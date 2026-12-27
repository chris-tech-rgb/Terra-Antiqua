"""Build north-up water classes, signed shore distances and river distances."""

import argparse
import hashlib
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
import rasterio
import requests
import shapely
from pyogrio.raw import read
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from rasterio.warp import transform
from scipy.ndimage import maximum_filter
from scipy.spatial import cKDTree

W, H = 14400, 7200
SCALE = 5
RADIUS = 4
NE = "https://naturalearth.s3.amazonaws.com/10m_physical/"
LAKES = "HydroLAKES_polys_v10_shp.zip"
SHAPE = "!HydroLAKES_polys_v10_shp/HydroLAKES_polys_v10.shp"
GEODAR = "GeoDAR_v10_v11.zip"
GDW = "GDW_v1_0_shp.zip"
SOURCES = {
    GDW: (
        "https://ndownloader.figshare.com/files/47913754",
        69745749,
        "2fe0b367ed3fcfb299160cd9652b16a8a19338951026ee2ac91edfebf1f3b7ae",
    ),
    "ne_10m_land.zip": (
        NE + "ne_10m_land.zip",
        3269070,
        "e547d749445eaa0964aba76738090ec88f5e63c4585122170f98c67a7ea922dc",
    ),
    "ne_10m_lakes.zip": (
        NE + "ne_10m_lakes.zip",
        2349685,
        "0803a06f9c3cb4671d89b68c48b142aad9366ba40f665245e12a913fbc61722a",
    ),
    "ne_10m_rivers_lake_centerlines.zip": (
        NE + "ne_10m_rivers_lake_centerlines.zip",
        2079507,
        "ded71b01870855ccfe19b51f2ec14c9bb48fae23c0e9f3c11974d426433b5c38",
    ),
    LAKES: (
        "https://data.hydrosheds.org/file/hydrolakes/" + LAKES,
        820295132,
        "9ef63498569dd7ccd0b8d8852da026e009a75f42d293f00e483f3b9fcfe8e1f9",
    ),
    GEODAR: (
        "https://zenodo.org/records/6163413/files/GeoDAR_v10_v11.zip?download=1",
        61769975,
        "c097a10d494a906e802ca7dff8b6b6de70bd6bf9f5eab26645018243a9e672e3",
    ),
}

# Modern diversions and evaporation ponds. Evidence for each override is in
# docs/waterways.md. IDs are pinned to the specific version of HydroLAKES.
EXCLUDE = (
    13922,
    13929,
    743,
    55,
    144,
    1356,
    137,
    138,
    14481,
    14485,
    172553,
    462,
    829,
    1492,
    1494,
    1495,
    15213,
    15221,
    15226,
    15235,
    15237,
    175580,
)


def fetch(cache, name):
    url, size, digest = SOURCES[name]
    target = cache / name

    def valid(path):
        if not path.is_file() or path.stat().st_size != size:
            return False
        with path.open("rb") as f:
            return hashlib.file_digest(f, "sha256").hexdigest() == digest

    if valid(target):
        return target
    if name.startswith("ne_") and valid(cache.parent / name):
        return cache.parent / name
    if target.exists():
        raise ValueError(
            f"Unexpected source at {target}. Check the version or use a fresh cache."
        )
    tmp = target.with_suffix(".download")
    for attempt in range(4):
        if valid(tmp):
            break
        offset = tmp.stat().st_size if tmp.is_file() else 0
        if offset >= size:
            offset = 0
        headers = {"Accept-Encoding": "identity"}
        if offset:
            headers["Range"] = f"bytes={offset}-"
        print(f"Fetching {name} from byte {offset}", flush=True)
        try:
            with requests.get(
                url, stream=True, timeout=(30, 360), headers=headers
            ) as response:
                response.raise_for_status()
                if response.status_code == 206:
                    if (
                        response.headers.get("Content-Range")
                        != f"bytes {offset}-{size - 1}/{size}"
                    ):
                        raise ValueError("Unexpected partial download")
                else:
                    offset = 0
                with tmp.open("ab" if offset else "wb") as f:
                    for chunk in response.iter_content(1024 * 1024):
                        f.write(chunk)
        except requests.RequestException:
            if attempt == 3:
                raise
            time.sleep(2**attempt)
    if not valid(tmp):
        raise ValueError(
            f"Failed checksum for {name}. Inspect the source before updating."
        )
    tmp.replace(target)
    return target


def features(path, columns, where=None):
    data, _, wkb, values = read(str(path), columns=columns, where=where)
    if data["crs"] != "EPSG:4326" or list(data["fields"]) != columns:
        raise ValueError(f"Unexpected source projection or fields in {path}")
    return shapely.from_wkb(wkb), values


# Outlet controls on documented pre-existing lakes. Sources in waterways.md.
NATURAL = (61, 730, 735, 738, 765, 772, 777, 788, 9096, 9106, 13078)


def dam_inventory(archive):
    # Use only matched reservoir footprints. A barrier point conveys no area.
    folder = str(archive) + "!GDW_v1_0_shp/"
    fields = ["GDW_ID", "DAM_TYPE", "LAKE_CTRL", "YEAR_DAM", "PRE_YEAR", "YEAR_SRC"]
    info, _, _, data = read(
        folder + "GDW_barriers_v1_0.shp", columns=fields, read_geometry=False
    )
    barrier, kind, control, year, before, source = data
    reservoirs, (links,) = features(folder + "GDW_reservoirs_v1_0.shp", ["GDW_ID"])
    if (
        list(info["fields"]) != fields
        or len(np.unique(barrier)) != 41145
        or len(np.unique(links)) != 35295
        or not np.isin(links, barrier).all()
    ):
        raise ValueError("Unexpected Global Dam Watch identifier join")
    order = np.argsort(barrier)
    match = order[np.searchsorted(barrier[order], links)]
    keep = np.isin(control, ["Yes", "Maybe", "Enlarged"]) | (kind == "Lake Control Dam")
    # PRE_YEAR alone gives only a latest possible date. Exclude unmatched
    # dates, unknown source codes, sentinel values and older structures.
    modern = (kind == "Dam") & ~keep & (year >= 1800) & (year <= 2024) & (before == -99)
    modern &= np.isin(source, ["GRanD", "Estimated", "JRC-GSW", "NID", "Other"])
    print(
        "GDW modern dam footprints",
        modern[match].sum(),
        "lake controls",
        keep[match].sum(),
        flush=True,
    )
    return reservoirs[modern[match]], reservoirs[keep[match]]


def polygons(files):
    # Natural Earth's land has one interior ring at the Caspian Sea.
    # Fill it here so that HydroLAKES controls the entire lake and islands.
    land, (names,) = features(files["ne_10m_land.zip"], ["featurecla"])
    rings = shapely.get_exterior_ring(shapely.get_parts(land[names != "Null island"]))
    land = shapely.polygons(rings)
    ne_all, (kind,) = features(files["ne_10m_lakes.zip"], ["featurecla"])
    ne = ne_all[kind == "Reservoir"]
    ne_lakes = ne_all[kind != "Reservoir"]
    lakes, (ids, types, _) = features(
        str(files[LAKES]) + SHAPE,
        ["Hylak_id", "Lake_type", "Lake_area"],
        "Lake_area >= 5 OR Lake_type <> 1",
    )
    if len(lakes) != 38179 or not np.isin(EXCLUDE, ids).all():
        raise ValueError(f"Unexpected HydroLAKES version, {len(lakes)} records")
    # GeoDAR v1.1 is in World Cylindrical Equal Area, ESRI 54034.
    geo_meta, _, geo_wkb, _ = read(
        str(files[GEODAR]) + "!GeoDAR_v10_v11/GeoDAR_v11_reservoirs.shp", columns=[]
    )

    def to_lonlat(xy):
        return np.column_stack(
            transform(geo_meta["crs"], "EPSG:4326", xy[:, 0], xy[:, 1])
        )

    geo = shapely.transform(shapely.from_wkb(geo_wkb), to_lonlat)
    if len(geo) != 21515:
        raise ValueError("Unexpected GeoDAR version")
    modern, controlled = dam_inventory(files[GDW])
    impoundments = np.concatenate((ne, geo, modern))
    interior = shapely.point_on_surface(lakes)

    def matches(features):
        match = shapely.STRtree(features).query(interior, predicate="intersects")[0]
        return np.isin(np.arange(len(lakes)), match)

    # GeoDAR also contains dammed natural lakes. Retain these where
    # independent Natural Earth classification supports a natural basin.
    natural = matches(controlled) | np.isin(ids, NATURAL) | (types == 3)
    preserve = natural | ((types == 1) & matches(ne_lakes))
    removed = (
        ((types == 2) & ~natural)
        | np.isin(ids, EXCLUDE)
        | (matches(impoundments) & ~preserve)
    )
    print("Excluding", int(removed.sum()), "HydroLAKES features", flush=True)
    layers = [
        (land, 0),
        (lakes[~removed & ~preserve], 2),
        (impoundments, 3),
        (lakes[removed], 3),
        (lakes[preserve & ~removed], 2),
    ]
    return layers


def paint(layers):
    """Rasterise the original vectors at 200 samples per geographic degree."""
    fine = np.full((H * SCALE, W * SCALE), 1, np.uint8)
    for shapes, value in layers:
        bounds = shapely.bounds(shapes)
        print("Painting class", value, len(shapes), "features", flush=True)
        # Limit conversion of detailed lakes to Python coordinate tuples.
        # Each stripe has an integer grid origin on the same affine grid.
        step = 10 * 40 * SCALE
        for row in range(0, H * SCALE, step):
            top, bottom = 90 - row / (40 * SCALE), 90 - (row + step) / (40 * SCALE)
            subset = (bounds[:, 1] < top) & (bounds[:, 3] > bottom)
            if not subset.any():
                continue
            out = fine[row : row + step]
            rasterize(
                ((s, value) for s in shapes[subset]),
                transform=from_bounds(
                    -180, bottom, 180, top, out.shape[1], out.shape[0]
                ),
                out=out,
            )
    return fine


def shore_distances(fine, workers):
    # Sample the nearest shoreline crossing on the fine pixel-centre lattice.
    # Overlapping halos cover the full radius even across the antimeridian.
    result = np.empty((H, W), dtype=np.int8)
    block = 400
    halo = RADIUS + 1
    offset = SCALE // 2

    def tile(pos):
        row, col = pos
        start = max(0, row - halo)
        stop = min(H, row + block + halo)
        left = col - halo
        right = col + block + halo
        region = fine[start * SCALE : stop * SCALE]
        if left < 0:
            part = np.hstack((region[:, left * SCALE :], region[:, : right * SCALE]))
        elif right > W:
            part = np.hstack(
                (region[:, left * SCALE :], region[:, : (right - W) * SCALE])
            )
        else:
            part = region[:, left * SCALE : right * SCALE]
        wet = (part == 1) | (part == 2)
        centre = wet[offset::SCALE, offset::SCALE]
        crop = np.s_[row - start : row - start + block, halo : halo + block]
        signed = np.where(centre[crop], -127, 127).astype(np.int8)
        y1, x1 = np.nonzero(wet[:, :-1] != wet[:, 1:])
        y2, x2 = np.nonzero(wet[:-1, :] != wet[1:, :])
        if len(y1) + len(y2):
            # Position transitions halfway between adjacent fine samples.
            boundary = np.vstack(
                (np.column_stack((y1, x1 + 0.5)), np.column_stack((y2 + 0.5, x2)))
            )
            nearby = np.zeros_like(centre)
            nearby[y1 // SCALE, x1 // SCALE] = True
            nearby[y2 // SCALE, x2 // SCALE] = True
            y, x = np.nonzero(maximum_filter(nearby, 2 * halo + 1)[crop])
            query = np.column_stack((y + row - start, x + halo)) * SCALE + offset
            d, _ = cKDTree(boundary).query(query, distance_upper_bound=RADIUS * SCALE)
            value = np.rint(np.minimum(d / (RADIUS * SCALE), 1) * 127).astype(np.int8)
            signed[y, x] = np.where(signed[y, x] < 0, -value, value)
        result[row : row + block, col : col + block] = signed

    jobs = [(row, col) for row in range(0, H, block) for col in range(0, W, block)]
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for i, _ in enumerate(pool.map(tile, jobs)):
            if (i + 1) % 144 == 0:
                print(f"Shore distance tiles {i + 1}/{len(jobs)}", flush=True)
    return result


def rivers(files, classes, workers):
    lines, (kind, name) = features(
        files["ne_10m_rivers_lake_centerlines.zip"], ["featurecla", "name"]
    )
    # Natural Earth labels parts of these waterways as rivers or lake links.
    # Use exact source names. Casiquiare, for example, is a natural bifurcation.
    artificial = np.isin(
        name,
        [
            "Suez Canal",
            "Ismailiya Canal",
            "Panama Canal",
            "Caledonian Canal",
            "Volga-Don Canal",
            "White Sea Canal",
            "Moscow Canal",
        ],
    )
    lines, kind, name = lines[~artificial], kind[~artificial], name[~artificial]
    lines, parent = shapely.get_parts(lines, return_index=True)
    # Omit the isolated modern link to the evaporation pans south of the
    # Dead Sea. The Jordan enters this terminal lake from the north.
    pans = (name[parent] == "Jordan") & (shapely.bounds(lines)[:, 3] < 31.4)
    kind = kind[parent]
    # The optional lake connector is a cartographic link. Only use one if
    # it crosses an actual excluded footprint. Never include canals.
    selected = lines[(kind == "River") & ~pans]
    crossings = lines[kind == "Lake Centerline"]
    path = np.zeros_like(classes, dtype=np.uint16)
    tx = from_bounds(-180, -90, 180, 90, W, H)
    rasterize(
        ((line, i + 1) for i, line in enumerate(crossings)),
        out=path,
        transform=tx,
        dtype=path.dtype,
    )
    indices = np.unique(path[classes == 3])
    selected = np.concatenate(
        (selected, crossings[indices[indices > 0].astype(int) - 1])
    )
    path.fill(0)
    rasterize(((line, 1) for line in selected), out=path, transform=tx)
    classes[(path == 1) & (classes == 0)] = 4
    classes[(path == 1) & (classes == 3)] = 5
    # Sample vectors at <=0.1 texel, retaining their subpixel offsets.
    xy = shapely.get_coordinates(
        shapely.segmentize(selected, max_segment_length=0.1 / 40)
    )
    xy = (xy - [-180, 90]) * [40, -40]
    tree = cKDTree(
        np.vstack((xy, xy[xy[:, 0] < 5] + [W, 0], xy[xy[:, 0] > W - 5] - [W, 0]))
    )
    d = np.full_like(classes, 255)
    width = RADIUS + 1
    close = maximum_filter(path, size=2 * width + 1, mode=("nearest", "wrap"))
    for row in range(0, H, 400):
        y, x = np.nonzero(close[row : row + 400])
        pts = np.column_stack((x, y + row)) + 0.5
        distance, _ = tree.query(pts, workers=workers, distance_upper_bound=RADIUS)
        d[y + row, x] = np.rint(np.minimum(distance / RADIUS, 1) * 255).astype(np.uint8)
    return d


def verify(output):
    classes = np.memmap(output / "waterways.u8", mode="r", dtype="u1", shape=(H, W))
    coast = np.memmap(output / "distance.i8", mode="r", dtype="i1", shape=(H, W))
    axes = np.memmap(output / "rivers.u8", mode="r", dtype="u1", shape=(H, W))
    for name in ["waterways.u8", "distance.i8", "rivers.u8"]:
        if (output / name).stat().st_size != W * H:
            raise ValueError(f"Unexpected dimensions for {name}")
    if set(np.unique(classes)) != set(range(6)) or not np.array_equal(
        coast < 0, (classes == 1) | (classes == 2)
    ):
        raise ValueError("Water classification and distance signs disagree")
    if np.any(coast == 0) or np.any(coast == -128) or np.any(axes[classes >= 4] > 100):
        raise ValueError("Unexpected distance samples")
    for name, lon, lat, allowed in [
        ("Pacific", -140, 0, (1,)),
        ("Sahara", 20, 22, (0,)),
        ("Caspian Sea", 51, 42, (2,)),
        ("Victoria", 33, -1, (2,)),
        ("Titicaca", -69.4, -15.8, (2,)),
        ("Tishrin", 38.2454, 36.5775, (3, 5)),
        ("Tharthar", 43.2009, 34.0493, (3, 5)),
        ("Manicouagan", -68.298, 51.3869, (3, 5)),
        ("Lower Red Lake", -95.088, 48.04, (2,)),
        ("Flathead", -114.127, 47.877, (2,)),
        ("Utah Lake", -111.81, 40.187, (2,)),
        ("Upper Klamath", -121.89, 42.41, (2,)),
        ("Three Gorges", 108.085, 30.353, (3, 5)),
        ("Gatun", -79.81, 9.17, (3,)),
        ("Canyon Ferry", -111.571, 46.513, (3, 5)),
        ("Nasser", 32.75, 23.1, (3, 5)),
        ("Salton", -115.82, 33.31, (3, 5)),
        ("Southern salt pans", 35.405, 31.17, (3, 5)),
    ]:
        c = classes[int((90 - lat) * 40), int((180 + lon) * 40)]
        if c not in allowed:
            raise ValueError(f"Unexpected {name} class {c}")
    for lon, lat in [
        (32.30, 30.96),
        (31.9, 30.56),
        (-79.81, 9.17),
        (-79.64, 9.05),
        (44.1, 48.61),
        (-5.07, 56.86),
    ]:
        if axes[int((90 - lat) * 40), int((180 + lon) * 40)] != 255:
            raise ValueError(f"Artificial river axis near {lon}, {lat}")
    print("Verified water classes", np.bincount(classes.ravel()), flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--cache", type=Path)
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--workers", type=int, default=4)
    p.add_argument("--check", action="store_true")
    args = p.parse_args()
    if args.check:
        verify(args.output)
        return
    if args.cache is None or args.workers < 1:
        p.error("A build needs --cache and a positive worker count")
    args.cache.mkdir(parents=True, exist_ok=True)
    args.output.mkdir(parents=True, exist_ok=True)
    sources = {name: fetch(args.cache, name) for name in SOURCES}
    with rasterio.Env(GDAL_CACHEMAX=256 * 1024**2):
        fine = paint(polygons(sources))
    classes = fine[SCALE // 2 :: SCALE, SCALE // 2 :: SCALE].copy()
    coast = shore_distances(fine, args.workers)
    del fine
    print("Measuring river distances", flush=True)
    axes = rivers(sources, classes, args.workers)
    classes.tofile(args.output / "waterways.u8")
    coast.tofile(args.output / "distance.i8")
    axes.tofile(args.output / "rivers.u8")
    verify(args.output)


if __name__ == "__main__":
    main()
