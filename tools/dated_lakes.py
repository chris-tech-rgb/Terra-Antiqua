"""Build basin-connected Lake Fucino scenarios on the Copernicus GLO-30 surface."""

import argparse
import hashlib
from itertools import pairwise
from pathlib import Path

import numpy as np
import rasterio
from bootstrap import download
from scipy.ndimage import distance_transform_edt, label, median_filter

TILES = {
    42: (42952996, "ce66eaaa51ec82ab45533544cd49be663deb9bfd2f0a42ccd9a64a1a10a83a79"),
    41: (36000875, "54e7c72ff95cd1fc355d7d4db457d4ce0ac056bfc2d32da9ee333ba3f83201ce"),
}
WEST, SOUTH, EAST, NORTH = 13.35, 41.85, 13.75, 42.15
COLS, ROWS = 1440, 1080
VOID = -32768
SEED = round((NORTH - 42.00) * 3600), round((13.57 - WEST) * 3600)
RADIUS_KM = 6371.0088
STEP = np.deg2rad(1 / 3600)
BANDS = (
    RADIUS_KM**2
    * STEP
    * -np.diff(np.sin(np.deg2rad(NORTH - np.arange(ROWS + 1) / 3600)))
)

# Display bins only. The first transition bisects two broad natural indicators.
# Later boundaries are mid-century conventions. See docs/dated-lakes.md.
# Values are upper envelope, bench midpoint and two fitted areas respectively.
SCENARIOS = [
    (-1000, -601, "low-limit", 6550, None),
    (-600, 50, "high", 6630, None),
    (51, 150, "partial", 6540, 90),
    (151, 500, "reduced", 6516, 60),
]


# Pixel-centre coordinates in the verified two-tile GLO-30 crop, east and south.
# Trace only the interior collector, Piccola Cinta around the Bacinetto, and
# short connecting reaches evident in the height residual. A radius is a
# processing footprint, not a measurement of the width of a channel.
CORRIDORS = [
    ("collector", 6, [(419, 561), (485, 561), (550, 561), (622, 560), (710, 558)]),
    (
        "inner ring",
        4,
        [
            (711, 559),
            (711, 542),
            (710, 516),
            (711, 500),
            (714, 490),
            (720, 479),
            (730, 467),
            (750, 451),
            (769, 441),
            (787, 436),
            (799, 435),
            (812, 436),
            (820, 438),
            (829, 443),
            (842, 455),
            (879, 500),
            (901, 529),
            (929, 571),
            (938, 589),
            (939, 600),
            (936, 610),
            (929, 618),
            (910, 625),
            (888, 628),
            (827, 628),
            (801, 626),
            (770, 620),
            (749, 609),
            (728, 591),
            (714, 577),
            (711, 568),
            (711, 559),
        ],
    ),
    ("north lateral", 3, [(750, 451), (746, 407), (738, 398)]),
    ("south lateral", 3, [(749, 609), (752, 643)]),
]


def interior_bed(z):
    """Interpolate across internal field works using a harmonic extension."""
    from scipy.sparse import coo_matrix
    from scipy.sparse.linalg import spsolve

    # Limit edits to the low basin interior. Do not infer an ancient outlet
    # or extend these corrections to the outer channels.
    interior = flooded(z, 6550)
    edit = np.zeros_like(z, dtype=bool)
    for _, radius, points in CORRIDORS:
        line = np.zeros_like(edit)
        for (x0, y0), (x1, y1) in pairwise(points):
            steps = 2 * max(abs(x1 - x0), abs(y1 - y0))
            xs = np.rint(np.linspace(x0, x1, steps + 1)).astype(int)
            ys = np.rint(np.linspace(y0, y1, steps + 1)).astype(int)
            line[ys, xs] = True
        edit |= (distance_transform_edt(~line) <= radius) & interior

    # Solve the local discrete Laplace equation with unedited heights as fixed
    # boundary values. Longitude samples are closer than latitude samples.
    y, x = np.nonzero(edit)
    n = len(y)
    at = np.full(z.shape, -1, np.int32)
    at[y, x] = np.arange(n)
    horizontal = np.cos(np.deg2rad(42.0)) ** -2
    rhs = np.zeros(n, float)
    row = [np.arange(n)]
    col = [np.arange(n)]
    coeff = [np.full(n, 2 * (1 + horizontal))]
    for dx, dy, weight in (
        (0, 1, 1),
        (0, -1, 1),
        (1, 0, horizontal),
        (-1, 0, horizontal),
    ):
        j = at[y + dy, x + dx]
        used = j >= 0
        row.append(np.flatnonzero(used))
        col.append(j[used])
        coeff.append(np.full(used.sum(), -weight))
        rhs[~used] += weight * z[y[~used] + dy, x[~used] + dx]
    matrix = coo_matrix(
        (np.concatenate(coeff), (np.concatenate(row), np.concatenate(col))),
        shape=(n, n),
    ).tocsr()
    fixed = z.copy()
    surface = spsolve(matrix, rhs, use_umfpack=False)
    if not np.isfinite(surface).all():
        raise ValueError("Invalid interior interpolation")
    fixed[edit] = np.rint(np.round(surface, 7)).astype(z.dtype)
    if np.any(fixed[~interior] != z[~interior]):
        raise ValueError("A correction reached the outer plain")
    return fixed


def read_dem(cache):
    blocks = []
    for lat, (size, digest) in TILES.items():
        stem = f"Copernicus_DSM_COG_10_N{lat}_00_E013_00_DEM"
        name = stem + ".tif"
        url = f"https://copernicus-dem-30m.s3.amazonaws.com/{stem}/{name}"
        download(cache, (name, url, size, digest))
        with rasterio.open(cache / name) as ds:
            if (
                ds.shape != (3600, 3600)
                or ds.crs.to_epsg() != 4326
                or not np.allclose(ds.xy(0, 0), (13, lat + 1), rtol=0, atol=1e-8)
            ):
                raise ValueError("Unexpected source grid")
            # Include the southern and eastern final postings. The 42 N line
            # belongs to the southern tile, with no duplicate at the seam.
            col = round((WEST - 13) * 3600)
            top = max(0, round((lat + 1 - NORTH) * 3600))
            bottom = min(3600, round((lat + 1 - SOUTH) * 3600) + 1)
            blocks.append(
                ds.read(
                    1, window=rasterio.windows.Window(col, top, COLS + 1, bottom - top)
                )
            )
    z = np.vstack(blocks).astype(np.float64)
    if (
        z.shape != (ROWS + 1, COLS + 1)
        or not np.isfinite(z).all()
        or z.min() < 300
        or z.max() > 3000
    ):
        raise ValueError("Unexpected elevation range or missing postings")
    # Four corner postings to cell centres, then decimetres.
    raw = np.rint(2.5 * (z[1:, 1:] + z[:-1, 1:] + z[1:, :-1] + z[:-1, :-1])).astype(
        "<i2"
    )
    # Suppress narrow cuts and spikes on the agricultural plain without
    # assigning corrections to historic markers or changing mountain relief.
    smooth = median_filter(raw, size=5)
    return np.where((raw <= 6700) & (smooth <= 6700), smooth, raw).astype("<i2"), raw


def flooded(z, dm):
    groups, _ = label((z != VOID) & (z <= dm))
    if not groups[SEED]:
        raise ValueError("Dry basin seed")
    wet = groups == groups[SEED]
    if wet[[0, -1], :].any() or wet[:, [0, -1]].any():
        raise ValueError("Water escapes the study area")
    return wet


def area(mask):
    return float(mask.sum(axis=1) @ BANDS)


def fit(z, target):
    # Search the monotone area curve for the nearest decimetre sample.
    lo, hi = 6500, 6630

    def at(level):
        return area(flooded(z, level))

    if not at(lo) < target < at(hi):
        raise ValueError("Target outside bracket")
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if at(mid) < target:
            lo = mid
        else:
            hi = mid
    return min((lo, hi), key=lambda dm: abs(at(dm) - target))


def manifest():
    rows = ["id\tfrom\tto\tlevel\tw\ts\te\tn\tcols\trows\tfilename"]
    for start, end, key, dm, _ in SCENARIOS:
        values = (
            "water-fucino",
            start,
            end,
            f"{dm / 10:g}",
            WEST,
            SOUTH,
            EAST,
            NORTH,
            COLS,
            ROWS,
            f"fucino-{key}.i16",
        )
        rows.append("\t".join(map(str, values)))
    return ("\n".join(rows) + "\n").encode("ascii")


def build(cache, output):
    base, raw = read_dem(cache)
    z = interior_bed(base)
    print(f"Interior adjustments {area(z != base):.3f} km2")
    # Include the dry fringe for sampling. Reject unconnected lows at each
    # selected level so the renderer only needs to test validity and height.
    outer = flooded(z, 6650)
    domain = distance_transform_edt(~outer) <= 32
    if domain[[0, -1], :].any() or domain[:, [0, -1]].any():
        raise ValueError("The study window clips the dry fringe")
    for start, end, key, dm, target in SCENARIOS:
        if target and fit(z, target) != dm:
            raise ValueError(f"Unexpected area inversion for {key}")
        wet = flooded(z, dm)
        values = np.where(domain & ((z > dm) | wet), z, VOID).astype("<i2")
        if not np.array_equal(wet, (values != VOID) & (values <= dm)):
            raise ValueError("Incomplete or extra water")
        print(
            f"{start}..{end} {key}, raw {area(flooded(raw, dm)):.3f} km2, "
            f"median {area(flooded(base, dm)):.3f} km2, "
            f"+/-1 m {area(flooded(z, dm - 10)):.3f}..{area(flooded(z, dm + 10)):.3f} km2"
        )
        values.tofile(output / f"fucino-{key}.i16")
    print(f"Independent 660 m scenario {area(flooded(z, 6600)):.3f} km2")
    (output / "lakes-dated.tsv").write_bytes(manifest())


def check(output):
    if (output / "lakes-dated.tsv").read_bytes() != manifest():
        raise ValueError("Incorrect dated lake table")
    previous = None
    for _, _, key, dm, target in sorted(SCENARIOS, key=lambda r: r[3]):
        data = (output / f"fucino-{key}.i16").read_bytes()
        z = np.frombuffer(data, dtype="<i2").reshape(ROWS, COLS)
        wet = flooded(z, dm)
        km2 = area(wet)
        if not np.array_equal(wet, (z != VOID) & (z <= dm)):
            raise ValueError("Disconnected water")
        if previous is not None and (previous & ~wet).any():
            raise ValueError("Stage footprints are not nested")
        previous = wet
        if target and abs(km2 - target) > 1:
            raise ValueError("Area does not match the intended scenario")
        if key == "high" and not 140 <= km2 <= 150:
            raise ValueError("High water outside reference area")
        print(
            f"{key} {dm / 10:g} m {wet.sum()} cells {km2:.3f} km2",
            hashlib.sha256(data).hexdigest(),
        )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if not args.check:
        if not args.cache or args.cache.resolve() == args.output.resolve():
            parser.error("Specify a separate --cache directory")
        for path in (args.cache, args.output):
            path.mkdir(parents=True, exist_ok=True)
        build(args.cache, args.output)
    check(args.output)


if __name__ == "__main__":
    main()
