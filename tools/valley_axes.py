"""Move schematic river reaches only when local relief resolves a continuous valley."""

import argparse
import itertools
import json
from collections import Counter
from pathlib import Path

import numpy as np
import shapely
from pyogrio.raw import read
from scipy.ndimage import gaussian_filter1d, minimum_filter
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import dijkstra
from scipy.spatial import cKDTree

KM = 111.2
RADIUS = 5.0
POINT = np.array([7.217, 45.721])


class Surface:
    def __init__(self, folder):
        self.world = np.empty((21600, 43200), dtype="<i2")
        self.region = {}
        for sec, n in [(30, 120), (15, 240)]:
            for north in range(-75, 91, 15):
                for west in range(-180, 180, 15):
                    file = folder / f"{sec}_{west}_{north}.i16"
                    if sec == 15 and not file.is_file():
                        continue
                    data = np.fromfile(file, dtype="<i2").reshape(15 * n, 15 * n)
                    if sec == 30:
                        x, y = (west + 180) * n, (90 - north) * n
                        self.world[y : y + 15 * n, x : x + 15 * n] = data
                    else:
                        self.region[(west, north)] = data
        self.tiles = len(self.region)
        self.fine = None
        if self.region:
            self.left = min(x for x, y in self.region)
            self.top = max(y for x, y in self.region)
            self.fine = np.full(
                (
                    (self.top - min(y for x, y in self.region) + 15) * 240,
                    (max(x for x, y in self.region) + 15 - self.left) * 240,
                ),
                -32768,
                dtype="<i2",
            )
            for (west, north), data in self.region.items():
                x = (west - self.left) * 240
                y = (self.top - north) * 240
                self.fine[y : y + 3600, x : x + 3600] = data
            self.region.clear()

    def height(self, q):
        x = (q[:, 0] + 180) % 360
        y = 90 - q[:, 1]
        z = sample(self.world, x * 120 - 0.5, y * 120 - 0.5, True)
        if self.fine is not None:
            u = (x - 180 - self.left) * 240 - 0.5
            v = (self.top - 90 + y) * 240 - 0.5
            ok = (
                (u >= 0)
                & (v >= 0)
                & (u < self.fine.shape[1] - 1)
                & (v < self.fine.shape[0] - 1)
            )
            if ok.any():
                fine = sample(self.fine, u[ok], v[ok], False)
                z[ok] = np.where(np.isfinite(fine), fine, z[ok])
        return z * 0.5


def sample(data, x, y, wrap):
    y = np.clip(y, 0, data.shape[0] - 1.00001)
    i = np.floor(x).astype(np.int32)
    j = np.floor(y).astype(np.int32)
    dx = x - i
    dy = y - j
    k = (i + 1) % data.shape[1] if wrap else i + 1
    a, b, c, d = data[j, i], data[j, k], data[j + 1, i], data[j + 1, k]
    z = ((1 - dx) * a + dx * b) * (1 - dy) + ((1 - dx) * c + dx * d) * dy
    if not wrap:
        z[np.minimum(np.minimum(a, b), np.minimum(c, d)) == -32768] = np.nan
    return z


def scale(lat):
    return KM * np.array([np.cos(np.radians(lat)), 1.0])


def subdivide(p, step):
    dp = np.diff(p, axis=0)
    distance = KM * np.hypot(
        dp[:, 0] * np.cos(np.radians((p[:-1, 1] + p[1:, 1]) / 2)), dp[:, 1]
    )
    count = np.maximum(1, np.ceil(distance / step).astype(int))
    orig = np.r_[0, count.cumsum()]
    a = np.repeat(np.arange(len(dp)), count)
    q = p[a] + dp[a] * ((np.arange(len(a)) - orig[a]) / count[a])[:, None]
    along = np.r_[0, np.cumsum(np.repeat(distance / count, count))]
    return np.vstack((q, p[-1])), orig, along


def profile(dem, p):
    z = dem.height(p)
    floor = z.copy()
    x = KM * np.cos(np.radians(p[:, 1]))
    for degree in range(0, 360, 45):
        a = np.radians(degree)
        for radius in [1.0, 2.0]:
            q = p.copy()
            q[:, 0] += np.cos(a) * radius / x
            q[:, 1] += np.sin(a) * radius / KM
            np.minimum(floor, dem.height(q), out=floor)
    return z, z - floor


def sections(along, z, relief, fixed):
    high = (relief > 90) & (z > 110)
    if not high.any():
        return
    # Retain stable valley-floor links on either side of each suspect reach.
    good = np.flatnonzero((relief < 42) & (z > 10))
    hits = np.flatnonzero(high)
    for lo, hi in itertools.pairwise(fixed):
        idx = hits[(hits > lo) & (hits < hi)]
        if not len(idx):
            continue
        groups = np.split(idx, 1 + np.flatnonzero(np.diff(along[idx]) > 10))
        prev = lo
        for group in groups:
            a, b = group[0], group[-1]
            before = good[(good >= prev) & (along[good] <= along[a] - 2.5)]
            after = good[(good <= hi) & (along[good] >= along[b] + 2.5)]
            left = before[-1] if len(before) else prev
            right = after[0] if len(after) else hi
            if left >= right or along[right] - along[left] < 4:
                continue
            if along[a] - along[left] > 14 or along[right] - along[b] > 14:
                continue
            if along[right] - along[left] > 175:
                continue
            prev = right
            yield left, right


def graph_path(points, links, start, end, cost):
    i, j, base = links
    weights = base * (cost[i] + cost[j]) * 0.5
    graph = csr_matrix((weights, (i, j)), shape=(len(points), len(points)))
    _, prev = dijkstra(graph, directed=False, indices=start, return_predecessors=True)
    route = [end]
    while route[-1] != start:
        k = prev[route[-1]]
        if k < 0:
            return None
        route.append(k)
    return np.array(route[::-1])


def uphill(z):
    # Largest ascent encountered in the direction of lower endpoint.
    v = z if z[0] >= z[-1] else z[::-1]
    return float(np.max(v - np.minimum.accumulate(v)))


def route(dem, p, old_z, along, counters):
    latitude = p[:, 1].mean()
    xy = scale(latitude)
    if xy[0] < 15:
        return
    low = p.min(axis=0) - 6.5 / xy
    high = p.max(axis=0) + 6.5 / xy
    n = 120
    if (
        dem.fine is not None
        and high[0] >= dem.left
        and low[0] < dem.left + dem.fine.shape[1] / 240
        and high[1] >= dem.top - dem.fine.shape[0] / 240
        and low[1] < dem.top
    ):
        n = 240
    x, y = [
        (np.arange(np.floor(a * n), np.ceil(b * n)) + 0.5) / n
        for a, b in zip(low, high)
    ]
    if len(x) * len(y) > 280000:
        return
    grid = np.stack(np.meshgrid(x, y), axis=-1)
    h, w = grid.shape[:2]
    q = grid.reshape(-1, 2)
    tree = cKDTree(p * xy)
    dist, nearest = tree.query(q * xy)
    z = dem.height(q)
    floor = minimum_filter(
        z.reshape(h, w), size=tuple((2 * np.ceil(1.35 * n / xy).astype(int) + 1)[::-1])
    ).ravel()
    above = z - floor
    inside = (dist <= RADIUS - 0.1) & (z > 0) & (np.abs(q[:, 0]) < 180)
    ends = np.argmin(np.sum(((q[:, None] - p[[0, -1]]) * xy) ** 2, axis=2), axis=0)
    if not inside[ends].all() or ends[0] == ends[1]:
        return
    # Ordered corridor stations block shortcuts across neighbouring bends.
    edges = []
    for offset in [1, w - 1, w, w + 1]:
        u = np.flatnonzero(inside[:-offset] & inside[offset:])
        v = u + offset
        ok = (np.abs(along[nearest[u]] - along[nearest[v]]) < 3.25) & (
            np.abs(u % w - v % w) <= 1
        )
        # Avoid diagonal jumps across blocked or elevated corners.
        if offset in (w - 1, w + 1):
            side1 = u + w
            side2 = v - w
            ridge = np.minimum(z[side1], z[side2]) - np.maximum(z[u], z[v])
            ok &= (inside[side1] | inside[side2]) & (ridge < 55)
        edges.append(np.stack((u[ok], v[ok])))
    i, j = np.concatenate(edges, axis=1)
    length = np.linalg.norm((q[i] - q[j]) * xy, axis=1)
    base = length + 0.015 * np.abs(z[i] - z[j])
    links = (i, j, base)
    bed = 1 + (above / 56) ** 1.35

    def solve(penalty):
        return graph_path(q, links, *ends, bed + penalty * (dist / 2.5) ** 2)

    primary = solve(0.42)
    if primary is None or len(primary) < 4:
        counters["disconnected"] += 1
        return
    alternate = solve(1.15)
    if (
        alternate is None
        or max(
            cKDTree(q[one] * xy).query(q[two] * xy)[0].max()
            for one, two in ((alternate, primary), (primary, alternate))
        )
        > 1.55
    ):
        counters["ambiguous"] += 1
        return
    fitted = q[primary].copy()
    smooth = gaussian_filter1d(fitted, 0.68, axis=0, mode="nearest")
    # Keep the native low cell at sharp bends where smoothing climbs the bank.
    keep = dem.height(smooth) <= z[primary] + 28
    fitted[keep] = smooth[keep]
    fitted[0] = p[0]
    fitted[-1] = p[-1]
    fitted = np.round(fitted, 5)
    if not shapely.is_simple(shapely.LineString(fitted)):
        counters["nonsimple_fit"] += 1
        return
    check, _, s = subdivide(fitted, 0.22)
    if s[-1] > 1.34 * along[-1] or s[-1] < 0.76 * along[-1]:
        counters["length"] += 1
        return
    delta, _ = tree.query(check * xy)
    if max(delta.max(), cKDTree(check * xy).query(p * xy)[0].max()) > RADIUS:
        counters["outside_corridor"] += 1
        return
    fresh = dem.height(check)
    # Stop at an unresolved pass, a large reverse climb or a weak improvement.
    if fresh.min() <= 0 or uphill(fresh) > max(82, min(145, uphill(old_z) * 0.60)):
        counters["ridge"] += 1
        return
    # Require a measurable improvement on a like-for-like dense profile.
    dense, _, _ = subdivide(p, 0.22)
    old_dense = dem.height(dense)
    if old_dense.mean() - fresh.mean() < 24 or uphill(fresh) > uphill(old_dense) + 25:
        counters["weak"] += 1
        return
    # Every alternate line must also stay below its original highest point.
    if fresh.max() > old_dense.max() + 4:
        counters["higher_peak"] += 1
        return
    counters["proposed"] += 1
    return fitted


def locks(lines, paths):
    # Keep both ends of every segment with a junction or rounded near-contact.
    parts = shapely.linestrings(
        np.concatenate([np.stack((p[:-1], p[1:]), 1) for p in paths])
    )
    indices = np.repeat(np.arange(len(lines)), [len(p) - 1 for p in paths])
    starts = np.r_[0, np.cumsum([len(p) - 1 for p in paths])]
    which = shapely.STRtree(parts)
    a, b = which.query(parts, predicate="dwithin", distance=0.000025)
    a = np.unique(a[indices[a] != indices[b]])
    pins = [{0, len(p) - 1} for p in paths]
    for k in a:
        row = indices[k]
        pins[row].update((k - starts[row], k - starts[row] + 1))
    return pins


def original_water(root):
    data = []
    for path in [
        str(root / "ne_10m_lakes.zip"),
        str(root / "GDW_v1_0_shp.zip") + "!GDW_v1_0_shp/GDW_reservoirs_v1_0.shp",
    ]:
        _, _, wkb, _ = read(path, columns=[])
        data.extend(shapely.from_wkb(wkb))
    water = np.array(data)
    bad = ~shapely.is_valid(water)
    water[bad] = shapely.make_valid(water[bad])
    return shapely.STRtree(water)


def intersections(lines):
    a, b = shapely.STRtree(lines).query(lines, predicate="intersects")
    return {
        (int(i), int(j)): lines[i].intersection(lines[j]) for i, j in zip(a, b) if i < j
    }


def enforce(lines, updated, water, counts):
    old = intersections(lines)
    while updated:
        ids = sorted(updated)
        new = lines.copy()
        new[ids] = [shapely.LineString(updated[k]) for k in ids]
        a, _ = water.query(new[ids], predicate="intersects")
        reject = {ids[k] for k in a}
        counts["water_rows"] += len(reject)
        current = intersections(new)
        for pair in old.keys() | current.keys():
            if (
                pair not in old
                or pair not in current
                or not current[pair].equals(old[pair])
            ):
                reject.update(k for k in pair if k in updated)
        if not reject:
            break
        for k in reject:
            del updated[k]
        counts["rejected_rows"] += len(reject)
    counts["preserved_intersections"] = len(old)


def read_axes(path):
    fields = [r.split("\t") for r in path.read_text("ascii").splitlines()]
    paths = [
        np.fromstring(c.replace(",", " "), sep=" ").reshape(-1, 2) for a, b, c in fields
    ]
    lines = np.array([shapely.LineString(p) for p in paths])
    return fields, paths, lines


def reports(dem, paths, ids):
    # Uniform 400 m stations prevent higher vertex counts biasing the comparison.
    chunks = []
    dist = []
    for i in ids:
        p = paths[i]
        dp = np.diff(p, axis=0)
        d = KM * np.hypot(
            dp[:, 0] * np.cos(np.radians((p[1:, 1] + p[:-1, 1]) * 0.5)), dp[:, 1]
        )
        s = np.r_[0, np.cumsum(d)]
        target = np.arange(0.2, s[-1], 0.4)
        dist.append(s[-1])
        chunks.append(np.stack([np.interp(target, s, v) for v in p.T], axis=1))
    lengths = np.array([len(p) for p in chunks])
    q = np.concatenate(chunks)
    z, above = profile(dem, q)
    row = np.repeat(np.asarray(ids), lengths)
    ridge = np.zeros_like(z, dtype=bool)
    ridge[5:-5] = (row[10:] == row[:-10]) & (
        z[5:-5] > np.maximum(z[:-10], z[10:]) + 100
    )
    return {
        "length_km": round(float(sum(dist)), 2),
        "stations": len(z),
        "over_100m": int(np.count_nonzero(above > 100)),
        "over_250m": int(np.count_nonzero(above > 250)),
        "ridge_100m": int(np.count_nonzero(ridge)),
    }


def example(dem, p):
    x, y = POINT
    cross = shapely.LineString(p).intersection(
        shapely.LineString([(x, y - 0.12), (x, y + 0.12)])
    )
    if cross.is_empty:
        return None
    a = shapely.get_coordinates(cross)
    q = a[np.argmin(abs(a[:, 1] - y))]
    z, excess = profile(dem, q[None, :])
    return {
        "lon": float(x),
        "lat": round(float(q[1]), 6),
        "height_m": round(float(z[0]), 1),
        "local_excess_m": round(float(excess[0]), 1),
    }


def build(args):
    source = args.data / "engineering" / "river-axes.tsv"
    if source.resolve() == args.output.resolve():
        raise ValueError("Select a separate candidate file")
    fields, paths, lines = read_axes(source)
    dem = Surface(args.data / "relief")
    print("Loaded", len(lines), "rows and", dem.tiles, "fine tiles", flush=True)
    counts = Counter()
    water = original_water(args.water)
    pins = locks(lines, paths)
    simple = shapely.is_simple(lines)
    chunks = [subdivide(p, 0.55) for p in paths]
    print("Profile stations", sum(len(q) for q, i, d in chunks), flush=True)
    split = np.cumsum([len(q) for q, i, d in chunks])[:-1]
    z, excess = profile(dem, np.concatenate([q for q, i, d in chunks]))
    zs, es = np.split(z, split), np.split(excess, split)
    updates = {}
    windows = {}
    maximum = {}
    example_id = int(shapely.STRtree(lines).nearest(shapely.Point(POINT)))
    for k in [example_id] + [i for i in range(len(paths)) if i != example_id]:
        if k % 1500 == 0:
            print("At", k, dict(counts), flush=True)
        p = paths[k]
        if not simple[k] or np.any(abs(np.diff(p[:, 0])) > 180):
            continue
        q, orig, along = chunks[k]
        new = []
        start = 0
        accepted = 0
        furthest = 0.0
        for a, b in sections(along, zs[k], es[k], orig[sorted(pins[k])]):
            counts["windows"] += 1
            fit = route(
                dem, q[a : b + 1], zs[k][a : b + 1], along[a : b + 1] - along[a], counts
            )
            if k == example_id:
                print("Example window", a, b, q[a], q[b], dict(counts), flush=True)
            if fit is None:
                continue
            if len(water.query(shapely.LineString(fit), predicate="intersects")):
                counts["blocked_windows"] += 1
                continue
            # Keep wet endpoints intact if the change would encroach on a lake.
            xy = scale(q[a : b + 1, 1].mean())
            moved = shapely.hausdorff_distance(
                shapely.LineString(q[a : b + 1] * xy), shapely.LineString(fit * xy)
            )
            if moved > RADIUS:
                counts["outside_corridor"] += 1
                continue
            furthest = max(furthest, moved)
            accepted += 1
            new.extend(q[orig[(orig >= start) & (orig < a)]])
            new.extend(fit)
            start = b + 1
        if new:
            new.extend(q[orig[orig >= start]])
            candidate = np.round(np.asarray(new), 5)
            candidate = candidate[
                np.r_[True, np.any(np.diff(candidate, axis=0) != 0, axis=1)]
            ]
            if not np.array_equal(candidate[[0, -1]], p[[0, -1]]):
                raise ValueError("Endpoint moved")
            if not shapely.is_simple(shapely.LineString(candidate)):
                counts["nonsimple_rows"] += 1
                continue
            updates[k] = candidate
            windows[k] = accepted
            maximum[k] = furthest
        if k == example_id:
            print(
                "Example before/after",
                example(dem, p),
                example(dem, updates.get(k, p)),
                flush=True,
            )
    enforce(lines, updates, water, counts)
    final = paths.copy()
    rows = []
    for i, (name, rank, coords) in enumerate(fields):
        if i in updates:
            final[i] = updates[i]
            coords = " ".join(f"{x:.5f},{y:.5f}" for x, y in final[i])
        rows.append(f"{name}\t{rank}\t{coords}\n")
    if not updates:
        raise ValueError("No unambiguous reaches")
    print("Measuring accepted reaches", len(updates), flush=True)
    ids = sorted(updates)
    before = reports(dem, paths, ids)
    after = reports(dem, final, ids)
    unchanged = reports(dem, paths, [k for k in range(len(paths)) if k not in updates])

    def totals(metric):
        return {k: round(metric[k] + unchanged[k], 2) for k in metric}

    stats = {
        "before_all_rows": totals(before),
        "after_all_rows": totals(after),
        "max_displacement_km": round(float(max(maximum[k] for k in ids)), 3),
        "accepted_windows": int(sum(windows[k] for k in ids)),
        "vertices_before": sum(map(len, paths)),
        "vertices_after": sum(map(len, final)),
        "rows": len(paths),
        "changed": len(updates),
        "counts": dict(counts),
        "fine_tiles": dem.tiles,
        "before_changed_rows": before,
        "after_changed_rows": after,
        "example_row": example_id + 1,
        "example_name": fields[example_id][0],
        "example_before": example(dem, paths[example_id]),
        "example_after": example(dem, final[example_id]),
    }
    print(json.dumps(stats, indent=2))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("".join(rows), encoding="ascii", newline="\n")
    stats["changed_rows_1based"] = [int(k) + 1 for k in ids]
    args.output.with_suffix(".stats.json").write_text(
        json.dumps(stats, indent=2) + "\n", encoding="ascii"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", type=Path, required=True)
    parser.add_argument("--water", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    build(parser.parse_args())
