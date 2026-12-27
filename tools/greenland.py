"""Reproject end-of-interval Greenland ice-surface differences to a display grid."""

import sys
from pathlib import Path

import numpy as np
import shapefile
from netCDF4 import Dataset
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from rasterio.warp import transform
from scipy.ndimage import map_coordinates

out = Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
lon, lat = np.meshgrid(-74.95 + np.arange(650) / 10, 83.95 - np.arange(250) / 10)
# The PISM computational box also includes parts of the Canadian Arctic.
# Restrict anomalies to the main landmass from the pinned Natural Earth archive.
with shapefile.Reader(sys.argv[3]) as land:
    ring = land.shape(0).__geo_interface__["coordinates"][32]
    xs, ys = zip(*ring[0])
    assert len(xs) == 15548 and -74 < min(xs) < -73 and 83 < max(ys) < 84
    mainland = rasterize(
        [({"type": "Polygon", "coordinates": ring}, 1)],
        lat.shape,
        transform=from_bounds(-75, 59, -10, 84, 650, 250),
    )
x, y = transform("EPSG:4326", "EPSG:3413", lon.ravel(), lat.ravel())
with Dataset(sys.argv[1]) as ds:
    ds.set_auto_mask(False)
    assert "3413" in ds["mapping"].crs_wkt
    assert all(np.all(np.diff(ds[k][:]) == 10000) for k in ("x", "y"))
    uv = np.vstack(
        ((np.array(y) - ds["y"][0]) / 10000, (np.array(x) - ds["x"][0]) / 10000)
    )

    def sample(a):
        return map_coordinates(a.astype(float), uv, order=1, cval=0).reshape(lat.shape)

    ends = -ds["time_bounds"][:, 1] / 31536000
    assert ends[-1] == 0
    base = ds["usurf"][-1]
    valid = (ds["thk"][-1] > 0) & (ds["cell_grounded_fraction"][-1] >= 0.999)
    for age in range(3000, 1499, -50):
        (i,) = np.flatnonzero(ends == age)
        common = valid & (ds["thk"][i] > 0) & (ds["cell_grounded_fraction"][i] >= 0.999)
        delta = np.where(sample(common) > 0.99999, sample(ds["usurf"][i] - base), 0)
        delta *= mainland
        assert np.isfinite(delta).all() and np.max(abs(delta)) < 3276
        np.rint(10 * delta).astype("<i2").tofile(out / f"{age}.i16")
        print(age, np.count_nonzero(delta), np.round([delta.min(), delta.max()], 1))
