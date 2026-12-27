"""Prepare desktop heightfields from public data. Keep the raster cache outside Git."""

import argparse
import json
import math
import zipfile
from pathlib import Path
from urllib.request import urlretrieve

import numpy as np
import rasterio
import shapefile
from rasterio.features import rasterize
from rasterio.io import MemoryFile
from rasterio.transform import from_bounds
from rasterio.warp import Resampling, reproject

p = argparse.ArgumentParser()
p.add_argument("--atlas", type=Path)
p.add_argument("--source", type=Path, required=True)
p.add_argument("--cache", type=Path, required=True)
p.add_argument("--output", type=Path, required=True)
p.add_argument("--only", choices=["world", "local", "model", "mountains"])
args = p.parse_args()
src = args.source
out = args.output
cache = args.cache
out.mkdir(exist_ok=True, parents=True)
cache.mkdir(exist_ok=True, parents=True)


def world():
    w, h = 14400, 7200
    with rasterio.open(src / "etopo.tif") as f:
        z = f.read(1, out_shape=(h, w), resampling=Resampling.bilinear)
        assert z.min() > -12000 and z.max() < 9200
        np.rint(z).astype("<i2").tofile(out / "earth.i16")
    land = shapefile.Reader(str(src / "ne_10m_land.zip"))
    lakes = shapefile.Reader(str(src / "ne_10m_lakes.zip"))
    shapes = [(f.__geo_interface__, 0) for f in land.iterShapes()]
    shapes += [
        (s.shape.__geo_interface__, 2)
        for s in lakes.iterShapeRecords()
        if s.record.featurecla in ("Lake", "Alkaline Lake", "Reservoir")
    ]
    wet = rasterize(
        shapes,
        (h, w),
        transform=from_bounds(-180, -90, 180, 90, w, h),
        fill=1,
        dtype="uint8",
    )
    wet.tofile(out / "earth.u8")


def read_grid(which, n):
    with zipfile.ZipFile(src / (which + "_mosaic.zip")) as z:
        with MemoryFile(z.read(f"{which}{n:03}.tif")) as f, f.open() as tile:
            if which == "SLW":
                assert np.allclose(tile.bounds, [-180, -90, 179.9, 90])
                if n == 0:
                    assert next(tile.sample([(-140, 1)]))[0] == tile.nodata
            else:
                assert np.allclose(tile.bounds, [-180.1, -90.1, 179.9, 90.1])
            return tile.read(1)


def model():
    base = read_grid("SLW", 0)
    assert base.shape == (5400, 10797)
    assert [
        base[int((90 - y) * 30), int((x + 180) * 30)] for x, y in [(20, 22), (3, 54)]
    ] == [0, 1]
    bits = np.zeros(base.shape, dtype=np.uint8)
    heights = []
    for i, n in enumerate([30, 25, 20, 15]):
        f = read_grid("SLW", n)
        bits[(base == 0) & (f == 1)] |= 1 << (2 * i)
        bits[(base == 1) & (f == 0)] |= 2 << (2 * i)
        r = read_grid("RSL", n)
        assert r.shape == (901, 1800) and np.max(np.abs(r)) < 100
        heights.append(r)
        print("Grid", n, int(((bits >> (2 * i)) > 0).sum()), flush=True)
    bits.tofile(out / "changes.u8")
    np.rint(np.stack(heights, axis=-1) * 100).astype("<i2").tofile(out / "rsl.i16")


def dem_file(x, y):
    tag = (
        f"{'N' if y >= 0 else 'S'}{abs(y):02}_00_{'E' if x >= 0 else 'W'}{abs(x):03}_00"
    )
    stem = f"Copernicus_DSM_COG_10_{tag}_DEM"
    target = cache / (stem + ".tif")
    if not target.exists():
        url = f"https://copernicus-dem-30m.s3.amazonaws.com/{stem}/{target.name}"
        print("Fetching", url, flush=True)
        urlretrieve(url, target)
    return target


def surface(name, bbox, w, h):
    a, b, d, e = bbox
    result = np.full((h, w), -9999, dtype=np.float32)
    tx = from_bounds(*bbox, w, h)
    for x in range(math.floor(a), math.ceil(d)):
        for y in range(math.floor(b), math.ceil(e)):
            with rasterio.open(dem_file(x, y)) as f:
                reproject(
                    rasterio.band(f, 1),
                    result,
                    src_transform=f.transform,
                    src_crs=f.crs,
                    dst_crs="EPSG:4326",
                    dst_transform=tx,
                    init_dest_nodata=False,
                    resampling=Resampling.bilinear,
                )
    result[result < -900] = 0
    # Height sampling of the vertex shader uses decimetres, or 20 cm increments for Etna.
    np.rint(result * (5 if name == "etna" else 10)).clip(-32767, 32767).astype(
        "<i2"
    ).tofile(out / (name + ".i16"))
    print(name, w, h, bbox, float(result.min()), float(result.max()), flush=True)


def marine(w, h, bbox, geoms):
    return rasterize(geoms, (h, w), transform=from_bounds(*bbox, w, h), dtype="uint8")


def local():
    if not args.atlas:
        p.error("--atlas is required for local coastal layers")
    root = args.atlas / "research"
    g = json.loads(
        (root / "aegean/gulfs.js")
        .read_text(encoding="utf-8-sig")
        .split("window.gulfs = ")[1]
        .split(";")[0]
    )
    for region, w, h, dem in [
        ("aegean", 4320, 3780, True),
        ("tyre", 1440, 1440, True),
        ("pharos", 1320, 1080, True),
        ("pearl", 3060, 2700, True),
        ("nile", 3800, 1950, False),
        ("canopic", 1950, 1770, False),
        ("mobile", 2800, 1740, False),
    ]:
        today = json.loads(
            (
                root
                / "modern"
                / (
                    "mobile_water.geojson"
                    if region == "mobile"
                    else region + ".geojson"
                )
            ).read_text(encoding="utf-8-sig")
        )
        bbox = today["bbox"]
        if dem:
            surface(region, bbox, w, h)
        color = np.zeros((h, w, 4), dtype=np.uint8)
        color[:, :, 0] = marine(
            w, h, bbox, [(f["geometry"], 1) for f in today["features"]]
        )
        if region in ("aegean", "pearl"):
            fs = [
                f
                for f in g["features"]
                if (f["properties"]["id"] == "pearl") == (region == "pearl")
            ]
        elif region == "mobile":
            fs = []
        else:
            fs = json.loads(
                (root / "levant" / (region + ".geojson")).read_text(
                    encoding="utf-8-sig"
                )
            )["features"]
        # 1 inferred water, 2 inferred land, 3 lagoon, 4 marsh, 5 channel centreline.
        for band, version in [(1, "brocard"), (2, "marriner")]:
            if region != "tyre" and band == 2:
                continue
            geoms = []
            for f in fs:
                props = f["properties"]
                if region == "tyre" and props.get("version") != version:
                    continue
                k = props["kind"]
                val = {
                    "water": 1,
                    "mainland": 2,
                    "island": 2,
                    "lagoon": 3,
                    "wetland": 4,
                    "river": 5,
                }.get(k)
                if val:
                    geoms.append((f["geometry"], val))
            if geoms:
                color[:, :, band] = marine(w, h, bbox, geoms)
        color.tofile(out / (region + ".rgba"))
        print(region, w, h, bbox, "modern + study features", len(fs), flush=True)


def mountains():
    for name, bbox in [
        ("etna", [14.8, 37.5, 15.3, 38]),
        ("olympus", [22, 40, 23, 41]),
        ("santorini", [25, 36, 26, 37]),
    ]:
        w, h = round((bbox[2] - bbox[0]) * 3600), round((bbox[3] - bbox[1]) * 3600)
        surface(name, bbox, w, h)


for action in [mountains, local, world, model]:
    if args.only is None or action.__name__ == args.only:
        action()
