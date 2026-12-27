"""Use three matching river approaches to replace generalised confluence geometry.

All outputs remain reference corridors. Dated geometry is external to this pass.
"""

import argparse
import csv
from collections import Counter, defaultdict
from itertools import permutations
from pathlib import Path
from zipfile import ZipFile

import numpy as np
import shapely as sh
from channel_scales import SHA256, xyz
from junction_repairs import (
    MASK,
    MASK_DIGEST,
    digest,
    encode,
    grid,
    metres,
    output_text,
    project,
    sample,
)
from pyogrio.raw import read
from rasterio.io import MemoryFile
from rasterio.warp import transform
from rasterio.windows import Window
from river_network import load
from scipy.ndimage import label
from scipy.spatial import cKDTree


def distances(line):
    return np.r_[0, np.cumsum(np.linalg.norm(np.diff(line, axis=0), axis=1))]


def nodes(path):
    if digest(path) != SHA256:
        raise ValueError("Wrong GRWL summary revision")
    meta, _, data, v = read(path)
    fields = dict(zip(meta["fields"], v, strict=True))
    lines = sh.from_wkb(data)
    pts, ix = sh.get_coordinates(lines, return_index=True)
    starts = np.r_[0, np.cumsum(np.bincount(ix))]
    ends = pts[np.column_stack([starts[:-1], starts[1:] - 1]).ravel()]
    if len(ends) != 2 * len(lines):
        raise ValueError("Expected uninterrupted reference lines")
    tree = cKDTree(xyz(ends))
    groups = tree.query_ball_tree(tree, 85)
    for i, g in enumerate(groups):
        if len(g) != 3 or i != min(g) or any(groups[j] != g for j in g):
            continue
        ids = np.array(g) // 2
        if (sh.get_type_id(lines[ids]) != 1).any():
            continue
        if len(set(ids)) < 3 or sum(fields["lakeFlag"][ids] == 0) < 2:
            continue
        if not set(fields["lakeFlag"][ids]).issubset({0, 1}):
            continue
        q = ends[g].mean(axis=0)
        arms = [
            (sh.get_coordinates(lines[k // 2])[:: 1 - 2 * (k % 2)] - q) * metres(q)
            for k in g
        ]
        if min(distances(a)[-1] for a in arms) < 5600:
            continue
        yield q, ids, arms


def directions(arms):
    xyzs = np.array([sample(r, 5500) for r in arms])
    if min(np.linalg.norm(xyzs, axis=1)) < 2100:
        return None
    angles = np.degrees(np.arctan2(xyzs[:, 1], xyzs[:, 0]))
    if min(np.diff(np.sort(angles), append=min(angles) + 360)) < 31:
        return None
    return angles


def fit(arm, ref, p, q):
    # Use the curving reference reach around the shared vertex.
    # Gradually return to the unmodified map axis outside the junction.
    dist = distances((arm - p) * metres(p))
    if dist[-1] < 6000:
        return None
    use = np.arange(0, 5501, 75.0)
    ref_points = sample(ref, use)
    base = sample((arm - q) * metres(q), use)
    t = np.clip((use - 1550) / 3900, 0, 1)[:, None]
    alpha = t * t * (3 - 2 * t)
    blended = ref_points * (1 - alpha) + base * alpha
    blended[0] = 0
    s = sh.LineString(blended).simplify(20)
    if not s.is_simple:
        return None
    pts = np.round(sh.get_coordinates(s) / metres(q) + q, 6)
    return pts, dist


def check_mask(win, offset, curve):
    # All three approaches must touch one connected body of ordinary river.
    groups, _ = label(win == 255, np.ones((3, 3)))
    yy, xx = np.nonzero(groups)
    if not len(yy):
        return False
    xy = np.stack((xx, yy), axis=1) + offset + 0.5
    d, idx = cKDTree(xy).query(curve)
    return len(set(groups[yy[idx], xx[idx]])) == 1 and d.max() <= 2.5


def wet(tile, q, refs):
    pts = np.vstack([sample(r, np.arange(80, 1520, 30)) / metres(q) + q for r in refs])
    x, y = transform("EPSG:4326", tile.crs, *pts.T)
    curve = np.column_stack(~tile.transform * (np.asarray(x), np.asarray(y)))
    a, b = np.floor(curve.min(axis=0)).astype(int) - 6
    c, d = np.ceil(curve.max(axis=0)).astype(int) + 6
    if a < 0 or b < 0 or c >= tile.width or d >= tile.height:
        return False
    win = tile.read(1, window=Window(a, b, c - a, d - b))
    if np.any(~np.isin(win, [0, 255])):
        return False
    return check_mask(win, [a, b], curve)


def scan(args):
    names, lines, widths = load([args.edition / "river-network.tsv"])
    raw = (args.edition / "river-network.tsv").read_text("ascii").splitlines()
    shapes = np.array([sh.LineString(a) for a in lines])
    index = sh.STRtree(shapes)
    pinned = Counter(tuple(p) for a in lines for p in a)
    refs = list(nodes(args.grwl / "GRWL_summaryStats_V01.02.zip"))
    tree = cKDTree(xyz(np.array([r[0] for r in refs])))
    planned = defaultdict(list)
    report = []
    with args.ends.open(encoding="utf8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            if row["reason"] != "insufficient_evidence":
                continue
            child = int(row["source_row"]) - 1
            host = int(row["nearest_row_in_2km"]) - 1
            side = int(row["side"])
            case = [
                child + 1,
                host + 1,
                row["name"],
                row["host"],
                row["gap_m"],
                "outside-scope",
                "",
            ]
            report.append(case)
            if row["kind"] != "end-interior" or float(row["gap_m"]) > 500:
                continue
            arm = lines[child][:: 1 - 2 * side]
            p = arm[0]
            if pinned[tuple(p)] > 1 or not np.allclose(
                p, [float(row["lon"]), float(row["lat"])], rtol=0, atol=0.000002
            ):
                continue
            _, k, _, v = project(lines[host], p)
            parts = [
                arm,
                np.vstack([v, lines[host][k::-1]]),
                np.vstack([v, lines[host][k + 1 :]]),
            ]
            weights = [
                widths[child][:: 1 - 2 * side],
                np.r_[widths[host][k], widths[host][k::-1]],
                np.r_[widths[host][k + 1], widths[host][k + 1 :]],
            ]
            if any(distances((a - a[0]) * metres(p))[-1] < 6000 for a in parts):
                continue
            case[5] = "junction-not-unique"
            angles = directions([(a - a[0]) * metres(p) for a in parts])
            if angles is None:
                continue
            found = []
            for j in tree.query_ball_point(xyz(p[None, :])[0], 2250):
                q, ids, curves = refs[j]
                actual = directions(curves)
                if actual is None:
                    continue
                for order in permutations(range(3)):
                    err = abs((angles - actual[list(order)] + 180) % 360 - 180)
                    if err.max() > 34 or err.mean() > 20:
                        continue
                    if not any(
                        np.array_equal(
                            np.roll(np.argsort(actual[list(order)]), n),
                            np.argsort(angles),
                        )
                        for n in range(3)
                    ):
                        continue
                    found.append((q, ids[list(order)], [curves[h] for h in order]))
            if len(found) != 1:
                continue
            q, ids, curves = found[0]
            case[6] = ",".join(map(str, ids))
            planned[grid(q)].append(
                (case, child, host, side, parts, weights, q, curves)
            )
    mask = args.grwl / MASK
    if digest(mask) != MASK_DIGEST:
        raise ValueError("Wrong GRWL mask revision")
    edited = set()
    paths = defaultdict(list)
    with ZipFile(mask) as z:
        for cell, plans in sorted(planned.items()):
            key = "GRWL_mask_V01.01/" + cell + ".tif"
            if key not in z.namelist():
                continue
            with MemoryFile(z.read(key)) as mem, mem.open() as tile:
                for case, i, j, side, parts, weights, q, refs3 in plans:
                    case[5] = "water-mask"
                    if not wet(tile, q, refs3):
                        continue
                    case[5] = "geometry"
                    if edited.intersection([i, j]):
                        continue
                    joined = []
                    for a, w, r in zip(parts, weights, refs3, strict=True):
                        pair = fit(a, r, a[0], q)
                        if pair is None:
                            break
                        pts, d = pair
                        if any(pinned[tuple(p)] > 1 for p in a[d <= 5500]):
                            break
                        if len(pts) < 2:
                            break
                        widths1 = -np.maximum(
                            1,
                            np.rint(
                                np.interp(np.linspace(0, 5500, len(pts)), d, np.abs(w))
                            ).astype(int),
                        )
                        geom = np.vstack([pts, a[d > 5500]])
                        result = sh.LineString(geom)
                        if not result.is_simple or len(set(map(tuple, geom))) < len(
                            geom
                        ):
                            break
                        changed = sh.LineString(geom[: len(pts) + 1])
                        old = sh.LineString(a[: np.sum(d <= 5500) + 1])
                        other = set(index.query(changed, predicate="intersects")) | set(
                            index.query(old, predicate="intersects")
                        )
                        if other - {i, j}:
                            break
                        joined.append((geom, np.r_[widths1, w[d > 5500]], pts, widths1))
                    if len(joined) != 3:
                        continue
                    left, right = joined[1:]
                    new = np.vstack([left[0][:0:-1], right[0]])
                    along = np.r_[left[1][:0:-1], right[1]]
                    cross = sh.LineString(new).intersection(sh.LineString(joined[0][0]))
                    if not sh.LineString(new).is_simple or cross.geom_type != "Point":
                        continue
                    if (
                        np.linalg.norm((sh.get_coordinates(cross)[0] - q) * metres(q))
                        > 1
                    ):
                        continue
                    raw[i] = encode(
                        names[i],
                        joined[0][0][:: 1 - 2 * side],
                        joined[0][1][:: 1 - 2 * side],
                    )
                    raw[j] = encode(names[j], new, along)
                    for u, (_, _, coords, scales) in enumerate(joined):
                        paths[i].append(
                            encode(
                                names[i if u == 0 else j], coords[::-1], scales[::-1]
                            )
                        )
                    edited.update([i, j])
                    case[5] = "three-arms-wet"
    args.output.mkdir(parents=True, exist_ok=False)
    output_text(args.output / "river-network.tsv", raw)
    output_text(
        args.output / "alignments.tsv",
        [
            p
            for case in report
            if case[5] == "three-arms-wet"
            for p in paths[case[0] - 1]
        ],
    )
    with (args.output / "decisions.tsv").open("w", encoding="utf8", newline="") as f:
        table = csv.writer(f, delimiter="\t")
        table.writerow(
            ["row", "host", "child", "receiver", "gap_m", "decision", "grwl_rows"]
        )
        table.writerows(report)
    print(Counter(row[5] for row in report))
    for row in report:
        if row[5] == "three-arms-wet":
            print(row)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ["edition", "ends", "grwl", "output"]:
        parser.add_argument(arg, type=Path)
    scan(parser.parse_args())
