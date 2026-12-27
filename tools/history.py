"""Rebuild two independent historical terrain studies without touching the app.

Usage and provenance: docs/terrain-history.md
Requires Python 3.11+, numpy, scipy, netCDF4, rasterio. Inputs are local files.
"""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
from zipfile import ZipFile

import netCDF4
import numpy as np
import rasterio
from rasterio.transform import from_bounds
from rasterio.warp import Resampling, reproject
from scipy.ndimage import convolve

MISSING = -32768
MOBILE = (-88.2205, 30.1595, -87.7795, 30.4105)
RAVENNA = (11.54, 44.11, 12.54, 44.65)

# File digests published by Zenodo. Use only the enhanced PalaeoDEM+ series.
RAVENNA_INPUTS = {
    "bronze": ("PalaeoDEM+_Bronze", "941c8d6b09ebaa25c665c4e43a98ce17"),
    "roman": ("PalaeoDEM+_Roman", "984eae5b072847b2d6818813ef44fbaf"),
    "modern": ("LocalDEM+", "7cb1fe761a524cc4057240441da6bdb4"),
}


def encode(output: Path, name: str, meters: np.ndarray):
    """Keep unknown cells separate from zero. Reject overflow instead of clipping it."""
    good = np.isfinite(meters)
    if not good.any():
        raise ValueError(f"All elevations are missing for {name}")
    cm = np.rint(meters[good].astype(np.float64) * 100)
    if cm.min() <= MISSING or cm.max() > 32767:
        raise OverflowError(name)
    data = np.full(meters.shape, MISSING, dtype="<i2")
    data[good] = cm
    dest = output / (name + ".i16")
    part = dest.with_suffix(".tmp")
    data.tofile(part)
    check = np.fromfile(part, "<i2").reshape(data.shape)
    if not np.array_equal(data, check):
        raise ValueError(f"Read-back failed: {dest}")
    part.replace(dest)
    print(
        f"{name}: {good.sum():,} valid of {good.size:,}, "
        f"{cm.min() / 100:.2f} to {cm.max() / 100:.2f} m"
    )
    return data


def mobile_grid(folder: Path, variant: str):
    """Bin rounded nodes and fill only gaps, keeping occupied grid cells fixed."""
    suffix = "" if variant == "rs" else "_" + variant.upper()
    key = "Initial_Elevations_RS" + suffix
    with ZipFile(folder / (key + ".zip")) as zf:
        with netCDF4.Dataset("adcirc", memory=zf.read(key + ".nc")) as nc:
            if nc["z"].units != "meters":
                raise ValueError("Unexpected source units")
            lon, lat, elev = (
                np.asarray(nc[k][0, :]) for k in ("Longitude", "Latitude", "z")
            )

    # Archive coordinates are multiples of 0.001 degree. Use a halo so the edges
    # receive the same interpolation support as the centre. Positive z is up.
    rows, cols, halo = 251, 441, 10
    x0, y0 = MOBILE[0] + 0.0005, MOBILE[3] - 0.0005
    shape = rows + 2 * halo, cols + 2 * halo
    idx = (np.abs(lon + 88) < 0.24) & (np.abs(lat - 30.285) < 0.145) & np.isfinite(elev)
    x = (lon[idx] - x0) * 1000 + halo
    y = (y0 - lat[idx]) * 1000 + halo
    if max(np.abs(x - np.rint(x)).max(), np.abs(y - np.rint(y)).max()) > 1e-5:
        raise ValueError("Source grid no longer uses millidegree coordinates")
    x, y = np.rint(x).astype(int), np.rint(y).astype(int)
    keep = (x >= 0) & (x < shape[1]) & (y >= 0) & (y < shape[0])
    cells = y[keep] * shape[1] + x[keep]
    heights = elev[idx][keep]
    order = np.lexsort((heights, cells))
    key, start, count = np.unique(cells[order], return_index=True, return_counts=True)
    # More than one unstructured node can have the same published coordinates.
    ordered = heights[order]
    raw = np.full(shape, np.nan)
    raw.flat[key] = (
        ordered[start + (count - 1) // 2] + ordered[start + count // 2]
    ) * 0.5

    result = raw.copy()
    sampled = np.isfinite(raw)
    # Fill from original medians only, with deterministic common support.
    # The search radius is in cells. The inverse-square weights account for
    # longitude convergence at the study latitude. No chaining across gaps.
    for radius in (2, 4, 8):
        dy, dx = np.mgrid[-radius : radius + 1, -radius : radius + 1]
        valid = (dx * dx + dy * dy <= radius * radius) & ((dx != 0) | (dy != 0))
        kernel = np.zeros_like(dx, dtype=float)
        distance2 = (dx * np.cos(np.radians(30.285))) ** 2 + dy**2
        kernel[valid] = 1 / distance2[valid]
        total = convolve(sampled.astype(float), kernel, mode="constant", cval=0)
        weighted = convolve(np.nan_to_num(raw), kernel, mode="constant", cval=0)
        use = ~np.isfinite(result) & (total > 0)
        result[use] = weighted[use] / total[use]

    core = np.s_[halo:-halo, halo:-halo]
    print(f"  {variant}: {sampled[core].sum():,} unique source positions in crop")
    assert np.array_equal(raw[sampled], result[sampled])
    return result[core]


def mobile(folder: Path, output: Path):
    grids = {}
    for key in ("rs", "mp", "ph", "mp_ph"):
        grids[key] = encode(output, "mobile-" + key, mobile_grid(folder, key))
    r = grids["rs"]
    for key in ("mp", "ph", "mp_ph"):
        m = grids[key]
        overlap = (m != MISSING) & (r != MISSING)
        changed = overlap & (r != m)
        delta = m[changed].astype(int) - r[changed].astype(int)
        print(
            f"  {key} vs rs: {delta.size:,} cells differ, "
            f"{delta.min() / 100:.2f} to {delta.max() / 100:.2f} m"
        )
    # Places at the centre of the two experimental changes. Catch swapped
    # axes, signs, filenames or misidentified controls.
    for key in ("mp", "mp_ph"):
        assert grids[key][180, 357] < 0 < r[180, 357]  # -87.863, 30.230
    for key in ("ph", "mp_ph"):
        assert grids[key][115, 88] > 0 > r[115, 88]  # -88.132, 30.295


def ravenna(folder: Path, output: Path):
    rows, cols = 1080, 2000
    target = from_bounds(*RAVENNA, cols, rows)
    historic_mask = None
    grids = {}
    for key, (label, checksum) in RAVENNA_INPUTS.items():
        path = folder / f"Ravenna_hinterland_{label}.tif"
        with path.open("rb") as f:
            if hashlib.file_digest(f, "md5").hexdigest() != checksum:
                raise ValueError(f"File differs from the Zenodo record: {path}")
        with rasterio.open(path) as src:
            if src.crs.to_epsg() != 25832 or src.shape != (5659, 7677):
                raise ValueError(f"Unexpected source geometry: {path}")
            # Compute the average in source metres. Discard cells whose centres
            # are outside the published study mask, including its internal holes.
            dest = np.full((rows, cols), np.nan, dtype=np.float64)
            centre = np.zeros((rows, cols), dtype="uint8")
            common = dict(
                src_transform=src.transform,
                src_crs=src.crs,
                dst_transform=target,
                dst_crs="EPSG:4326",
            )
            # The modern raster extends far beyond both historical models.
            # Restrict means to the identical native study footprint in all layers.
            mask = src.read_masks(1)
            if historic_mask is None:
                historic_mask, grid = mask, src.transform
            if grid != src.transform or np.any((historic_mask > 0) & (mask == 0)):
                raise ValueError("Input rasters no longer share study support")
            if key == "roman" and not np.array_equal(mask, historic_mask):
                raise ValueError("Historical study masks differ")
            source = src.read(1)
            source[historic_mask == 0] = src.nodata
            reproject(
                source,
                dest,
                src_nodata=src.nodata,
                dst_nodata=np.nan,
                resampling=Resampling.average,
                **common,
            )
            del source
            reproject(historic_mask, centre, resampling=Resampling.nearest, **common)
            dest[centre == 0] = np.nan
            grids[key] = encode(output, "ravenna-" + key, dest)
    assert [grids[k][500, 820] for k in ("bronze", "roman", "modern")] == [
        427,
        1053,
        1455,
    ]
    for past in ("bronze", "roman"):
        a, b = grids[past], grids["modern"]
        common = (a != MISSING) & (b != MISSING)
        diff = (a[common].astype(int) - b[common].astype(int)) / 100
        print(
            f"  {past} minus modern: {diff.size:,} overlapping cells, "
            f"median {np.median(diff):.2f} m, range {diff.min():.2f} to {diff.max():.2f} m"
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--mobile", type=Path, help="Folder with four USGS ZIP archives"
    )
    parser.add_argument(
        "--ravenna", type=Path, help="Folder with three Zenodo GeoTIFFs"
    )
    parser.add_argument(
        "--output", type=Path, required=True, help="Destination history directory"
    )
    opts = parser.parse_args()
    if not (opts.mobile or opts.ravenna):
        parser.error("Supply at least one input directory")
    opts.output.mkdir(parents=True, exist_ok=True)
    if opts.mobile:
        mobile(opts.mobile, opts.output)
    if opts.ravenna:
        ravenna(opts.ravenna, opts.output)
