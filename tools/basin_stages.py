"""Build bounded lake scenarios using the installed ETOPO grid and independent observations."""

import argparse
from pathlib import Path

import numpy as np
from scipy.ndimage import binary_dilation, gaussian_filter, label, zoom


def terrain(root, x, y):
    return (
        np.fromfile(root / "relief" / f"30_{x}_{y}.i16", dtype="<i2").reshape(
            1800, 1800
        )
        * 0.5
    )


def grid(height):
    # Model subdivisions carry no additional terrain information.
    return np.round(
        zoom(gaussian_filter(height, 0.7), 3, order=1, mode="nearest", grid_mode=True),
        1,
    )


def connected(z, h, seed):
    v, _ = label(z <= h)
    if not v[seed]:
        raise ValueError("Dry basin seed")
    mask = v == v[seed]
    if mask[[0, -1]].any() or mask[:, [0, -1]].any():
        raise ValueError("Unbounded flood")
    return mask


def area(mask, n):
    c = np.cos(np.deg2rad(n - (np.arange(len(mask)) + 0.5) / 360))
    return np.sum(mask.sum(axis=1) * c) * (111.195 / 360) ** 2


def export(root, key, z, h, seed, w, n, start, end, samples):
    water = connected(z, h, seed)
    # A narrow dry rim keeps the water/land contour inside the valid domain.
    rim = binary_dilation(water, iterations=12)
    bed = np.where(rim, np.maximum(z, np.where(water, -3200, h + 0.3)), -3276.8)
    filename = f"{key}.i16"
    (np.rint(bed * 10).astype("<i2")).tofile(root / filename)
    height, width = z.shape
    print(key, "model level", h, "area sq km", round(area(water, n)))
    r, c = np.nonzero(water)
    for lon, lat in samples:
        dist = (
            np.min(
                np.hypot(
                    (w + (c + 0.5) / 360 - lon) * np.cos(np.radians(lat)),
                    n - (r + 0.5) / 360 - lat,
                )
            )
            * 111.195
        )
        print(
            "control",
            lon,
            lat,
            "bed",
            z[int((n - lat) * 360), int((lon - w) * 360)],
            "nearest wet cell km",
            round(dist, 2),
        )
    return [
        key,
        start,
        end,
        h,
        w,
        n - height / 360,
        w + width / 360,
        n,
        width,
        height,
        filename,
    ]


def build(data, output):
    output.mkdir(parents=True, exist_ok=True)
    v = np.hstack([terrain(data, i, 45) for i in (75, 90)])
    z = grid(v[360:780, 1560:2160])
    seed = (648, 882)
    h = min(
        (i / 10 for i in range(7870, 7921)),
        key=lambda q: abs(area(connected(z, q, seed), 42) - 11602),
    )
    print("Lop Nur at nominal 792 m", round(area(connected(z, 792, seed), 42)))
    items = [
        export(
            output,
            "lop",
            z,
            h,
            seed,
            88,
            42,
            -202,
            359,
            [(90.95384, 40.52955), (90.49766, 40.21535), (90.27644, 40.21567)],
        )
    ]
    # An explicitly exposed surface is distinct from an unmodelled date.
    items.append(["lop", 360, 470, "exposed", *items[0][4:]])
    z = grid(terrain(data, 15, 30)[1200:1800, :840])
    items.append(
        export(
            output,
            "bodele",
            z,
            185,
            (1020, 960),
            15,
            20,
            -550,
            -350,
            [(18.02833, 16.68422)],
        )
    )
    with (output / "basins.tsv").open("w", encoding="ascii", newline="\n") as f:
        print("id\tfrom\tto\tlevel\tw\ts\te\tn\tcols\trows\tfilename", file=f)
        for row in items:
            print(*row, sep="\t", file=f)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    build(args.data, args.output)
