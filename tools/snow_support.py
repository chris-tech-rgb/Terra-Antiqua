"""Build or verify optional land snow, nearby marine ice and Antarctic shelf appearance aids."""

import argparse
from hashlib import sha256
from pathlib import Path

import numpy as np
import sea_ice as ice

LIMIT_M = 0.040
SITES = (
    ("North Dakota", -100.5, 47.5),
    ("Minnesota", -94.5, 47.5),
    ("Lake Superior margin", -89.5, 46.5),
    ("Maine", -69.5, 45.5),
    ("New York", -75.5, 43.5),
    ("Wyoming", -110.5, 44.5),
    ("Siberia", 93.5, 56.5),
    ("Poland", 21.5, 52.5),
    ("Jilin", 126.5, 43.5),
    ("Oregon", -121.5, 44.5),
    ("Colorado", -106.5, 39.5),
    ("Lower Mississippi", -91.5, 32.5),
    ("Patagonia", -70.5, -49.5),
    ("Central Sahara", 12.5, 23.5),
)


def cached(root, key):
    """Never invoke the network fallback. Pin every range to the original release."""
    data = (root / (key + ".bin")).read_bytes()
    if sha256(data).hexdigest() != ice.SHAS[key]:
        raise ValueError(f"Unexpected cache content: {key}")
    return data


def source(root, bp):
    block = int(bp < 2400)
    shift = block * 64
    header = cached(root, ("snow-330", "snow-341")[block])
    fractions = cached(root, f"area-{block}")
    snow_attrs = header.rsplit(b"SNOWHLND", 1)[-1][:150]
    land_attrs = fractions.rsplit(b"LANDFRAC", 1)[-1][:160]
    if not (
        b"units\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x01m" in snow_attrs
        and b"Water equivalent snow depth" in snow_attrs
        and b"time: mean" in snow_attrs
        and b"ka BP" in header
        and b"noleap" in header
        and b"Fraction of sfc area covered by land" in land_attrs
    ):
        raise ValueError("Unexpected TraCE units, statistic or calendar")
    axes = []
    for size, start in ((48, 8388), (96, 8980)):
        coord = np.frombuffer(header, ">f8", size, start + shift)
        area_coord = np.frombuffer(fractions, ">f8", size, start + shift + 12)
        if not np.array_equal(coord, area_coord):
            raise ValueError("Snow and land coordinates disagree")
        axes.append(coord)
    lat, lon = axes
    if not (np.all(np.diff(lat) > 0) and np.allclose(lon, np.arange(96) * 3.75)):
        raise ValueError("Unexpected model grid")
    # The pinned LANDFRAC range includes the first four complete monthly records only.
    land = np.ndarray((4, 48, 96), ">f4", buffer=fractions, offset=10176 + shift,
                      strides=(18484, 384, 4))
    if not (np.all(land == land[:1]) and land.min() >= 0 and land.max() <= 1):
        raise ValueError("Unexpected model land support")
    area = land[0].astype("f8")
    raw = cached(root, f"snow-{bp}")
    snow = ice.original_months(raw, bp)  # all month indices and ka BP coordinates
    dates = np.ndarray((1200,), ">i4", buffer=raw, offset=18440, strides=(18484,))
    years = np.arange(22001 - bp - 50, 22001 - bp + 50)
    expected = years[:, None] * 10000 + np.arange(1, 13) * 100 + 15
    if not np.array_equal(dates.reshape(100, 12), expected):
        raise ValueError(f"Unexpected year or month at {bp} BP")
    if not (np.isfinite(snow).all() and snow.min() >= 0 and np.max(snow - area) <= .001
            and not np.any(snow[:, area == 0])):
        raise ValueError(f"Inconsistent SWE or land fraction at {bp} BP")
    print(f"{bp} BP: run {33 + block}, model years {years[0]}-{years[-1]}, 1200 monthly records")
    return lat, lon, area, snow


def monthly(lat, lon, land, values):
    # min(SWE_land / limit, 1) * land, without dividing by tiny coastal fractions.
    # Clip each year independently. Snow-free months remain in the denominator.
    if values.shape != (100, 48, 96):
        raise ValueError("Expected one hundred matching months")
    mean = values.mean(axis=0, dtype="f8")
    support = np.minimum(values.astype("f8") / LIMIT_M, land).mean(axis=0)
    occurrence = (values > 0).mean(axis=0) * land
    if np.any(support > np.minimum(occurrence, mean / LIMIT_M) + 1e-12):
        raise ValueError("Weight exceeds occurrence or clamped century-mean SWE")
    grid = ice.gridded(lat, lon, support, land)
    # Independent unquantized water-equivalent field for the site diagnostics.
    a, b = ice.interpolate_pair(lat, lon, mean, land)
    mm = np.divide(1000 * a, b, out=np.zeros_like(a), where=b > 1e-6)
    if np.any(grid[b <= 1e-6]) or np.any(grid / 255. > np.minimum(mm / 40., 1.) + .5 / 255. + 1e-12):
        raise ValueError("Unexpected regridded weight")
    return grid, mm, ice.gridded(lat, lon, mean, land)


def marine_climatology(root, lat, lon, land, bp):
    # Require the cache before calling routines with a download fallback.
    for key in ("ice-header", "land-header", "coords-header", "land-coords-header",
                str(bp), f"land-{bp}", "original-33" if bp >= 2400 else "original-34"):
        if not (root / f"{key}.bin").is_file():
            raise FileNotFoundError(f"Missing offline range {key}")
    if not all(np.allclose(a, b) for a, b in zip(ice.ice_data(root), (lat, lon))):
        raise ValueError("Sea-ice and snow grids disagree")
    primary, ocean = ice.get_ice(root, bp)
    _, _, alternate = ice.get_original(root, bp, lat, lon)
    if not np.all(ocean == ocean[:1]):
        raise ValueError("Time-varying marine support within a source block")
    return primary, ocean[0], alternate, 1 - land


def adjacent(lat, lon, marine, month):
    primary, ocean, alternate, other = marine
    selector = slice(month - 1, None, 12)
    pa = primary[selector].mean(axis=0, dtype="f8")
    aa = alternate[selector].mean(axis=0, dtype="f8")
    baseline = ice.gridded(lat, lon, pa, ocean, (aa, other))
    p, f = ice.interpolate_pair(lat, lon, pa, ocean)
    a, g = ice.interpolate_pair(lat, lon, aa, other)
    # Use the alternate simulation only where the main run lacks a marine component.
    supported = f > 1e-6
    gap = ~supported & (g <= 1e-6)
    numerator = np.where(gap, 0., np.where(supported, p, a))
    denominator = np.where(gap, 0., np.where(supported, f, g))
    # A single compact pass in native grid units. No propagation through other gaps.
    totals = np.zeros((2, 180, 360))
    pair = np.stack((numerator, denominator))
    dy, dx = np.diff(lat).min(), np.diff(lon).min()
    for j in range(-3, 4):
        for i in range(-3, 4):
            weight = 1 - (i / dx) ** 2 - (j / dy) ** 2
            if weight <= 0 or (not i and not j):
                continue
            src = slice(max(0, -j), min(180, 180 - j))
            dst = slice(max(0, j), min(180, 180 + j))
            totals[:, dst] += weight * np.roll(pair[:, src], i, axis=2)
    fill = gap & (totals[1] > 1e-6)
    result = baseline.copy()
    estimate = totals[0, fill] / totals[1, fill]
    if not (np.isfinite(estimate).all() and estimate.min() >= 0 and estimate.max() <= 1.01):
        raise ValueError("Unexpected adjacent ice ratio")
    result[fill] = np.rint(255 * np.clip(estimate, 0, 1)).astype("u1")
    if not np.array_equal(result[~gap], baseline[~gap]) or np.any(result[gap & ~fill]):
        raise ValueError("Out-of-bounds marine extension")
    return result, gap.astype("u1"), baseline


def store(target, pixels, verify):
    if not verify:
        temp = target.with_suffix(".part")
        temp.write_bytes(pixels.tobytes())
        temp.replace(target)
    if target.read_bytes() != pixels.tobytes():
        raise ValueError(f"Output mismatch: {target}")
    print(target.name, pixels.nbytes, sha256(pixels).hexdigest())


SHELF_SHA = "b0172d698436f871f49339cea5c7155e3d98648360521cc4bbc44a026c0edc38"


def shelf_grid(path, terrain):
    """Sample only floating shelf polygons on the atlas reference grid."""
    from io import BytesIO
    from zipfile import ZipFile

    import shapefile
    import shapely
    from rasterio.warp import transform

    data = path.read_bytes()
    if sha256(data).hexdigest() != SHELF_SHA:
        raise ValueError("Expected the SCAR ADD v7.12 medium-resolution coastline polygon archive")
    with ZipFile(BytesIO(data)) as archive:
        files = {ext: BytesIO(archive.read(f"add_coastline_medium_res_polygon_v7_12.{ext}"))
                 for ext in ("shp", "shx", "dbf")}
        with shapefile.Reader(**files) as reader:
            parts = [shapely.geometry.shape(row.shape.__geo_interface__)
                     for row in reader.iterShapeRecords() if row.record.surface == "ice shelf"]
    if len(parts) != 329:
        raise ValueError("Unexpected shelf count")
    shelves = shapely.union_all([g if g.is_valid else shapely.make_valid(g) for g in parts])
    shapely.prepare(shelves)
    # In south polar stereographic, radius is independent of longitude.
    # Compute each row radius once. Counting cell centres avoids a longitude seam.
    lat = -60 - (np.arange(1200) + .5) / 40
    lon = np.deg2rad(-180 + (np.arange(14400) + .5) / 40)
    _, radius = transform("EPSG:4326", "EPSG:3031", np.zeros_like(lat), lat)
    sine, cosine = np.sin(lon), np.cos(lon)
    counts = np.zeros((120, 1440), dtype="f8")
    stats = np.zeros(5, dtype="i8")
    if terrain is not None:
        def antarctic(file, dtype):
            return np.memmap(terrain / file, mode="r", dtype=dtype, shape=(7200, 14400))[-1200:]
        ocean = antarctic("earth.u8", "u1")
        surface = antarctic("earth.i16", "<i2")
    for i in range(0, 1200, 20):
        row = slice(i, i + 20)
        r = np.array(radius[row])[:, None]
        shelf = shapely.intersects_xy(shelves, r * sine, r * cosine)
        counts[i // 10:i // 10 + 2] = shelf.reshape(2, 10, 1440, 10).mean(axis=(1, 3))
        if terrain is not None:
            sea = ocean[row] == 1
            elevated = sea & (surface[row] > 0)
            stats += (shelf.sum(), (sea & shelf).sum(), (elevated & shelf).sum(),
                      (elevated & ~shelf).sum(), ((ocean[row] == 2) & shelf).sum())
    if terrain is not None:
        print("Native samples: shelf, shelf marine, shelf marine above zero,"
              " non-shelf marine above zero, shelf lake", *stats)
    return np.rint(counts * 255).astype("u1")


def run(cache, output, verify=False, reference=None, shelf=None, terrain=None):
    if terrain is not None and shelf is None:
        raise ValueError("--terrain requires --shelf")
    if shelf is not None:
        grid = shelf_grid(shelf, terrain)
        if not verify:
            output.mkdir(parents=True, exist_ok=True)
        store(output / "shelf-support.u8", grid, verify)
    data = {month: [] for month in ice.MONTHS}
    nearby = {month: [] for month in ice.MONTHS}
    mask = None
    for bp in ice.BANDS:
        lat, lon, land, snow = source(cache, bp)
        marine = marine_climatology(cache, lat, lon, land, bp)
        for month, fields in data.items():
            result, gap, baseline = adjacent(lat, lon, marine, month)
            if mask is not None and not np.array_equal(gap, mask):
                raise ValueError("Marine coverage changes by month or age")
            mask = gap
            nearby[month].append((result, baseline))
            fields.append(monthly(lat, lon, land, snow[month - 1::12]))
    if not verify:
        output.mkdir(parents=True, exist_ok=True)
    store(output / "marine-gap.u8", mask, verify)
    for month, fields in data.items():
        key = ice.MONTHS[month].lower()
        pixels, water, original = [np.stack(layers, axis=2) for layers in zip(*fields)]
        if pixels.shape != (180, 360, 4) or pixels.dtype != np.uint8:
            raise ValueError("Unexpected output layout")
        if reference is not None:
            baseline = reference / f"snow-{key}.rgba"
            if baseline.read_bytes() != original.tobytes():
                raise ValueError(f"Original mean SWE mismatch: {baseline}")
            print("Verified mean SWE", baseline.name)
        target = output / f"snow-light-{key}.rgba"
        store(target, pixels, verify)
        close, baseline = [np.stack(layers, axis=2) for layers in zip(*nearby[month])]
        if reference is not None:
            ref_ice = reference / f"ice-{key}.rgba"
            if ref_ice.read_bytes() != baseline.tobytes():
                raise ValueError(f"Original sea-ice mismatch: {ref_ice}")
            print("Verified sea ice", ref_ice.name)
        store(output / f"near-ice-{key}.rgba", close, verify)
        print("Site, longitude, latitude | mean SWE (mm) | display weight (%) in BP order", *ice.BANDS)
        for name, x, y in SITES:
            i, j = int(90 - y), int(x + 180)
            print(f"{name}, {x}, {y} |", *np.round(water[i, j], 2),
                  "|", *np.round(pixels[i, j].astype("f8") * (100 / 255), 1))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--verify", action="store_true", help="Require matching outputs without writing")
    parser.add_argument("--reference", type=Path, help="Check the four original edition grids")
    parser.add_argument("--shelf", type=Path, help="ADD v7.12 medium-resolution coastline polygon ZIP")
    parser.add_argument("--terrain", type=Path, help="Optional Data root for reference-mask diagnostics")
    run(**vars(parser.parse_args()))
