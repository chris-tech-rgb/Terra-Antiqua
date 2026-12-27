"""Prepare a lake-connected high-water envelope and modern heights for Longmu Co."""

import argparse
import hashlib
from pathlib import Path

import numpy as np
import rasterio
from bootstrap import download
from scipy.ndimage import binary_propagation, generate_binary_structure

STEM = "Copernicus_DSM_COG_10_N34_00_E080_00_DEM"
URL = f"https://copernicus-dem-30m.s3.amazonaws.com/{STEM}/{STEM}.tif"
SOURCE = (
    STEM + ".tif",
    URL,
    35341582,
    "c3b0ce657130e5e120772db7e012edddfd72ab5eb843af5be9e97f27241f68b6",
)
WEST, SOUTH, EAST, NORTH = 80.30, 34.54, 80.60, 34.70
WIDTH, HEIGHT = 1080, 576
SEED = (80.46, 34.61)
OFFSET = 5000
SURFACE = 5010
BASELINE = 5004
# Lin et al. (2024), Table 1. Relative levels are scenarios, not a chronology.
TUFA = {
    "LMC2": 5024,
    "LMC4": 5027,
    "LMC5": 5028,
    "LMC6": 5031,
    "LMC7": 5033,
    "LMC8": 5037,
}
HIGH = max(TUFA.values()) - BASELINE + SURFACE
CROSS = generate_binary_structure(2, 1)


def connected(eligible):
    seed = np.zeros_like(eligible)
    i = int((SEED[0] - WEST) * 3600)
    j = int((NORTH - SEED[1]) * 3600)
    if not eligible[j, i]:
        raise ValueError("The selected water level does not cover the lake interior")
    seed[j, i] = True
    return binary_propagation(seed, mask=eligible, structure=CROSS)


def surface(path, output):
    with rasterio.open(path) as ds:
        if (
            ds.shape != (3600, 3600)
            or ds.crs.to_epsg() != 4326
            or not np.allclose(ds.xy(0, 0), (80, 35), atol=1e-8, rtol=0)
        ):
            raise ValueError("Unexpected GLO-30 grid")
        grid = ds.read(1)
    if not np.isfinite(grid).all() or grid.min() < 3500 or grid.max() > 8500:
        raise ValueError("Unexpected elevation range")
    # Validate both lake surfaces before selecting the eastern basin.
    if (
        np.count_nonzero(grid == SURFACE) < 135011
        or grid[round((35 - SEED[1]) * 3600), round((SEED[0] - 80) * 3600)] != SURFACE
        or grid[round((35 - 34.61) * 3600), round((80.24 - 80) * 3600)] != 5056
    ):
        raise ValueError("The modern lake reference has changed")
    # Keep the enclosing relief for a transition away from the lake.
    around = np.pad(grid, ((0, 1), (0, 1)), mode="edge")
    centres = (
        around[:-1, :-1] + around[:-1, 1:] + around[1:, :-1] + around[1:, 1:]
    ) * 0.25
    np.rint((centres - OFFSET) * 10).astype("<i2").tofile(output / "surround.i16")
    row = round((35 - NORTH) * 3600)
    col = round((WEST - 80) * 3600)
    a = grid[row : row + HEIGHT + 1, col : col + WIDTH + 1].astype(np.float64)
    # The tile contains postings on whole arcseconds. Average adjacent
    # corners to locate each sample at the centre of the output cell.
    centre = (a[:-1, :-1] + a[1:, :-1] + a[:-1, 1:] + a[1:, 1:]) / 4
    return np.rint((centre - OFFSET) * 10).astype("<i2")


def check(height, water):
    if height.shape != (HEIGHT, WIDTH) or water.shape != height.shape:
        raise ValueError("Incorrect regional shape")
    high_water = connected(height <= (HIGH - OFFSET) * 10)
    if not np.array_equal(high_water, water):
        raise ValueError("Unexpected maximum extent")
    if water[[0, -1], :].any() or water[:, [0, -1]].any():
        raise ValueError("The high-water connected component hits the crop edge")
    if not 120000 < connected(height <= (SURFACE - OFFSET) * 10).sum() < 150000:
        raise ValueError("Unexpected reference footprint")
    for name, reported in [("Reference", BASELINE), *TUFA.items()]:
        level = SURFACE + reported - BASELINE
        eligible = (water == 1) & (height <= (level - OFFSET) * 10)
        count = np.count_nonzero(connected(eligible))
        print(
            name,
            level,
            "m",
            count,
            "connected cells,",
            eligible.sum() - count,
            "additional threshold cells",
        )
    for name, values in (("height.i16", height), ("water.u8", water)):
        print(name, hashlib.sha256(values).hexdigest())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    heights = args.output / "height.i16"
    water = args.output / "water.u8"
    if args.check:
        check(
            np.fromfile(heights, "<i2").reshape(HEIGHT, WIDTH),
            np.fromfile(water, "u1").reshape(HEIGHT, WIDTH),
        )
        return
    if not args.cache or args.cache.resolve() == args.output.resolve():
        parser.error("Specify a separate --cache directory")
    for folder in (args.cache, args.output):
        folder.mkdir(exist_ok=True, parents=True)
    download(args.cache, SOURCE)
    height = surface(args.cache / SOURCE[0], args.output)
    mask = connected(height <= (HIGH - OFFSET) * 10).astype("u1")
    check(height, mask)
    height.tofile(heights)
    mask.tofile(water)


if __name__ == "__main__":
    main()
