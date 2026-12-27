"""Build a checked WGS84 index of approved IHO-IOC GEBCO undersea names."""

import argparse
import hashlib
import itertools
import json
import math
import re
import time
import unicodedata
from collections import Counter, defaultdict
from pathlib import Path

import requests
from shapely import wkt
from shapely.geometry import Point

API = "https://www.ngdc.noaa.gov/gazetteer/api/v1/feature"
ARCGIS = (
    "https://services2.arcgis.com/C8EMgrsFcRFL6LrL/arcgis/rest/services/"
    "Undersea_Features/FeatureServer"
)
CREDIT = "IHO-IOC GEBCO Gazetteer of Undersea Feature Names, www.gebco.net"
# Pin the ordered API records and the independent feature service membership.
API_SHA = "fd2aa87d06b3b13ecb4c95b0b43d7c2264586e1f5dd1405d7a7f6a8b0fc944bc"
INDEX_SHA = "b1e694cd80b5b6505f7dceccf0ac6aa3c1e8781e12fdeca5eb546243bc2f5021"
LAYERS = (("points", 2646), ("paths", 1136), ("rings", 1695))
TOTAL = 5358
SINGULAR = {
    "Seamounts": "Seamount",
    "Hills": "Hill",
    "Canyons": "Canyon",
    "Knolls": "Knoll",
    "Reefs": "Reef",
    "Guyots": "Guyot",
    "Banks": "Bank",
    "Ridges": "Ridge",
    "Valleys": "Valley",
    "Shoals": "Shoal",
    "Pingos": "Pingo",
    "Deeps": "Deep",
    "Calderas": "Caldera",
    "Mounds": "Mound",
    "Sea Valleys": "Sea Valley",
    "Bars": "Bar",
    "Seachannel": "Sea Channel",
    "UNKNOWN": "Unclassified",
}
# Each phrase is explicitly associated with this feature by its own source entry.
ALSO = {
    2993: "Four North Fracture Zone",
    3168: "Columbia Channel",
    3331: "West Mariana Basin",
    6040: "Rio Grande Oeste Plateau",
    6041: "Rio Grande Leste Plateau",
    6577: "Yaeyama Ridge",
    6750: "Mobil Seamount",
    6751: "Telecom Knoll",
    889613: "Zhongshabei Canyon Province",
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def signature(data):
    return digest(json.dumps(data, sort_keys=True, separators=(",", ":")).encode())


def clean(s):
    return unicodedata.normalize("NFC", " ".join(s.split()))


def read_page(cache, filename, url, offline, audit):
    path = cache / filename
    if not path.is_file():
        if offline:
            raise FileNotFoundError(path)
        for attempt in range(3):
            try:
                response = requests.get(url, timeout=(15, 75))
                response.raise_for_status()
                body = response.json()
                require(
                    "items" in body or "features" in body, f"Invalid page: {filename}"
                )
                part = path.with_suffix(".part")
                part.write_bytes(response.content)
                part.replace(path)
                break
            except requests.RequestException:
                if attempt == 2:
                    raise
                time.sleep(2 ** (attempt + 1))
    data = path.read_bytes()
    audit["inputs"].append({"file": filename, "url": url, "sha256": digest(data)})
    return json.loads(data)


def source(cache, offline, audit):
    features = []
    for page in range(1, math.ceil(TOTAL / 200) + 1):
        url = (
            API
            + f"?page={page}&itemsPerPage=200&order=featureId%3Aasc&approvalState=APPROVED"
        )
        data = read_page(cache, f"ncei-{page:02d}.json", url, offline, audit)
        require(
            data["totalItems"] == TOTAL
            and data["totalPages"] == math.ceil(TOTAL / 200)
            and data["page"] == page
            and data["itemsPerPage"] == 200
            and len(data["items"]) == min(200, TOTAL - len(features)),
            "Gazetteer release or page count changed",
        )
        features.extend(data["items"])
    ids = [int(row["featureId"]) for row in features]
    require(
        ids == sorted(set(ids)) and len(ids) == TOTAL, "Repeated or missing source ID"
    )
    require(
        all(row["approvalState"] == "APPROVED" for row in features),
        "Non-approved feature",
    )
    require(
        signature(features) == API_SHA,
        "Gazetteer has changed. Review a fresh snapshot first.",
    )
    audit["last_update"] = max(row["timeLastUpdated"] for row in features)
    # Check all IDs, names and classes against a second representation of the catalogue.
    service = []
    for layer, (geometry, size) in enumerate(LAYERS):
        for offset in range(0, size, 2000):
            url = (
                ARCGIS + f"/{layer}/query?where=1%3D1&outFields=*&returnGeometry=true"
                f"&orderByFields=OBJECTID&resultOffset={offset}&resultRecordCount=2000&f=json"
            )
            data = read_page(cache, f"arc-{layer}-{offset}.json", url, offline, audit)
            require(
                data["spatialReference"]["wkid"] == 4326
                and len(data["features"]) == min(2000, size - offset)
                and bool(data.get("exceededTransferLimit")) == (size > offset + 2000),
                f"Unexpected feature layer {layer}",
            )
            for row in data["features"]:
                fields = row["attributes"]
                require(
                    row["geometry"].get(geometry), "Missing feature service geometry"
                )
                service.append(
                    (int(fields["FEATURE_ID"]), fields["NAME"], fields["TYPE"])
                )
    require(
        signature(sorted(service)) == INDEX_SHA, "Feature service membership changed"
    )
    expected = {
        (int(r["featureId"]), clean(r["name"]), r["genericTerm"]) for r in features
    }
    require(
        expected == {(i, clean(n), t) for i, n, t in service},
        "Gazetteer and GIS index disagree",
    )
    audit["gis_layers"] = dict(LAYERS)
    return features


def aliases(row, accepted):
    specific, term = clean(row["name"]), row["genericTerm"]
    fid = int(row["featureId"])
    values = {}
    if " / " in specific:
        for part in specific.split(" / "):
            values[part + " " + term] = "Component of dual name"
    if fid == 1935:
        values["Medina Ridge"] = "Parenthetical name"
    note = clean(row.get("comments", ""))
    # Restrict matches to the reviewed formula. Exclude divided features and
    # other objects mentioned in the prose, including nearby islands.
    for alt in re.findall(
        r"(?:^|[.!?]\s+)Shown as ([^.;,]{1,64}) in the ACUF Gazetteer\.", note
    ):
        if " and " not in alt:
            values[alt.strip('"')] = "ACUF form reported by GEBCO"
    if fid in ALSO:
        require(ALSO[fid] in note, "Alias no longer documented")
        values[ALSO[fid]] = "Other name in GEBCO notes"
    return {k: v for k, v in values.items() if k.casefold() != accepted.casefold()}


def components(g):
    if g.geom_type.startswith("Multi") or g.geom_type == "GeometryCollection":
        for member in g.geoms:
            yield from components(member)
    else:
        require(
            not g.is_empty and g.geom_type in ("Point", "Polygon", "LineString"),
            "Unsupported or missing source geometry",
        )
        yield g


def coordinate(p):
    x, y = p
    if not -180 <= x <= 180:
        x = (x + 180) % 360 - 180
    require(-180 <= x <= 180 and -90 <= y <= 90, "Invalid position")
    return round(x, 10), round(y, 10)


def line_parts(path):
    # Keep each source segment on its short longitude arc. A cut contributes
    # one endpoint at each side of the map, without connecting the two edges.
    part = [path[0]]
    for x, y in path[1:]:
        u, v = part[-1]
        if abs(x - u) > 180:
            edge = math.copysign(180.0, u)
            shifted = x + 2 * edge
            require(shifted != u, "Ambiguous seam segment")
            at = round(v + (edge - u) * (y - v) / (shifted - u), 10)
            if part[-1] != (edge, at):
                part.append((edge, at))
            if len(part) > 1:
                yield part
            part = [(-edge, at)]
        if part[-1] != (x, y):
            part.append((x, y))
    if len(part) > 1:
        yield part


def nearest(p, paths):
    # Reconcile a source label falling off its path. Project in a local
    # longitude-latitude plane and return a point exactly on a source segment.
    x, y = p
    scale = math.cos(math.radians(y))
    best = (math.inf, None)
    for kind, coords in paths:
        pairs = (
            [(coords[0], coords[0])] if kind == "point" else itertools.pairwise(coords)
        )
        for (u, v), (a, b) in pairs:
            dx, dy = (a - u) * scale, b - v
            q, r = math.remainder(x - u, 360.0) * scale, y - v
            t = (
                min(1.0, max(0.0, (q * dx + r * dy) / (dx * dx + dy * dy)))
                if dx or dy
                else 0.0
            )
            d = math.hypot(q - t * dx, r - t * dy)
            if d < best[0]:
                best = d, coordinate((u + t * (a - u), v + t * (b - v)))
    return best[1]


def geometry(row, facts):
    fid = row["featureId"]
    label = coordinate((row["singlePointLongitude"], row["singlePointLatitude"]))
    parts = [g for w in row["geometries"] for g in components(wkt.loads(w))]
    if not parts:
        return label, []
    paths = []
    inside = False
    for g in parts:
        if g.geom_type == "Polygon":
            shift = 360 if g.bounds[0] > 180 else 0
            if g.is_valid:
                inside |= g.covers(Point(label[0] + shift, label[1]))
            else:
                facts["invalid_source_boundary"] = True
            pieces = [("area", ring.coords) for ring in (g.exterior, *g.interiors)]
            if g.interiors:
                facts["inner_rings"] = len(g.interiors)
        elif g.geom_type == "LineString":
            pieces = [("line", g.coords)]
        else:
            pieces = [("point", g.coords)]
        for kind, coords in pieces:
            path = []
            for xy in coords:
                p = coordinate(xy)
                if not path or p != path[-1]:
                    path.append(p)
                else:
                    facts["adjacent_repeats"] = facts.get("adjacent_repeats", 0) + 1
                if abs(xy[0]) > 180:
                    facts["wrapped"] = True
            for seq in line_parts(path) if kind == "line" else [path]:
                require(
                    all(abs(a[0] - b[0]) < 180 for a, b in itertools.pairwise(seq)),
                    "Uncut seam",
                )
                if kind == "line" and any(abs(x) == 180 for x, y in seq):
                    facts["touches_seam"] = True
                if kind == "area":
                    require(
                        len(set(seq)) >= 3 and seq[0] == seq[-1],
                        "Open or collapsed ring",
                    )
                if (kind, seq) in paths:
                    facts["duplicate_parts"] = facts.get("duplicate_parts", 0) + 1
                else:
                    paths.append((kind, seq))
    # The third part repeats the first two, plus the actual crossing.
    if fid == "1781":
        require(
            len(paths) == 4
            and paths[0][1] == paths[2][1][:-1]
            and paths[1][1] == paths[3][1][1:],
            "Recheck Lomonosov source multipart",
        )
        paths = paths[2:]
        facts["contained_parts"] = 2
    require(paths, "A geometry has no usable part")
    anchor = label if inside else nearest(label, paths)
    if anchor != label:
        facts["source_label"] = label
    return anchor, [(kind, v) for kind, v in paths if kind != "point" or v[0] != anchor]


def decimal(value):
    return f"{value:.10f}".rstrip("0").rstrip(".") if value else "0"


def tsv(rows):
    lines = []
    for row in rows:
        require(
            not any(set(field) & set("\t\r\n") for field in row), "Invalid TSV field"
        )
        lines.append("\t".join(row))
    return ("\n".join(lines) + "\n").encode("utf-8")


def build(cache, offline):
    audit = {
        "credit": CREDIT,
        "inputs": [],
        "api_sha256": API_SHA,
        "index_sha256": INDEX_SHA,
        "rejected": [],
        "missing_coordinates": [],
        "features": {},
    }
    names = [("id", "class", "lon", "lat", "name", "aliases", "source", "url")]
    shapes = [("id", "kind", "path")]
    matches = defaultdict(list)
    classes, kinds, trenches = Counter(), Counter(), Counter()
    entries = source(cache, offline, audit)
    for f in entries:
        fid = f["featureId"]
        key = "seabed-" + fid
        raw = f["genericTerm"]
        group = SINGULAR.get(raw, raw)
        label = clean(f["name"]) + (" " + raw if raw != "UNKNOWN" else "")
        require(
            label and "|" not in label and re.fullmatch(r"seabed-[1-9][0-9]*", key),
            f"Unexpected name or ID {fid}",
        )
        other = aliases(f, label)
        require(all("|" not in alt for alt in other), "Ambiguous alias delimiter")
        facts = {"state": f["featureStateId"], "generic": raw, "aliases": other}
        anchor, paths = geometry(f, facts)
        facts["path_counts"] = Counter(k for k, _ in paths)
        audit["features"][key] = facts
        matches[label.casefold()].append(key)
        classes[group] += 1
        if group == "Trench":
            trenches[paths[0][0] if paths else "point"] += 1
        names.append(
            (
                key,
                group,
                *map(decimal, anchor),
                label,
                "|".join(other),
                CREDIT,
                API + "?featureId=" + fid,
            )
        )
        for kind, path in paths:
            kinds[kind] += 1
            shapes.append(
                (key, kind, " ".join(decimal(x) + "," + decimal(y) for x, y in path))
            )
    audit["approved"] = len(entries)
    audit["classes"] = classes
    audit["shapes"] = kinds
    audit["trenches"] = trenches
    audit["same_names"] = {k: v for k, v in matches.items() if len(v) > 1}
    audit["alias_count"] = sum(len(v["aliases"]) for v in audit["features"].values())
    audit["anchor_only"] = sum(not v["path_counts"] for v in audit["features"].values())
    require(trenches == {"line": 28, "area": 1, "point": 10}, "Trench coverage changed")
    return {"seabed.tsv": tsv(names), "seabed-shapes.tsv": tsv(shapes)}, audit


def run(cache, output, offline=False, verify=False):
    if not verify:
        cache.mkdir(parents=True, exist_ok=True)
    products, audit = build(cache, offline or verify)
    audit["outputs"] = {name: digest(data) for name, data in products.items()}
    if not verify:
        output.mkdir(parents=True, exist_ok=True)
        for name, data in products.items():
            pending = output / (name + ".part")
            pending.write_bytes(data)
            pending.replace(output / name)
        (cache / "audit.json").write_text(
            json.dumps(audit, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
            encoding="utf-8",
        )
    for name, data in products.items():
        require((output / name).read_bytes() == data, f"Output mismatch: {name}")
    for key in (
        "approved",
        "anchor_only",
        "alias_count",
        "shapes",
        "trenches",
        "classes",
        "outputs",
    ):
        print(key, audit[key])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument(
        "--offline", action="store_true", help="Require all cached source pages"
    )
    parser.add_argument(
        "--verify",
        action="store_true",
        help="Compare both TSVs offline without writing",
    )
    run(**vars(parser.parse_args()))
