"""Build a separate ocean-mouth line file and audit original dry river ends."""

import argparse
import csv
import hashlib
import itertools
import json
import math
from collections import Counter
from functools import lru_cache
from pathlib import Path

import numpy as np
import requests
import shapely
from estuary_contacts import (
    REGIONAL,
    cell,
    crossed,
    exclusion_index,
    original_ends,
    raster,
    shore_byte,
)
from scipy.ndimage import label
from shapely.ops import substring
from waterways import features, fetch

# Official named watercourses. Pin geometry rather than a WFS timestamp.
FRANCE = {
    (4.39590, 43.46755): (
        "fr-petit",
        "COURDEAU0000002000805250",
        "4.34,43.42,4.43,43.49",
        "8d78c7c7d11258c87a6331698b21c661f8e314a5388daa0ca434d665c1f50b9c",
    ),
    (4.69458, 43.57912): (
        "fr-grand",
        "COURDEAU0000002000804457",
        "4.68,43.55,4.72,43.60",
        "e180e04a4f6b90a6bcf2966bbd6ae117973c7b88a2b74d5d6ab7a581d43f2a5e",
    ),
}


def course(cache, start, previous):
    tag, code, bbox, digest = FRANCE[start]
    file = cache / (tag + ".json")
    if file.exists():
        content = file.read_bytes()
    else:
        query = {
            "SERVICE": "WFS",
            "VERSION": "2.0.0",
            "REQUEST": "GetFeature",
            "TYPENAMES": "BDTOPO_V3:cours_d_eau",
            "OUTPUTFORMAT": "application/json",
            "SRSNAME": "CRS:84",
            "BBOX": bbox + ",CRS:84",
            "COUNT": "1000",
        }
        response = requests.get(
            "https://data.geopf.fr/wfs/ows", params=query, timeout=60
        )
        response.raise_for_status()
        content = response.content
    (geometry,) = (
        f["geometry"]
        for f in json.loads(content)["features"]
        if f["properties"]["cleabs"] == code
    )
    raw = json.dumps(geometry, separators=(",", ":"))
    if hashlib.sha256(raw.encode("ascii")).hexdigest() != digest:
        raise ValueError(f"Updated BD TOPO geometry for {code} needs review")
    if not file.exists():
        file.write_bytes(content)
    parts = shapely.get_parts(shapely.line_merge(shapely.from_geojson(raw)))
    end = shapely.Point(start)
    part = min(parts, key=end.distance)
    if part.distance(end) > 0.0125 or part.coords[-1][1] >= start[1]:
        raise ValueError("Unexpected outlet registration")
    downstream = substring(part, part.project(end), part.length)
    # Use the first forward vertex of the independently named source.
    # A direct jump to its closest point would turn the channel backwards.
    u = np.subtract(start, previous)
    for i, p in enumerate(downstream.coords[1:], 1):
        v = np.subtract(p, start)
        if np.dot(u, v) > 0.25 * np.linalg.norm(u) * np.linalg.norm(v):
            if np.linalg.norm(v) > 0.018:
                break
            line = shapely.LineString([start, *downstream.coords[i:]])
            return np.round(shapely.get_coordinates(line.simplify(0.00012)), 6)
    raise ValueError("No forward junction on the named route")


def smooth(a, b, x):
    t = min(1, max(0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


def interpolate(x, y, get):
    i, j = math.floor(x), math.floor(y)
    a, b = x - i, y - j
    return (1 - b) * ((1 - a) * get(j, i) + a * get(j, i + 1)) + b * (
        (1 - a) * get(j + 1, i) + a * get(j + 1, i + 1)
    )


class Coast:
    """Reproduce the close and far marine signs outside regional overrides."""

    def __init__(self, data, pack):
        self.data = data
        self.pack = pack
        self.wet = raster(data, pack, "waterways/waterways.u8", "u1")
        self.shore = raster(data, pack, "waterways/distance.i8", "i1")
        self.z = raster(data, pack, "earth.i16", "<i2")
        self.changes = np.memmap(data / "changes.u8", "u1", "r", shape=(5400, 10797))
        self.rsl = np.memmap(data / "rsl.i16", "<i2", "r", shape=(901, 1800, 4))
        self.delta = np.memmap(pack / "floodplains.u8", "u1", "r", shape=self.wet.shape)
        labels, _ = label(self.wet == 1)
        seed = labels[cell(-150, 0)]
        if not seed:
            raise ValueError("Missing marine component")
        self.open = labels == seed
        self.tile = lru_cache(maxsize=10)(self.load_tile)

    def load_tile(self, seconds, west, top):
        file = f"relief/{seconds}_{west}_{top}.i16"
        n = 15 * 3600 // seconds
        values = np.memmap(self.data / file, "<i2", "c", shape=(n, n))
        patch = self.pack / (file + ".edit")
        if patch.exists():
            k, v = np.fromfile(patch, "<u4").reshape(-1, 2).T
            values.ravel()[k] = v.astype("<i2")
        return values

    def relief(self, x, y, seconds):
        grid = 3600 // seconds
        n = 15 * grid

        def get(j, i):
            ix, i = divmod(i, n)
            jy, j = divmod(j, n)
            return float(self.tile(seconds, 15 * ix - 180, 90 - 15 * jy)[j, i]) * 0.5

        return interpolate((180 + x) * grid - 0.5, (90 - y) * grid - 0.5, get)

    def marine(self, xy):
        # At an ocean target all four interpolating cells see sea at most
        # one cell away. Exclude nearby lakes to guarantee full weighting.
        j, i = cell(*xy)
        return (
            self.open[j, i] and not (self.wet[j - 2 : j + 3, i - 2 : i + 3] == 2).any()
        )

    def signs(self, x, y):
        """Return the worst signed shore in each of the two view regimes."""
        shore = shore_byte(self.shore, x, y) * 4 / 127
        xx, yy = 180 + x, 90 - y
        z = shore_byte(self.z, x, y)
        levels = interpolate(xx * 5, yy * 5, lambda j, i: self.rsl[j, i % 1800] * 0.01)
        lookup = np.array([0.0, 1.0, -1.0, 0.0])
        shift = np.arange(4) * 2
        changes = interpolate(
            xx * 30 - 0.5,
            yy * 30 - 0.5,
            lambda j, i: lookup[(int(self.changes[j, i]) >> shift) & 3],
        )

        def sign(height, relief):
            value = shore
            height_term = np.clip((height - levels) / 4, -1, 1)
            cross = np.where(
                changes > 0,
                np.minimum(value, height_term),
                np.maximum(value, height_term),
            )
            t = np.clip((np.abs(changes) - 0.045) / 0.705, 0, 1)
            value = value + (cross - value) * t * t * (3 - 2 * t) * (
                1 - smooth(2.5, 4, abs(value))
            )
            if relief and abs(y) > 59:
                f = np.clip((np.abs(value) - 3.1) / 0.89, 0, 1)
                mix = 1 - f * f * (3 - 2 * f)
                value += (np.clip((height - levels) / 70, -2, 2) - value) * mix
            return float(value.max())

        far = sign(z, False)
        fine = sign(self.relief(x, y, 30), True)
        if 7.4 < x < 52.6 and 22.4 < y < 52.6:
            fine = max(fine, sign(self.relief(x, y, 15), True))
        return far, fine


class Boundaries:
    def __init__(self, cache, canals):
        land, _ = features(fetch(cache, "ne_10m_land.zip"), ["featurecla"])
        parts = shapely.get_parts(land)
        shapely.prepare(parts)
        self.land = shapely.STRtree(parts)
        self.blocked = exclusion_index(cache, canals)

    def touches(self, geometry):
        return any(
            self.land.geometries[k].intersects(geometry)
            for k in self.land.query(geometry)
        )

    def inland(self, xy):
        return self.touches(shapely.Point(xy))


def check_path(path, coast, limits):
    line = shapely.LineString(path)
    if not line.is_simple or not line.is_valid:
        return "non_simple"
    if len(limits.blocked.query(line, predicate="dwithin", distance=0.004)):
        return "inland_water_or_engineering"
    cells = [k for a, b in itertools.pairwise(path) for k in crossed(a, b)]
    if any(coast.wet[k] in (2, 3, 5) for k in cells):
        return "lake_or_impoundment"
    if not coast.marine(path[-1]):
        return "no_open_sea"
    if max(coast.signs(*path[-1])) >= -0.02:
        return "unstable_endpoint"
    return ""


def extend(path, coast, limits):
    end = path[-1]
    direction = end - path[-2]
    norm = np.linalg.norm(direction)
    if norm < 0.00005 or norm > 1:
        return "unsupported_bearing"
    direction /= norm
    if not limits.inland(end - direction * min(0.003, norm)) or limits.inland(
        end + direction * 0.002
    ):
        return "no_source_coast_crossing"
    previous = shore_byte(coast.shore, *end)
    entered = coast.open[cell(*end)]
    fallback = None
    failure = "no_joint_marine_target"
    for step in range(1, 51):
        q = np.round(end + direction * (0.0005 * step), 6)
        value = shore_byte(coast.shore, *q)
        if value > previous + 0.0001:
            failure = "turns_back_from_coast"
            break
        previous = value
        if entered and not coast.open[cell(*q)]:
            failure = "second_coast_crossing"
            break
        entered = coast.open[cell(*q)]
        if value > -2 or not coast.marine(q):
            continue
        if max(coast.signs(*q)) >= -0.02:
            continue
        if step > 4 and limits.touches(
            shapely.LineString([end + direction * 0.002, q])
        ):
            failure = "crosses_source_land"
            break
        if limits.inland(q):
            continue
        if value <= -5:
            return np.vstack((path, q))
        # Some narrow estuaries never attain the preferred overlap.
        # Stop on the first still-water side of the same crossing.
        if fallback is None:
            fallback = q
    return failure if fallback is None else np.vstack((path, fallback))


def propose(start, previous, coast, limits, cache):
    x, y = start
    if abs(x) > 179.7 or abs(y) > 89:
        return "grid_edge"
    i, j = cell(x, y)
    if not coast.open[i - 2 : i + 3, j - 2 : j + 3].any() and start not in FRANCE:
        return "no_nearby_ocean"
    if any(w - 0.1 < x < e + 0.1 and s - 0.1 < y < n + 0.1 for w, s, e, n in REGIONAL):
        return "regional_override"
    if coast.wet[i, j] in (2, 3, 5):
        return "lake_or_impoundment"
    if start in FRANCE:
        path = course(cache, start, previous)
        if not coast.marine(path[-1]) or max(coast.signs(*path[-1])) >= -0.02:
            path = extend(path, coast, limits)
    else:
        if (
            coast.marine(start)
            and shore_byte(coast.shore, *start) < -5
            and max(coast.signs(*start)) < -0.02
        ):
            return "already_submerged"
        path = extend(np.asarray([previous, start]), coast, limits)
        if not isinstance(path, str):
            path = path[1:]
    if isinstance(path, str):
        return path
    reason = check_path(path, coast, limits)
    return reason or path


def ends(file):
    def xy(token):
        return tuple(map(float, token.split(",")))

    source = (file / "river-axes.tsv").read_text("ascii").splitlines()
    widths = (file / "channel-form.tsv").read_text("ascii").splitlines()
    for row, (raw, shaped) in enumerate(zip(source, widths, strict=True), 1):
        name, rank, coordinates = raw.split("\t")
        n, r, line, w = shaped.split("\t")
        before, after = coordinates.split(), line.split()
        if (name, rank) != (n, r) or [before[0], before[-1]] != [after[0], after[-1]]:
            raise ValueError(f"Source terminal mismatch at row {row}")
        for i, j in ((0, 1), (-1, -2)):
            yield row, name, rank, xy(before[i]), xy(before[j]), -abs(int(w.split()[i]))


def run(args):
    cache, output = args.cache, args.output
    output.parent.mkdir(parents=True, exist_ok=True)
    archive = args.ign or output.parent
    archive.mkdir(parents=True, exist_ok=True)
    source = original_ends(cache)
    rows = list(ends(args.pack))
    counts = Counter(row[3] for row in rows)
    existing = {
        tuple(map(float, row.split("\t")[:2]))
        for row in (args.pack / "estuary-contacts.tsv").read_text("ascii").splitlines()
    }
    coast = Coast(args.data, args.pack)
    limits = Boundaries(cache, args.canals)
    report, links = [], []
    for row, name, rank, start, previous, width in rows:
        if start in existing:
            status = "prior_estuary_contact"
        elif source.get(start) != [previous] or counts[start] != 1:
            status = "cut_shared_or_nonterminal"
        else:
            status = propose(start, previous, coast, limits, archive)
        delta = int(coast.delta[cell(*start)])
        result = [""] * 5
        if not isinstance(status, str):
            path = status
            text = " ".join(f"{x:.6f},{y:.6f}" for x, y in path)
            scales = " ".join([str(width)] * len(path))
            links.append(f"{name}\t{rank}\t{text}\t{scales}\n")
            far, close = coast.signs(*path[-1])
            result = [len(links), *path[-1], f"{far:.6f}", f"{close:.6f}"]
            status = "named_ign_course" if start in FRANCE else "source_coast_overlap"
        report.append([row, name, *start, delta, status, *result])
    if not links:
        raise ValueError("No marine contacts")
    output.write_text("".join(links), encoding="ascii", newline="\n")
    with output.with_suffix(".audit.tsv").open(
        "w", encoding="ascii", newline=""
    ) as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(
            [
                "row",
                "name",
                "lon",
                "lat",
                "delta",
                "result",
                "link",
                "target_lon",
                "target_lat",
                "far_max",
                "close_max",
            ]
        )
        writer.writerows(report)
    print(
        "Terminal classifications", dict(sorted(Counter(r[5] for r in report).items()))
    )
    print("Links", len(links), "delta terminals", sum(r[4] for r in report if r[6]))


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for field in ("cache", "data", "pack", "canals", "output"):
        cli.add_argument("--" + field, type=Path, required=True)
    cli.add_argument("--ign", type=Path, help="Cache for the two BD TOPO WFS responses")
    run(cli.parse_args())
