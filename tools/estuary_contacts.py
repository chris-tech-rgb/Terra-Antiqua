"""Prepare optional, separately screened marine contacts for dry river axes."""

import argparse
import itertools
from collections import Counter, defaultdict
from math import floor
from pathlib import Path

import numpy as np
import shapely
from river_axes import RIVERS, SKIP, water_index
from scipy.ndimage import label
from waterways import GDW, features, fetch

# Exclude high-latitude relief blends, nested coast grids and regional models.
REGIONAL = (
    (18, 30, 38, 43),
    (14, 58, 20, 61),
    (30, 21, 33, 23),
    (14.25, 37.2, 15.45, 38.4),
    (11.54, 44.11, 12.54, 44.65),
    (112.9, 21.90, 113.75, 22.65),
    (-88.7, 30.03, -87.3, 30.9),
)


def raster(data, pack, name, dtype):
    values = np.memmap(data / name, dtype=dtype, mode="c", shape=(7200, 14400))
    edit = pack / (name + ".edit")
    if edit.exists():
        index, replacement = np.fromfile(edit, dtype="<u4").reshape(-1, 2).T
        values.ravel()[index] = replacement.astype(dtype)
    return values


def original_ends(cache):
    lines, (types, ids) = features(fetch(cache, RIVERS), ["featurecla", "rivernum"])
    ends = defaultdict(list)
    for line, kind, number in zip(lines, types, ids, strict=True):
        if kind != "River" or number in SKIP:
            continue
        for part in shapely.get_parts(shapely.line_merge(line)):
            if number == 229 and part.bounds[3] < 31.4:
                continue
            for i, j in ((0, 1), (-1, -2)):
                ends[tuple(np.round(part.coords[i], 5))].append(
                    tuple(np.round(part.coords[j], 5))
                )
    return ends


def terminals(file):
    def xy(token):
        return tuple(map(float, token.split(",")))

    for row in file.read_text("ascii").splitlines():
        _, _, points = row.split("\t")
        tokens = points.split()
        for i, j in ((0, 1), (-1, -2)):
            yield xy(tokens[i]), xy(tokens[j])


def exclusion_index(cache, canals):
    barriers, _ = features(
        str(fetch(cache, GDW)) + "!GDW_v1_0_shp/GDW_barriers_v1_0.shp", ["GDW_ID"]
    )
    axes = []
    for row in canals.read_text("ascii").splitlines():
        _, _, _, tokens = row.split("\t")
        axes.append(
            shapely.LineString(
                [tuple(map(float, p.split(","))) for p in tokens.split()]
            )
        )
    if not axes:
        raise ValueError("Missing canal screening lines")
    return shapely.STRtree(
        np.concatenate((water_index(cache).geometries, barriers, axes))
    )


def shore_byte(grid, x, y):
    u, v = (x + 180) * 40 - 0.5, (90 - y) * 40 - 0.5
    i, j = floor(u), floor(v)
    a, b = u - i, v - j
    return (1 - b) * ((1 - a) * grid[j, i] + a * grid[j, i + 1]) + b * (
        (1 - a) * grid[j + 1, i] + a * grid[j + 1, i + 1]
    )


def cell(x, y):
    return int((90 - y) * 40), int((x + 180) * 40)


def crossed(start, end):
    # Account for a short corner crossing between otherwise safe probe points.
    cuts = [0.0, 1.0]
    for a, b in zip(start, end):
        if a != b:
            for h in range(floor(min(a, b) * 40) + 1, int(np.ceil(max(a, b) * 40))):
                cuts.append((h / 40 - a) / (b - a))
    cuts.sort()
    checks = cuts + [(a + b) / 2 for a, b in itertools.pairwise(cuts)]
    return [cell(*(start + (end - start) * f)) for f in sorted(checks)]


def build(cache, data, pack, canals):
    wet = raster(data, pack, "waterways/waterways.u8", "u1")
    shore = raster(data, pack, "waterways/distance.i8", "i1")
    delta = np.memmap(pack / "floodplains.u8", dtype="u1", mode="r", shape=wet.shape)
    changes = np.memmap(data / "changes.u8", dtype="u1", mode="r", shape=(5400, 10797))
    # Require edge-connected sea, even if a detached pond carries marine class 1.
    ocean, _ = label(wet == 1)
    pacific = ocean[cell(-150, 0)]
    if not pacific:
        raise ValueError("Invalid marine seed")
    blocked = exclusion_index(cache, canals)
    land, _ = features(fetch(cache, "ne_10m_land.zip"), ["featurecla"])
    parts = shapely.get_parts(land)
    shapely.prepare(parts)
    tree = shapely.STRtree(parts)

    def inland(point):
        loc = shapely.Point(point)
        return any(parts[k].contains(loc) for k in tree.query(loc))

    original = original_ends(cache)
    ends = list(terminals(pack / "river-axes.tsv"))
    count = Counter(start for start, _ in ends)
    audit = Counter()
    contacts = []
    for terminal, previous in ends:
        if original.get(terminal) != [previous] or count[terminal] != 1:
            continue
        audit["matching original ends"] += 1
        x, y = terminal
        if abs(x) >= 179.7 or abs(y) >= 58.9:
            continue
        if any(
            w - 0.1 < x < e + 0.1 and s - 0.1 < y < n + 0.1 for w, s, e, n in REGIONAL
        ):
            continue
        j, i = cell(x, y)
        distance = shore_byte(shore, x, y)
        if wet[j, i] not in (4, 1) or not 0 < distance <= 16:
            continue
        audit["dry shore band"] += 1
        a, b = int((180 + x) * 30), int((90 - y) * 30)
        if changes[b - 2 : b + 3, a - 2 : a + 3].any():
            continue
        if delta[j - 1 : j + 2, i - 1 : i + 2].any():
            continue
        if np.isin(wet[j - 3 : j + 4, i - 3 : i + 4], (2, 3, 5)).any():
            continue
        audit["stable surroundings"] += 1
        start = np.array(terminal)
        direction = start - previous
        length = np.linalg.norm(direction)
        if length < 0.001 or length > 1:
            continue
        direction /= length
        # The natural terminal must straddle the source marine shore.
        # Heading is the unmodified last reach, never a nearest-water search.
        test = start + direction * 0.0002
        if not inland(start - direction * 0.0002) or inland(test):
            continue
        audit["source coast crossings"] += 1
        for step in range(1, 49):
            end = np.round(start + direction * (0.0005 * step), 6)
            sample = shore_byte(shore, *end)
            if sample >= distance:
                break
            distance = sample
            if sample >= -5 or wet[cell(*end)] != 1:
                continue
            if ocean[cell(*end)] != pacific:
                break
            ray = shapely.LineString((test, end))
            if any(parts[k].intersects(ray) for k in tree.query(ray)):
                break
            line = shapely.LineString((start, end))
            if len(blocked.query(line, predicate="dwithin", distance=0.02)):
                break
            cells = crossed(start, end)
            classes = [int(wet[k]) for k in cells]
            if not set(classes) <= {1, 4} or classes != sorted(classes, reverse=True):
                break
            contacts.append((*terminal, *end))
            break
    print(dict(audit))
    if not contacts or len({p[:2] for p in contacts}) != len(contacts):
        raise ValueError("No valid contacts or duplicate terminal")
    return sorted(contacts)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for field in ("cache", "data", "pack", "canals", "output"):
        parser.add_argument("--" + field, type=Path, required=True)
    args = parser.parse_args()
    contacts = build(args.cache, args.data, args.pack, args.canals)
    lines = [f"{x:.5f}\t{y:.5f}\t{a:.6f}\t{b:.6f}\n" for x, y, a, b in contacts]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("".join(lines), encoding="ascii", newline="\n")
    print("Marine contacts", len(lines))


if __name__ == "__main__":
    main()
