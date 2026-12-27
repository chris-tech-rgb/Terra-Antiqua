"""List apparent interruptions between water components on diagnostic frames.

These are visual leads. A close pair across a bank, island, levee or dry
divide can be real. Never use this output to create a new reach.
"""

import argparse
import csv
from pathlib import Path

import numpy as np
from PIL import Image
from scipy import ndimage as nd
from scipy.spatial import cKDTree


def probe(path, span):
    rgb = np.asarray(Image.open(path))[:, :, :3]
    wet = rgb[:, :, 2] >= 100
    labels, count = nd.label(wet, np.ones((3, 3)))
    river = wet & (rgb[:, :, 0] >= 70)
    if count < 2 or not river.any():
        return
    bank = wet & ~nd.binary_erosion(wet)
    coords = np.argwhere(bank)
    tips = np.argwhere(bank & river)
    if len(tips) == 0:
        return
    nearby = cKDTree(coords).query_ball_point(tips, span)
    found = {}
    for (y, x), indices in zip(tips, nearby, strict=True):
        n = labels[y, x]
        for i in indices:
            v, u = coords[i]
            m = labels[v, u]
            if n == m:
                continue
            key = min(n, m), max(n, m)
            d = (x - u) ** 2 + (y - v) ** 2
            if key not in found or d < found[key][0]:
                found[key] = (d, x, y, u, v, n, m)
    length = np.bincount(labels[river], minlength=count + 1)
    area = np.bincount(labels.ravel())
    for d, x, y, u, v, n, m in sorted(found.values()):
        kind = "channel" if length[m] else "other-water"
        yield (
            x,
            y,
            u,
            v,
            round(float(d) ** 0.5, 2),
            kind,
            area[n],
            area[m],
            length[n],
            length[m],
        )


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("coverage", type=Path)
    ap.add_argument("output", type=Path)
    ap.add_argument("--span", type=int, default=8, choices=range(2, 17))
    a = ap.parse_args()
    files = sorted(a.coverage.glob("*-mask.png"))
    if not files:
        ap.error("No diagnostic frames")
    count = 0
    with a.output.open("w", encoding="utf8", newline="") as f:
        writer = csv.writer(f, delimiter="\t")
        writer.writerow(
            [
                "frame",
                "x1",
                "y1",
                "x2",
                "y2",
                "separation_px",
                "neighbour",
                "area1",
                "area2",
                "river1",
                "river2",
            ]
        )
        for path in files:
            for row in probe(path, a.span):
                writer.writerow((path.name.removesuffix("-mask.png"), *row))
                count += 1
    print(len(files), "frames,", count, "component pairs for review")


if __name__ == "__main__":
    main()
