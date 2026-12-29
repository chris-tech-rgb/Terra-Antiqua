"""Prepare cartographic river axes and a separate candidate delta grid."""

import argparse
import unicodedata
import xml.etree.ElementTree as ET
from collections import Counter
from pathlib import Path
from zipfile import ZipFile

import numpy as np
import shapely
from bootstrap import download
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from waterways import GDW, features, fetch

RIVERS = "ne_10m_rivers_lake_centerlines.zip"
LAKES = "ne_10m_lakes.zip"
RESERVOIRS = "!GDW_v1_0_shp/GDW_reservoirs_v1_0.shp"

# Exact Natural Earth v5.0.0 rivernum values. Several artificial links
# carry the generic River class. The two mixed reaches are left unresolved.
SKIP = {
    209: "Suez Canal",
    210: "Ismailiya Canal",
    227: "Panama Canal",
    953: "Caledonian Canal",
    406586: "Volga-Don Canal",
    405895: "White Sea Canal",
    406588: "Moscow Canal",
    602: "Sio",
    619: "Hindiyah Channel",
}
# Keep the natural Casiquiare connection under the source's shorter name.
NAMES = {942: "Casiquiare"}
ASCII_MAP = str.maketrans({"\u0131": "i", "\u00de": "Th", "\u2013": "-", "\u2019": "'"})


def ascii_name(name):
    text = unicodedata.normalize("NFKD", name.translate(ASCII_MAP))
    result = "".join(ch for ch in text if not unicodedata.combining(ch))
    if not result.isascii() or not result.isprintable():
        raise ValueError(f"Unexpected river name {name!r}")
    return result


def water_index(cache):
    lakes, _ = features(fetch(cache, LAKES), ["featurecla"])
    reservoirs, _ = features(str(fetch(cache, GDW)) + RESERVOIRS, ["GDW_ID"])
    if len(lakes) != 1355 or len(reservoirs) != 35295:
        raise ValueError("Unexpected water polygon inventory")
    water = np.concatenate((lakes, reservoirs))
    bad = ~shapely.is_valid(water)
    water[bad] = shapely.make_valid(water[bad])
    print("Water polygons", len(water), flush=True)
    return shapely.STRtree(water)


def dry_parts(line, water):
    # Clip on the original line. Only round for the final interchange file.
    for hit in sorted(water.query(line, predicate="intersects")):
        line = line.difference(water.geometries[hit])
        if line.is_empty:
            return
    yield from rounded_parts(line)


def rounded_parts(line):
    for part in shapely.get_parts(line):
        if part.geom_type != "LineString" or part.is_empty:
            continue
        rounded = shapely.remove_repeated_points(
            shapely.LineString(np.round(part.coords, 5))
        )
        if rounded.length > 0:
            yield rounded


def resolve_rounding(result, water):
    # A rounded cut endpoint can fall just inside water. Shorten those
    # paths against a 0.00002-degree guard in a local window, then recheck.
    paths = np.asarray([path for _, _, path in result])
    i, j = water.query(paths, predicate="intersects")
    retry = {}
    for k, h in zip(i, j):
        retry.setdefault(k, []).append(h)
    print("Clipped parts", len(paths), "rounding checks", len(retry), flush=True)
    if not retry:
        yield from result
        return
    for k, (priority, name, path) in enumerate(result):
        if k in retry:
            for h in sorted(retry[k]):
                wet = water.geometries[h]
                if path.is_empty:
                    break
                for point in shapely.get_coordinates(path.intersection(wet)):
                    x, y = point
                    cut = shapely.clip_by_rect(
                        wet, x - 0.001, y - 0.001, x + 0.001, y + 0.001
                    )
                    path = path.difference(cut.buffer(0.00002, quad_segs=2))
            for rounded in rounded_parts(path):
                yield priority, name, rounded
        else:
            yield priority, name, path


def build(cache):
    lines, columns = features(
        fetch(cache, RIVERS), ["scalerank", "featurecla", "name", "rivernum", "name_en"]
    )
    water = water_index(cache)
    result = []
    for line, (rank, kind, original, number, english) in zip(
        lines, zip(*columns), strict=True
    ):
        if kind != "River" or number in SKIP:
            continue
        name = ascii_name(NAMES.get(number) or english or original or "Unnamed river")
        priority = 0 if rank <= 3 else 1 if rank <= 6 else 2
        for path in shapely.get_parts(shapely.line_merge(line)):
            # A disconnected southern Jordan record enters present-day
            # evaporation ponds. The river enters the Dead Sea from the north.
            if number == 229 and path.bounds[3] < 31.4:
                continue
            for part in dry_parts(path, water):
                result.append((priority, name, part))
    for _ in range(3):
        result = list(resolve_rounding(result, water))
    result.sort(key=lambda item: (item[0], item[1], item[2].bounds))
    check(result, water)
    return result


def check(result, water):
    if {level for level, _, _ in result} != {0, 1, 2}:
        raise ValueError("Missing river priority")
    paths = np.asarray([path for _, _, path in result])
    if not shapely.is_valid(paths).all():
        raise ValueError("Invalid river geometry")
    if any("canal" in name.lower() for _, name, _ in result):
        raise ValueError("Unexpected canal name")
    pair = water.query(paths, predicate="intersects")
    if pair.shape[1]:
        i, j = pair
        crossed = shapely.intersection(paths[i], water.geometries[j])
        if np.any(shapely.length(crossed) > 0):
            row = i[shapely.length(crossed).argmax()]
            raise ValueError(f"Water overlap on {result[row][1]} at row {row + 1}")
    index = shapely.STRtree(paths)
    for x, y in (
        (32.30, 30.96),
        (31.90, 30.56),
        (-79.64, 9.05),
        (44.10, 48.61),
        (35.41, 31.28),
    ):
        if len(index.query(shapely.Point(x, y).buffer(0.03), predicate="intersects")):
            raise ValueError(f"Artificial link near {x}, {y}")
    print("Parts by priority", dict(Counter(priority for priority, _, _ in result)))
    print("Vertices", shapely.get_num_coordinates(paths).sum())


DELTAS = (
    "edmonds-2020-deltas.xlsx",
    (
        "https://static-content.springer.com/esm/art%3A10.1038%2Fs41467-020-18531-4/"
        "MediaObjects/41467_2020_18531_MOESM3_ESM.xlsx"
    ),
    652104,
    "bd16854a28076f3a4b0235456507d0ecc0515b91265f0e906b7141ca7e4c914d",
)


def delta_hulls(cache):
    """Edmonds et al. (2020) five-point geomorphic screening polygons."""
    download(cache, DELTAS)
    with ZipFile(cache / DELTAS[0]) as workbook:
        strings = [
            "".join(s.itertext())
            for s in ET.fromstring(workbook.read("xl/sharedStrings.xml"))
        ]
        rows = ET.fromstring(workbook.read("xl/worksheets/sheet1.xml")).findall(
            ".//{*}row"
        )
    headers = ["ID"] + [
        p + "_" + a for p in ("RM", "DN", "S1", "S2", "OB") for a in ("Lat", "Lon")
    ]
    if [strings[int(c.findtext("{*}v"))] for c in rows[2][:11]] != headers:
        raise ValueError("Unexpected delta columns")
    points = {}
    for row in rows[3:]:
        if not len(row) or not row[0].findtext("{*}v"):
            continue
        key = strings[int(row[0].findtext("{*}v"))]
        if key in points or any(
            c.get("r") != col + row.get("r")
            for col, c in zip("ABCDEFGHIJK", row[:11], strict=True)
        ):
            raise ValueError(f"Unexpected delta record {key}")
        points[key] = [float(c.findtext("{*}v")) for c in row[1:11]]
    if len(points) != 2174:
        raise ValueError("Unexpected number of deltas")
    xy = np.asarray(list(points.values())).reshape(-1, 5, 2)[:, :, ::-1]
    if (
        not np.isfinite(xy).all()
        or np.any(np.abs(xy) > [180, 90])
        or np.ptp(xy[:, :, 0], axis=1).max() > 180
    ):
        raise ValueError("Invalid or dateline-crossing delta coordinates")
    hulls = shapely.convex_hull(shapely.multipoints(xy))
    if not np.all(shapely.area(hulls) > 0):
        raise ValueError("Degenerate delta polygon")
    return hulls


def write_floodplains(cache, output):
    hulls = delta_hulls(cache)
    tx = from_bounds(-180, -90, 180, 90, 14400, 7200)
    # A contact flag, including small deltas narrower than one grid cell.
    # The screen never changes elevation or asserts inundation.
    grid = rasterize(
        hulls, out_shape=(7200, 14400), transform=tx, all_touched=True, dtype="uint8"
    )
    for x, y, expected in (
        (31.1, 30.9, 1),
        (90, 23.3, 1),
        (-90.6, 30, 1),
        (0, 0, 0),
        (-150, 12, 0),
    ):
        if grid[int((90 - y) * 40), int((180 + x) * 40)] != expected:
            raise ValueError(f"Delta screening failed near {x}, {y}")
    output.parent.mkdir(parents=True, exist_ok=True)
    grid.tofile(output)
    print(
        f"Wrote {grid.sum()} candidate delta cells from {len(hulls)} hulls to {output}"
    )


def zab_context(tile):
    """Print the modern water guides for the two Zab rivers in hellenistic.h.

    These are graphic comparisons. Never include them in the drainage topology,
    the water mask, the modelled heights or a count of historical roads.
    """
    import hashlib

    import rasterio
    from scipy.sparse import csr_matrix
    from scipy.sparse.csgraph import connected_components, dijkstra

    # EC JRC/Google Global Surface Water v1.4 occurrence, 40E/40N, 1984-2021.
    expected = "10decffbe340157fd3452c6cd018cedd8a663e4c3ef4df502175753283dbd763"
    if hashlib.sha256(tile.read_bytes()).hexdigest() != expected:
        raise ValueError("Expected occurrence_40E_40Nv1_4_2021.tif")
    boxes = [(43.12, 35.76, 44.34, 36.87), (43.27, 35.18, 44.74, 36.087)]
    # On the Greater Zab retain only the common part of paths to *both* arms
    # of the Tigris. On the Lesser Zab stop well outside the modern barrage.
    cases = [
        [(20, [(44.18, 36.64), (43.31, 35.96), (43.30, 35.78)])],
        [
            (18, [(44.442, 35.859), (44.147, 35.786)]),
            (25, [(44.09, 35.65), (43.918, 35.562)]),
            (12, [(43.829, 35.52), (43.44, 35.245)]),
        ],
    ]

    def axis(g, tr, lim, anchors):
        # Eight connected neighbours. Penalize variable water on bars, but
        # give an unobserved or dry cell no edge at all.
        row, col = np.nonzero((g >= lim) & (g <= 100))
        ids = np.full(g.shape, -1, dtype=np.int32)
        ids[row, col] = np.arange(len(row))
        cost = (1 + (100.0 - g[row, col]) * 0.023) ** 2
        edges = []
        for di, dj in [(1, -1), (1, 0), (1, 1), (0, 1)]:
            ri, cj = row + di, col + dj
            u = np.flatnonzero((ri < g.shape[0]) & (cj >= 0) & (cj < g.shape[1]))
            v = ids[ri[u], cj[u]]
            u, v = u[v >= 0], v[v >= 0]
            length = np.hypot(di, dj * 0.81)
            edges.append((u, v, (cost[u] + cost[v]) * length / 2))
        i, j, weights = map(np.concatenate, zip(*edges))
        graph = csr_matrix((weights, (i, j)), shape=(len(col), len(col)))
        _, components = connected_components(graph, directed=False)
        sizes = np.bincount(components)

        def seed(x, y):
            j, i = (~tr) * (x, y)
            d = (row - int(i)) ** 2 + ((col - int(j)) * 0.81) ** 2
            d[sizes[components] < 500] = np.inf
            if d.min() > (0.05 / tr.a) ** 2:
                raise ValueError("Missing water at reference point")
            return d.argmin()

        start, *ends = [seed(*q) for q in anchors]
        _, prev = dijkstra(graph, directed=False, indices=start, return_predecessors=True)

        def path(last):
            out = [last]
            while out[-1] != start:
                k = prev[out[-1]]
                if k < 0:
                    raise ValueError("Disconnected water. Do not bridge this gap.")
                out.append(k)
            return out[::-1]

        points = []
        for cells in zip(*(path(k) for k in ends)):
            if len(set(cells)) > 1:
                break
            k = cells[0]
            points.append(tr * (col[k] + 0.5, row[k] + 0.5))
        if len(points) < 20:
            raise ValueError("Insufficient common reach")
        return list(shapely.LineString(points).simplify(0.0006).coords)

    with rasterio.open(tile) as dataset:
        for n, (box, reaches) in enumerate(zip(boxes, cases)):
            win = rasterio.windows.from_bounds(*box, transform=dataset.transform)
            win = win.round_offsets().round_lengths()
            water, transform = dataset.read(1, window=win), dataset.window_transform(win)
            print(f"    resources[{n}].reaches = {{")
            for level, seeds in reaches:
                pts = axis(water, transform, level, seeds)
                print("        {")
                for start in range(0, len(pts), 4):
                    print("            " + " ".join(
                        f"{{{x:.5f}, {y:.5f}}}," for x, y in pts[start:start+4]
                    ))
                print("        },")
            print("    };")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, help="River axes TSV")
    parser.add_argument("--zab-context", type=Path, help="Print reference reaches from a JRC water tile")
    parser.add_argument(
        "--floodplains", type=Path, help="Optional candidate delta grid"
    )
    args = parser.parse_args()
    if args.zab_context:
        if args.output or args.floodplains:
            parser.error("Generate reference reaches separately from the model")
        zab_context(args.zab_context)
        return
    if not (args.output or args.floodplains):
        parser.error("Specify --output, --floodplains or both")
    if (
        args.output
        and args.floodplains
        and args.output.resolve() == args.floodplains.resolve()
    ):
        parser.error("Use separate output paths")
    args.cache.mkdir(parents=True, exist_ok=True)
    if args.floodplains:
        write_floodplains(args.cache, args.floodplains)
    if not args.output:
        return
    result = build(args.cache)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="ascii", newline="\n") as f:
        for priority, name, part in result:
            coords = " ".join(f"{x:.5f},{y:.5f}" for x, y in part.coords)
            f.write(f"{name}\t{priority}\t{coords}\n")
    print(f"Wrote {len(result)} axes to {args.output}")


if __name__ == "__main__":
    main()
