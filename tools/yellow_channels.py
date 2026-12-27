"""Prepare the optional Yellow River chronology. See docs/yellow-channels.md."""

import argparse
from itertools import pairwise
from pathlib import Path

import numpy as np
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from shapely.geometry import LineString

# GeoNames settlements linking the two regional diagrams.
TOWNS = {
    "Puyang": (115.04363, 35.75641),
    "Yanggu": (115.77528, 36.11056),
    "Shen": (115.66722, 36.24111),
    "Liaocheng": (116.00247, 36.45064),
    "Jinan": (116.99722, 36.66833),
    "Taian": (117.12, 36.18528),
    "Dezhou": (116.36706, 37.44661),
    "Hengshui": (115.68348, 37.73908),
    "Zibo": (118.06333, 36.79056),
    "Dongying": (118.49165, 37.46271),
}
F9 = {
    "Puyang": (303, 793),
    "Yanggu": (580, 617),
    "Shen": (532, 564),
    "Liaocheng": (644, 454),
    "Jinan": (1024, 333),
    "Taian": (1080, 537),
}
F1 = {
    "Puyang": (169, 1182),
    "Yanggu": (305, 1095),
    "Shen": (280, 1071),
    "Liaocheng": (335, 1017),
    "Jinan": (520, 957),
    "Taian": (555, 1057),
    "Dezhou": (385, 784),
    "Hengshui": (276, 733),
    "Zibo": (709, 913),
    "Dongying": (799, 756),
}
NORTH = [
    (266, 830),
    (255, 813),
    (257, 797),
    (272, 781),
    (267, 717),
    (284, 659),
    (302, 631),
    (322, 630),
    (329, 616),
    (354, 612),
    (383, 561),
    (378, 542),
    (395, 537),
    (397, 516),
]
EAST = [
    (266, 830),
    (279, 827),
    (302, 830),
    (330, 819),
    (340, 801),
    (365, 795),
    (373, 784),
    (388, 779),
    (407, 765),
    (437, 758),
    (449, 739),
    (464, 726),
    (497, 704),
    (513, 699),
    (529, 704),
    (537, 686),
    (552, 684),
    (571, 678),
    (583, 662),
    (605, 655),
    (647, 646),
    (666, 634),
    (685, 593),
    (679, 565),
    (698, 545),
    (688, 528),
    (710, 465),
    (725, 424),
    (738, 364),
    (752, 340),
    (775, 323),
    (791, 298),
    (797, 270),
    (805, 264),
    (804, 219),
    (814, 208),
]
# Tan's reconstruction of the later trunk as compared in Hasegawa's figure 1
LOWER = [
    (408, 912),
    (416, 899),
    (435, 883),
    (479, 831),
    (507, 826),
    (533, 839),
    (543, 824),
    (562, 822),
    (598, 803),
    (631, 801),
    (664, 791),
    (716, 773),
    (732, 763),
]


def georef(m, points):
    def affine(coords):
        return np.column_stack((list(coords), np.ones(len(coords))))

    xy = affine(m.values())
    ll = np.asarray([TOWNS[t] for t in m])
    transform = np.linalg.lstsq(xy, ll, rcond=None)[0]
    err = np.linalg.norm((xy @ transform - ll) * [89, 111], axis=1)
    print("controls", len(m), "approx residuals (km)", np.round(err, 2))
    return (affine(points) @ transform).round(3)


# Regional observations beyond the obscured part of figure 9.
NORTH_REJOIN = [
    (524, 339),
    (552, 357),
    (575, 351),
    (602, 356),
    (656, 358),
    (676, 365),
    (718, 365),
    (738, 329),
    (749, 292),
    (746, 254),
    (756, 225),
    (756, 209),
]
JOIN = (113.54565, 34.97570)
FIRST, LAST = -602, 500


def reconstruct():
    north = georef(F9, NORTH)
    east = georef(F9, EAST)
    continuation = georef(F9, NORTH_REJOIN)
    # Locality proxies only. Do not model individual bends in these gaps.
    approach = [
        JOIN,
        (113.80151, 35.19033),
        (114.19411, 35.14664),
        (114.51593, 35.56895),
        *georef(F9, [(207, 835), (240, 843)]),
        north[0],
    ]
    gap = [north[-1], (115.28132, 36.5405), continuation[0]]
    tail = [
        continuation[-1],
        TOWNS["Dezhou"],
        (116.53535, 37.88697),
        (116.85334, 38.31124),
        (117.348, 38.37209),
    ]
    downstream = [east[-1], *georef(F1, LOWER)[2:]]
    rows = [
        (FIRST, LAST, "possible", approach),
        # The Gaotang record describes a loss of flow during the Huzi breach.
        # Leave the lower route blank until closure. No geometry for the diversion.
        *(
            (lo, hi, kind, path)
            for lo, hi in [(FIRST, -133), (-109, 10)]
            for kind, path in [
                ("active", north),
                ("possible", gap),
                ("possible", continuation),
                ("possible", tail),
            ]
        ),
        (11, 69, "possible", east),
        (70, LAST, "active", east),
        (11, LAST, "possible", downstream),
    ]
    for year in (FIRST, -300, -133, -132, -110, -109, -1, 1, 10, 11, 69, 70, LAST):
        reaches = [points for lo, hi, status, points in rows if lo <= year <= hi]
        for a, b in pairwise(reaches):
            if not np.array_equal(a[-1], b[0]):
                raise ValueError(f"Disconnected route in year {year}")
        line = LineString([tuple(v) for part in reaches for v in part])
        if not line.is_simple or line.coords[0] != JOIN:
            raise ValueError(f"Invalid route in year {year}")
    print("Branch:", north[0], "north:", north[7], "east:", east[17])
    return rows


def exclusion(pack):
    ids = (pack / "river-ids.tsv").read_text(encoding="utf-8-sig").splitlines()[1:]
    reference = []
    with (pack / "river-network.tsv").open(encoding="utf-8-sig") as stream:
        for ident, line in zip(ids, stream, strict=True):
            if ident == "river-66":
                pts = [
                    tuple(map(float, v.split(","))) for v in line.split("\t")[2].split()
                ]
                if max(v[0] for v in pts) > JOIN[0]:
                    reference.append(LineString(pts))
    if not any(JOIN in list(line.coords) for line in reference):
        raise ValueError("Reference network lacks the expected upstream join")
    # The footprint is a rendering exclusion for a named modern reference only.
    bounds = (JOIN[0] + 0.00005, 34.5, 119.5, 38.3)
    cols, rows = 1200, 760
    transform = from_bounds(*bounds, cols, rows)
    cut = rasterize(
        [(line.buffer(0.035), 255) for line in reference],
        out_shape=(rows, cols),
        transform=transform,
        dtype="uint8",
    )
    n = 0
    for reach in reference:
        for lon, lat in reach.coords:
            if lon > JOIN[0]:
                x, y = ~transform * (lon, lat)
                if not (0 <= x < cols and 0 <= y < rows and cut[int(y), int(x)] == 255):
                    raise ValueError(f"Uncovered modern vertex {lon},{lat}")
                n += 1
    print(f"Checked {n} modern vertices in {len(reference)} reference sections")
    name = "yellow-cut.u8"
    (pack / name).write_bytes(cut.tobytes())
    entry = ("yellow", FIRST, LAST, *bounds, cols, rows, name, "river-66")
    (pack / "exclusion-east.tsv").write_text(
        "system\tfrom\tto\tw\ts\te\tn\tcols\trows\tfile\tids\n"
        + "\t".join(map(str, entry))
        + "\n",
        encoding="utf-8",
        newline="\n",
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pack", type=Path, required=True)
    pack = parser.parse_args().pack
    data = ["system\tfrom\tto\tstatus\twidth_m\tpoints"]
    for lo, hi, status, path in reconstruct():
        points = " ".join(f"{x:.6f},{y:.6f}" for x, y in path)
        data.append(f"yellow\t{lo}\t{hi}\t{status}\t300\t{points}")
    exclusion(pack)
    (pack / "channels-east.tsv").write_text(
        "\n".join(data) + "\n", encoding="utf-8", newline="\n"
    )


if __name__ == "__main__":
    main()
