"""Build the optional offline RGB textures from georeferenced open data.

Python 3.11+ with numpy, rasterio, Pillow, requests, scipy. See docs/imagery.md.
Input files and results stay outside the source tree via explicit CLI paths.
"""

import math
from argparse import ArgumentParser
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
from time import sleep

import numpy as np
import rasterio
import requests
from PIL import Image, ImageCms
from rasterio.enums import Resampling

NASA = "https://assets.science.nasa.gov/content/dam/science/esd/eo/images/bmng/bmng-base/august/"
ESA = "https://esa-worldcover-s2.s3.eu-central-1.amazonaws.com/rgbnir/2021/"
# All bounds follow west, south, east, north. Endpoints are pixel edges.
BASE = {
    "natural": (
        "world.200408.3x21600x10800_geo.tif",
        (-180, -90, 180, 90),
        (16384, 8192),
    ),
    "mediterranean": (
        "world.200408.3x21600x21600.C1_geo.tif",
        (10, 20, 44, 48),
        (8160, 6720),
    ),
}
LOCAL = {
    "etna": ((14.8, 37.5, 15.3, 38), 1),
    "etna2": ((14.25, 37.2, 15.45, 38.4), 2),
    "miletus": ((26.7, 37.2, 27.9, 38.25), 2),
}
ICC = ImageCms.ImageCmsProfile(ImageCms.createProfile("sRGB")).tobytes()


def transfer(url, destination):
    if destination.exists():
        return
    partial = destination.with_suffix(".part")
    with requests.get(url, stream=True, timeout=(15, 180)) as response:
        response.raise_for_status()
        with partial.open("wb") as target:
            for chunk in response.iter_content(1024 * 1024):
                target.write(chunk)
        if "Content-Length" in response.headers:
            assert partial.stat().st_size == int(response.headers["Content-Length"])
    partial.replace(destination)


def export(rgb, name, output):
    """Store north-up, three-channel sRGB, 4:4:4 JPEGs without app-specific metadata."""
    file = output / (name + ".jpg")
    tmp = output / (name + ".writing")
    assert rgb.dtype == np.uint8 and rgb.shape[2] == 3
    Image.fromarray(rgb).save(tmp, "JPEG", quality=95, subsampling=0, icc_profile=ICC)
    Image.MAX_IMAGE_PIXELS = 200_000_000
    with Image.open(tmp) as im:
        assert im.size == (rgb.shape[1], rgb.shape[0]) and im.mode == "RGB"
        assert im.info["icc_profile"] == ICC
        im.load()
        print(name, im.size, "bytes", tmp.stat().st_size, flush=True)
    tmp.replace(file)


def base(name, cache, output):
    remote, bounds, (w, h) = BASE[name]
    transfer(NASA + remote, cache / remote)
    with rasterio.open(cache / remote) as dataset:
        assert dataset.crs.to_epsg() == 4326 and dataset.count == 3
        assert dataset.dtypes == ("uint8",) * 3
        expected = (-180, -90, 180, 90) if name == "natural" else (0, 0, 90, 90)
        assert np.allclose(expected, dataset.bounds, rtol=0, atol=0.000001)
        win = dataset.window(*bounds).round_offsets().round_lengths()
        assert np.allclose(dataset.window_bounds(win), bounds, rtol=0, atol=0.000001)
        data = np.empty((h, w, 3), np.uint8)
        dataset.read(
            out=data.transpose(2, 0, 1), window=win, resampling=Resampling.lanczos
        )
    export(data, name, output)


def section(url, start, stop):
    # Fetch half-open byte ranges from a public, immutable GeoTIFF.
    for attempt in range(4):
        try:
            r = requests.get(
                url, headers={"Range": f"bytes={start}-{stop - 1}"}, timeout=(12, 90)
            )
            r.raise_for_status()
            if r.status_code != 206 or len(r.content) != stop - start:
                raise ValueError("Unexpected byte range in " + url)
            return r.content
        except (requests.RequestException, ValueError):
            if attempt == 3:
                raise
            sleep(1 + 2**attempt)


def subset(file, url, bounds):
    # Preserve original TIFF headers/offsets. Only the blocks covering this
    # footprint are cached. A partial TIFF must never be used for another area.
    if file.exists():
        return
    tmp = file.with_suffix(".pending")
    tmp.write_bytes(section(url, 0, 65536))
    with rasterio.open(tmp) as d:
        assert d.crs.to_epsg() == 4326 and d.shape == (12000, 12000)
        assert d.tags()["product_type"] == "Sentinel-2 median L2A (RGBNIR) composite"
        assert (
            "Band 1: B04 (Red), Band 2: B03 (Green), Band 3: B02 (Blue)"
            in d.tags()["bands"]
        )
        assert d.scales[:3] == (0.0001,) * 3 and d.offsets[:3] == (0.0,) * 3
        bh, bw = d.block_shapes[0]
        w = d.window(*bounds).round_offsets().round_lengths()
        blocks = []
        for j in range(w.row_off // bh, math.ceil((w.row_off + w.height) / bh)):
            for i in range(w.col_off // bw, math.ceil((w.col_off + w.width) / bw)):
                size = int(d.get_tag_item(f"BLOCK_SIZE_{i}_{j}", "TIFF", bidx=1) or 0)
                if size:
                    start = int(d.get_tag_item(f"BLOCK_OFFSET_{i}_{j}", "TIFF", bidx=1))
                    blocks.append((start - 4, start + size + 4))
    spans = []
    for start, stop in sorted(blocks):
        if (
            spans
            and start - spans[-1][1] < 1024
            and stop - spans[-1][0] < 16 * 1024 * 1024
        ):
            spans[-1][1] = stop
        else:
            spans.append([start, stop])
    # COG block leaders and trailers occupy four bytes in this dataset.
    with ThreadPoolExecutor(max_workers=7) as pool, tmp.open("r+b") as cache:
        tasks = {pool.submit(section, url, a, b): a for a, b in spans}
        for result in as_completed(tasks):
            cache.seek(tasks.pop(result))
            cache.write(result.result())
    tmp.replace(file)
    print(file.name, "downloaded", sum(b - a for a, b in spans), flush=True)


def gather(name, cache):
    (west, south, east, north), _ = LOCAL[name]
    for x in range(math.floor(west), math.ceil(east)):
        for y in range(math.floor(south), math.ceil(north)):
            bounds = (max(west, x), max(south, y), min(east, x + 1), min(north, y + 1))
            remote = f"ESA_WorldCover_10m_2021_v200_N{y:02}E{x:03}_S2RGBNIR.tif"
            file = cache / (f"{name}-" + remote)
            subset(file, ESA + f"N{y:02}/" + remote, bounds)
            yield file, bounds


def regional(name, cache, output):
    from scipy.ndimage import gaussian_filter

    (west, south, east, north), factor = LOCAL[name]
    rows, cols = round((north - south) * 12000), round((east - west) * 12000)
    values = np.zeros((3, rows, cols), np.uint16)
    gaps = np.zeros((rows, cols), bool)
    water = np.zeros_like(gaps)
    for file, bounds in gather(name, cache):
        x0 = round((bounds[0] - west) * 12000)
        y0 = round((north - bounds[3]) * 12000)
        x1 = round((bounds[2] - west) * 12000)
        y1 = round((north - bounds[1]) * 12000)
        area = np.s_[y0:y1, x0:x1]
        with rasterio.open(file, OVERVIEW_LEVEL="NONE") as d:
            win = d.window(*bounds).round_offsets().round_lengths()
            assert np.allclose(d.window_bounds(win), bounds, rtol=0, atol=1e-7)
            arr = d.read(window=win)
            values[:, y0:y1, x0:x1] = arr[:3]
            gaps[area] = arr.max(axis=0) == 0
            del arr
        # Land cover is used to distinguish missing ocean RGB from land gaps.
        cell = f"N{3 * math.floor(bounds[1] / 3):02}E{3 * math.floor(bounds[0] / 3):03}"
        mapfile = cache / f"ESA_WorldCover_10m_2021_v200_{cell}_Map.tif"
        transfer(
            "https://esa-worldcover.s3.eu-central-1.amazonaws.com/v200/2021/map/"
            + mapfile.name,
            mapfile,
        )
        with rasterio.open(mapfile) as d:
            win = d.window(*bounds).round_offsets().round_lengths()
            assert np.allclose(d.window_bounds(win), bounds, rtol=0, atol=1e-7)
            mask = d.read(1, window=win)
            assert not np.any(mask == 0)
            water[area] = mask == 80
            del mask
    gaps_land = gaps & ~water
    y, x = np.nonzero(gaps_land)
    del gaps_land
    print(
        name,
        "missing land samples",
        len(y),
        "missing water samples",
        gaps.sum() - len(y),
        flush=True,
    )
    assert len(y) < 0.0001 * rows * cols
    # Ocean gaps are deliberately flat. Sample the scene median in measured
    # WorldCover water and taper the junction only within mapped water.
    subset_water = water[::8, ::8] & ~gaps[::8, ::8]
    ocean = np.median(values[:, ::8, ::8][:, subset_water], axis=1)
    print(name, "median water DN", ocean, flush=True)
    soft = gaussian_filter(gaps[::8, ::8].astype("float32"), sigma=26.0)
    soft = np.clip(soft * 2, 0, 1)
    # Fixed all-band display stretch. No NIR pseudo-colour, terrain or labels.
    lut = np.rint(255 * np.minimum(np.arange(65536) / 3400, 1) ** 0.69).astype(np.uint8)
    image = np.empty((rows // factor, cols // factor, 3), np.uint8)
    for i in range(0, rows, 256):
        j = min(i + 256, rows)
        alpha = np.repeat(np.repeat(soft[i // 8 : j // 8, :], 8, 0), 8, 1)
        # Independent mosaic tiles disagree visibly over dark blue water.
        # Preserve bright shallows, non-blue lakes and every non-water pixel.
        # This low-signal taper uses measured colour only, never elevation.
        r, g, b = values[:, i:j].astype("float32")
        blue = np.clip((b - g + 10) / 80, 0, 1) * np.clip((b - r + 10) / 115, 0, 1)
        dim = np.clip((450 - b) / 110, 0, 1) * np.clip((355 - g) / 100, 0, 1)
        alpha = np.maximum(alpha, blue * dim * 0.95)
        alpha[gaps[i:j]] = 1
        alpha[~water[i:j]] = 0
        for c in range(3):
            a = values[c, i:j] * (1 - alpha) + ocean[c] * alpha
            if factor > 1:
                a = a.reshape(-1, factor, cols // factor, factor).mean(axis=(1, 3))
            image[i // factor : j // factor, :, c] = lut[np.rint(a).astype(np.uint16)]
    del values, gaps, water
    if len(y):
        # Retain a coarser published reference for the small non-water gaps.
        remote = BASE["mediterranean"][0]
        transfer(NASA + remote, cache / remote)
        with rasterio.open(cache / remote) as d:
            win = d.window(west, south, east, north).round_offsets().round_lengths()
            assert np.allclose(
                d.window_bounds(win), (west, south, east, north), rtol=0, atol=1e-7
            )
            colour = d.read(window=win)
        image[y // factor, x // factor] = colour[:, y // 50, x // 50].T
    export(image, name, output)


def etna_surface(cache, output):
    """Produce the extended Etna DSM and class flags in desktop byte order."""
    from rasterio.transform import from_bounds
    from rasterio.warp import reproject
    from rasterio.windows import Window

    west, south, east, north = bounds = LOCAL["etna2"][0]
    step = 3600
    cols, rows = round((east - west) * step), round((north - south) * step)
    # The AWS DSM COGs contain pixel-centred postings, with duplicate
    # postings removed on south and east edges. Stitch before resampling.
    grid = np.full((rows + 1, cols + 1), np.nan, np.float32)
    for x in range(math.floor(west), math.ceil(east)):
        for y in range(math.floor(south), math.ceil(north)):
            stem = f"Copernicus_DSM_COG_10_N{y:02}_00_E{x:03}_00_DEM"
            file = cache / (stem + ".tif")
            transfer(
                f"https://copernicus-dem-30m.s3.amazonaws.com/{stem}/{file.name}", file
            )
            with rasterio.open(file) as d:
                assert d.shape == (step, step) and d.crs.to_epsg() == 4326
                assert np.allclose(d.xy(0, 0), (x, y + 1), atol=1e-8, rtol=0)
                i = round((x - west) * step)
                j = round((north - y - 1) * step)
                x0, x1 = max(0, i), min(cols + 1, i + step)
                y0, y1 = max(0, j), min(rows + 1, j + step)
                win = Window(x0 - i, y0 - j, x1 - x0, y1 - y0)
                grid[y0:y1, x0:x1] = d.read(1, window=win)
    assert np.isfinite(grid).all()
    z = 0.25 * (grid[:-1, :-1] + grid[:-1, 1:] + grid[1:, :-1] + grid[1:, 1:])
    assert z.max() < 4000 and z.max() > 3000 and z.min() > -300
    # A signed short counts fifths of a metre. Keep the raw surface,
    # including modern buildings. The water flag controls water rendering.
    raw = np.rint(z * 5).astype("<i2")
    del grid, z
    flags = np.zeros((rows, cols, 4), np.uint8)
    for x in [12, 15]:
        mapfile = cache / f"ESA_WorldCover_10m_2021_v200_N36E{x:03}_Map.tif"
        transfer(
            "https://esa-worldcover.s3.eu-central-1.amazonaws.com/v200/2021/map/"
            + mapfile.name,
            mapfile,
        )
        box = (max(west, x), south, min(east, x + 3), north)
        x0, x1 = round((box[0] - west) * step), round((box[2] - west) * step)
        with rasterio.open(mapfile) as d:
            win = d.window(*box).round_offsets().round_lengths()
            assert np.allclose(d.window_bounds(win), box, rtol=0, atol=1e-7)
            lc = d.read(1, window=win)
            assert not np.any(lc == 0)
            fraction = np.empty((rows, x1 - x0), np.float32)
            reproject(
                (lc == 80).astype(np.uint8),
                fraction,
                src_transform=d.window_transform(win),
                src_crs=d.crs,
                dst_transform=from_bounds(*box, x1 - x0, rows),
                dst_crs=d.crs,
                resampling=Resampling.average,
            )
            flags[:, x0:x1, 0] = fraction >= 0.5
            del lc, fraction
    # Sanity checks at Etna and in open water on each coast.
    for lon, lat, wet in [(15, 37.75, 0), (15.4, 37.58, 1), (14.8, 38.22, 1)]:
        i, j = round((lon - west) * step), round((north - lat) * step)
        assert flags[j, i, 0] == wet
        if wet:
            assert abs(raw[j, i]) < 5
        else:
            assert raw[j, i] > 10000
    print(
        "Etna surface",
        bounds,
        raw.shape,
        "peak m",
        int(raw.max()) / 5,
        "water cells",
        np.count_nonzero(flags[..., 0]),
        flush=True,
    )
    for file, value in [("etna2.i16", raw), ("etna2.rgba", flags)]:
        tmp = output / (file + ".working")
        value.tofile(tmp)
        assert tmp.stat().st_size == value.nbytes
        tmp.replace(output / file)


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("names", nargs="*")
    args = parser.parse_args()
    args.cache.mkdir(parents=True, exist_ok=True)
    args.output.mkdir(parents=True, exist_ok=True)
    for name in args.names or [*BASE, *LOCAL]:
        if name in BASE:
            base(name, args.cache, args.output)
        elif name in LOCAL:
            regional(name, args.cache, args.output)
            if name == "etna2":
                etna_surface(args.cache, args.output)
        else:
            parser.error("Unknown target: " + name)
