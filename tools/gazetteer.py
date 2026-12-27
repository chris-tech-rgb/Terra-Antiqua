"""Build offline feature identities, relationships and a one-degree hit index."""

import argparse
import hashlib
import re
import struct
import unicodedata
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from itertools import combinations
from pathlib import Path

import numpy as np
import place_names as pn
import river_axes as ra
import shapely
import waterways as water
from pyogrio.raw import read

HEADER = "id\tcategory\tlon\tlat\ten\tzh\tregion\taliases\tsource"
SOURCES = {
    "marine": "NE-M",
    "region": "NE-G",
    "point": "NE-P",
    "river": "NE-R",
    "lake": "NE-L",
}
REGIONS = {
    "Africa",
    "Asia",
    "Europe",
    "North America",
    "South America",
    "Oceania",
    "Antarctica",
    "Australasia",
}
MICRO = 1_000_000
BREAK = -2_147_483_648


def tidy(s):
    return " ".join(str(s or "").replace("|", " ").split())


def fold(s):
    return "".join(
        c
        for c in unicodedata.normalize("NFKD", s.casefold())
        if not unicodedata.combining(c)
    )


def variants(row):
    names = []
    for key in ("name", "name_alt", "namealt", "name_zht"):
        s = tidy(row.get(key))
        if not s or len(s) > 150 or pn.ARTIFICIAL.search(s):
            continue
        names += re.split(r";\s*| / ", s)
    return names


@dataclass
class Feature:
    key: str
    category: int
    en: str
    zh: str
    source: str
    region: str = ""
    aliases: list = field(default_factory=list)
    parts: list = field(default_factory=list)
    labels: list = field(default_factory=list)
    anchor: tuple | None = None

    def record(self):
        x, y = self.anchor
        seen = {self.en.casefold(), self.zh.casefold()}
        extra = []
        for v in [*self.aliases, self.en]:
            for s in [tidy(v), fold(tidy(v))]:
                if s and s.casefold() not in seen:
                    extra.append(s)
                    seen.add(s.casefold())
        return "\t".join(
            [
                self.key,
                str(self.category),
                f"{x:.7f}",
                f"{y:.7f}",
                self.en,
                self.zh,
                self.region,
                "|".join(extra),
                self.source,
            ]
        )


def get_source(names):
    rows = []
    for group in SOURCES:
        for fid, g, r in pn.load(names, group):
            info = pn.describe(group, fid, r)
            if group == "river":
                if r["featurecla"] not in ("River", "River (Intermittent)") or (
                    int(r["rivernum"]) in ra.SKIP and not info
                ):
                    continue
                if info is None:
                    text = r["name_en"] or r["name"] or "Unnamed river"
                    info = ("river", text, text)
            if not info:
                continue
            rows.append((group, fid, g, r, info))
    return rows


def identities(rows):
    # Source Q identifiers are occasionally reused for unrelated namesakes.
    # Require local geographic consistency before merging records.
    parent = list(range(len(rows)))

    def root(i):
        while i != parent[i]:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    families = defaultdict(list)
    for i, (group, fid, g, row, info) in enumerate(rows):
        q = row.get("wikidataid")
        if group == "river":
            n = int(row["rivernum"])
            families[(group, "number", n, fid if n == 303 else None)].append(i)
        if q:
            families[(group, "link", q, fold(info[1]), pn.CATEGORY[info[0]])].append(i)
    for key, members in families.items():
        for a, b in combinations(members, 2):
            ga, gb = rows[a][2], rows[b][2]
            if (
                key[1] == "number"
                or ga.distance(gb) < (0.65 if key[0] == "river" else 0.05)
                or (key[0] == "marine" and key[2] in ("Q97", "Q98"))
            ):
                parent[root(b)] = root(a)
    by_group = defaultdict(list)
    for i in range(len(rows)):
        by_group[root(i)].append(i)
    keys = {}
    for members in by_group.values():
        group = rows[members[0]][0]
        fid = min(rows[i][1] for i in members)
        if group == "river":
            num = min(int(rows[i][3]["rivernum"]) for i in members)
            key = f"river-{num}" + (f"-{fid}" if num == 303 else "")
        else:
            key = f"{group}-{fid}"
        for i in members:
            keys[i] = key
    if len(set(keys.values())) != len(by_group):
        raise ValueError("Source key collision")
    return keys


def labels(pack, names):
    rows = get_source(names)
    keys = identities(rows)
    objects = {}
    candidates = defaultdict(list)
    river_ids = {}
    for i, (group, fid, g, r, info) in enumerate(rows):
        key = keys[i]
        kind, en, zh = info
        cat = pn.CATEGORY[kind]
        # The source label polygon for the Anatolian peninsula inherits
        # the wrong continental index. This only changes the catalogue.
        reg = "Asia" if key == "region-705" and en == "Anatolia" else r.get("region")
        item = objects.setdefault(
            key,
            Feature(
                key,
                cat,
                tidy(en),
                tidy(zh),
                SOURCES[group],
                reg if reg in REGIONS else "",
            ),
        )
        item.aliases.extend(
            [en, zh, *variants(r)] if not (group == "river" and fid == 985) else [en]
        )
        item.parts.append(g)
        candidates[(cat, en, zh, kind)].append((key, g))
        if group == "river":
            river_ids[fid] = key
    content = (pack / "names.tsv").read_text("utf8")
    pn.check(content)
    match = []
    for line in content.splitlines()[1:]:
        cat, x, y, rank, en, zh, kind = line.split("\t")
        xy = float(x), float(y)
        hits = candidates[(int(cat), en, zh, kind)]
        d, key = min((g.distance(shapely.Point(xy)), key) for key, g in hits)
        if d > 1e-7:
            raise ValueError(f"Unmatched label {en}")
        if objects[key].category != int(cat):
            raise ValueError("Mixed categories in " + key)
        objects[key].labels.append((int(rank), xy))
        match.append(key)
    for item in objects.values():
        if item.labels:
            item.anchor = min(item.labels, key=lambda pair: pair[0])[1]
        else:
            geom = max(item.parts, key=lambda p: p.length)
            point = (
                geom.interpolate(0.5, normalized=True)
                if item.source == "NE-R"
                else geom.representative_point()
            )
            item.anchor = point.coords[0]
    print("Natural Earth objects", len(objects), "labels", len(match), flush=True)
    return objects, river_ids, match


def output_table(path, items):
    path.write_text(
        HEADER + "\n" + "\n".join(o.record() for o in items) + "\n",
        encoding="utf8",
        newline="\n",
    )


def retained(cache):
    # Reuse the identical water selection. Source IDs are recovered by a
    # second read of the same pinned archive and exact WKB equality.
    files = {}
    for name, (_, size, digest) in water.SOURCES.items():
        path = cache / name
        if not path.is_file() and name.startswith("ne_"):
            path = cache.parent / name
        with path.open("rb") as stream:
            if (
                path.stat().st_size != size
                or hashlib.file_digest(stream, "sha256").hexdigest() != digest
            ):
                raise ValueError("Unexpected water file " + name)
        files[name] = path
    selected = np.concatenate([polys for polys, v in water.polygons(files) if v == 2])
    lookup = {g.bounds: i for i, g in enumerate(selected)}
    if len(lookup) != len(selected):
        raise ValueError("Ambiguous lake bounds")
    fields = ["Hylak_id", "Lake_name", "Continent", "Lake_type", "Lake_area"]
    meta, _, wkb, columns = read(
        str(files[water.LAKES]) + water.SHAPE,
        columns=fields,
        where="Lake_area >= 5 OR Lake_type <> 1",
    )
    if list(meta["fields"]) != fields:
        raise ValueError("Lake metadata field order changed")
    labels = {}
    for i, block in enumerate(wkb):
        g = shapely.from_wkb(block)
        j = lookup.get(g.bounds)
        if j is not None and g.equals_exact(selected[j], 0):
            labels[j] = tuple(col[i] for col in columns)
    if len(labels) != len(selected):
        raise ValueError("Missing lake metadata")
    print(
        "Retained lakes",
        len(labels),
        "coordinates",
        shapely.get_num_coordinates(selected).sum(),
        flush=True,
    )
    return selected, [labels[k] for k in range(len(selected))]


GAUGES = [
    (
        "river-santa-cruz-az",
        "USGS Professional Paper 1584, Cortaro reach",
        "https://pubs.usgs.gov/pp/1584/report.pdf#page=70",
    ),
    (
        "river-beiluo",
        "Acta Ecologica Sinica, table 1, Zhuangtou",
        "https://stxb.ijournals.cn/stxb/article/html/stxb201710121828",
    ),
    (
        "river-li-guangxi",
        "Guangxi Department of Ecology and Environment, Mopanshan section, row 28",
        "https://sthjt.gxzf.gov.cn/zfxxgk/zfxxgkgl/fdzdgknr/ghjg/hbgh/P020250120565430347340.pdf#page=18",
    ),
]


def coordinates(row):
    return np.fromstring(row[2].replace(",", " "), sep=" ").reshape(-1, 2)


def network(pack, names, objects, river_ids):
    raw = (pack / "river-axes.tsv").read_text("ascii").splitlines()
    network = [
        s.split("\t")
        for s in (pack / "river-network.tsv").read_text("ascii").splitlines()
    ]
    channel = [
        s.split("\t")
        for s in (pack / "channel-form.tsv").read_text("ascii").splitlines()
    ]
    if len(raw) != len(channel) or len(network) < len(raw):
        raise ValueError("Missing reference channel rows")
    sources = []
    keys = []
    labels = []
    for fid, g, r in pn.load(names, "river"):
        num = int(r["rivernum"])
        if r["featurecla"] != "River" or num in ra.SKIP:
            continue
        name = ra.ascii_name(
            ra.NAMES.get(num) or r["name_en"] or r["name"] or "Unnamed river"
        )
        rank = 0 if r["scalerank"] <= 3 else 1 if r["scalerank"] <= 6 else 2
        sources.append(g)
        keys.append(river_ids[fid])
        labels.append([name, str(rank)])
    index = shapely.STRtree(sources)
    ids = []
    arms = defaultdict(set)
    terminal_rows = defaultdict(set)
    for i, s in enumerate(raw):
        row = s.split("\t")
        if row[:2] != channel[i][:2] or row[:2] != network[i][:2]:
            raise ValueError("Unexpected channel label sequence")
        p = coordinates(row)
        start = shapely.Point(p[0])
        candidates = index.query(start, predicate="dwithin", distance=0.00004)
        matches = {
            keys[k]
            for k in candidates
            if labels[k] == row[:2]
            and sources[k].distance(shapely.Point(p[-1])) < 0.00004
        }
        if len(matches) != 1:
            raise ValueError(
                f"Unresolved feature for source row {i + 1} {row[:2]} {matches}"
            )
        obj = matches.pop()
        ids.append(obj)
        vertices = network[i][2].split()
        for pt in (vertices[0], vertices[-1]):
            terminal_rows[(row[0], pt)].add(obj)
    for i, row in enumerate(network[len(raw) :], len(raw)):
        pts = row[2].split()
        hits = terminal_rows[(row[0], pts[0])]
        if len(hits) != 1:
            hits = hits & terminal_rows[(row[0], pts[-1])]
        if len(hits) != 1:
            raise ValueError(f"Unresolved connector {i + 1}")
        ids.append(next(iter(hits)))
    for k in set(river_ids.values()):
        objects[k].parts = []
    # Find shared vertices only at channel terminals. A crossing in the
    # interior of two polylines does not establish a confluence.
    for key, row in zip(ids, network, strict=True):
        seq = row[2].split()
        for p in (seq[0], seq[-1]):
            arms[p].add(key)
        objects[key].parts.append(shapely.LineString(coordinates(row)))
    endpoints = []
    owners = []
    for key, row in zip(ids, network, strict=True):
        seq = row[2].split()
        for p in seq:
            if p in arms:
                arms[p].add(key)
        for p in (seq[0], seq[-1]):
            endpoints.append(tuple(map(float, p.split(","))))
            owners.append(key)
    joins = {
        (a, "junction", b)
        for members in arms.values()
        for a, b in combinations(sorted(members), 2)
    }
    for key in set(river_ids.values()):
        item = objects[key]
        if item.parts:
            close = min(
                item.parts, key=lambda g: g.distance(shapely.Point(item.anchor))
            )
            item.anchor = close.interpolate(
                close.project(shapely.Point(item.anchor))
            ).coords[0]
        else:
            item.parts = [shapely.Point(item.anchor)]
    print(
        "Network",
        len(ids),
        "objects",
        len(set(ids)),
        "junctions",
        len(joins),
        flush=True,
    )
    return ids, joins, shapely.points(endpoints), owners


def gauge_entries(objects):
    # Independent observation anchors, never additional channel segments.
    for code, x, y, en, region in [
        (
            "river-santa-cruz-az",
            -111.09389,
            32.35111,
            "Santa Cruz River",
            "North America",
        ),
        ("river-beiluo", 109.83333, 35.03333, "Beiluo River", "Asia"),
        ("river-li-guangxi", 110.4286, 25.1492, "Li River", "Asia"),
    ]:
        objects[code] = Feature(
            code, 3, en, en, "GAUGE", region, parts=[shapely.Point(x, y)], anchor=(x, y)
        )


def lake_join(objects, lakes, rows, points, owners, joins):
    # Match one large lake to at most one named label, allowing for the
    # source shorelines to differ. Ignore small neighbouring basins.
    named = [
        (k, g)
        for k, o in objects.items()
        if o.category == 2 and o.source == "NE-L"
        for g in o.parts
    ]
    shores = shapely.STRtree([g.boundary for _, g in named])
    river, body = shores.query(points, predicate="dwithin", distance=0.00004)
    for a, b in zip(river, body):
        joins.add((owners[a], "lake-contact", named[b][0]))
    index = shapely.STRtree(lakes)
    centres = shapely.point_on_surface(lakes)
    merged = {}
    choices = []
    for key, item in objects.items():
        if item.category != 2:
            continue
        lake = max(item.parts, key=lambda p: p.area)
        hits = index.query(lake)
        for i in hits:
            g = lakes[i]
            if not 0.35 <= g.area / lake.area <= 2.85:
                continue
            if not (g.covers(shapely.Point(item.anchor)) or lake.covers(centres[i])):
                continue
            a = lake.intersection(g).area
            match = min(a / g.area, a / lake.area)
            if match >= 0.56:
                choices.append((match, key, int(i)))
    paired = set()
    for _, key, i in sorted(choices, reverse=True):
        if i not in merged and key not in paired:
            merged[i] = key
            paired.add(key)
    print("Named lake matches", len(merged), flush=True)
    # This is an approximate pick boundary for the existing lake mask.
    # Keep topology at the source for membership and outlet tests.
    simplified = shapely.simplify(lakes, 0.00145, preserve_topology=False)
    keys = {}
    for i in sorted(range(len(rows)), key=lambda k: rows[k][0]):
        hid, raw, cont, _, _ = rows[i]
        name = tidy(raw)
        if pn.ARTIFICIAL.search(name):
            name = ""
        if i in merged:
            key = merged[i]
            item = objects[key]
            item.source = "NE-L+HL"
            item.aliases.extend([name] if name else [])
        else:
            key = f"hydro-{hid}"
            text = name or "Unnamed lake"
            item = Feature(key, 2, text, text, "HL")
            objects[key] = item
        g = simplified[i]
        if g.is_empty or not g.is_valid:
            g = lakes[i]
        if item.anchor is None or not g.covers(shapely.Point(item.anchor)):
            item.anchor = g.representative_point().coords[0]
        item.parts = [g]
        item.region = cont if cont in REGIONS else ""
        keys[i] = key
    r, c = index.query(points, predicate="dwithin", distance=0.00004)
    for a, b in zip(r, c):
        if lakes[b].boundary.distance(points[a]) <= 0.00004:
            joins.add((owners[a], "lake-contact", keys[b]))
    print(
        "Lake contacts", sum(rel == "lake-contact" for a, rel, b in joins), flush=True
    )
    return paired


def write_ids(output, name, keys):
    (output / name).write_text(
        "id\n" + "\n".join(keys) + "\n", encoding="ascii", newline="\n"
    )


def singles(geometry):
    if geometry.is_empty:
        return
    if geometry.geom_type in ("LineString", "Polygon", "Point"):
        yield geometry
    elif hasattr(geometry, "geoms"):
        for member in geometry.geoms:
            yield from singles(member)


def encode(part):
    if part.geom_type == "Point":
        kind = 0
        points = np.rint(np.asarray(part.coords) * MICRO).astype("<i4")
    elif part.geom_type == "LineString":
        kind = 1
        points = np.rint(np.asarray(part.coords) * MICRO).astype("<i4")
    else:
        kind = 2
        points = np.rint(np.asarray(part.exterior.coords) * MICRO).astype("<i4")
    x, y = points.min(axis=0)
    u, v = points.max(axis=0)
    if kind == 2 and len(part.interiors):
        rings = [points]
        separator = np.full((1, 2), BREAK, dtype="<i4")
        for ring in part.interiors:
            pts = np.rint(np.asarray(ring.coords) * MICRO).astype("<i4")
            if len(pts) >= 4:
                rings.extend((separator, pts))
        points = np.concatenate(rings)
    return kind, points, (int(x), int(y), int(u), int(v))


def spatial(path, items):
    cells = [[] for _ in range(64800)]
    parts = bytearray()
    points = bytearray()
    kinds = Counter()
    for obj, item in enumerate(items):
        count = 0
        for source in item.parts:
            for g in singles(source):
                kind, coords, box = encode(g)
                w, s, e, n = box
                if (
                    min(w, s) < -180 * MICRO
                    or e > 180 * MICRO
                    or s < -90 * MICRO
                    or n > 90 * MICRO
                ):
                    raise ValueError(f"Invalid bounds for {item.key} {box}")
                part = len(parts) // 32
                parts.extend(
                    struct.pack("<4I4i", obj, kind, len(points) // 8, len(coords), *box)
                )
                points.extend(coords.tobytes())
                count += 1
                kinds[kind] += 1
                # Include both closed sides of a cell-border hit. An exact
                # longitude of +180 or -180 is accessible from either side.
                left = max(0, 180 + w // MICRO)
                right = min(359, 180 + e // MICRO)
                top = max(0, min(179, 90 + (-n) // MICRO))
                bottom = min(179, 90 + (-s) // MICRO)
                for y in range(top, bottom + 1):
                    for x in range(left, right + 1):
                        cells[y * 360 + x].append(part)
                    if w == -180 * MICRO and right != 359:
                        cells[y * 360 + 359].append(part)
                    if e == 180 * MICRO and left != 0:
                        cells[y * 360].append(part)
        if not count:
            raise ValueError("Empty spatial object " + item.key)
    starts = np.r_[0, np.cumsum(list(map(len, cells)))].astype("<u4")
    refs = np.fromiter(
        (x for cell in cells for x in cell), dtype="<u4", count=int(starts[-1])
    )
    print(
        "Spatial",
        dict(kinds),
        "points",
        len(points) // 8,
        "refs",
        len(refs),
        "largest cell",
        max(map(len, cells)),
        flush=True,
    )
    with path.open("wb") as f:
        f.write(
            struct.pack(
                "<4s4I",
                b"TAO1",
                len(items),
                len(parts) // 32,
                len(points) // 8,
                len(refs),
            )
        )
        f.write(starts.tobytes())
        f.write(refs.tobytes())
        f.write(parts)
        f.write(points)


def verify(output):
    head, *table = (output / "objects.tsv").read_text("utf8").splitlines()
    rows = [line.split("\t") for line in table]
    ids = {row[0] for row in rows}
    if (
        head != HEADER
        or len(ids) != len(rows)
        or any(len(r) != 9 or not 0 <= int(r[1]) <= 9 for r in rows)
    ):
        raise ValueError("Invalid object table")
    for tag, base, header in [
        ("objects-labels.tsv", "names.tsv", 1),
        ("river-ids.tsv", "river-network.tsv", 0),
    ]:
        h, *entries = (output / tag).read_text("ascii").splitlines()
        if (
            h != "id"
            or not set(entries) <= ids
            or len(entries)
            != len((output / base).read_text("utf8").splitlines()) - header
        ):
            raise ValueError("Linkage order check failed")
    for line in (output / "object-links.tsv").read_text("ascii").splitlines()[1:]:
        a, rel, b = line.split("\t")
        if (
            a not in ids
            or b not in ids
            or a == b
            or rel not in ("junction", "lake-contact")
        ):
            raise ValueError("Invalid object relationship")
    blob = output / "objects.bin"
    with blob.open("rb") as f:
        magic, n, k, v, r = struct.unpack("<4s4I", f.read(20))
        if (
            magic != b"TAO1"
            or n != len(rows)
            or blob.stat().st_size != 20 + 64801 * 4 + r * 4 + k * 32 + v * 8
        ):
            raise ValueError("Bad index size")
        offsets = np.fromfile(f, "<u4", 64801)
        refs = np.fromfile(f, "<u4", r)
        parts = np.fromfile(f, "<u4", k * 8).reshape(-1, 8)
        xy = np.fromfile(f, "<i4", v * 2).reshape(-1, 2)
    if (
        offsets[0] != 0
        or offsets[-1] != r
        or np.any(offsets[1:] < offsets[:-1])
        or refs.max() >= k
        or len(np.unique(refs)) != k
    ):
        raise ValueError("Invalid cell postings")
    if (
        parts[:, 0].max() >= n
        or len(np.unique(parts[:, 0])) != n
        or parts[:, 1].max() > 2
        or np.any(parts[:, 2] + parts[:, 3] > v)
    ):
        raise ValueError("Invalid spatial records")
    normal = xy[:, 0] != BREAK
    if np.any(np.abs(xy[normal]) > [180 * MICRO, 90 * MICRO]) or np.any(
        xy[~normal, 1] != BREAK
    ):
        raise ValueError("Invalid coordinate")
    print(
        "Verified",
        len(ids),
        "IDs",
        k,
        "parts",
        v,
        "vertex slots",
        blob.stat().st_size,
        "bytes",
        flush=True,
    )


def build(args):
    output = args.pack
    objects, river_ids, refs = labels(output, args.names)
    ids, joins, points, owners = network(output, args.names, objects, river_ids)
    gauge_entries(objects)
    selected, info = retained(args.water)
    lake_join(objects, selected, info, points, owners, joins)
    items = list(objects.values())
    print(
        "By category",
        sorted(Counter(item.category for item in items).items()),
        flush=True,
    )
    print(
        "By source", sorted(Counter(item.source for item in items).items()), flush=True
    )
    output_table(output / "objects.tsv", items)
    write_ids(output, "objects-labels.tsv", refs)
    write_ids(output, "river-ids.tsv", ids)
    for filename, header, records in [
        ("object-links.tsv", "from\trelation\tto", sorted(joins)),
        ("gauge-sources.tsv", "id\tsource\turl", GAUGES),
    ]:
        (output / filename).write_text(
            header + "\n" + "".join("\t".join(line) + "\n" for line in records),
            encoding="ascii",
            newline="\n",
        )
    spatial(output / "objects.bin", items)
    verify(output)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pack", type=Path, required=True)
    parser.add_argument("--water", type=Path)
    parser.add_argument("--names", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if args.check:
        verify(args.pack)
    elif not args.names or not args.water:
        parser.error("--names and --water are required for a build")
    else:
        build(args)
