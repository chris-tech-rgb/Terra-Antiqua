"""Measure the actual rendered water union in controlled vertical views.
Coverage blue = total water, green = receiver, red = channel. An eight-
connected screen path is necessary, not proof of flow or of the historical
course. Avoid false passes caused by a neighbouring branch via a path tube.
"""

import argparse
import csv
import math
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage as nd


def records(axes, group):
    for i, line in enumerate(axes.read_text("utf8").splitlines()):
        name, _rank, points, widths = line.split("\t")
        xy = np.array([list(map(float, p.split(","))) for p in points.split()])
        yield (
            f"{group}-{i + 1}",
            name,
            xy,
            abs(np.array([int(v) for v in widths.split()])),
        )


def view(path):
    x, y = (path.min(axis=0) + path.max(axis=0)) * 0.5
    metric = (path - [x, y]) * [math.cos(math.radians(y)) * 111195, -111195]
    d = max(8500, math.ceil(np.abs(metric).max() * 3.8))
    return x, y, d, metric


def measure(png, points, d, w, receiver):
    image = np.asarray(Image.open(png))[:, :, :3]
    h, n = image.shape[:2]
    px = h / (2 * math.tan(math.radians(22)) * d)
    p = points * px + [n * 0.5, h * 0.5]
    margin = max(10, min(160, round(max(w) * px * 0.85)))
    x, y = np.maximum(0, np.floor(p.min(axis=0)).astype(int) - margin - 4)
    a, b = np.ceil(p.max(axis=0)).astype(int) + margin + 4
    rgb = image[y:b, x:a]
    p -= np.array([x, y])
    tube = Image.new("L", (rgb.shape[1], rgb.shape[0]))
    draw = ImageDraw.Draw(tube)
    draw.line(list(map(tuple, p)), fill=1, width=2 * margin, joint="curve")
    radii = []
    for (u, v), width in zip([p[0], p[-1]], [w[0], w[-1]]):
        draw.ellipse((u - margin, v - margin, u + margin, v + margin), 1)
        r = max(2, min(margin, round(0.45 * width * px)))
        radii.append(
            np.s_[
                max(0, round(v) - r) : round(v) + r + 1,
                max(0, round(u) - r) : round(u) + r + 1,
            ]
        )
    mask = np.asarray(tube) > 0
    labels, _ = nd.label(mask & (rgb[:, :, 2] >= 100), np.ones((3, 3)))
    start, end = radii
    first = set(labels[start][rgb[start][:, :, 0] >= 70]) - {0}
    last = set(labels[end][rgb[end][:, :, 1 if receiver else 2] >= 100]) - {0}
    if not first:
        return "upstream-unresolved"
    if not last:
        return "receiver-unresolved"
    if not first & last:
        # A rounded bend can leave the source-line tube. Test that as a
        # separate category and preserve the original conservative result.
        world, _ = nd.label(image[:, :, 2] >= 100, np.ones((3, 3)))
        region = world[y:b, x:a]
        a = set(region[start][rgb[start][:, :, 0] >= 70]) - {0}
        b = set(region[end][rgb[end][:, :, 1 if receiver else 2] >= 100]) - {0}
        return "outside-tube" if a & b else "gap"
    return "screen-path"


def run(args):
    views = []
    table = []
    for f in args.axes:
        for key, name, path, widths in records(f, f.stem.lower()):
            x, y, d, metric = view(path)
            views.append(f"{key} {x:.7f} {y:.7f} {d} 0 0 {args.year} 0 0\n")
            if args.check:
                for root in args.check:
                    file = root / (key + "-mask.png")
                    res = (
                        measure(file, metric, d, widths, "outlet" in key)
                        if file.is_file()
                        else "not-tested"
                    )
                    table.append([key, name, root.parent.name, x, y, d, args.year, res])
    if args.check:
        from collections import Counter

        with args.output.open("w", encoding="utf8", newline="") as file:
            w = csv.writer(file, delimiter="\t")
            w.writerow(
                ("case", "name", "run", "lon", "lat", "distance", "year", "result")
            )
            w.writerows(table)
        print(Counter((r[2], r[0].rsplit("-", 1)[0], r[-1]) for r in table))
    else:
        args.output.parent.mkdir(exist_ok=True, parents=True)
        args.output.write_text("".join(views), encoding="ascii")
        print("Views:", len(views))


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("output", type=Path)
    ap.add_argument("axes", nargs="+", type=Path)
    ap.add_argument("--year", type=int, default=-300)
    ap.add_argument("--check", type=Path, nargs="+")
    run(ap.parse_args())
