"""Build the four global CHELSA-TraCE21k climate slices. See docs/climate.md."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
import rasterio as rio
from bootstrap import download
from rasterio.warp import reproject

WIDTH, HEIGHT = 4320, 2160
NORTH = 72  # 6 degrees north of the first source row
TIMES = (-10, -5, 0, 5)  # 3.0, 2.5, 2.0, 1.5 ka BP in the publisher's Table 4
FIELDS = {"bio01": "temperature", "bio12": "precipitation", "bio10": "warmest"}
ROOT = "https://zhc-c.s3.cloud.switch.ch/chelsa01/chelsa_trace21k/global/bioclim/"


# Original GeoTIFF size and SHA-256 for each variable and signed time ID.
SOURCES = {
    ("bio01", -10): (128933153, "2216938ad16335874c3a7886886f4f6c71c597c35b53a5eee30c80488939ce7d"),
    ("bio01", -5): (128974057, "d3944a1b6df0fa00fe837c927a6f9cd0de6357e1e849d7c68eed1ce2666e1b9e"),
    ("bio01", 0): (128703504, "bb451992fa7ebfc26aba858298e18c70865d476bdb76bc35167885de0232ebf4"),
    ("bio01", 5): (129087196, "4c02bbebeb1caf1cc39719366805d57ae39dfd50f896f0008239c6b31b1259f0"),
    ("bio10", -10): (136337986, "9181b3415736575777282ff509a2a6496f8d7ec252d42f184ad81f7cd2ca3fdb"),
    ("bio10", -5): (136720965, "8d7529cbd22ccc399082884ed7fb356843e0e1a43e9d9ed819f9994a0d33e99a"),
    ("bio10", 0): (141974450, "aad80ae4a8aaf4bc052f541264213b33041f99847c85b1575eff27e5a15f143c"),
    ("bio10", 5): (142840653, "1a52105f3fab5ee93442283a3bb627a42a2831b074cd6ddc27129a299436a31b"),
    ("bio12", -10): (440756585, "c1898918b843c0fa23365a2ef617a1d51c5cb1c93ccd73d62d006a1569413763"),
    ("bio12", -5): (437959345, "be2cbcf13d90d487907d1d6227839dcb87e2b58c608310adfaf1f648ce9fc555"),
    ("bio12", 0): (437643232, "b03dee360ded031f3525a4b2a01ee6f2aa97f5b4f7667d427ef64affed42c144"),
    ("bio12", 5): (438181459, "732497534f973d7c9d0b65b958fbbc7b306fcb3a39add0edd2df64daebc7641a"),
}


def filename(variable, time_id):
    return f"CHELSA_TraCE21k_{variable}_{time_id:04d}_V.1.0.tif"


def aggregate(path, variable, time_id):
    """Average full-resolution source cells with their true half-arcsecond offset."""
    is_rain = variable == "bio12"
    grid = np.empty((HEIGHT, WIDTH), np.float32)
    with rio.open(path) as src:
        tags = src.tags()
        if not (
            src.crs == rio.crs.CRS.from_epsg(4326)
            and src.shape == (20880, 43200)
            and src.count == 1
            and src.dtypes == ("uint16",)
            and src.nodata == 65535
            and np.allclose(src.bounds, (-180, -90, 180, 84), atol=0.00015, rtol=0)
            and tags["variable"] == variable
            and tags["datetime"] == f"{time_id:04d}"
            and tags["variable_unit"] == ("kg m-2 year-1" if is_rain else "K")
            and src.scales == ((1.0,) if is_rain else (0.1,))
            and src.offsets == (0.0,)
        ):
            raise ValueError(f"Incompatible CHELSA metadata: {path}")
        reproject(
            rio.band(src, 1),
            grid,
            dst_crs=src.crs,
            dst_transform=rio.transform.from_bounds(-180, -90, 180, 90, WIDTH, HEIGHT),
            resampling=rio.enums.Resampling.average,
            dst_nodata=np.nan,
            warp_mem_limit=192,
            num_threads=2,
        )

    # Padding prevents bilinear interpolation against invalid values. The
    # coverage file still distinguishes these texels from source-supported cells.
    valid = np.isfinite(grid)
    if valid[:NORTH].any() or not valid[NORTH:].all():
        raise ValueError(f"Unexpected gaps in {path}")
    if is_rain:
        # Section "Grid Structure" documents false zeros at the dateline.
        # The first 8 and last 12 source columns are empty, affecting one
        # output cell at the west edge and two at the east edge. The source
        # precipitation grid also goes uniformly to zero below 80 S.
        stop = 2040
        if np.any(grid[stop + 2 :] != 0) or not np.any(grid[stop - 1] > 0):
            raise ValueError(f"Unexpected polar precipitation boundary in {path}")
        grid[stop:] = grid[stop - 1]
        valid[stop:] = False
        grid[:, 0] = grid[:, 1]
        grid[:, -2:] = grid[:, -3:-2]
        valid[:, 0] = valid[:, -2:] = False
    else:
        # Source integers are tenths of kelvins. Keep tenths of degrees C.
        grid -= 2731.5
    grid[:NORTH] = grid[NORTH]
    low, high = (0, 32767) if is_rain else (-1000, 700)
    if not (low <= grid.min() <= grid.max() <= high):
        raise ValueError(f"Unexpected climate range in {path}")
    values = np.rint(grid).astype("<i2")
    print(f"  {path.name}: {values.min()}..{values.max()}, {valid.sum()} supported cells", flush=True)
    return values, valid


def save(path, data):
    temp = path.with_suffix(path.suffix + ".tmp")
    data.tofile(temp)
    if temp.stat().st_size != data.nbytes:
        raise OSError(f"Short write: {temp}")
    temp.replace(path)


def build(cache, output):
    output.mkdir(parents=True, exist_ok=True)
    coverage = np.full((HEIGHT, WIDTH), 15, dtype=np.uint8)
    cube = np.empty((HEIGHT, WIDTH, 4), dtype="<i2")
    for variable, layer in FIELDS.items():
        for i, time_id in enumerate(TIMES):
            path = cache / filename(variable, time_id)
            cube[:, :, i], valid = aggregate(path, variable, time_id)
            coverage[~valid] &= 15 ^ (1 << i)
        save(output / (layer + ".i16"), cube)
    save(output / "coverage.u8", coverage)


def verify(output):
    expected = np.zeros((HEIGHT, WIDTH), np.uint8)
    expected[NORTH:2040, 1:-2] = 15
    path = output / "coverage.u8"
    if not np.array_equal(np.fromfile(path, dtype=np.uint8), expected.ravel()):
        raise ValueError(f"Invalid coverage mask: {path}")
    for variable, layer in FIELDS.items():
        path = output / (layer + ".i16")
        if path.stat().st_size != HEIGHT * WIDTH * 8:
            raise ValueError(f"Bad file size: {path}")
        a = np.memmap(path, mode="r", dtype="<i2", shape=(HEIGHT, WIDTH, 4))
        low, high = (0, 32767) if variable == "bio12" else (-1000, 700)
        if not (low <= a.min() <= a.max() <= high):
            raise ValueError(f"Invalid value range: {path}")
        if any(np.array_equal(a[:, :, i], a[:, :, i - 1]) for i in range(1, 4)):
            raise ValueError(f"Unexpected duplicate slices: {path}")
        # Check coordinate order and units at two interior grid cells.
        amazon = a[1140, 1440]  # 5 S, 60 W
        sahara = a[780, 2400]  # 25 N, 20 E
        if variable == "bio12":
            plausible = np.all((amazon > 1000) & (sahara < 200))
        else:
            plausible = np.all((amazon > 180) & (amazon < 360) & (a[1920, 2160] < 50))
        if not plausible:
            raise ValueError(f"Unexpected climate at reference points: {path}")
        if variable == "bio10":
            annual = np.memmap(output / "temperature.i16", mode="r", dtype="<i2", shape=a.shape)
            if np.any(a < annual):
                raise ValueError("Warmest quarter below annual mean")
        print("Verified", path, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, default=Path("../TerraCache/climate"))
    parser.add_argument("--output", type=Path, default=Path("../Data/climate"))
    parser.add_argument("--workers", type=int, default=4, help="Concurrent input downloads")
    parser.add_argument("--check", action="store_true", help="Validate existing output offline")
    args = parser.parse_args()
    if not args.check:
        args.cache.mkdir(parents=True, exist_ok=True)
        with ThreadPoolExecutor(max_workers=args.workers) as pool:
            jobs = []
            for (variable, time_id), (size, digest) in SOURCES.items():
                name = filename(variable, time_id)
                url = ROOT + variable + "/" + name
                jobs.append(pool.submit(download, args.cache, (name, url, size, digest)))
            for job in jobs:
                job.result()
        with rio.Env(GDAL_CACHEMAX=192 * 1024**2):
            build(args.cache, args.output)
    verify(args.output)


if __name__ == "__main__":
    main()
