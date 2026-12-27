"""Audit marine terminals and add short reference overlaps inside mapped water."""

import argparse
import csv
from collections import Counter
from itertools import pairwise
from pathlib import Path

import numpy as np
import shapely as geom
from estuary_contacts import REGIONAL, cell, crossed, original_ends, shore_byte
from ocean_links import Boundaries, Coast
from river_network import load

# All context-specific shorelines stay outside this global operation.
PROTECTED = (
    *REGIONAL,
    (3.75, 51.35, 6.75, 52.75),
    (113.5457, 34.5, 119.5, 38.3),
    (-75, 59, -10, 84),
)
DEG = 111195.0


def metric(p):
    return DEG * np.array([np.cos(np.radians(p[1])), 1.0])


def coastal_zone(p):
    x, y = p
    return any(
        w - 0.1 < x < e + 0.1 and s - 0.1 < y < n + 0.1 for w, s, e, n in PROTECTED
    )


def distance_field(grid, xy):
    u = (xy[..., 0] + 180) * 40 - 0.5
    v = (90 - xy[..., 1]) * 40 - 0.5
    i, j = u.astype(int), v.astype(int)
    a, b = u - i, v - j
    return (1 - b) * ((1 - a) * grid[j, i] + a * grid[j, i + 1]) + b * (
        (1 - a) * grid[j + 1, i] + a * grid[j + 1, i + 1]
    )


def open_signs(coast, p):
    # At full sea weight both the base and detail branches must be wet
    # for every dated shelf frame and for the unshifted reference.
    return max(*coast.signs(*p), shore_byte(coast.shore, *p) * 4 / 127)


def verify(line, coast, limits, index, row):
    q = line[-1]
    if coastal_zone(q) or not coast.marine(q) or open_signs(coast, q) > -0.025:
        return "unverified_water"
    if any(coast.wet[k] in (2, 3, 5) for a, b in pairwise(line) for k in crossed(a, b)):
        return "lake_or_impoundment"
    feature = geom.LineString(line)
    # Guard against even brief land re-entry near the initial offset.
    steps = np.arange(0, 151, 3)
    path = geom.LineString((line - line[0]) * metric(line[0]))
    xy = line[0] + geom.get_coordinates(path.interpolate(steps)) / metric(line[0])
    dry = np.array([limits.inland(point) for point in xy])
    if dry[-1] or np.any(dry[1:] & ~dry[:-1]):
        return "second_crossing"
    if not feature.is_simple or not feature.is_valid:
        return "bad_geometry"
    if len(limits.blocked.query(feature, predicate="dwithin", distance=0.002)):
        return "protected_water_or_engineering"
    for k in index.query(feature, predicate="intersects"):
        if k != row or not feature.touches(index.geometries[k]):
            return "other_channel"
    return ""


def mouth(p, previous, coast, limits, index, row):
    # Sample seaward bearings around the actual terminal heading. Stay on the
    # same side of the shoreline once wet. The raw vector shore and gridded
    # surface can differ by a fraction of a marine cell in narrow inlets.
    scale = metric(p)
    heading = (p - previous) * scale
    length = np.linalg.norm(heading)
    if not 10 < length < 40000:
        return "bearing"
    heading /= length
    if not limits.inland(p - heading * min(length, 550) / scale):
        return "source_not_landward"
    step = np.arange(0, 3651, 50)
    angles = np.arange(-60, 61, 4)
    rad = np.deg2rad(angles)
    directions = np.outer(np.cos(rad), heading) + np.outer(
        np.sin(rad), [-heading[1], heading[0]]
    )
    pts = p + (directions / scale)[:, None, :] * step[None, :, None]
    dry = np.zeros(pts.shape[:2], bool)
    bounds = geom.box(*pts.min(axis=(0, 1)), *pts.max(axis=(0, 1)))
    for k in limits.land.query(bounds):
        dry |= geom.intersects_xy(limits.land.geometries[k], pts[..., 0], pts[..., 1])
    start = (~dry).argmax(axis=1)
    if not np.any((~dry[:, :4]).any(axis=1)):
        return "no_vector_shore"
    # A short initial offset can accommodate disagreement between independent
    # source lines. No land is allowed after the first marine sample.
    possible = (np.arange(len(step))[None, :] >= start[:, None]) & (start[:, None] <= 3)
    possible &= ~(dry & possible).cumsum(axis=1).astype(bool)
    shore = distance_field(coast.shore, pts)
    jj = ((90 - pts[..., 1]) * 40).astype(int)
    ii = ((180 + pts[..., 0]) * 40).astype(int)
    sea = coast.open[jj, ii]
    possible &= sea & (shore <= -2) & (step >= 100)
    possible &= ~((~sea) & (sea.cumsum(axis=1) > 0)).cumsum(axis=1).astype(bool)
    # Keep shore progress broadly monotone, allowing at most two signed
    # bytes of local variation along this single, short coastal stroke.
    possible &= ~(shore > np.minimum.accumulate(shore, axis=1) + 2).cumsum(
        axis=1
    ).astype(bool)
    a, b = np.where(possible)
    score = step[b] * (1 + (angles[a] / 45) ** 2) + np.abs(angles[a]) * 9
    reason = "no_joint_target"
    rejected = set()
    for k in np.argsort(score, kind="stable"):
        m, n = a[k], b[k]
        if m in rejected:
            continue
        q = np.round(pts[m, n], 6)
        if not coast.marine(q) or open_signs(coast, q) > -0.025:
            continue
        # The full vector test rejects narrow islands between probes.
        anchor = pts[m, start[m]]
        if limits.touches(geom.LineString((anchor, q))):
            rejected.add(m)
            reason = "vector_reentry"
            continue
        path = np.vstack([p, q])
        reason = verify(path, coast, limits, index, row)
        if not reason:
            return path
        rejected.add(m)
    return reason


def curved(p, previous, coast, limits, index, row):
    """Resolve a tidal bend only through connected vector marine space."""
    from scipy.ndimage import distance_transform_edt
    from scipy.sparse import coo_matrix
    from scipy.sparse.csgraph import dijkstra

    m = metric(p)
    heading = (p - previous) * m
    heading /= np.linalg.norm(heading)
    step = 60.0
    axis = np.arange(-150, 151)
    span = len(axis)
    offset = np.stack(np.meshgrid(axis, axis), axis=-1).reshape(-1, 2) * step
    xy = p + offset / m
    if np.max(abs(xy[:, 0])) > 179.85:
        return "edge_risk"
    reach = np.linalg.norm(offset, axis=1)
    along = offset @ heading
    dry = np.zeros(len(offset), dtype=bool)
    bounds = geom.box(*xy.min(axis=0), *xy.max(axis=0))
    for k in limits.land.query(bounds):
        dry |= geom.intersects_xy(limits.land.geometries[k], *xy.T)
    starts = (~dry) & (along >= 0.42 * reach) & (reach <= 150)
    if not starts.any():
        return "no_vector_approach"
    # Route through seaward, connected marine space. Land, marginal lakes
    # and modern impoundments cannot become waypoints on the route.
    jj = ((90 - xy[:, 1]) * 40).astype(int)
    ii = ((180 + xy[:, 0]) * 40).astype(int)
    wet = (
        (~dry)
        & (reach <= 8780)
        & (along >= 0.12 * reach)
        & (~np.isin(coast.wet[jj, ii], [2, 3, 5]))
    )
    clear = distance_transform_edt((~dry).reshape(span, span)).ravel()
    target = wet & (reach >= 300) & (along >= 0.35 * reach) & coast.open[jj, ii]
    target &= (distance_field(coast.shore, xy) <= -2) & (clear >= 2)
    if not target.any():
        return "no_stable_sea"
    origin = len(offset) // 2
    use = np.flatnonzero(wet)
    edges = []
    for shift in (1, span, span + 1, span - 1):
        keep = wet[use + shift]
        if shift in (span - 1, span + 1):
            keep &= wet[use + span] & wet[use + shift - span]
        a = use[keep]
        edges.append((a, a + shift))
    seeds = np.flatnonzero(starts & wet & (reach > 0))
    edges.append((np.full(len(seeds), origin), seeds))
    a, b = map(np.concatenate, zip(*edges, strict=True))
    # A clearance penalty prevents tracks clinging to banks. Avoid a
    # sharp turn away from the observed direction at the start of the path.
    width = np.minimum(clear[a], clear[b])
    edge_cost = np.linalg.norm(offset[b] - offset[a], axis=1) * (
        1 + 4 / (width + 1) ** 1.5
    )
    edge_cost += np.where(a == origin, (reach[b] - along[b]) * 5, 0)
    graph = coo_matrix((edge_cost, (a, b)), shape=(len(xy), len(xy))).tocsr()
    cost, prev = dijkstra(
        graph, directed=False, indices=origin, limit=17000, return_predecessors=True
    )
    choices = np.where(target & np.isfinite(cost))[0]
    rank = cost[choices] + 0.35 * (reach[choices] - along[choices])
    trials = 0
    for t in choices[np.argsort(rank, kind="stable")[:1600]]:
        if not coast.marine(xy[t]) or open_signs(coast, xy[t]) > -0.026:
            continue
        trials += 1
        if trials > 40:
            break
        ids = [t]
        while ids[-1] != origin:
            ids.append(prev[ids[-1]])
        pts = offset[ids[::-1]]
        if np.linalg.norm(np.diff(pts, axis=0), axis=1).sum() > min(
            10000, 1.5 * reach[t]
        ):
            continue
        for tol in (105, 55, 25):
            simple = geom.get_coordinates(geom.LineString(pts).simplify(tol))
            # Fair interior bends. Preserve both endpoints and test all the
            # resulting segments again against the full vector shore.
            if len(simple) > 2:
                a, b = simple[:-1], simple[1:]
                inner = np.stack(
                    [0.72 * a + 0.28 * b, 0.28 * a + 0.72 * b], axis=1
                ).reshape(-1, 2)
                simple = np.vstack([simple[0], inner, simple[-1]])
            path = np.round(p + simple / m, 6)
            if simple[1] @ heading < 0.28 * np.linalg.norm(simple[1]):
                continue
            gap = min(150.0, reach[t] / 2)
            cut = geom.LineString(simple).interpolate(gap)
            beyond = np.cumsum(np.linalg.norm(np.diff(simple, axis=0), axis=1)) > gap
            wet_part = np.vstack([p + geom.get_coordinates(cut) / m, path[1:][beyond]])
            if limits.touches(geom.LineString(wet_part)):
                continue
            if verify(path, coast, limits, index, row):
                continue
            return path
    return "unresolved_bend"


def fair(path, previous, limits):
    """Derive a continuous centre path from bank clearance and incoming direction."""
    from scipy.ndimage import (
        distance_transform_edt,
        gaussian_filter,
        gaussian_filter1d,
        map_coordinates,
    )

    p = path[0]
    m = metric(p)
    axis = (path - p) * m
    total = np.linalg.norm(np.diff(axis, axis=0), axis=1).sum()
    samples = max(5, int(np.ceil(total / 105)) + 1)
    points = geom.get_coordinates(
        geom.LineString(axis).interpolate(np.linspace(0, 1, samples), normalized=True)
    )
    # Estimate local cross-channel clearance in the source marine polygon.
    step = 40.0
    low = axis.min(axis=0) - 1660
    high = axis.max(axis=0) + 1660
    ix, iy = np.meshgrid(
        *[np.arange(a, b, step) for a, b in zip(low, high, strict=True)]
    )
    x, y = p[0] + ix / m[0], p[1] + iy / m[1]
    dry = np.zeros(x.shape, bool)
    for k in limits.land.query(geom.box(x.min(), y.min(), x.max(), y.max())):
        dry |= geom.intersects_xy(limits.land.geometries[k], x, y)
    field = (
        distance_transform_edt(~dry) * step if dry.any() else np.full(x.shape, 2000.0)
    )
    smoothed = gaussian_filter(np.minimum(field, 1400), 2.5)
    dy, dx = np.gradient(smoothed, step)
    along = (p - previous) * m
    along /= np.linalg.norm(along)
    initial = points.copy()

    def along_track(raster, track):
        return map_coordinates(
            raster, ((track - low) / step).T[::-1], order=1, mode="nearest"
        )

    # Repeatedly relax toward the medial portion of the mapped inlet. No
    # lateral oscillation is added when there is no supporting bank geometry.
    for _ in range(14):
        gradient = np.column_stack([along_track(d, points) for d in (dx, dy)])
        tangent = np.gradient(points, axis=0)
        tangent /= np.maximum(1.0, np.linalg.norm(tangent, axis=1))[:, None]
        side = gradient - (gradient * tangent).sum(axis=1)[:, None] * tangent
        candidate = points + side * min(30.0, total / 45)
        candidate = 0.92 * candidate + 0.08 * initial
        candidate[0] = initial[0]
        candidate[-1] = initial[-1]
        ghost = -along * (total / (samples - 1))
        flared = gaussian_filter1d(
            np.vstack([ghost, candidate, 2 * candidate[-1] - candidate[-2]]),
            1.1,
            axis=0,
        )
        points[1:-1] = flared[2:-2]
    for fraction in (1, 0.66, 0.33):
        pts = initial + (points - initial) * fraction
        course = geom.LineString(pts)
        if not course.is_simple or course.length > 10000:
            continue
        line = geom.get_coordinates(course.simplify(min(8.0, total / 100)))
        if len(line) < 3:
            continue
        xy = np.round(p + line / m, 6)
        equal = geom.LineString(line)
        beyond = np.cumsum(np.linalg.norm(np.diff(line, axis=0), axis=1)) > 150
        gap = geom.get_coordinates(equal.interpolate(150))
        tail = np.vstack([p + gap / m, xy[1:][beyond]])
        if limits.touches(geom.LineString(tail)):
            continue
        if not (line[1] @ along > 0.16 * np.linalg.norm(line[1])):
            continue
        fitted = np.maximum(1, along_track(field, line))
        return xy, fitted
    return None, None


def run(data, edition, cache, canals, output):
    pack = data / "engineering"
    coast = Coast(data, pack)
    limits = Boundaries(cache, canals)
    source = original_ends(cache)
    names, lines, widths = load([edition / "river-network.tsv"])
    ids = (edition / "river-ids.tsv").read_text(encoding="ascii").splitlines()[1:]
    if len(ids) != len(names):
        raise ValueError("Unpaired river IDs")
    contacts = {
        tuple(map(float, row.split()[:2]))
        for row in (pack / "estuary-contacts.tsv")
        .read_text(encoding="ascii")
        .splitlines()
    }
    index = geom.STRtree(
        geom.linestrings(
            np.concatenate(lines),
            indices=np.repeat(np.arange(len(lines)), list(map(len, lines))),
        )
    )
    counts = Counter(tuple(p) for line in lines for p in line[[0, -1]])
    stats = Counter()
    audit = []
    approved = []
    for i, line in enumerate(lines):
        name, _rank = names[i]
        for j in (0, -1):
            p = line[j]
            start = tuple(p)
            if counts[start] != 1:
                stats["shared"] += 1
                continue
            if start in contacts:
                stats["existing"] += 1
                continue
            if abs(p[0]) > 179.6 or abs(p[1]) > 82:
                stats["edge"] += 1
                continue
            a, b = cell(*p)
            if not coast.open[a - 4 : a + 5, b - 4 : b + 5].any():
                stats["inland"] += 1
                continue
            far, detail = coast.signs(*p)
            byte = shore_byte(coast.shore, *p)
            if max(far, detail) < -0.01 and byte < 0:
                stats["wet"] += 1
                continue
            entry = [
                i + 1,
                ids[i],
                name,
                *p,
                int(coast.delta[a, b]),
                round(byte, 3),
                round(far, 4),
                round(detail, 4),
            ]
            previous = line[1 if j == 0 else -2]
            if len(source.get(start, [])) != 1:
                status = "no_original_terminal"
            elif coastal_zone(p):
                status = "regional"
            elif coast.wet[a, b] in (2, 3, 5):
                status = "not_marine"
            else:
                status = mouth(p, previous, coast, limits, index, i)
            bend = False
            if isinstance(status, str) and status in {
                "no_joint_target",
                "vector_reentry",
            }:
                status = curved(p, previous, coast, limits, index, i)
                bend = True
            if not isinstance(status, str):
                status, clearance = fair(status, previous, limits)
                if status is None:
                    status = "no_bank_guidance"
                else:
                    reason = verify(status, coast, limits, index, i)
                    if reason:
                        status = reason
            target = [""] * 6
            if not isinstance(status, str):
                path = status
                start_width = int(abs(widths[i][j]))
                width = np.full(len(path), -start_width, dtype=int)
                if len(path) > 2:
                    # Blend the host width into a clearance-limited symbol.
                    # These are rendering scales, not measured cross sections.
                    d = np.cumsum(
                        np.linalg.norm(np.diff(path, axis=0) * metric(p), axis=1)
                    )
                    fade = np.minimum(1, d / max(450, 2 * start_width))
                    clipped = np.minimum(
                        start_width, np.maximum(25, 1.5 * clearance[1:])
                    )
                    width[1:] = -np.rint(
                        (1 - fade) * start_width + fade * clipped
                    ).astype(int)
                if any(
                    geom.LineString(path).intersects(geom.LineString(line2))
                    for _, _, line2, _ in approved
                ):
                    status = "other_addition"
                else:
                    approved.append((i, width, path, j))
                    q = path[-1]
                    metres = np.linalg.norm(
                        np.diff(path, axis=0) * metric(p), axis=1
                    ).sum()
                    target = [
                        len(approved),
                        *q,
                        round(metres),
                        *np.round(coast.signs(*q), 4),
                    ]
                    status = "tidal_bend" if bend else "coastal_overlap"
            stats[status] += 1
            audit.append([*entry, status, *target])
    if sum(stats.values()) != 2 * len(lines):
        raise ValueError("Incomplete audit")
    output.mkdir(parents=True, exist_ok=True)
    records = []
    keys = ["id"]
    for i, width, path, j in approved:
        pts = " ".join(f"{x:.6f},{y:.6f}" for x, y in path)
        values = " ".join(map(str, width))
        records.append("\t".join((*names[i], pts, values)))
        keys.append(ids[i])
    target = output / "outlet-repairs.tsv"
    target.write_bytes("".join(row + "\n" for row in records).encode("ascii"))
    (output / "outlet-ids.tsv").write_bytes(("\n".join(keys) + "\n").encode("ascii"))
    with (output / "outlet-audit.tsv").open("w", encoding="ascii", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(
            [
                "row",
                "id",
                "name",
                "lon",
                "lat",
                "delta",
                "shore",
                "far_max",
                "near_max",
                "status",
                "addition",
                "end_lon",
                "end_lat",
                "metres",
                "end_far",
                "end_near",
            ]
        )
        writer.writerows(audit)
    labels, reloaded, values = load([target])
    for (i, width, path, j), label, parsed, w in zip(
        approved, labels, reloaded, values, strict=True
    ):
        if (
            label != names[i]
            or not np.array_equal(parsed[0], lines[i][j])
            or np.any(w != width)
        ):
            raise ValueError("Lost source link")
        if verify(parsed, coast, limits, index, i):
            raise ValueError("Unsafe serialized addition")
    print("Network rows", len(lines), "outcomes", dict(stats))
    print("Delta overlaps", sum(row[5] != 0 and bool(row[10]) for row in audit))
    print("Length", sum(row[13] or 0 for row in audit), "metres")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("data", "edition", "cache", "canals", "output"):
        parser.add_argument("--" + key, type=Path, required=True)
    run(**vars(parser.parse_args()))
