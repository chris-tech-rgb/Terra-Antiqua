"""Complete the optional lower Yellow River scenario in a separate directory."""

import argparse
import csv
import math
import shutil
from pathlib import Path

import numpy as np
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from scipy.interpolate import CubicHermiteSpline
from shapely.geometry import LineString, Point, Polygon


# Readings from the Western Han lobe in Li 1994, fig. 1. The image frame
# spans 1,032 pixels from its left to right neat line. Huanghua and 10 km
# scale bar are registration controls. These are alternative ridge segments.
def lobe(xy):
    return [(117.348 + (x - 472) / 1284, 38.37209 + (279 - y) / 1634) for x, y in xy]


# Shore before accumulation of the ancient lobe, Wang et al., fig. 1A.
# Top left of the reference figure. Longitude and latitude ticks are
# (270,118 E), (1652,119 E), (341,38 N) and (1723,37 N).
def coast(xy):
    return [(118 + (x - 270) / 1382, 38 - (y - 341) / 1382) for x, y in xy]


# Regional controls constrain a corridor, never a surveyed bank. Keep
# interpolated curves tangent to neighbouring segments. Do not add noise.
def curve(coords, closed=False):
    points = np.asarray(coords, dtype=float)
    if closed:
        points = np.vstack([points[-1], points, points[:2]])
    step = np.linalg.norm(np.diff(points, axis=0) * [89, 111], axis=1)
    s = np.r_[0, np.cumsum(step)]
    grad = np.gradient(points, s, axis=0)
    path = CubicHermiteSpline(s, points, grad)
    chosen = range(1, len(step) - 1) if closed else range(len(step))
    samples = [
        np.linspace(s[i], s[i + 1], max(2, math.ceil(step[i] / 1.3)), endpoint=False)
        for i in chosen
    ]
    out = path(np.r_[np.concatenate(samples), s[chosen.stop]]).round(6)
    return [tuple(p) for p in out]


def points(row):
    return [tuple(map(float, t.split(","))) for t in row.split()]


def string(path):
    return " ".join(f"{x:.6f},{y:.6f}" for x, y in path)


def check_cut(pack, mask, join):
    west, south, east, north = map(float, mask[3:7])
    width, height = map(int, mask[7:9])
    cut = np.fromfile(pack / "yellow-cut.u8", "u1").reshape(height, width)
    transform = ~from_bounds(west, south, east, north, width, height)
    found = False
    checked = 0
    with (
        (pack / "river-ids.tsv").open(encoding="utf-8-sig") as ids,
        (pack / "river-network.tsv").open(encoding="utf-8-sig") as routes,
    ):
        next(ids)
        for ident, row in zip(ids, routes, strict=True):
            if ident.strip() != "river-66":
                continue
            for lon, lat in points(row.split("\t")[2]):
                if (lon, lat) == join:
                    found = True
                elif lon > join[0]:
                    x, y = transform * (lon, lat)
                    if not (
                        0 <= x < width
                        and 0 <= y < height
                        and cut[int(y), int(x)] == 255
                    ):
                        raise ValueError("Original mask misses a downstream vertex")
                    checked += 1
    if not found or not checked:
        raise ValueError("No join to river-66 in this reference network")
    print(
        "Verified the upstream vertex and downstream mask at",
        checked,
        "reference vertices",
    )


def run(pack, data, out):
    if out.resolve() in (
        pack.resolve(),
        data.resolve(),
    ) or out.resolve().is_relative_to((data / "editions").resolve()):
        raise ValueError("Use a separate staging folder")
    out.mkdir(exist_ok=True, parents=True)
    with (pack / "channels-east.tsv").open(encoding="utf-8-sig") as stream:
        old = list(csv.reader(stream, delimiter="\t"))
    header, *rows = old
    if len(rows) != 12 or any(x[0] != "yellow" for x in rows):
        raise ValueError("Expected the twelve original lower Yellow reaches")
    approach = points(rows[0][-1])
    if approach[-1] != (114.933, 35.682) or approach[0] != (113.54565, 34.9757):
        raise ValueError("Incompatible original route")
    # The early northern distributary interpretation. Regional turns read
    # from Cangzi and Walker fig. 13, constrained toward the Tianjin sector
    # by He et al. fig. 7. Do not continue the later Puyang reach north.
    early = curve(
        [
            *approach[:4],
            (114.621, 35.652),
            (114.701, 35.766),
            (114.802, 36.028),
            (114.864, 36.217),
            (114.903, 36.404),
            (114.968, 36.64),
            (114.99, 36.884),
            (115.061, 37.172),
            (115.069, 37.351),
            (115.105, 37.543),
            (115.212, 37.656),
            (115.396, 37.789),
            (115.526, 37.923),
            (115.726, 38.021),
            (115.844, 38.081),
            (116.053, 38.18),
            (116.185, 38.355),
            (116.329, 38.49),
            (116.447, 38.641),
            (116.623, 38.759),
            (116.696, 38.862),
            (116.831, 38.893),
            (117.012, 38.973),
            (117.113, 39.046),
            (117.223, 39.065),
            (117.344, 39.01),
            (117.37, 39.013),
        ]
    )
    # Preserve the local reach through Gaotang. Follow Hasegawa fig. 21
    # past Dezhou, then one Huanghua interpretation within Li's lobe.
    north = curve(
        [
            points(rows[4][-1])[0],
            (116.325, 37.165),
            (116.373, 37.289),
            (116.36706, 37.44661),
            (116.424, 37.48),
            (116.54, 37.571),
            (116.615, 37.631),
            (116.635, 37.694),
            (116.699, 37.710),
            (116.744, 37.798),
            (116.816, 37.814),
            (116.838, 37.909),
            (116.904, 37.957),
            (116.978, 38.005),
            (117.074, 38.025),
            *lobe(
                [
                    (137, 783),
                    (204, 739),
                    (241, 687),
                    (291, 636),
                    (329, 577),
                    (327, 527),
                    (307, 473),
                    (285, 401),
                    (304, 349),
                    (339, 308),
                    (399, 282),
                    (472, 279),
                    (511, 249),
                    (525, 211),
                    (552, 175),
                    (561, 136),
                    (571, 103),
                    (594, 72),
                    (628, 54),
                ]
            ),
        ]
    )
    # Hasegawa fig. 12, lower trunk north of the former Jishui estuary.
    # The final short tangent enters the possible water surface.
    east = curve(
        [
            *points(rows[-1][-1])[:-2],
            (117.922, 37.328),
            (118.025, 37.329),
            (118.072, 37.342),
            (118.109, 37.366),
            (118.144, 37.367),
            (118.161, 37.364),
            (118.235, 37.394),
            (118.315, 37.419),
            (118.361, 37.445),
            (118.41, 37.458),
            (118.467, 37.478),
            (118.498, 37.499),
            (118.51, 37.547),
            (118.529, 37.572),
        ]
    )
    # The breach transferred water to the southeast through Juye and
    # the Si-Huai drainage. This is a flood route, not a stable new trunk.
    huzi = curve(
        [
            approach[-1],
            (115.069, 35.646),
            (115.266, 35.609),
            (115.489, 35.577),
            (115.67, 35.558),
            (115.829, 35.501),
            (116.005, 35.477),
            (116.19, 35.448),
            (116.373, 35.421),
            (116.554, 35.371),
            (116.622, 35.24),
            (116.657, 35.097),
            (116.775, 34.981),
            (116.859, 34.829),
            (116.94, 34.695),
            (116.983, 34.54),
            (117.101, 34.398),
            (117.161, 34.346),
            (117.251, 34.336),
            (117.414, 34.329),
            (117.554, 34.343),
            (117.713, 34.303),
            (117.868, 34.232),
            (118.003, 34.171),
            (118.116, 34.065),
            (118.262, 33.967),
            (118.389, 33.899),
            (118.523, 33.837),
            (118.637, 33.749),
            (118.782, 33.694),
            (118.914, 33.626),
            (119.018, 33.62),
            (119.112, 33.661),
            (119.193, 33.724),
            (119.28, 33.767),
            (119.382, 33.811),
            (119.486, 33.892),
            (119.592, 33.937),
            (119.652, 33.979),
            (119.693, 34.013),
        ]
    )
    result = []

    def add(lo, hi, path):
        result.append(["yellow", str(lo), str(hi), "possible", "300", string(path)])

    add(-1000, -603, early)
    add(-602, 500, curve(approach))
    for idx in (1, 5):
        result.extend(rows[idx : idx + 3])
        add(*rows[idx + 3][1:3], north)
    add(-132, -110, huzi)
    result.extend(rows[9:11])
    add(11, 500, east)
    # Restricted water additions. Close the seaward edges inside existing
    # open water. The offshore sides do not represent former shore traces.
    bohai = curve(
        [
            (118.22, 39.093),
            (117.985, 39.119),
            (117.862, 39.197),
            (117.721, 39.204),
            (117.608, 39.192),
            (117.517, 39.118),
            (117.385, 39.075),
            (117.332, 39.013),
            (117.366, 38.925),
            (117.447, 38.843),
            (117.484, 38.737),
            (117.503, 38.648),
            (117.551, 38.584),
            *lobe(
                [
                    (582, 107),
                    (632, 178),
                    (650, 252),
                    (700, 282),
                    (779, 268),
                    (797, 303),
                    (789, 380),
                    (841, 437),
                    (904, 473),
                    (915, 510),
                    (859, 557),
                    (847, 619),
                ]
            ),
            (117.729, 38.087),
            (117.84, 37.998),
            *coast(
                [
                    (232, 418),
                    (301, 430),
                    (368, 473),
                    (441, 551),
                    (510, 603),
                    (567, 630),
                    (670, 636),
                    (732, 642),
                    (766, 660),
                    (808, 712),
                    (865, 798),
                    (923, 891),
                    (965, 943),
                    (1021, 996),
                    (1085, 1036),
                    (1180, 1096),
                    (1246, 1160),
                    (1292, 1221),
                    (1318, 1304),
                    (1321, 1384),
                    (1341, 1447),
                    (1390, 1483),
                    (1460, 1519),
                ]
            ),
            (119.064, 37.118),
            (119.376, 37.173),
            (119.625, 37.345),
            (119.536, 37.786),
            (119.493, 38.193),
            (119.129, 38.55),
            (118.53, 38.77),
        ],
        True,
    )
    jiangsu = curve(
        [
            (119.641, 34.769),
            (119.566, 34.648),
            (119.588, 34.507),
            (119.604, 34.365),
            (119.629, 34.189),
            (119.688, 34.059),
            (119.659, 33.982),
            (119.72, 33.874),
            (119.812, 33.755),
            (119.965, 33.652),
            (120.086, 33.511),
            (120.214, 33.371),
            (120.424, 33.232),
            (120.727, 33.148),
            (120.98, 33.214),
            (120.913, 33.774),
            (120.818, 34.451),
            (120.206, 34.722),
        ],
        True,
    )
    water = np.memmap(
        data / "waterways" / "waterways.u8", "u1", "r", shape=(7200, 14400)
    )
    earth = np.memmap(data / "earth.u8", "u1", "r", shape=water.shape)
    dem = np.memmap(data / "earth.i16", "<i2", "r", shape=water.shape)
    polys = [Polygon(r) for r in (bohai, jiangsu)]
    for poly in polys:
        if not poly.is_valid:
            raise ValueError("Invalid coastal polygon")
        x, y, w, h = poly.bounds
        left, top = int((x + 180) * 40), int((90 - h) * 40)
        right, bottom = int((w + 180) * 40) + 1, int((90 - y) * 40) + 1
        roi = np.s_[top:bottom, left:right]
        affine = from_bounds(
            left / 40 - 180,
            90 - bottom / 40,
            right / 40 - 180,
            90 - top / 40,
            right - left,
            bottom - top,
        )
        mask = rasterize([(poly, 1)], out_shape=water[roi].shape, transform=affine)
        overlap = (mask != 0) & (water[roi] == 1) & (earth[roi] == 1)
        z = dem[roi][(mask != 0) & (water[roi] != 1)]
        print(
            "Coast overlap with both marine grids",
            overlap.sum(),
            "of",
            mask.sum(),
            "dry height percentiles",
            np.percentile(z, [50, 95, 99, 100]),
        )
        if not len(z) or max(z) > 12:
            raise ValueError("Unexpected rise on coastal lowland")
        if overlap.sum() < 100:
            raise ValueError("Missing open-water overlap")
    for year in (-1000, -603, -602, -133, -132, -110, -109, 10, 11, 69, 70, 500):
        parts = [points(a[5]) for a in result if int(a[1]) <= year <= int(a[2])]
        route = parts[0].copy()
        for path in parts[1:]:
            if path[0] != route[-1]:
                raise ValueError(f"Disconnected route in {year}")
            route.extend(path[1:])
        line = LineString(route)
        cell = polys[int(-132 <= year <= -110)]
        terminal = Point(route[-1])
        if not line.is_simple or route[0] != approach[0] or not cell.contains(terminal):
            raise ValueError(f"Invalid route or mouth in {year} at {route[-1]}")
        if line.intersection(cell).geom_type != "LineString":
            raise ValueError(f"More than one coastal crossing in {year}")
        x, y = np.array(route).T
        z = dem[((90 - y) * 40).astype(int), ((180 + x) * 40).astype(int)]
        print(
            year,
            route[-1],
            len(route),
            "terminal marine overlap in degrees",
            round(line.intersection(cell).length, 4),
            "largest reference DEM rise",
            max(z - np.minimum.accumulate(z)),
        )
    with (pack / "exclusion-east.tsv").open(encoding="utf-8-sig") as fh:
        maskhead, excluded = csv.reader(fh, delimiter="\t")
    if excluded[:3] != ["yellow", "-602", "500"] or excluded[9:] != [
        "yellow-cut.u8",
        "river-66",
    ]:
        raise ValueError("Unexpected exclusion template")
    check_cut(pack, excluded, approach[0])
    # Match the two phase labels used by the channel table exactly.
    masks = [maskhead, ["yellow", "-1000", "-603", *excluded[3:]], excluded]
    for fn, items in (
        ("channels-east.tsv", [header, *result]),
        ("exclusion-east.tsv", masks),
        (
            "yellow-coast.tsv",
            [
                ["from", "to", "path"],
                [-1000, 500, string(bohai)],
                [-1000, 500, string(jiangsu)],
            ],
        ),
    ):
        with (out / fn).open("w", encoding="utf8", newline="") as fh:
            csv.writer(fh, delimiter="\t", lineterminator="\n").writerows(items)
    shutil.copyfile(pack / "yellow-cut.u8", out / "yellow-cut.u8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("pack", "data", "out"):
        parser.add_argument("--" + arg, required=True, type=Path)
    run(**vars(parser.parse_args()))
