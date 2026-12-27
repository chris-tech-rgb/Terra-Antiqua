"""Screen documented artificial islands and port extensions against JRC GSW 1.4."""

import argparse
from pathlib import Path

import numpy as np
import rasterio
from bootstrap import download
from rasterio.features import rasterize, shapes
from rasterio.windows import Window
from scipy.ndimage import label
from shapely.geometry import box, shape

URL = "https://storage.googleapis.com/global-surface-water/downloads2021/transitions/transitions_{}v1_4_2021.tif"
TILES = {
    "0E_60N": (
        19030328,
        "59e1b6497620715072d418c3c8d7115351b51f4328aef75295f560a056769c32",
    ),
    "10W_40N": (
        15536158,
        "ee29eadb1d1efe48b9f7f7394fc1609579bd06955b54599fa5c7e7146be384b9",
    ),
    "120W_40N": (
        15938782,
        "643552db62cda28c94f0108769bb5406808028a68ef79a10387b04c43706e604",
    ),
    "130E_40N": (
        16068056,
        "3f41455656b7478d1ae431f329cc8b023d471a5790c06605553f976f7ef657a0",
    ),
    "130W_40N": (
        14817584,
        "8396c9d3d57662c79b2a923527b0d1cd519a963ed89d209eab13115d4239f02c",
    ),
    "150E_30S": (
        13306940,
        "c36fb821b17c2ff4ba06b0676076579ec11931c57166a217c782902b3981f0b9",
    ),
    "50E_30N": (
        16080618,
        "24d36d5c74a5405b28211602d37cb38efab548c85e0e51f9a86b0c5f9cdb948d",
    ),
}
# Stop at the artificial causeway so that the natural Yerba Buena Island stays out.
TREASURE = (-122.383, 37.8155, -122.358, 37.836)
KOBE = "https://www.city.kobe.lg.jp/documents/58618/20250528173030.pdf#page=10"
DUBAI = "https://science.nasa.gov/earth/earth-observatory/world-of-change/dubai/"
THUMS = "https://www.slc.ca.gov/wp-content/uploads/sites/355/2018/10/Offshore-California.pdf#page=8"

# Older islands are verified *separate* artificial bodies. Each window has
# a reviewed number of objects. Never run this test on mainland shoreline.
# Fields: title, source, tile, (west,south,east,north), minimum cells, older objects.
SITES = (
    ("Kobe Port Island", KOBE, "130E_40N", (135.196, 34.645, 135.249, 34.687), 1000, 1),
    (
        "Kobe Rokko Island",
        KOBE,
        "130E_40N",
        (135.249, 34.676, 135.298, 34.7015),
        1000,
        1,
    ),
    (
        "Tokyo Central Breakwater",
        "https://www.kankyo.metro.tokyo.lg.jp/resource/landfill/photo/chubou_air/",
        "130E_40N",
        (139.789, 35.581, 139.832, 35.615),
        2500,
        2,
    ),
    (
        "San Francisco Treasure Island",
        "https://media.api.sf.gov/documents/TI_Sub-Phase_Application_3_Book-Revision_1_-_reduced.pdf#page=123",
        "130W_40N",
        TREASURE,
        2000,
        1,
    ),
    (
        "Long Beach THUMS",
        THUMS,
        "120W_40N",
        (-118.184, 33.757, -118.177, 33.761),
        40,
        1,
    ),
    (
        "Long Beach THUMS",
        THUMS,
        "120W_40N",
        (-118.162, 33.750, -118.157, 33.755),
        40,
        1,
    ),
    (
        "Long Beach THUMS",
        THUMS,
        "120W_40N",
        (-118.165, 33.739, -118.160, 33.744),
        40,
        1,
    ),
    (
        "Long Beach THUMS",
        THUMS,
        "120W_40N",
        (-118.142, 33.738, -118.136, 33.743),
        40,
        1,
    ),
    (
        "Kobe Airport",
        "https://www.city.kobe.lg.jp/documents/45374/2009_gaibukansa.pdf#page=25",
        "130E_40N",
        (135.204, 34.625, 135.246, 34.645),
        1000,
        0,
    ),
    (
        "Kansai International Airport",
        "https://www.kansai-airports.co.jp/en/sustainability/environment/seaweed-bed/",
        "130E_40N",
        (135.198, 34.410, 135.269, 34.460),
        50,
        0,
    ),
    (
        "Tokyo Haneda offshore extension",
        "https://www.pa.ktr.mlit.go.jp/kyoku/history/pdf/2-5.haneda.pdf#page=3",
        "130E_40N",
        (139.770, 35.527, 139.829, 35.573),
        1000,
        0,
    ),
    ("Dubai Palm Jumeirah", DUBAI, "50E_30N", (55.105, 25.0965, 55.161, 25.143), 20, 0),
    ("Dubai The World", DUBAI, "50E_30N", (55.125, 25.186, 55.214, 25.261), 15, 0),
    ("Dubai Palm Jebel Ali", DUBAI, "50E_30N", (54.946, 24.970, 55.029, 25.041), 50, 0),
    (
        "Rotterdam Maasvlakte 2",
        "https://www.portofrotterdam.com/sites/default/files/2023-03/widening-the-yangtze-canal.pdf#page=1",
        "0E_60N",
        (3.957, 51.912, 4.041, 51.991),
        500,
        0,
    ),
    (
        "Sydney Airport third runway",
        "https://www.airservicesaustralia.com/wp-content/uploads/2025/02/20200908_Sydney-Control-Tower-HMPAPPs.pdf#page=32",
        "150E_30S",
        (151.187, -33.976, 151.197, -33.956),
        500,
        0,
    ),
    (
        "Tanger Med 2",
        "https://www.tangermed.ma/wp-content/uploads/2023/10/ACTIVITIES-REPORT-2019.pdf#page=37",
        "10W_40N",
        (-5.546, 35.850, -5.517, 35.878),
        500,
        0,
    ),
)


def rings(g):
    """Cut at a hole edge to encode simple polygons without covering any gaps."""
    if g.is_empty or not g.area:
        return
    if g.geom_type != "Polygon":
        for part in g.geoms:
            yield from rings(part)
    elif g.interiors:
        x0, y0, x1, y1 = g.bounds
        y = g.interiors[0].bounds[1]
        if not y0 < y < y1:
            raise ValueError("Invalid cut")
        for clip in (box(x0, y0, x1, y), box(x0, y, x1, y1)):
            yield from rings(g.intersection(clip))
    else:
        yield g.simplify(0)


def cells(src, bounds, minimum, older):
    w, s, e, n = bounds
    c, r = ~src.transform * (w, n)
    d, t = ~src.transform * (e, s)
    win = Window(round(c), round(r), round(d - c), round(t - r))
    transform = src.window_transform(win)
    a = src.read(1, window=win)
    accepted = a == 3
    if older:
        accepted |= a == 0
    ids, _ = label(accepted)
    keep = np.bincount(ids.ravel()) >= minimum
    keep[0] = False
    if not keep.any() or (older and keep.sum() != older):
        raise ValueError(f"Unexpected components at {bounds}")
    mask = keep[ids]
    if older and (
        mask[0].any()
        or mask[:, [0, -1]].any()
        or (mask[-1].any() and bounds != TREASURE)
    ):
        raise ValueError(f"Older island reaches an unreviewed boundary at {bounds}")
    return mask, transform


def polygons(mask):
    pieces = [
        p
        for geo, _ in shapes(mask.astype(np.uint8), mask=mask, connectivity=4)
        for p in rings(shape(geo).buffer(0))
    ]
    if not all(p.is_valid and not p.interiors for p in pieces):
        raise ValueError("Invalid polygon")
    if sum(p.area for p in pieces) != mask.sum() or not np.array_equal(
        rasterize(pieces, out_shape=mask.shape), mask
    ):
        raise ValueError("Conversion changed water evidence")
    return pieces


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    args.cache.mkdir(parents=True, exist_ok=True)
    for tile, (size, digest) in TILES.items():
        download(args.cache, (tile + ".tif", URL.format(tile), size, digest))
    rows = []
    for title, url, tile, bounds, minimum, older in SITES:
        with rasterio.open(args.cache / (tile + ".tif")) as src:
            mask, tr = cells(src, bounds, minimum, older)
        parts = polygons(mask)
        print(title, mask.sum(), "cells", len(parts), "rings")
        for p in parts:
            coords = (tr * xy for xy in p.exterior.coords[:-1])
            points = " ".join(f"{x:.5f},{y:.5f}" for x, y in coords)
            rows.append(f"{title}\t{url}\t{points}\n")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("".join(rows), encoding="ascii", newline="\n")
    print(f"Wrote {len(rows)} polygons to {args.output}")


if __name__ == "__main__":
    main()
