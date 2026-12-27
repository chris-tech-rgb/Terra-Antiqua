"""Build optional GLO-90 surface grids for the eastern Mediterranean or study regions."""

import argparse
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
import rasterio
import requests
from rasterio.transform import from_bounds
from rasterio.warp import Resampling, reproject
from rasterio.windows import Window

REGIONS = ((-70, -17, -68, -15), (14, 58, 20, 61), (30, 21, 33, 23))


def fetch(pair):
    x, y = pair
    # COG names use signed southwest corners, including in S and W hemispheres.
    lat = f"{'N' if y >= 0 else 'S'}{abs(y):02}"
    lon = f"{'E' if x >= 0 else 'W'}{abs(x):03}"
    stem = f"Copernicus_DSM_COG_30_{lat}_00_{lon}_00_DEM"
    url = f"https://copernicus-dem-90m.s3.amazonaws.com/{stem}/{stem}.tif"
    path = args.cache / (stem + ".tif")
    if not path.exists():
        for attempt in range(4):
            try:
                r = requests.get(url, timeout=(20, 45))
                if r.status_code == 404:
                    return None
                r.raise_for_status()
                if len(r.content) <= 500:
                    raise ValueError("Invalid DEM response")
                part = path.with_suffix(".part")
                part.write_bytes(r.content)
                part.replace(path)
                break
            except (requests.RequestException, ValueError):
                if attempt == 3:
                    print("Unavailable", stem, flush=True)
                    return None
                time.sleep(2)
    return path


def convert(pair):
    x, y = pair
    path = tiles[pair]
    dst = args.output / f"{x}_{y}.i16"
    if path is None or (dst.exists() and dst.stat().st_size == 2880000):
        return

    # Copernicus stores point samples, with (0, 0) at the northwest corner.
    # Supply one additional column and row for interpolation at the eastern
    # and southern margins. Direct reprojection leaves false zero lines there.
    with rasterio.open(path) as src:
        width = src.width
        if not (
            src.crs == rasterio.crs.CRS.from_epsg(4326)
            and src.height == 1200
            and width in (1200, 800, 600)
            and np.allclose(src.xy(0, 0), (x, y + 1), rtol=0, atol=1e-8)
            and np.allclose(src.res, (1 / width, 1 / 1200), rtol=0, atol=1e-8)
        ):
            raise ValueError(f"Unexpected grid: {path.name}")
        transform = src.transform
        surface = np.pad(src.read(1), ((0, 1), (0, 1)), mode="edge")

    # Repeat the nearest posting only where a neighbouring tile is absent.
    east = tiles.get((x + 1, y))
    if east:
        with rasterio.open(east) as neighbour:
            surface[:-1, -1] = neighbour.read(1, window=Window(0, 0, 1, 1200))[:, 0]
    surface[-1] = surface[-2]
    south = tiles.get((x, y - 1))
    final_row = None
    if south:
        with rasterio.open(south) as neighbour:
            row = neighbour.read(1, window=Window(0, 0, neighbour.width, 1))[0]
        corner = row[-1]
        southeast = tiles.get((x + 1, y - 1))
        if southeast:
            with rasterio.open(southeast) as neighbour:
                corner = neighbour.read(1, window=Window(0, 0, 1, 1))[0, 0]
        samples = np.append(row, corner)
        if len(row) == width:
            surface[-1] = samples
        else:
            # At 60 N the two source rows have different longitude spacing.
            # Sample each row once at output cell centres before averaging.
            u = (np.arange(1200) + 0.5) / 1200
            upper = np.interp(u, np.arange(width + 1) / width, surface[-2])
            lower = np.interp(u, np.arange(len(row) + 1) / len(row), samples)
            final_row = 0.5 * (upper + lower)

    z = np.empty((1200, 1200), np.float32)
    reproject(
        surface,
        z,
        src_transform=transform,
        src_crs="EPSG:4326",
        dst_transform=from_bounds(x, y, x + 1, y + 1, 1200, 1200),
        dst_crs="EPSG:4326",
        dst_nodata=np.nan,
        resampling=Resampling.bilinear,
    )
    if final_row is not None:
        z[-1] = final_row
    if not np.isfinite(z).all():
        raise ValueError(f"Missing cells after resampling {path.name}")
    # Distinguish original water-flat candidates from near-zero dry land.
    values = np.rint(z * 5).clip(-32766, 32766).astype("<i2")
    values[(values == 0) & (z != 0)] = 1
    part = dst.with_suffix(".tmp")
    values.tofile(part)
    part.replace(dst)
    print(x, y, flush=True)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--cache", type=Path, required=True)
    p.add_argument("--output", type=Path, required=True)
    p.add_argument(
        "--regional-only",
        action="store_true",
        help="Build only the Titicaca, central Sweden and Nile study regions",
    )
    args = p.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    args.cache.mkdir(parents=True, exist_ok=True)
    if args.regional_only:
        cells = [
            (x, y) for w, s, e, n in REGIONS for x in range(w, e) for y in range(s, n)
        ]
    else:
        cells = [(x, y) for x in range(18, 38) for y in range(30, 43)]
        focus = ((25, 36), (33, 34), (23, 35), (29, 36))
        cells.sort(
            key=lambda xy: min((xy[0] - a) ** 2 + (xy[1] - b) ** 2 for a, b in focus)
        )
    with ThreadPoolExecutor(7) as pool:
        # Acquire all available neighbours before reading the boundary samples.
        tiles = dict(zip(cells, pool.map(fetch, cells)))
    for pair in cells:
        convert(pair)
