"""Reproduce the Portus inner harbour water footprint from a published plan."""

import argparse
import json
from pathlib import Path

import numpy as np
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from rasterio.warp import transform
from scipy.ndimage import label
from shapely.geometry import Polygon

# Salomon et al. (2023), figure 2, lower map. Measurements in the cropped
# page frame specified in docs/portus-basin.md. The entrance is cut off at
# the quay alignment. Nothing outside the hexagon is reconstructed.
CORNERS = np.array(
    [
        [1152, 709],
        [1312, 717],
        [1387, 857],
        [1307, 992],
        [1142, 990],
        [1066, 848],
    ],
    float,
)
BOUNDS = (12.257, 41.776, 12.268, 41.784)
NX, NY = 448, 448
SURFACE = -8
VOID = -32768
SOURCE = "https://doi.org/10.1007/s12685-023-00324-3"


def calibrate(horizontal, vertical, labels):
    design = np.column_stack([horizontal, vertical, np.ones(len(horizontal))])
    ticks = np.tile(labels, 2)
    fit = np.linalg.lstsq(design, ticks, rcond=None)[0]
    if np.max(np.abs(design @ fit - ticks)) > 5:
        raise ValueError("Inconsistent printed frame ticks")
    return np.column_stack([CORNERS, np.ones(6)]) @ fit


def ring():
    # The two sets of printed border ticks form an oblique graticule.
    x = calibrate(
        [211, 549, 889, 1227, 1567, 1905, 163, 502, 842, 1180, 1520, 1859],
        np.repeat([97, 1562], 6),
        np.arange(1362000, 1368000, 1000),
    )
    y = calibrate(
        np.repeat([138, 2199], 5),
        [168, 505, 844, 1180, 1520, 235, 570, 910, 1246, 1585],
        np.arange(5130000, 5125000, -1000),
    )
    # The map frame is UTM. The labelled grid magnitudes and convergence
    # instead correspond to Web Mercator. Test the scale back in UTM.
    lon, lat = transform("EPSG:3857", "EPSG:4326", x, y)
    east, north = transform("EPSG:4326", "EPSG:32633", lon, lat)
    xy = np.column_stack([east, north])
    sides = np.linalg.norm(xy - np.roll(xy, 1, axis=0), axis=1)
    hectares = Polygon(xy).area / 10000
    if not (31 < hectares < 34 and sides.min() > 335 and sides.max() < 375):
        raise ValueError("Quay dimensions disagree with archaeological plan")
    print(f"{hectares:.3f} ha, sides {sides.min():.1f} to {sides.max():.1f} m")
    return Polygon(zip(lon, lat, strict=True))


def build(output):
    shape = ring()
    print(f"Plan centroid {shape.centroid.x:.6f}, {shape.centroid.y:.6f}")
    grid = rasterize(
        [(shape, SURFACE)],
        out_shape=(NY, NX),
        fill=VOID,
        transform=from_bounds(*BOUNDS, NX, NY),
        dtype="int16",
    )
    active = grid == SURFACE
    if label(active)[1] != 1 or active[[0, -1]].any() or active[:, [0, -1]].any():
        raise ValueError("Missing, fragmented or clipped basin")
    output.mkdir(parents=True, exist_ok=True)
    grid.astype("<i2").tofile(output / "portus.i16")
    fields = ("portus", 112, 500, SURFACE / 10, *BOUNDS, NX, NY, "portus.i16")
    header = "id\tfrom\tto\tlevel\tw\ts\te\tn\tcols\trows\tfilename\n"
    (output / "basins.tsv").write_bytes(
        (header + "\t".join(map(str, fields)) + "\n").encode("ascii")
    )
    feature = {
        "type": "Feature",
        "id": "port-portus",
        "geometry": shape.__geo_interface__,
        "properties": {
            "source": SOURCE,
            "figure": 2,
            "from": 112,
            "to": 500,
            "meaning": "Surface footprint only. Bed unknown.",
        },
    }
    (output / "portus.geojson").write_text(
        json.dumps(feature, indent=2) + "\n", encoding="ascii"
    )
    restored = np.fromfile(output / "portus.i16", dtype="<i2").reshape(NY, NX)
    if not np.array_equal(grid, restored):
        raise ValueError("Failed to round-trip surface grid")
    print(f"{active.sum()} surface cells, {grid.nbytes} bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", required=True, type=Path)
    build(parser.parse_args().output)
