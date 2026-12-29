"""Recheck the source of the eastern route layer, independent of the renderer.

No files are modified. The base audit needs only Python 3.10+. Optional terrain
and surface-water checks take local rasters documented in docs/eastern-roads.md.
"""

import argparse
import itertools
import math
import re
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

SOURCE = Path(__file__).resolve().parents[1] / "src" / "eastern_routes.inc"
HEADER = re.compile(
    r'^group\(L"([^"]+)", L"(?:\\.|[^"\\])*", (-?\d+), (-?\d+), L"([^"]+)",'
)
POINT = re.compile(r"\{(-?[\d.]+),(-?[\d.]+)\}")


@dataclass
class Study:
    start: int
    stop: int
    kind: str
    legs: list
    source: str


def check(condition, message):
    if not condition:
        raise ValueError(message)


def read_routes(source):
    text = source.read_text(encoding="utf-8-sig")
    rows = {}
    for item in re.split(r"(?=^group\()", text, flags=re.MULTILINE)[1:]:
        head = HEADER.match(item)
        check(head, f"Cannot parse {item[:110]}")
        key, start, stop, kind = head.groups()
        a, b = int(start), int(stop)
        check((a == b == 0) or (a and b and a <= b), f"Invalid evidence dates in {key}")
        check(key not in rows, f"Duplicate id {key}")
        body = item.split("\n    }", 1)[0]
        legs = []
        for line in body.splitlines():
            if not line.strip().startswith("{{"):
                continue
            points = tuple((float(x), float(y)) for x, y in POINT.findall(line))
            check(
                len(points) >= 2 and len(points) == line.count("{") - 1,
                f"Incomplete geometry in {key}",
            )
            check(all(-180 <= x <= 180 and -90 <= y <= 90 for x, y in points), key)
            check(
                all(p != q for p, q in itertools.pairwise(points)),
                f"Repeated vertex in {key}",
            )
            legs.append(points)
        check(legs and 'L"http' in body, f"Missing line or source in {key}")
        rows[key] = Study(a, b, kind, legs, body)
    segments = [leg for r in rows.values() for leg in r.legs]
    check(rows and len(segments) == text.count("\n        {{"), "Unparsed geometry")
    distinct = {min(leg, leg[::-1]) for leg in segments}
    print(
        f"{len(rows)} studies, {len(segments)} lines, {len(distinct)} distinct complete lines"
    )
    print(dict(Counter(r.kind for r in rows.values())))
    for year in (-331, -1, 1, 14, 15, 150):
        match = [r for r in rows.values() if r.start <= year <= r.stop]
        print(
            f"{year:4d} in range: {len(match)} studies / {sum(len(r.legs) for r in match)} lines"
        )
    stations = text.split('itinerary(L"parthian",', 1)[1].split("\n    });", 1)[0]
    parts = re.findall(r'\{L"([^"]+)", L"(\d+[–\d]*)"\}', stations)
    ids = [k for k, _ in parts]
    chapters = set()
    last = 0
    for k, chapters_text in parts:
        bounds = list(map(int, chapters_text.split("–")))
        check(k in rows and last <= bounds[0] <= bounds[-1], f"Check section {k}")
        last = bounds[0]
        chapters.update(range(bounds[0], bounds[-1] + 1))
        check((rows[k].start, rows[k].stop) == (1, 14), f"Dating conflict in {k}")
    check(
        chapters == set(range(1, 20)) and len(set(ids)) == len(ids),
        "Incomplete or repeated sections in Parthian Stations",
    )
    check(
        set(ids) == {k for k, r in rows.items() if "parthian_stations.htm" in r.source},
        "Check the set of studies using the Schoff translation",
    )
    print(
        f"Parthian Stations: {len(parts)} studies, {sum(len(rows[k].legs) for k in ids)} lines"
    )
    key = "mes-arbela-plain"
    opts = re.findall(
        r'\{L"([^"]+)", (\d+)\}', text.split(f'group(L"{key}"')[1].split(");")[0]
    )
    check(
        [int(n) for _, n in opts] == [2] * 5 and len(rows[key].legs) == 10,
        "Crossing groups",
    )
    for (name, _), approach, exit_leg in zip(
        opts, rows[key].legs[::2], rows[key].legs[1::2]
    ):
        check(
            approach[-1] != exit_leg[0] and exit_leg[-1] == (44.01, 36.19),
            f"Check the open crossing at {name}",
        )
    return rows


def terrain_checks(routes, path):
    import numpy as np
    import rasterio
    import scipy.ndimage as ndi
    import scipy.sparse as sp
    import scipy.sparse.csgraph as graph
    from shapely.affinity import scale
    from shapely.geometry import LineString

    def relief_corridor(d, anchors, weight=48, blur=0.70):
        xs, ys = zip(*anchors)
        y0, x0 = d.index(min(xs) - 0.135, max(ys) + 0.135)
        y1, x1 = d.index(max(xs) + 0.135, min(ys) - 0.135)
        wdt, hgt = x1 - x0, y1 - y0
        z = d.read(1, window=((y0, y1), (x0, x1))).astype("float64")
        if blur:
            z = ndi.gaussian_filter(z, blur)
        mx = d.res[0] * 111320 * math.cos(math.radians(np.mean(ys)))
        my = d.res[1] * 110574
        ids = np.arange(z.size).reshape(z.shape)
        I = []
        J = []
        V = []
        for dx, dy in [(0, 1), (1, 0), (1, 1), (1, -1)]:
            A = ids[max(0, -dy) : hgt - max(0, dy), : wdt - dx].ravel()
            B = A + dx + dy * wdt
            length = (dx * mx) ** 2 + (dy * my) ** 2
            slope2 = ((z.ravel()[A] - z.ravel()[B]) ** 2) / length
            I.append(A)
            J.append(B)
            V.append(length**0.5 * (1 + weight * slope2))
        matrix = sp.csr_matrix(
            (np.concatenate(V), (np.concatenate(I), np.concatenate(J))),
            shape=(z.size, z.size),
        )
        yy, xx = rasterio.transform.rowcol(d.transform, np.array(xs), np.array(ys))
        anchor_idx = ids[np.array(yy) - y0, np.array(xx) - x0]
        path = [anchor_idx[0]]
        for a, b in itertools.pairwise(anchor_idx):
            _cost, prev = graph.dijkstra(
                matrix, directed=False, indices=int(a), return_predecessors=True
            )
            steps = []
            while b != a:
                steps.append(b)
                b = prev[b]
                check(b >= 0, "Unreachable control in the relief model")
            path.extend(reversed(steps))
        X, Y = rasterio.transform.xy(
            d.transform, y0 + np.array(path) // wdt, x0 + np.array(path) % wdt
        )
        coords = np.column_stack((X, Y))
        coords[0], coords[-1] = anchors[0], anchors[-1]
        return LineString(coords)

    anchors = {
        "ir-stations-media": [
            (47.96, 34.50),
            (48.12012, 34.78241),
            (48.16334, 34.81296),
            (48.52, 34.80),
        ],
        "ir-stations-gates": [(51.44, 35.59), (52.17604, 35.2774), (52.49, 35.28)],
    }
    with rasterio.open(path) as d:
        check(
            d.crs.is_geographic and abs(d.res[0] - 1 / 240) < 1e-7,
            "Use the 15 arc-second tile",
        )
        for key, controls in anchors.items():
            line = relief_corridor(d, controls)
            pts = tuple(
                (round(x, 3), round(y, 3)) for x, y in line.simplify(0.008).coords
            )
            check(routes[key].legs == [pts], f"Recheck terrain controls in {key}")
            xkm = 111.32 * math.cos(math.radians(np.mean([p[1] for p in controls])))

            def metric(line, factor=xkm):
                return scale(line, factor, 110.574, origin=(0, 0))

            alternative = relief_corridor(d, [controls[0], controls[-1]])
            separation = metric(line).hausdorff_distance(metric(alternative))
            print(
                f"{key}: {len(pts)} points verified, removing interior controls shifts the model by up to ~{separation:.2f} km"
            )


def water_checks(routes, atlas, occurrence, worldcover):
    # The sample is tied to distance along a single drawn geometry. Counts show
    # overlaps with today's rasters, never kilometres of ancient inundation.
    import numpy as np
    import rasterio

    def samples(path, points):
        with rasterio.open(path) as ds:
            check(ds.crs.is_geographic, "Expected longitude/latitude coverage")
            for x, y in points:
                check(
                    ds.bounds.left <= x < ds.bounds.right
                    and ds.bounds.bottom < y <= ds.bounds.top,
                    "Wrong raster tile",
                )
            return np.array([item[0] for item in ds.sample(points, indexes=1)])

    line = np.asarray(routes["mes-narmalcha"].legs[0])
    diff = np.diff(line, axis=0)
    n = np.ceil(np.linalg.norm(diff, axis=1) * 112 / 0.2).astype(int)
    points = np.concatenate(
        [np.linspace(p, q, t, endpoint=False) for p, q, t in zip(line, line[1:], n)]
        + [line[-1:]]
    )
    grid = np.memmap(atlas, np.uint8, "r", shape=(7200, 14400))
    x = np.floor((180 + points[:, 0]) * 40).astype(int)
    y = np.floor((90 - points[:, 1]) * 40).astype(int)
    mask = grid[y, x] == 2
    n_cells = len(np.unique(np.column_stack((x[mask], y[mask])), axis=0))
    print(
        f"Hit toward Seleucia: {n_cells} inland-water atlas cells, {mask.sum()} sampled positions."
    )
    if not mask.any():
        return
    jrc = samples(occurrence, points[mask])
    esa = samples(worldcover, points[mask])
    print(
        f"JRC occurrence above zero {((jrc > 0) & (jrc <= 100)).sum()}, 50–100% {((jrc >= 50) & (jrc <= 100)).sum()}, no data {(jrc == 255).sum()}"
    )
    print(f"WorldCover open water {(esa == 80).sum()} of {len(esa)}")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--source", type=Path, default=SOURCE)
    p.add_argument("--terrain", type=Path, help="ETOPO 2022 N45E045 15s surface tile")
    p.add_argument(
        "--water",
        nargs=3,
        type=Path,
        metavar=("EARTH", "JRC", "ESA"),
        help="Atlas earth.u8, JRC 40E 40N occurrence and WorldCover N33E042",
    )
    args = p.parse_args()
    rows = read_routes(args.source)
    if args.terrain:
        terrain_checks(rows, args.terrain)
    if args.water:
        water_checks(rows, *args.water)


if __name__ == "__main__":
    main()
