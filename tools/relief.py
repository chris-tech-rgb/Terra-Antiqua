"""Build optional NOAA relief and bathymetry tiles. All heights use 0.5 m storage units."""

from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse
import time

import numpy as np
import rasterio
import requests
from rasterio.windows import Window

BASE = "https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/"
TILE = 15


def fetch(spec):
    seconds, north, west = spec
    name = f"ETOPO_2022_v1_{seconds}s_{'N' if north >= 0 else 'S'}{abs(north):02}{'E' if west >= 0 else 'W'}{abs(west):03}_surface.tif"
    url = BASE + f"{seconds}s/{seconds}s_surface_elev_gtif/" + name
    dst = args.cache / name
    if dst.exists():
        return dst
    for attempt in range(5):
        try:
            with requests.get(url, stream=True, timeout=(15, 90)) as r:
                r.raise_for_status()
                with dst.with_suffix(".part").open("wb") as out:
                    for chunk in r.iter_content(1048576):
                        out.write(chunk)
                if dst.with_suffix(".part").stat().st_size != int(
                    r.headers["Content-Length"]
                ):
                    raise ValueError("Incomplete download")
            dst.with_suffix(".part").replace(dst)
            break
        except (ValueError, requests.RequestException, KeyError):
            if attempt == 4:
                raise
            time.sleep(1 + attempt)
    return dst


def chunk(offset):
    n = 1585813987
    end = min(n - 1, offset + 8388607)
    p = args.cache / f"part-{offset}.bin"
    if not p.exists() or p.stat().st_size != end - offset + 1:
        for attempt in range(6):
            try:
                url = (
                    BASE
                    + "30s/30s_surface_elev_gtif/ETOPO_2022_v1_30s_N90W180_surface.tif"
                )
                with requests.get(
                    url, headers={"Range": f"bytes={offset}-{end}"}, timeout=80
                ) as r:
                    if (
                        r.status_code != 206
                        or r.headers.get("Content-Range") != f"bytes {offset}-{end}/{n}"
                    ):
                        raise ValueError("Range mismatch")
                    b = r.content
                    if len(b) != end - offset + 1:
                        raise ValueError("Truncated tile")
                    p.write_bytes(b)
                    break
            except (ValueError, requests.RequestException):
                if attempt == 5:
                    raise
                time.sleep(attempt + 1)
    return p


def export(tile, seconds, west, north):
    n = 3600 // seconds
    assert abs(tile.res[0] - 1 / n) < 1e-8
    x, y = round((west - tile.bounds.left) * n), round((tile.bounds.top - north) * n)
    data = tile.read(1, window=Window(x, y, TILE * n, TILE * n))
    assert data.shape == (TILE * n, TILE * n)
    assert data.min() > -12000 and data.max() < 9100
    dest = args.output / f"{seconds}_{west}_{north}.i16"
    np.rint(data * 2).astype("<i2").tofile(dest.with_suffix(".tmp"))
    dest.with_suffix(".tmp").replace(dest)


def region(t):
    seconds, north, west = t
    p = fetch(t)
    with rasterio.open(p) as tile:
        export(tile, seconds, west, north)
    print(p.name, flush=True)


def main():
    args.cache.mkdir(exist_ok=True, parents=True)
    args.output.mkdir(exist_ok=True, parents=True)
    with ThreadPoolExecutor(6) as pool:
        if not args.world_only:
            list(
                pool.map(
                    region, [(15, y, x) for y in (45, 30, 60) for x in (15, 30, 0, 45)]
                )
            )
        if args.region_only:
            return
        p = args.cache / "ETOPO_2022_v1_30s_N90W180_surface.tif"
        if not p.exists():
            with p.with_suffix(".tmp").open("wb") as f:
                for i, part in enumerate(
                    pool.map(chunk, range(0, 1585813987, 8388608))
                ):
                    f.write(part.read_bytes())
                    if i % 10 == 0:
                        print(f.tell(), flush=True)
            p.with_suffix(".tmp").replace(p)
        with rasterio.open(p) as tile:
            for y in range(90, -90, -TILE):
                for x in range(-180, 180, TILE):
                    export(tile, 30, x, y)
                print(y, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--world-only", action="store_true")
    parser.add_argument("--region-only", action="store_true")
    args = parser.parse_args()
    main()
