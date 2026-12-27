"""Build a junction-aware rendering network from screened channels and audited links."""

import argparse
import hashlib
import json
import math
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np
import shapely as geom
from channel_scales import SHA256, directions, xyz
from pyogrio.raw import read
from scipy.spatial import cKDTree

DEG = 111195.0


def load(files):
    labels = []
    lines = []
    scales = []
    for path in files:
        with path.open(encoding="ascii") as data:
            for row in data:
                label, rank, line, widths = row.strip().split("\t")
                coords = np.fromstring(line.replace(",", " "), sep=" ").reshape(-1, 2)
                width = np.fromstring(widths, dtype=int, sep=" ")
                if (
                    len(width) != len(coords)
                    or len(width) < 2
                    or not np.isfinite(coords).all()
                ):
                    raise ValueError("Inconsistent channel lengths")
                if np.any(abs(coords) > [180, 90]) or np.any(
                    (abs(width) < 1) | (abs(width) > 3500)
                ):
                    raise ValueError("Out-of-range channel data")
                labels.append((label, rank))
                lines.append(coords)
                scales.append(width)
    return labels, lines, scales


def reach_widths(grwl, lines, scales):
    """Use a separate, conservative tidal-reach hint only on otherwise unscaled stations."""
    if hashlib.sha256(grwl.read_bytes()).hexdigest() != SHA256:
        raise ValueError("Unexpected GRWL source")
    meta, _, wkb, cols = read(grwl)
    v = dict(zip(meta["fields"], cols))
    w = v["width_med_"]
    ok = (v["lakeFlag"] == 2) & (w >= 30) & (w <= 2000) & (v["nSegPx"] >= 10)
    shapes = geom.segmentize(geom.from_wkb(wkb[ok]), 0.0025)
    p, ids = geom.get_coordinates(shapes, return_index=True)
    nodes = xyz(p)
    axis = directions(nodes, ids)
    idx = cKDTree(nodes)
    coords = xyz(np.concatenate(lines))
    heading = directions(
        coords, np.repeat(np.arange(len(lines)), list(map(len, lines)))
    )
    dist, near = idx.query(coords, workers=3)
    parallel = abs(np.sum(heading * axis[near], axis=1))
    hint = w[ok][ids[near]]
    eligible = (parallel > 0.83) & (dist < np.minimum(1500, 750 + hint))
    count = 0
    for scale, case, h in zip(
        scales,
        np.split(eligible, np.cumsum(list(map(len, lines)))[:-1]),
        np.split(hint, np.cumsum(list(map(len, lines)))[:-1]),
    ):
        if len(scale) < 3 or not case.any():
            continue
        use = (
            case
            & (np.convolve(case.astype(int), np.ones(3), "same") >= 2)
            & (scale < 0)
        )
        # A coastal width may include an estuarine expansion. Retain the sign
        # of the schematic scale and limit the influence of this proxy.
        base = abs(scale[use])
        scale[use] = -np.rint(np.minimum(4 * base, base**0.25 * h[use] ** 0.75)).astype(
            int
        )
        count += int(use.sum())
    return count


def match(labels, lines, widths, base):
    # Lock existing end-to-end contacts before testing end-to-interior joins.
    shapes = np.array([geom.LineString(r) for r in lines])
    tree = geom.STRtree(shapes[:base])
    ends = np.vstack([r[[0, -1]] for r in lines])
    degree = Counter(map(tuple, ends))
    cuts = defaultdict(list)
    accepted = []
    decisions = Counter()
    for tip, p in enumerate(ends[: base * 2]):
        i = tip // 2
        if degree[tuple(p)] > 1:
            decisions["shared_end"] += 1
            continue
        j = 0 if tip % 2 == 0 else -1
        metric = np.array([DEG * max(0.15, math.cos(math.radians(p[1]))), DEG])
        back = (lines[i][1 if j == 0 else -2] - p) * metric
        heading = back / max(1.0e-8, np.linalg.norm(back))
        options = []
        for host in sorted(
            tree.query(geom.Point(p), predicate="dwithin", distance=0.002)
        ):
            if host == i:
                continue
            # Project to the receiving reach in a local metric frame.
            path = (lines[host] - p) * metric
            v = np.diff(path, axis=0)
            L = np.maximum(1.0e-8, np.linalg.norm(v, axis=1))
            u = np.clip(-np.sum(v * path[:-1], axis=1) / (L * L), 0, 1)
            h = path[:-1] + u[:, None] * v
            k = int(np.argmin(np.linalg.norm(h, axis=1)))
            d = float(np.linalg.norm(h[k]))
            if (k == 0 and u[k] == 0) or (k == len(v) - 1 and u[k] == 1):
                continue
            f = float(u[k])
            along = v[k] / L[k]
            same = labels[host][0] == labels[i][0] and labels[i][0] != "Unnamed river"
            W = abs(widths[host][k]) * (1 - f) + abs(widths[host][k + 1]) * f
            contact = d <= min(60, 0.5 * (abs(widths[i][j]) + W) + 5)
            if d > 2:
                if not contact and not (same and d <= 140):
                    continue
                if abs(heading @ along) > 0.963 or heading @ h[k] > 0.75 * d:
                    continue
            options.append((d, int(host), k, f, W))
        if len(options) != 1:
            decisions["no_unique_receiver"] += 1
            continue
        d, host, k, f, W = options[0]
        a, b = lines[host][k : k + 2]
        q = np.round((1 - f) * a + f * b, 6)
        if min(f, 1 - f) * np.linalg.norm((b - a) * metric) < 2:
            q = a.copy() if f < 0.5 else b.copy()
        if np.linalg.norm((q - p) * metric) > 145 or np.allclose(
            q, lines[i][1 if j == 0 else -2], rtol=0, atol=1.0e-6
        ):
            continue
        if d > 2:
            bridge = geom.LineString([p, q])
            if any(
                x != host and x != i for x in tree.query(bridge, predicate="intersects")
            ):
                continue
        # Keep the input head in the provenance log. No named end is
        # connected on name alone, and no free line is run across a gap.
        accepted.append((i, j, host, k, f, q.copy(), d, p.copy(), round(W)))
    moved = {(i, 0 if j == 0 else len(lines[i]) - 1) for i, j, *rest in accepted}
    audit = []
    for i, j, host, k, f, q, d, p, W in accepted:
        if (host, k) in moved or (host, k + 1) in moved:
            decisions["dependent_end"] += 1
            continue
        if not any(np.array_equal(q, v) for v in lines[host][k : k + 2]):
            cuts[host].append((k, f, q, -W))
        lines[i][j] = q
        # Taper a tributary into the host. An unusually wide value
        # measured directly on the receiving river can leak up a tributary.
        if widths[i][j] < 0 or abs(widths[i][j]) > 2 * W:
            widths[i][j] = -max(1, min(abs(widths[i][j]), int(0.9 * W)))
        decisions["anchor" if d <= 2 else "estimated_join"] += 1
        audit.append([i + 1, host + 1, round(d, 2), *p, *q])
    for row, items in cuts.items():
        by_point = {tuple(a[2]): a for a in items}
        for k, f, q, scale in sorted(
            by_point.values(), key=lambda a: (a[0], a[1]), reverse=True
        ):
            lines[row] = np.insert(lines[row], k + 1, q, axis=0)
            widths[row] = np.insert(widths[row], k + 1, scale)
    return audit, decisions


def write(args):
    labels, lines, scale = load([args.channels, args.inland, args.ocean])
    base = sum(1 for _ in args.channels.open(encoding="ascii"))
    ocean = sum(1 for _ in args.ocean.open(encoding="ascii"))
    if base != 9237:
        raise ValueError("Unexpected channel edition")
    source_ends = {tuple(p) for r in lines[:base] for p in r[[0, -1]]}
    for i, r in enumerate(lines[base:], base):
        if tuple(r[0]) not in source_ends or (
            i < len(lines) - ocean and tuple(r[-1]) not in source_ends
        ):
            raise ValueError("Stale or unrelated link")
    tidal = reach_widths(args.grwl, lines, scale)
    anchors, decisions = match(labels, lines, scale, base)
    # A taper must stay continuous at a source-file cut.
    arm = defaultdict(list)
    for i, r in enumerate(lines):
        for j in (0, -1):
            arm[tuple(r[j])].append((i, j))
    for arms in arm.values():
        if len(arms) == 2:
            w = round(math.sqrt(math.prod(abs(float(scale[i][j])) for i, j in arms)))
            for i, j in arms:
                scale[i][j] = int(np.sign(scale[i][j])) * w
    for i, host, d, x, y, u, v in anchors:
        if not np.any(np.all(lines[host - 1] == (u, v), axis=1)):
            raise ValueError("Lost a shared junction")
    args.output.parent.mkdir(exist_ok=True, parents=True)
    with args.output.open("w", encoding="ascii", newline="\n") as f:
        for (name, rank), line, w in zip(labels, lines, scale):
            xy = " ".join(f"{x:.6f},{y:.6f}" for x, y in line)
            f.write("\t".join([name, rank, xy, " ".join(map(str, w))]) + "\n")
    audit = {
        "source": base,
        "inland": len(lines) - ocean - base,
        "ocean": ocean,
        "tidal_hints": tidal,
        "decisions": decisions,
    }
    print(audit)
    audit["junctions"] = anchors
    args.output.with_suffix(".json").write_text(
        json.dumps(audit, indent=1), encoding="ascii"
    )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("channels", "inland", "ocean", "grwl", "output"):
        p.add_argument(name, type=Path)
    write(p.parse_args())
