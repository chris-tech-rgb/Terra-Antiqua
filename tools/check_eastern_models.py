"""Recompute 99 undated road models from local rasters.

Use Python 3.10+, numpy, scipy and rasterio. See docs/eastern-roads.md for
filenames, the choice of gradients and the independent survey comparison.
The solver reads only the two endpoints of each model and the independent controls below.
"""

import argparse
import itertools
import math
from functools import lru_cache
from pathlib import Path

import numpy as np
import rasterio
from audit_eastern_routes import SOURCE, check, read_routes
from rasterio.windows import Window
from scipy.ndimage import gaussian_filter
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import dijkstra


def dist(a, b):
    return (
        math.hypot(
            (a[0] - b[0]) * math.cos(math.radians((a[1] + b[1]) / 2)), a[1] - b[1]
        )
        * 111.32
    )


def length(l):
    return sum(dist(a, b) for a, b in itertools.pairwise(l))


@lru_cache(5)
def ht(y, x):
    key = f"N{y:02}E{x:03}"
    d = (skadi / (key + ".hgt")).read_bytes()
    return np.frombuffer(d, dtype=">i2").reshape(3601, 3601)[::-1, :]


@lru_cache(None)
def water(x, y):
    q = rasterio.open(occurrence / f"occurrence_{x}E_{y}Nv1_4_2021.tif")
    check(
        (q.width, q.height) == (40000, 40000)
        and abs(q.bounds.left - x) < 0.001
        and abs(q.bounds.top - y) < 0.001,
        f"Bad water tile: {q.name}",
    )
    return q


@lru_cache(8)
def coarse(y, x, step):
    n = 3600 // step
    return ht(y, x)[:-1, :-1].reshape(n, step, n, step).mean(axis=(1, 3))


def getWater(x0, y0, x1, y1, n):
    occ = np.zeros((y1 - y0, x1 - x0))
    for u in range(x0 // (10 * n) * 10, 1 + (x1 - 1) // (10 * n) * 10, 10):
        for v in range(y0 // (10 * n) * 10 + 10, 11 + (y1 - 1) // (10 * n) * 10, 10):
            lo, hi, bot, top = (
                max(x0, u * n),
                min(x1, (u + 10) * n),
                max(y0, (v - 10) * n),
                min(y1, v * n),
            )
            c = 4000 / n
            q = water(u, v)
            # Pool the full-resolution cells by nearest cell boundary.
            xx = np.rint(np.arange(lo, hi + 1) * c - u * 4000).astype(int)
            yy = np.rint(v * 4000 - np.arange(top, bot - 1, -1) * c).astype(int)
            vals = q.read(
                1, window=Window(xx[0], yy[0], xx[-1] - xx[0], yy[-1] - yy[0])
            )
            # 255 is missing. It carries no penalty and supplies no dry-land evidence.
            vals[vals == 255] = 0
            occ[bot - y0 : top - y0, lo - x0 : hi - x0] = np.maximum.reduceat(
                np.maximum.reduceat(vals, xx[:-1] - xx[0], axis=1),
                yy[:-1] - yy[0],
                axis=0,
            )[::-1, :]
    return occ


def simplify(q, tol=0.0022):
    if len(q) < 3:
        return q
    x, y = q[0]
    u, v = q[-1]
    c = 0.83
    d, j = max(
        (
            abs((i - x) * (v - y) - (k - y) * (u - x))
            * c
            / math.hypot((u - x) * c, v - y),
            l,
        )
        for l, (i, k) in enumerate(q)
    )
    if d <= tol:
        return [q[0], q[-1]]
    return simplify(q[: j + 1], tol)[:-1] + simplify(q[j:], tol)


def solve(a, b, extra=0):
    L = dist(a, b)
    step = 16 if L > 80 else 8 if L > 28 else 4 if L > 9 else 2 if L > 4 else 1
    N = 3600 // step
    pad = max(16, round(min(0.21, 0.0036 * L) * N)) * (1 + extra)
    x0 = int(min(a[0], b[0]) * N) - pad
    y0 = int(min(a[1], b[1]) * N) - pad
    x1 = int(max(a[0], b[0]) * N) + pad + 1
    y1 = int(max(a[1], b[1]) * N) + pad + 1
    grid = np.empty((y1 - y0, x1 - x0))
    iy, ix = np.indices(grid.shape)
    ix += x0
    iy += y0
    for sy in np.unique(iy // N):
        for sx in np.unique(ix // N):
            s = (ix // N == sx) & (iy // N == sy)
            if s.any():
                grid[s] = coarse(sy, sx, step)[iy[s] % N, ix[s] % N]
    check(grid.min() > -32000, "Missing elevation")
    z = gaussian_filter(grid, 0.8)
    water0 = getWater(x0, y0, x1, y1, N)
    wet = np.where(water0 == 255, 0, np.maximum(0, water0 - 4) / 96)

    dy = 111120 / N
    dx = dy * math.cos(math.radians((a[1] + b[1]) / 2))
    h, w = z.shape

    def idx(qq):
        return (int(qq[1] * N) - y0) * w + int(qq[0] * N) - x0

    pos = np.arange(h * w, dtype=np.int32).reshape(h, w)
    starts = []
    ends = []
    lengths = []
    penalties = []
    for j in range(-2, 3):
        for i in range(-2, 3):
            if math.gcd(abs(i), abs(j)) != 1:
                continue
            y = slice(max(0, -j), min(h, h - j))
            x = slice(max(0, -i), min(w, w - i))
            u, v = pos[y, x].ravel(), pos[y, x].ravel() + i + j * w
            m = math.hypot(i * dx, j * dy)
            s = (z.ravel()[v] - z.ravel()[u]) / m
            starts.append(u)
            ends.append(v)
            lengths.append(np.full(u.shape, m))
            penalties.append(s * s)
    i, j, d, p = map(np.concatenate, [starts, ends, lengths, penalties])

    # Evaluate halfway too for longer steps, discourage any long movement inside a water body.
    # Avoid midpoint wrap at edge: on odd rows compute the two bracketing cells in 2D.
    X = i % w + j % w
    Y = i // w + j // w
    mid = np.maximum(wet[Y // 2, X // 2], wet[(Y + 1) // 2, (X + 1) // 2])
    penalties = (wet.ravel()[i] + wet.ravel()[j] + 2 * mid) * 0.25
    routes = []
    for penalty in [96, 192, 384]:
        G = csr_matrix(
            (d * (1 + penalty * p + penalties * 18), (i, j)), shape=(pos.size, pos.size)
        )
        _c, prev = dijkstra(G, indices=idx(a), return_predecessors=True)
        t = idx(b)
        q = []
        while t != idx(a):
            row, col = divmod(t, w)
            if not (0 < row < h - 1 and 0 < col < w - 1):
                raise ValueError("margin")
            q.append([round((x0 + col + 0.5) / N, 5), round((y0 + row + 0.5) / N, 5)])
            t = int(prev[t])
        steps = len(q)
        q = simplify([a] + q[::-1][:-1] + [b], min(0.0015, 0.61 / N))
        if len(q) == 2 and L > 0.5:
            r = steps // 2
            # Retain the actual grid control nearest the midpoint.
            t = idx(b)
            for _ in range(r):
                t = prev[t]
            row, col = divmod(t, w)
            q.insert(
                1, [round((x0 + col + 0.5) / N, 5), round((y0 + row + 0.5) / N, 5)]
            )
        routes.append(q)
    return routes


def uncross(q):
    def side(p, a, b):
        return (p[0] - a[0]) * (b[1] - a[1]) - (p[1] - a[1]) * (b[0] - a[0])

    out = []
    for p in q:
        while len(out) >= 3:
            c = out[-1]
            for i, (a, b) in enumerate(itertools.pairwise(out)):
                x = side(a, c, p)
                y = side(b, c, p)
                if x * y < 0 and side(p, a, b) * side(c, a, b) < 0:
                    z = [round(v + x / (x - y) * (u - v), 5) for v, u in zip(a, b)]
                    out = out[: i + 1]
                    if z != a and z != p:
                        out.append(z)
                    break
            else:
                break
        if not out or out[-1] != p:
            out.append(p)
    return out


# Slopes carry more weight in two high mountain valleys and the Sinjar
# ridge. Favour shorter alternatives at Khorheh and on the Alborz descent.
WEIGHTS = {
    "geo-mid-khorheh": 96,
    "geo-mid-yanisar": 96,
    "geo-span-iri-karun-uplands": 384,
    "geo-mid-karsi": 384,
    "geo-mid-kotur-east": 384,
    "geo-four-cayster": 96,
    "geo-four-milyas": 96,
    "geo-four-phaselis": 96,
    "geo-four-sagalassus": 96,
    "geo-four-gates": 96,
}


# Some trials compare a particular side of a basin, pass or lagoon.
# A bend is a search constraint, not an observation of the route.
CONTROLS = {
    "geo-span-iri-tamukkan-dalaki": [[51.3391, 29.471]],
    "geo-span-four-eg-lagoon": [[32.425, 30.891]],
    "geo-span-four-eg-ghaba": [[32.41667, 30.96667]],
    "geo-four-eg-kharga-teir": [[30.55817, 25.51822]],
    "geo-four-bayir-maan": [[36.18, 30.32]],
    "geo-four-zekari": [[42.8618381, 41.8276309]],
    "geo-span-four-latmian": [[27.685, 37.593], [27.58, 37.442]],
    "geo-four-milyas": [[29.91, 36.71]],
    "geo-four-phaselis": [[30.376, 36.738], [30.518, 36.892]],
}


def compare(key, path):
    via = CONTROLS.get(key, [])
    routes = [[path[0]] for _ in range(3)]
    for a, b in zip([path[0]] + via, via + [path[-1]]):
        try:
            result = solve(a, b)
        except ValueError as e:
            if str(e) != "margin":
                raise
            result = solve(a, b, 1)
        for r, p in zip(routes, result):
            r.extend(p[1:])
    options = [uncross(q) for q in routes]
    q = options[[96, 192, 384].index(WEIGHTS.get(key, 192))]
    if key == "geo-mid-abrat":
        # Omit a control that crosses and immediately recrosses the source track.
        q.remove([42.38069, 36.38181])
    check(q == path, f"Different terrain alignment for {key}")
    print(
        key, "/".join(f"{length(z):.2f}" for z in options), "km", WEIGHTS.get(key, 192)
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--skadi", type=Path, required=True)
    parser.add_argument("--water", type=Path, required=True)
    args = parser.parse_args()
    skadi, occurrence = args.skadi, args.water
    studies = read_routes(SOURCE)
    interior = regional = 0
    for key, study in studies.items():
        if key.startswith(("geo-mid-", "geo-span-", "geo-four-")):
            compare(key, [list(p) for p in study.legs[0]])
            if key.startswith(("geo-four-", "geo-span-four-")):
                regional += 1
            else:
                interior += 1
    check(interior == 37 and regional == 62, "Missing terrain links")
    count = interior + regional
    print(f"Reproduced {count} undated models")
