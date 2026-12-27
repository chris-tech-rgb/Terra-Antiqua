"""Build a signed-distance tidal scenario from dated geographic interpretations."""

import argparse
import csv
import math
from pathlib import Path

import numpy as np
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from scipy.ndimage import distance_transform_edt
from shapely.geometry import Polygon


def build(source, destination):
    phases = {}
    with source.open(encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            start, end = int(row["from"]), int(row["to"])
            poly = Polygon(
                [tuple(map(float, pair.split(","))) for pair in row["path"].split()]
            )
            if not poly.is_valid or not (
                -1000 <= start <= end <= 500 and start and end
            ):
                raise ValueError("Invalid interval or tidal polygon")
            phases.setdefault((start, end), []).append(poly)
    destination.mkdir(exist_ok=True, parents=True)
    lines = ["id\tfrom\tto\tw\ts\te\tn\tcols\trows\tfile"]
    previous = -1001
    for index, ((start, end), rings) in enumerate(sorted(phases.items())):
        if start <= previous:
            raise ValueError("Merge concurrent polygons into one scene first")
        previous = end
        bounds = np.array([p.bounds for p in rings])
        w, s = np.floor(bounds[:, :2].min(axis=0) - 0.3)
        e, n = np.ceil(bounds[:, 2:].max(axis=0) + 0.3)
        # Four samples per arcminute smooth the drawing of an uncertain edge.
        # This sampling density is unrelated to palaeogeographic precision.
        width, height = int((e - w) * 240), int((n - s) * 240)
        if not (
            0 < width <= 8192
            and 0 < height <= 8192
            and -180 <= w < e <= 180
            and -90 <= s < n <= 90
        ):
            raise ValueError("Extent exceeds one supported scene")
        area = rasterize(
            [(p, 1) for p in rings],
            out_shape=(height, width),
            transform=from_bounds(w, s, e, n, width, height),
        ).astype(bool)
        scale = (111.195 / 240, 111.195 / 240 * math.cos(math.radians((s + n) / 2)))
        km = distance_transform_edt(~area, scale) - distance_transform_edt(area, scale)
        filename = f"tidal-{index}.i16"
        np.rint(np.clip(km / 12, -1, 1) * 32767).astype("<i2").tofile(
            destination / filename
        )
        lines.append(
            "\t".join(
                map(
                    str,
                    (f"tidal-{index}", start, end, w, s, e, n, width, height, filename),
                )
            )
        )
    (destination / "estuaries.tsv").write_text(
        "\n".join(lines) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    build(args.source, args.destination)
