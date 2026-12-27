"""Rebuild pre-impoundment Nile relief from SND 0944-001 survey vectors."""

import argparse
import hashlib
from pathlib import Path
import requests
import numpy as np
import pyogrio
import shapely
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from rasterio.warp import transform
from scipy.interpolate import LinearNDInterpolator
from scipy.ndimage import distance_transform_edt, gaussian_filter

URL = "https://api.researchdata.se/dataset/snd0944-1/1.0/file/data/SND%200944-001-V1.0.zip"
SHA = "dbb1b60075a8be5051cc36a53c440b74bbed67f73027193e214dd787d813ca39"
EXTENT = (31.14, 21.71, 31.54, 22.26)
W, H = 1440, 1980
GRID = from_bounds(*EXTENT, W, H)


def layer(path, name):
    prefix = "/vsizip/" + path.resolve().as_posix() + "/SND 0944-001-V1.0/"
    meta, _, wkb, fields = pyogrio.raw.read(prefix + name + ".shp")
    assert meta["crs"] == "EPSG:22992" and meta["fields"][-1].lower() == "corr_eleva"
    geom = shapely.from_wkb(wkb)
    valid = ~shapely.is_empty(geom) & ~shapely.is_missing(geom)
    valid &= np.all(np.abs(shapely.bounds(geom)) < 1e7, axis=1)

    def project(points):
        return np.stack(
            transform(meta["crs"], "EPSG:4326", points[:, 0], points[:, 1]), axis=1
        )

    return shapely.transform(geom[valid], project), fields[-1][valid]


def build(cache, out):
    cache.mkdir(parents=True, exist_ok=True)
    out.mkdir(parents=True, exist_ok=True)
    path = cache / "Faras.zip"
    if not path.exists():
        r = requests.get(URL, timeout=90)
        r.raise_for_status()
        path.write_bytes(r.content)
    assert hashlib.sha256(path.read_bytes()).hexdigest() == SHA
    river, levels = layer(path, "The River Nile")
    assert set(levels) == {117, 127}
    water = rasterize(zip(river, levels), (H, W), transform=GRID, dtype="uint8")
    marks = []
    for name in [
        "Elevation Contours",
        "West Bank Spot Elevations",
        "East Bank Spot Elevations",
        "Nile Shores",
    ]:
        shapes, z = layer(path, name)
        marks.extend(zip(shapes, z))
    samples = rasterize(marks, (H, W), transform=GRID, dtype="float32")
    iy, ix = np.nonzero(samples)
    # Thin line vertices, keeping isolated spot heights. Within this small area
    # longitude is scaled by cos(22 degrees) to approximate horizontal distance.
    idx = np.unique((iy // 2) * (W // 2) + (ix // 2), return_index=True)[1]
    iy, ix = iy[idx], ix[idx]
    interpolator = LinearNDInterpolator(np.c_[iy, 0.927 * ix], samples[iy, ix])
    y, x = np.indices((H, W))
    z = interpolator(y, 0.927 * x)
    z[water > 0] = water[water > 0]
    good = np.isfinite(z)
    # Limit extrapolation across unsupported outer reaches of the survey.
    dist = distance_transform_edt((samples == 0) & (water == 0))
    support = np.clip((95 - dist) / 48, 0, 1) * np.clip(
        distance_transform_edt(good) / 55, 0, 1
    )
    z = np.nan_to_num(z)
    z = gaussian_filter(z, 3.2)
    z[water > 0] = water[water > 0]
    wet = water > 0
    shore = distance_transform_edt(~wet) - distance_transform_edt(wet)
    shore = gaussian_filter(shore - 0.5 * np.sign(shore), 0.54)
    # Heights and signed bank distance are continuous. Separate the fade from
    # the measurements and only involve the river surface next to its banks.
    level = gaussian_filter(water.astype(float), 2) / np.maximum(
        0.0001, gaussian_filter(wet.astype(float), 2)
    )
    level = np.where(wet, level, z)
    v = np.stack(
        [z * 10, level * 10, np.clip(shore * 100, -2000, 2000), support * 32767],
        axis=-1,
    )
    np.rint(v).astype("<i2").tofile(out / "survey.i16")
    print(
        len(marks),
        "constraints,",
        wet.sum(),
        "channel cells,",
        int((support >= 0.99).sum()),
        "interior cells",
    )
    for row in range(250, 1800, 200):
        cols = np.flatnonzero(wet[row] & (support[row] > 0.95))
        if len(cols):
            col = cols[len(cols) // 2]
            print(GRID * (col + 0.5, row + 0.5), round(level[row, col], 1), len(cols))


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    build(args.cache, args.output)
