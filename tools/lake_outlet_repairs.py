"""Screen additional river contacts at ordinary lakes against two independent grids."""

import argparse
import csv
import re
from collections import Counter
from itertools import pairwise
from pathlib import Path

import numpy as np
import shapely as geom
from estuary_contacts import cell, crossed
from inland_links import segment, source
from lake_contacts import NATURAL, Catalog, Masks, key
from outlet_repairs import coastal_zone, metric
from river_axes import LAKES as NE_LAKES
from river_axes import RIVERS
from river_network import load
from waterways import GDW, GEODAR, LAKES, SHAPE, features, fetch


def built_in(header):
    values = set()
    for line in header.read_text("utf8").splitlines():
        hit = re.match(r"^\s*\{\{(-?\d+), (-?\d+)\}, \{\{", line)
        if hit:
            values.add(tuple(map(int, hit.groups())))
    if not values:
        raise ValueError("No existing lake contacts were identified")
    return values


def reserved(p):
    x, y = p
    # The Caspian and local bathymetric histories have separate controls.
    return (
        coastal_zone(p)
        or (46 < x < 56 and 36 < y < 48)
        or (88 < x < 93 and 38.5 < y < 42)
        or (15 < x < 20 and 15 < y < 20)
        or (-70.3 < x < -68.2 and -17.5 < y < -14.8)
        or (13.3 < x < 13.8 and 41.8 < y < 42.2)
    )


class Sources:
    def __init__(self, files):
        self.streams, self.axes, _ = source(files[RIVERS])
        self.stream_index = geom.STRtree([a.geometry for a in self.streams])
        self.ax_index = geom.STRtree([a.geometry for a in self.axes])
        lakes, (ids, types, areas) = features(
            str(files[LAKES]) + SHAPE,
            ["Hylak_id", "Lake_type", "Lake_area"],
            "Lake_area >= 5 OR Lake_type <> 1",
        )
        if len(ids) != 38179:
            raise ValueError("Unexpected HydroLAKES release")
        use = (areas >= 5) & (types != 2)
        lakes, ids = lakes[use], ids[use]
        self.hydro = geom.STRtree(lakes)
        self.ids = ids

    def candidate(self, p, prev, name, rank):
        origin = geom.Point(p)
        sources = [
            self.streams[k]
            for k in self.stream_index.query(
                origin, predicate="dwithin", distance=0.00004
            )
            if self.streams[k].name == name and self.streams[k].rank == int(rank)
        ]
        if len(sources) != 1:
            return "ambiguous_source"
        a = sources[0]
        line = a.geometry
        station = line.project(origin)
        back = line.project(geom.Point(prev))
        if abs(back - station) < 0.00001:
            return "unknown_direction"
        end = line.length if station > back else 0.0
        route = segment(line, station, station + np.clip(end - station, -0.11, 0.11))
        route[0] = tuple(p)
        # A river may have been clipped just short of its published endpoint.
        # If so, include only a matching centreline at that same endpoint.
        centre = None
        if abs(station - end) < 0.002:
            if len(route) == 1:
                route = [tuple(p)]
            tip = line.interpolate(end)
            axes = []
            for k in self.ax_index.query(tip, predicate="dwithin", distance=0.001):
                item = self.axes[k]
                if item.number != a.number:
                    continue
                for start in [0, -1]:
                    if geom.Point(item.geometry.coords[start]).distance(tip) < 0.001:
                        axes.append((item, start))
            if len(axes) > 1:
                return "ambiguous_centerlines"
            if axes:
                item, j = axes[0]
                extra = item.geometry.coords[:]
                route += extra if j == 0 else extra[::-1]
                centre = item.fid
        if len(route) < 2:
            return "no_source_continuation"
        points = np.round(np.asarray(route), 6)
        line = geom.remove_repeated_points(geom.LineString(points), tolerance=0.000002)
        if line.is_empty or line.length < 0.00003:
            return "no_source_continuation"
        return a.fid, centre, line


def validate(points, masks, catalog, tree, i):
    geo = geom.LineString(points)
    if not geo.is_simple or not geo.is_valid:
        return "invalid_path"
    for a, b in pairwise(points):
        for k in crossed(a, b):
            if masks.wet[k] in (1, 3, 5) or masks.delta[k]:
                return "marine_impoundment_or_delta"
    for j in tree.query(geo, predicate="intersects"):
        if j != i or not geo.touches(tree.geometries[i]):
            return "already_hit_a_channel"
    for j in catalog.lakes.query(geo, predicate="intersects"):
        if catalog.kind[j] not in NATURAL:
            return "non_natural_ne_water"
    return catalog.blocked(geo)


def follow(src, provenance, masks, catalog, tree, i):
    _, centre, axis = provenance
    coords = geom.get_coordinates(axis)
    start = coords[0]
    m = metric(start)
    length = 0.0
    visited = [start]
    previous_far, previous_fine = masks.sample(start)
    for a, b in pairwise(coords):
        d = np.linalg.norm((a - b) * m)
        count = max(1, int(np.ceil(d / 35)))
        for step in range(1, count + 1):
            length += d / count
            if length > 5200:
                return "no_common_water_in_range"
            q = np.round(a + (b - a) * (step / count), 6)
            j, k = cell(*q)
            if masks.delta[j, k] or masks.wet[j, k] in (1, 3, 5):
                return "marine_impoundment_or_delta"
            far, fine = masks.sample(q)
            if (previous_far < -1 and far > 0) or (previous_fine < -2 and fine > 0):
                return "water_reversal"
            previous_far = min(previous_far, far)
            previous_fine = min(previous_fine, fine)
            if far >= -1 or fine >= -2:
                continue
            if (masks.wet[j - 6 : j + 7, k - 6 : k + 7] == 1).any():
                return "marine_influence"
            point = geom.Point(q)
            ids = src.hydro.query(point, predicate="within")
            if len(ids) != 1:
                continue
            points = np.vstack([visited, q])
            reason = validate(points, masks, catalog, tree, i)
            if reason:
                return reason
            # A lake centreline is admissible only in a matching natural
            # lake footprint. Never extend across inter-basin dry ground.
            if centre is not None:
                targets = catalog.natural.query(point, predicate="within")
                if len(targets) != 1:
                    continue
                source_lake = catalog.natural.geometries[targets[0]]
                if geom.LineString(points).difference(source_lake).length > 0.0025:
                    return "centerline_outside_lake"
            return points, int(src.ids[ids[0]]), far, fine, length
        visited.append(b)
    return "source_ends_before_water"


def run(data, edition, cache, canals, output):
    files = {
        name: fetch(cache, name) for name in (RIVERS, NE_LAKES, LAKES, GDW, GEODAR)
    }
    src = Sources(files)
    catalog = Catalog(files, canals)
    masks = Masks(data, data / "engineering")
    embedded = built_in(Path(__file__).resolve().parents[1] / "src" / "drainage.h")
    names, lines, widths = load([edition / "river-network.tsv"])
    ids = (edition / "river-ids.tsv").read_text("ascii").splitlines()[1:]
    counts = Counter(key(p) for line in lines for p in line[[0, -1]])
    tree = geom.STRtree(
        geom.linestrings(
            np.concatenate(lines),
            indices=np.repeat(np.arange(len(lines)), list(map(len, lines))),
        )
    )
    stats = Counter()
    report = []
    approved = []
    for i, line in enumerate(lines):
        name, rank = names[i]
        for j in [0, -1]:
            p = line[j]
            if counts[key(p)] != 1:
                stats["shared"] += 1
                continue
            if key(p) in embedded:
                stats["built_in"] += 1
                continue
            if abs(p[0]) > 179.8 or abs(p[1]) > 85:
                stats["grid_edge"] += 1
                continue
            pt = geom.Point(p)
            y, x = cell(*p)
            if not (
                (masks.wet[y - 4 : y + 5, x - 4 : x + 5] == 2).any()
                or len(catalog.natural.query(pt, predicate="dwithin", distance=0.04))
                or len(src.hydro.query(pt, predicate="dwithin", distance=0.04))
            ):
                stats["away_from_water"] += 1
                continue
            far, fine = masks.sample(p)
            info = [i + 1, ids[i], name, *p, round(far, 3), round(fine, 3)]
            details = [""] * 2
            target = [""] * 7
            if reserved(p):
                reason = "separate_study"
            elif masks.wet[y, x] in (1, 3, 5) or masks.delta[y, x]:
                reason = "marine_impoundment_or_delta"
            elif far < 0 and fine < 0:
                reason = "already_wet"
            else:
                found = src.candidate(p, line[1 if j == 0 else -2], name, rank)
                if isinstance(found, str):
                    reason = found
                else:
                    fid, centre, _ = found
                    details = [fid, centre if centre is not None else ""]
                    tested = follow(src, found, masks, catalog, tree, i)
                    if isinstance(tested, str):
                        reason = tested
                    else:
                        path, lake, ff, fc, length = tested
                        reason = (
                            "lake_centerline" if centre is not None else "clipped_river"
                        )
                        if any(
                            geom.LineString(path).intersects(geom.LineString(old))
                            for _, old, _, _ in approved
                        ):
                            reason = "other_addition"
                        else:
                            approved.append((i, path, j, -abs(int(widths[i][j]))))
                            target = [
                                len(approved),
                                lake,
                                *path[-1],
                                round(ff, 3),
                                round(fc, 3),
                                round(length),
                            ]
            report.append([*info, *details, reason, *target])
            stats[reason] += 1
    if sum(stats.values()) != 2 * len(lines):
        raise ValueError("Missing terminal")
    print(stats)
    output.mkdir(parents=True, exist_ok=True)
    with (output / "lake-outlet-audit.tsv").open(
        "w", encoding="ascii", newline=""
    ) as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(
            [
                "row",
                "id",
                "name",
                "lon",
                "lat",
                "coarse",
                "fine",
                "river_fid",
                "centerline_fid",
                "reason",
                "addition",
                "hydrolakes",
                "end_lon",
                "end_lat",
                "end_coarse",
                "end_fine",
                "metres",
            ]
        )
        writer.writerows(report)
    texts = []
    keys = ["id"]
    for i, path, j, width in approved:
        coords = " ".join(f"{x:.6f},{y:.6f}" for x, y in path)
        values = " ".join([str(width)] * len(path))
        texts.append("\t".join([*names[i], coords, values]))
        keys.append(ids[i])
    target = output / "lake-outlet-repairs.tsv"
    target.write_bytes("".join(row + "\n" for row in texts).encode("ascii"))
    (output / "lake-outlet-ids.tsv").write_bytes(
        ("\n".join(keys) + "\n").encode("ascii")
    )
    _, serialized, _ = load([target])
    for (i, _, j, _), line in zip(approved, serialized, strict=True):
        if not np.array_equal(line[0], lines[i][j]) or max(masks.sample(line[-1])) >= 0:
            raise ValueError("Contact no longer shared or wet")
        if validate(line, masks, catalog, tree, i):
            raise ValueError("Unsafe serialized path")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for keyname in ("data", "edition", "cache", "canals", "output"):
        parser.add_argument("--" + keyname, type=Path, required=True)
    run(**vars(parser.parse_args()))
