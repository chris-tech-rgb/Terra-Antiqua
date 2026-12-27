"""Prepare a fixed-bed water-level scenario for Lago Menor. See docs/titicaca.md."""

import argparse
from pathlib import Path
from xml.etree import ElementTree
from zipfile import ZipFile

import numpy as np
import rasterio
from bootstrap import download
from rasterio.transform import from_bounds
from rasterio.warp import Resampling, reproject

BATHY = "Titicaca_2020_Bathymetry_Small_Basin.zip"
SOURCES = (
    (
        BATHY,
        f"https://zenodo.org/api/records/7730452/files/{BATHY}/content",
        167241,
        "fe54e65c511a3607cd4f017c133409915069840acaa0d611ab9fb5ef66d595ea",
    ),
    (
        "lake.xlsx",
        (
            "https://data.mendeley.com/public-files/datasets/9fkdt5j35v/files/"
            "70df1055-e4b9-4e8a-8472-a52537538857/file_downloaded"
        ),
        18354,
        "8d68ed0f372780dc48856111aca8292081f34cafc59538c681eaf689490c9fa3",
    ),
)
BOUNDS = (-69.1, -16.65, -68.55, -16.15)
WIDTH, HEIGHT = 660, 600
MISSING = -32768
# Fig. 1 in Guedron et al. (2023) uses 3810 m for modern mean lake level.
# Aligning the independent relative bathymetry to that zero is an assumption.
ZERO_CM = 381000
YEARS = [-1000, *range(-900, 501, 50)]


def read_levels(path):
    """Read columns A through E of the pinned workbook without evaluating formulas."""
    with ZipFile(path) as book:
        sheet = ElementTree.fromstring(book.read("xl/worksheets/sheet2.xml"))
        strings = ElementTree.fromstring(book.read("xl/sharedStrings.xml"))
        labels = ["".join(s.itertext()) for s in strings]
    header = [
        "Year CE/BCE",
        "Modeled Lake Titicaca level (masl)",
        "Cumulative error (m) resulting from the combination of the 8 models",
        "Maximum modeled Lake Titicaca level (masl)",
        "Minimum modeled Lake Titicaca level (masl)",
    ]
    in_table = False
    levels = []
    for row in sheet.findall(".//{*}row"):
        values = {}
        for cell in row.findall("{*}c"):
            raw = cell.findtext("{*}v")
            if raw is not None:
                values[cell.get("r")[0]] = labels[int(raw)] if cell.get("t") == "s" else raw
        if not in_table:
            in_table = [values.get(c) for c in "ABCDE"] == header
            continue
        if "A" not in values:
            continue
        year, mean, error, high, low = (float(values[c]) for c in "ABCDE")
        if -1000 <= year <= 500:
            if not (
                low <= mean <= high
                and abs(low + error - mean) < 1e-6
                and abs(high - error - mean) < 1e-6
                and year.is_integer()
            ):
                raise ValueError(f"Invalid envelope or year in source row {row.get('r')}")
            levels.append((int(year), round(mean * 100), round(low * 100), round(high * 100)))
    return np.array(sorted(levels), dtype=np.int32)


def read_bed(path):
    """Regrid relative heights only within the modern small-basin raster support."""
    name = f"/vsizip/{path.resolve().as_posix()}/{path.stem}/bathy_small/hdr.adf"
    grid = np.empty((HEIGHT, WIDTH), dtype=np.float32)
    with rasterio.open(name) as src:
        if not (
            src.crs == rasterio.crs.CRS.from_epsg(32719)
            and src.shape == (510, 588)
            and np.allclose(src.res, (90, 90))
            and np.allclose(
                src.bounds, (492692.08, 8164451.78, 545612.08, 8210351.78), rtol=0, atol=0.02
            )
            and src.nodata is not None
        ):
            raise ValueError("Unexpected source georeferencing")
        data = src.read(1, masked=True)
        if not (data.count() == 134396 and -51 < data.min() < -50 and 0 <= data.max() < 0.005):
            raise ValueError("Unexpected source coverage or relative height range")
        reproject(
            rasterio.band(src, 1),
            grid,
            src_nodata=src.nodata,
            dst_crs="EPSG:4326",
            dst_transform=from_bounds(*BOUNDS, WIDTH, HEIGHT),
            dst_nodata=np.nan,
            resampling=Resampling.bilinear,
        )
    bed = np.full(grid.shape, MISSING, dtype="<i2")
    valid = np.isfinite(grid)
    # Sub-centimetre positive rounding residues at the margin represent zero.
    bed[valid] = np.rint(np.minimum(0, grid[valid]) * 100)
    return bed


def validate(bed, levels):
    if levels.shape != (len(YEARS), 4) or list(levels[:, 0]) != YEARS:
        raise ValueError("Expected 30 published time bins, including the era boundary")
    _, mean, low, high = levels.T
    if not (
        np.all(low <= mean)
        and np.all(mean <= high)
        and low.min() > 379000
        and high.max() < ZERO_CM
        and np.all(np.abs(high + low - 2 * mean) <= 1)
    ):
        raise ValueError("Invalid modelled lake-level range")
    early = levels[YEARS.index(-800)]
    late = levels[YEARS.index(500)]
    if tuple(early) != (-800, 379674, 379545, 379803) or tuple(late) != (500, 380522, 380352, 380693):
        raise ValueError("Unexpected modelled values at the test dates")
    valid = bed != MISSING
    cells = bed[valid].astype(np.int32)
    if not (
        132000 <= cells.size <= 133000
        and -5060 <= cells.min() <= -5040
        and cells.max() == 0
        and not valid[[0, -1], :].any()
        and not valid[:, [0, -1]].any()
    ):
        raise ValueError("Invalid small-basin footprint or height range")
    for row, col, expected in ((420, 109, -942), (186, 327, -885)):
        value = int(bed[row, col])
        if abs(value - expected) > 3 or not early[3] < ZERO_CM + value < late[2]:
            raise ValueError("Water-level crossing check failed")
    print(f"Verified {len(levels)} levels and {cells.size} supported grid cells")
    for year, level, _, _ in (early, late):
        wet = np.count_nonzero(cells + ZERO_CM < level)
        print(f"{year:+d}: {level / 100:.2f} m, {wet} cells below the mean surface")


def check(output):
    path = output / "bed.i16"
    if path.stat().st_size != HEIGHT * WIDTH * 2:
        raise ValueError(f"Incorrect byte count: {path}")
    bed = np.fromfile(path, dtype="<i2").reshape(HEIGHT, WIDTH)
    levels = np.loadtxt(output / "levels.tsv", dtype=np.int32, delimiter="\t")
    validate(bed, levels)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, default=Path("../TerraCache/titicaca"))
    parser.add_argument("--output", type=Path, default=Path("../Data/titicaca"))
    parser.add_argument("--check", action="store_true", help="Check existing output offline")
    args = parser.parse_args()
    if args.check:
        check(args.output)
        return
    args.cache.mkdir(parents=True, exist_ok=True)
    for source in SOURCES:
        download(args.cache, source)
    bed = read_bed(args.cache / BATHY)
    levels = read_levels(args.cache / "lake.xlsx")
    validate(bed, levels)
    args.output.mkdir(parents=True, exist_ok=True)
    heights = args.output / "bed.i16.tmp"
    dates = args.output / "levels.tsv.tmp"
    bed.tofile(heights)
    dates.write_text(
        "".join("\t".join(map(str, row)) + "\n" for row in levels), encoding="ascii", newline="\n"
    )
    heights.replace(args.output / "bed.i16")
    dates.replace(args.output / "levels.tsv")


if __name__ == "__main__":
    main()
