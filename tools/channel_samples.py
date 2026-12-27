"""Optional cross checks of reach scales against GRWL transects, never a mask overlay."""

import hashlib
from concurrent.futures import ThreadPoolExecutor
from zipfile import ZipFile

import numpy as np
from rasterio.io import MemoryFile
from rasterio.warp import transform

SHA = "7ee65a4b1d61faaf275f74920b8fc4587b49f845a066800e42ce413513bc5bfb"


def adjust(archive, pts, tangent, median, use):
    with archive.open("rb") as stream:
        if hashlib.file_digest(stream, "sha256").hexdigest() != SHA:
            raise ValueError("Unexpected GRWL mask product")
    lon, lat = pts.T
    zones = (np.floor((lon + 180) / 6) + 1).astype(int)
    bands = (np.floor(abs(lat) / 4) + 1).astype(int) * np.where(lat >= 0, 1, -1)
    tags = bands * 100 + zones
    supported = use & (median >= 90) & (median <= 2500)
    result = median.copy().astype(float)
    counts = np.zeros(len(result), bool)

    def tile(t):
        prefix = "N" if t > 0 else "S"
        zone = int(t % 100)
        band = chr(64 + abs(int(t // 100)))
        item = f"GRWL_mask_V01.01/{prefix}{band}{zone:02d}.tif"
        subset = np.flatnonzero(supported & (tags == t))
        with ZipFile(archive) as cache:
            if item not in cache.namelist():
                return
            data = cache.read(item)
        with MemoryFile(data) as mem, mem.open() as ds:
            if ds.crs is None or abs(ds.transform.a - 30) > 0.01:
                return
            # Match the actual projected raster transform, not a nominal tile extent.
            px, py = transform("EPSG:4326", ds.crs, lon[subset], lat[subset])
            px, py = np.array(px), np.array(py)
            cx = (px - ds.transform.c) / ds.transform.a
            cy = (py - ds.transform.f) / ds.transform.e
            l, b = np.radians(pts[subset].T)
            tx, ty, tz = tangent[subset].T
            east = -tx * np.sin(l) + ty * np.cos(l)
            north = tz * np.cos(b) - np.sin(b) * (tx * np.cos(l) + ty * np.sin(l))
            dx, dy = transform(
                "EPSG:4326",
                ds.crs,
                lon[subset] - north * 0.001 / np.cos(b),
                lat[subset] + east * 0.001,
            )
            dx = np.array(dx) - px
            dy = py - np.array(dy)
            mag = np.maximum(0.001, np.hypot(dx, dy))
            mask = ds.read(1)
            steps = np.arange(-105, 106)
            xx = (cx[:, None] + (dx / mag)[:, None] * steps).astype("i4")
            yy = (cy[:, None] + (dy / mag)[:, None] * steps).astype("i4")
            inside = (xx >= 0) & (yy >= 0) & (xx < ds.width) & (yy < ds.height)
            hit = mask[yy.clip(0, ds.height - 1), xx.clip(0, ds.width - 1)] == 255
            central = 105
            left = np.argmax(~hit[:, central::-1], axis=1)
            right = np.argmax(~hit[:, central:], axis=1)
            observed = 30.0 * (left + right - 1)
            good = (
                inside.all(axis=1)
                & (left > 0)
                & (right > 0)
                & (observed >= 90)
                & (observed > 0.52 * median[subset])
                & (observed < 1.8 * median[subset])
            )
            # A local cross section can temper, but never replace, the
            # reach median. Do not export pixel locations or shoreline shapes.
            key = subset[good]
            result[key] = 0.55 * observed[good] + 0.45 * median[key]
            counts[key] = True

    with ThreadPoolExecutor(max_workers=2) as pool:
        for i, _ in enumerate(pool.map(tile, np.unique(tags[supported]))):
            if i % 120 == 0:
                print("Tiles", i, flush=True)
    print("Screened river transects", counts.sum(), flush=True)
    return result
