"""Screen modern mining footprints for a separate terrain-anomaly test."""

import argparse
import hashlib
import re
import warnings
from pathlib import Path

import numpy as np
import pyogrio
import requests
import shapely
from pyogrio.raw import read
from rasterio.warp import transform
from waterways import GDW, GEODAR, LAKES, SHAPE, SOURCES

DOI = "https://doi.org/10.1594/PANGAEA.942325"
URL = "https://download.pangaea.de/dataset/942325/files/global_mining_polygons_v2.gpkg"
SHA256 = "6936e2743a21ba952b4de3e4b6f77099a0aa4479f7e2639d9d1b0787876a3ea1"
# A small angular margin prevents accidental edge contacts after text rounding.
CLEARANCE = 0.001


def inventory(local):
    if local is None:
        with requests.get(URL, timeout=(20, 150)) as response:
            response.raise_for_status()
            data = response.content
    else:
        data = local.read_bytes()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise ValueError(
            "Unexpected PANGAEA GeoPackage. Verify the release before use."
        )
    # An in-memory GDAL filename cannot carry the .gpkg extension.
    with warnings.catch_warnings():
        warnings.filterwarnings(
            "ignore",
            message=".*GPKG application_id, but non conformant file extension.*",
        )
        meta, ids, wkb, columns = read(data, return_fids=True)
    if (
        meta["crs"] != "EPSG:4326"
        or meta["geometry_type"] != "Polygon"
        or list(meta["fields"]) != ["ISO3_CODE", "COUNTRY_NAME", "AREA"]
        or len(np.unique(ids)) != 44929
    ):
        raise ValueError("Unexpected polygon table")
    code, _, area = columns
    return ids, code, area, shapely.from_wkb(wkb)


def water_sources(root):
    files = {}
    for name, (_, size, digest) in SOURCES.items():
        path = root / name
        if not path.is_file() and name.startswith("ne_"):
            path = root.parent / name
        if not path.is_file() or path.stat().st_size != size:
            raise ValueError(f"Missing water source {name}. Build waterways first.")
        with path.open("rb") as stream:
            if hashlib.file_digest(stream, "sha256").hexdigest() != digest:
                raise ValueError(f"Unexpected water source {name}")
        files[name] = str(path)
    return files


def screen_lakes(geoms, src):
    # Test all 1.4 million source envelopes, including sub-grid lakes. Reading
    # only spatial matches keeps the full shoreline archive out of memory.
    fids, bounds = pyogrio.read_bounds(src)
    if len(fids) != 1427688:
        raise ValueError("Unexpected HydroLAKES release")
    tree = shapely.STRtree(geoms)
    matches = []
    for offset in range(0, len(fids), 50000):
        window = bounds[:, offset : offset + 50000]
        boxes = shapely.box(
            window[0] - CLEARANCE,
            window[1] - CLEARANCE,
            window[2] + CLEARANCE,
            window[3] + CLEARANCE,
        )
        indices = tree.query(boxes)[0]
        if len(indices):
            matches.append(fids[offset + np.unique(indices)])
    if not matches:
        raise ValueError("No lake envelope intersects the mining layer")
    _, idx, wkb, _ = read(
        src, columns=[], fids=np.concatenate(matches), return_fids=True
    )
    if len(idx) != sum(map(len, matches)):
        raise ValueError("Incomplete HydroLAKES geometry read")
    return shapely.from_wkb(wkb)


def masks(files, geoms):
    _, _, wkb, (kinds,) = read(files["ne_10m_land.zip"], columns=["featurecla"])
    land = shapely.get_parts(shapely.from_wkb(wkb[kinds != "Null island"]))
    # Keep footprints fully inside one land part, including its interior holes.
    inside = shapely.STRtree(land).query(geoms, predicate="within")[0]
    yield "Outside land", ~np.isin(np.arange(len(geoms)), inside)

    def contact(source):
        ids = shapely.STRtree(source).query(
            geoms, predicate="dwithin", distance=CLEARANCE
        )[0]
        return np.isin(np.arange(len(geoms)), ids)

    yield "Near coast", contact(shapely.boundary(land))
    for name in ["ne_10m_rivers_lake_centerlines.zip", "ne_10m_lakes.zip"]:
        _, _, wkb, _ = read(files[name], columns=[])
        yield name, contact(shapely.from_wkb(wkb))
    yield "HydroLAKES", contact(screen_lakes(geoms, files[LAKES] + SHAPE))
    _, _, wkb, _ = read(
        files[GDW] + "!GDW_v1_0_shp/GDW_reservoirs_v1_0.shp", columns=[]
    )
    yield "Global Dam Watch", contact(shapely.from_wkb(wkb))
    geo, _, wkb, _ = read(
        files[GEODAR] + "!GeoDAR_v10_v11/GeoDAR_v11_reservoirs.shp", columns=[]
    )

    def lonlat(coords):
        return np.column_stack(
            transform(geo["crs"], "EPSG:4326", coords[:, 0], coords[:, 1])
        )

    yield "GeoDAR", contact(shapely.transform(shapely.from_wkb(wkb), lonlat))


def build(local, water, out):
    files = water_sources(water)
    ids, code, area, p = inventory(local)
    print("Input polygons and distinct area codes", len(p), len(set(code)), flush=True)
    # Reject invalid rings and compound footprints. Never fill excluded holes.
    valid = shapely.is_valid(p) & (shapely.get_num_interior_rings(p) == 0)
    # Avoid narrow linear disturbances, unresolved sites and very large
    # industrial complexes. The width test approximates ground distances.
    west, south, east, north = shapely.bounds(p).T
    width = (east - west) * 111.2 * np.cos(np.radians((north + south) * 0.5))
    height = (north - south) * 111.2
    size = (
        (area >= 1.0)
        & (area <= 250.0)
        & (np.minimum(width, height) >= 0.9)
        & (np.maximum(width, height) <= 30.0)
    )
    shape_area = shapely.area(p)
    compact = (shape_area >= 0.55 * shapely.area(shapely.convex_hull(p))) & (
        shape_area >= 0.25 * shapely.area(shapely.envelope(p))
    )
    select = valid & size & compact
    print(
        "Geometry exclusions",
        int((~valid).sum()),
        "size",
        int((valid & ~size).sum()),
        "compactness",
        int((valid & size & ~compact).sum()),
        flush=True,
    )
    ids, code, area, p = ids[select], code[select], area[select], p[select]
    keep = np.ones(len(p), dtype=bool)
    for source, blocked in masks(files, p):
        print("Additional exclusions", source, int((blocked & keep).sum()), flush=True)
        keep &= ~blocked
    # Preserve original vertices and stable source IDs. No smoothing,
    # convex hull substitution, inferred depths or fill between sites.
    rows = []
    for index in np.argsort(ids):
        if not keep[index]:
            continue
        if not re.fullmatch("[A-Z]{3}", code[index]):
            raise ValueError(f"Unexpected ISO3 code at FID {ids[index]}")
        ring = np.round(np.asarray(p[index].exterior.coords), 7)
        if not np.array_equal(ring[0], ring[-1]) or not shapely.Polygon(ring).is_valid:
            keep[index] = False
            continue
        coords = " ".join(f"{x:.7f},{y:.7f}" for x, y in ring)
        rows.append(f"Mining footprint {code[index]} {ids[index]}\t{DOI}\t{coords}\n")
    if not rows:
        raise ValueError("No eligible mining sites")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("".join(rows), encoding="ascii", newline="\n")
    print(
        f"Output: {len(rows)} polygons in {len(set(code[keep]))} source area codes, {area[keep].sum():,.2f} square km of mapped land use"
    )
    print("West, south, east, north", shapely.total_bounds(p[keep]))
    print("Output bytes", out.stat().st_size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--water", type=Path, required=True, help="Verified raw waterways cache"
    )
    parser.add_argument(
        "--source", type=Path, help="Optional existing PANGAEA .gpkg for offline use"
    )
    parser.add_argument("--output", type=Path, required=True, help="Target mines.tsv")
    args = parser.parse_args()
    build(args.source, args.water, args.output)


if __name__ == "__main__":
    main()
