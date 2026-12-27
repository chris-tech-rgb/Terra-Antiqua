"""Rebuild and audit the lake contacts embedded in drainage.h, without editing it."""

import argparse
import csv
import math
import re
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import pairwise
from pathlib import Path

import numpy as np
import shapely
from estuary_contacts import cell, crossed, raster, shore_byte, terminals
from pyogrio.raw import read
from rasterio.warp import transform
from river_axes import LAKES, RESERVOIRS, RIVERS, SKIP
from waterways import GDW, GEODAR, SOURCES, features, fetch, polygons

NATURAL = ("Lake", "Alkaline Lake")
LIMIT = 0.05
E5 = 100000


class Margins:
    """Decode the renderer's sparse TAL1 blocks and sample at cell centres."""

    def __init__(self, file):
        self.data = file.read_bytes()
        if self.data[:8] != b"TAL1\xf0\x00\x00\x00":
            raise ValueError("Invalid inland margin header")
        self.offsets = np.frombuffer(self.data, "<u4", 64801, 8)
        self.origin = 8 + self.offsets.nbytes
        if self.origin + int(self.offsets[-1]) != len(self.data):
            raise ValueError("Invalid inland margin size")
        self.tile = lru_cache(maxsize=128)(self.decode)

    def decode(self, tid):
        pos, end = (self.origin + int(b) for b in self.offsets[tid : tid + 2])
        im = np.full((240, 240), 127, "i1")
        while pos < end:
            code = self.data[pos]
            pos += 1
            j, i = divmod(code % 100, 10)
            if code >= 200 or (code < 100 and pos + 576 > end):
                raise ValueError("Invalid inland margin block")
            tile = im[24 * j : 24 * j + 24, 24 * i : 24 * i + 24]
            if code >= 100:
                tile.fill(-127)
            else:
                tile[:] = np.frombuffer(self.data, "i1", 576, pos).reshape(24, 24)
                pos += 576
        return im

    def at(self, j, i):
        y, j = divmod(min(43199, max(0, j)), 240)
        x, i = divmod(i % 86400, 240)
        return int(self.tile(y * 360 + x)[j, i])

    def field(self, x, y):
        u, v = (180 + x) * 240 - 0.5, (90 - y) * 240 - 0.5
        i, j = math.floor(u), math.floor(v)
        a, b = u - i, v - j
        return (1 - b) * ((1 - a) * self.at(j, i) + a * self.at(j, i + 1)) + b * (
            (1 - a) * self.at(j + 1, i) + a * self.at(j + 1, i + 1)
        )


def key(point):
    return tuple(round(float(c) * E5) for c in point)


def valid_geometry(objects):
    bad = ~shapely.is_valid(objects)
    objects[bad] = shapely.make_valid(objects[bad])
    return objects


def river_sources(archive):
    streams, (kinds, nums) = features(archive, ["featurecla", "rivernum"])
    ends = defaultdict(list)
    axes = []
    for fid, (line, kind, num) in enumerate(zip(streams, kinds, nums, strict=True)):
        if kind not in ("River", "Lake Centerline") or num in SKIP:
            continue
        for part in shapely.get_parts(shapely.line_merge(line)):
            if kind == "Lake Centerline":
                for seq in (part.coords[:], part.coords[::-1]):
                    axes.append((fid, int(num), seq))
            elif num != 229 or part.bounds[3] >= 31.4:
                for i in (0, -1):
                    ends[int(num)].append((shapely.Point(part.coords[i]), part))
    return ends, axes


class Catalog:
    def __init__(self, files, canals):
        self.river, self.axes = river_sources(files[RIVERS])
        lakes, (self.kind,) = features(files[LAKES], ["featurecla"])
        self.lakes = shapely.STRtree(valid_geometry(lakes))
        self.natural = shapely.STRtree(lakes[np.isin(self.kind, NATURAL)])
        dams, _ = features(str(files[GDW]) + RESERVOIRS, ["GDW_ID"])
        self.reservoirs = shapely.STRtree(valid_geometry(dams))
        gdw, _ = features(str(files[GDW]) + "!GDW_v1_0_shp/GDW_barriers_v1_0.shp", [])
        geo = str(files[GEODAR]) + "!GeoDAR_v10_v11/GeoDAR_v11_"
        geodams, _ = features(geo + "dams.shp", [])
        self.barriers = shapely.STRtree(np.concatenate([gdw, geodams]))
        data, _, wkb, _ = read(geo + "reservoirs.shp", columns=[])
        self.crs = data["crs"]
        self.geo = shapely.STRtree(valid_geometry(shapely.from_wkb(wkb)))
        cuts = []
        for row in canals.read_text("ascii").splitlines():
            tokens = row.split("\t")[3].split()
            cuts.append(
                shapely.LineString([tuple(map(float, p.split(","))) for p in tokens])
            )
        if not cuts:
            raise ValueError("Missing canal exclusion geometry")
        self.canals = shapely.STRtree(cuts)

    def blocked(self, path):
        if len(self.reservoirs.query(path, predicate="intersects")):
            return "gdw_reservoir"
        if len(self.barriers.query(path, predicate="dwithin", distance=0.001)):
            return "near_barrier"
        if len(self.canals.query(path, predicate="dwithin", distance=0.02)):
            return "near_canal"
        points = shapely.get_coordinates(shapely.segmentize(path, 0.0001))
        xy = np.column_stack(transform("EPSG:4326", self.crs, *points.T))
        if len(self.geo.query(shapely.LineString(xy), predicate="intersects")):
            return "geodar_reservoir"
        return ""


def retained_lakes(files):
    # Independent support for the audit, at the pre-simplification vector scale.
    layers = polygons(files)
    return shapely.STRtree(np.concatenate([g for g, v in layers if v == 2]))


class Masks:
    def __init__(self, data, pack):
        self.wet = raster(data, pack, "waterways/waterways.u8", "u1")
        self.shore = raster(data, pack, "waterways/distance.i8", "i1")
        self.delta = np.memmap(pack / "floodplains.u8", "u1", "r", shape=self.wet.shape)
        self.margins = Margins(pack / "lake-margins.bin")

    def sample(self, xy):
        return shore_byte(self.shore, *xy), self.margins.field(*xy)

    def corridor(self, path):
        entered = False
        for a, b in pairwise(np.asarray(path.coords)):
            for k in crossed(a, b):
                if self.delta[k]:
                    return "delta"
                value = self.wet[k]
                if value != 2 and (entered or value != 4):
                    return "interrupted_water_corridor"
                entered = value == 2
        if not entered:
            return "missing_class_2"
        under = False
        for q in shapely.get_coordinates(shapely.segmentize(path, 0.0002)):
            value = shore_byte(self.shore, *q)
            if under and value >= 0:
                return "coarse_shore_reversal"
            under = value < 0
        return ""


def prefix(start, seq, masks, lakes):
    """Follow a source path up to its first common wet position."""
    points = [start]
    if math.dist(start, seq[0]) > 0.00001:
        points.append(tuple(np.round(seq[0], 5)))
    points.extend(tuple(np.round(p, 5)) for p in seq[1:])
    length = 0.0
    for i, (a, b) in enumerate(pairwise(points)):
        distance = math.dist(a, b)
        steps = max(1, math.ceil(distance / 0.0005))
        for h in range(1, steps + 1):
            length += distance / steps
            if length > LIMIT:
                return "no_common_water_in_range"
            q = tuple(round(x + (y - x) * h / steps, 5) for x, y in zip(a, b))
            k = cell(*q)
            if masks.delta[k]:
                return "delta"
            if masks.wet[k] not in (2, 4):
                return "interrupted_water_corridor"
            if masks.wet[k] == 2:
                far, fine = masks.sample(q)
                if (
                    far < -2
                    and fine < -1
                    and len(lakes.query(shapely.Point(q), predicate="within"))
                ):
                    return shapely.LineString(points[: i + 1] + [q])
    return "source_ends_before_contact"


def try_contact(source, vertices, masks, catalog):
    fid, number, seq = source
    start, previous = vertices
    p = shapely.Point(start)
    q = shapely.Point(previous)
    mouth = shapely.Point(seq[0])
    # The same original unbranched reach has to support both outgoing vertices.
    if not any(
        mouth.distance(end) < 0.001
        and p.distance(end) < 0.001
        and max(p.distance(reach), q.distance(reach)) <= 0.00002
        for end, reach in catalog.river[number]
    ):
        return "different_or_missing_source_reach"
    k = cell(*start)
    if masks.delta[k]:
        return "delta"
    if masks.wet[k] not in (2, 4):
        return "interrupted_water_corridor"
    far, fine = masks.sample(start)
    if far < -5 and fine < -1 and masks.wet[k] == 2:
        return "already_submerged"
    if far > 50:
        return "outside_coarse_shore_band"
    path = prefix(start, seq, masks, catalog.lakes)
    if isinstance(path, str):
        return path
    if not path.is_simple or path.length > LIMIT:
        return "invalid_or_long_prefix"
    hits = catalog.lakes.query(path, predicate="intersects")
    if len(hits) != 1 or catalog.kind[hits[0]] not in NATURAL:
        return "ambiguous_or_artificial_lake"
    lake_id = int(hits[0])
    lake = catalog.lakes.geometries[lake_id]
    if (
        path.difference(lake).length > 0.004
        or path.intersection(lake).geom_type != "LineString"
    ):
        return "source_shore_mismatch"
    reason = masks.corridor(path) or catalog.blocked(path)
    if reason:
        return reason
    return fid, lake_id, tuple(map(key, path.coords))


def classify(ends, catalog, masks, retained):
    points = shapely.points([start for start, _ in ends])
    tree = shapely.STRtree(points)
    matches = defaultdict(list)
    ambiguous = set()
    for source in catalog.axes:
        hits = tree.query(
            shapely.Point(source[2][0]), predicate="dwithin", distance=0.001
        )
        if len(hits) == 1:
            matches[hits[0]].append(source)
        else:
            ambiguous.update(hits)

    def nearby(index):
        return set(index.query(points, predicate="dwithin", distance=LIMIT)[0])

    ne, hydro = nearby(catalog.natural), nearby(retained)
    removed = set(
        catalog.reservoirs.query(points, predicate="dwithin", distance=0.001)[0]
    )
    contacts, records = [], []
    for i, (start, previous) in enumerate(ends):
        k = cell(*start)
        far, fine = masks.sample(start)
        wet = int(masks.wet[k])
        if i not in ne and i not in hydro:
            status = "no_nearby_natural_polygon"
        elif i in matches:
            attempts = [
                try_contact(s, (start, previous), masks, catalog) for s in matches[i]
            ]
            approved = [p for p in attempts if isinstance(p, tuple)]
            if len(approved) == 1:
                contacts.append(approved[0])
                status = "contact"
            elif approved:
                status = "ambiguous_centerlines"
            else:
                status = min(attempts)
        elif wet in (3, 5) or i in removed:
            status = "at_impoundment"
        elif masks.delta[k]:
            status = "delta"
        elif wet == 1:
            status = "marine"
        elif wet == 2 and far < 0 and fine < 0:
            status = "already_submerged"
        elif i in ambiguous:
            status = "nonunique_terminal"
        else:
            status = "no_source_centerline"

        records.append(
            (
                i // 2 + 1,
                "end" if i % 2 else "start",
                *start,
                int(i in ne),
                int(i in hydro),
                int(i in removed),
                int(masks.delta[k]),
                wet,
                f"{far:.5f}",
                f"{fine:.5f}",
                len(matches[i]),
                status,
            )
        )
    return sorted(contacts), records


def validate(contacts, ends, masks, retained, pack):
    # Re-read quantised output independently from the floating-point search.
    counts = Counter(key(start) for start, _ in ends)
    shaped = pack / "channel-form.tsv"
    if shaped.exists():
        keys = []
        for row in shaped.read_text("ascii").splitlines():
            coords = row.split("\t")[2].split()
            for token in (coords[0], coords[-1]):
                keys.append(key(map(float, token.split(","))))
        if Counter(keys) != counts:
            raise ValueError("Channel-form endpoints differ from river axes")
    if not contacts or len({p[0] for _, _, p in contacts}) != len(contacts):
        raise ValueError("Missing or duplicate lake contacts")
    report = []
    for fid, lake_id, xy in contacts:
        path = shapely.LineString(np.asarray(xy) / E5)
        x, y = path.coords[-1]
        j, i = cell(x, y)
        far, fine = masks.sample((x, y))
        # Every interpolation neighbour sees a closer lake than marine cell.
        # Full-resolution near view uses a smooth blend close to the shore.
        sea = (masks.wet[j - 2 : j + 3, i - 2 : i + 3] == 1).any()
        t = min(1, max(0, (abs(far) * 4 / 127 - 0.65) / 0.85))
        weight = 1 - t * t * (3 - 2 * t)
        near = (1 - weight) * far + weight * fine * (127 / 384)
        if (
            counts[xy[0]] != 1
            or sea
            or masks.corridor(path)
            or far >= -2
            or fine >= -1
            or near >= 0
        ):
            raise ValueError(f"Failed two-scale contact at {xy[0]}")
        point = shapely.Point(x, y)
        offset = point.distance(retained.geometries[retained.nearest(point)])
        report.append(
            (
                fid,
                lake_id,
                *path.coords[0],
                x,
                y,
                len(xy) - 1,
                f"{path.length:.7f}",
                f"{far:.6f}",
                f"{fine:.6f}",
                f"{near:.6f}",
                f"{offset:.9f}",
            )
        )
    return report


def initializer(contacts):
    def fmt(xy):
        return "{" + str(xy[0]) + ", " + str(xy[1]) + "}"

    lines = []
    for fid, lid, points in contacts:
        tail = ", ".join(map(fmt, points[1:]))
        lines.append(f"        {{{fmt(points[0])}, {{{tail}}}}}, // {fid}/{lid}\n")
    return "".join(lines)


def check_table(header, contacts):
    text = header.read_text(encoding="utf8")
    table = text.split(">> contacts = {", 1)[1].split("};", 1)[0]
    actual = []
    for entry, fid, lid in re.findall(r"([^/]+)//\s*(\d+)/(\d+)", table):
        points = tuple(
            (int(x), int(y)) for x, y in re.findall(r"\{(-?\d+),\s*(-?\d+)\}", entry)
        )
        actual.append((int(fid), int(lid), points))
    if actual != contacts:
        extra = set(actual) - set(contacts)
        missing = set(contacts) - set(actual)
        raise ValueError(
            f"Contact table mismatch: {len(extra)} unexpected, {len(missing)} missing"
        )


def tsv(file, fields, rows):
    with file.open("w", encoding="ascii", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(fields.split())
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for field in ("cache", "data", "pack", "canals", "output"):
        parser.add_argument("--" + field, type=Path, required=True)
    parser.add_argument(
        "--check", type=Path, help="Compare the rebuilt rows to a drainage.h header"
    )
    args = parser.parse_args()
    files = {name: fetch(args.cache, name) for name in SOURCES}
    ends = list(terminals(args.pack / "river-axes.tsv"))
    masks = Masks(args.data, args.pack)
    retained = retained_lakes(files)
    catalog = Catalog(files, args.canals)
    contacts, records = classify(ends, catalog, masks, retained)
    report = validate(contacts, ends, masks, retained, args.pack)
    out = args.output
    out.mkdir(exist_ok=True, parents=True)
    (out / "contacts.inc").write_text(
        initializer(contacts), encoding="ascii", newline="\n"
    )
    tsv(
        out / "endpoints.tsv",
        "row side lon lat natural_earth hydrolakes gdw delta class far_byte fine_byte candidates status",
        records,
    )
    tsv(
        out / "contacts.tsv",
        "axis lake from_lon from_lat to_lon to_lat segments degrees far_byte fine_byte near_equivalent vector_gap",
        report,
    )
    totals = Counter(row[-1] for row in records)
    summary = [
        f"Endpoints: {len(records)}",
        f"Near a Natural Earth lake or alkaline lake: {sum(row[4] for row in records)}",
        f"Near a retained HydroLAKES polygon: {sum(row[5] for row in records)}",
        f"Near either source: {sum(row[4] or row[5] for row in records)}",
        f"Contacts: {len(contacts)}",
        f"Lake records: {len({c[1] for c in contacts})}",
        f"Segments before corner rounding: {sum(row[6] for row in report)}",
        f"Inside unsmoothed retained polygons: {sum(float(r[-1]) == 0 for r in report)}",
        f"Largest unsmoothed offset in degrees: {max(float(r[-1]) for r in report)}",
        "",
        "Endpoint classification",
        *(f"{k}: {v}" for k, v in sorted(totals.items())),
    ]
    (out / "summary.txt").write_text(
        "\n".join(summary) + "\n", encoding="ascii", newline="\n"
    )
    print("\n".join(summary))
    if args.check:
        check_table(args.check, contacts)
        print("All embedded contacts match")


if __name__ == "__main__":
    main()
