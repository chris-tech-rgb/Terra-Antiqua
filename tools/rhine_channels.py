"""Derive schematic Rhine-Meuse river axes from the Utrecht delta time series."""

import argparse
import hashlib
import re
from collections import Counter
from itertools import pairwise
from pathlib import Path

import numpy as np
import requests
import shapely
from pyogrio.raw import read
from rasterio.features import rasterize
from rasterio.transform import from_bounds, from_origin
from rasterio.warp import Resampling, reproject, transform
from scipy.ndimage import (
    distance_transform_edt,
    gaussian_filter1d,
    label,
)
from shapely.ops import substring
from skimage.morphology import skeletonize

BASE = "https://archaeology.datastations.nl/api/access/datafile/"
SOURCES = {
    "tydserie.shp": (
        3041787,
        "d1e65a7402b7d0e2b8653ece4e3decf6db18a227bb18ba1b63c3d4d3af74bd82",
    ),
    "tydserie.dbf": (
        3041944,
        "fb20613334f2dc3a448e82a839c57464c64fe5e83cf0f4f54fbb83a2582ccc64",
    ),
    "tydserie.shx": (
        3041757,
        "08389244f2ce01ed41220621dc60202b7606790bbb5c8021be43ebe5369f1dc5",
    ),
    "tydserie.prj": (
        3041781,
        "b9515dfdb5a4827fb262b1c4f848e2e777bf1b36e85c4fd693339d90b12b6518",
    ),
    "timeseries.lyr": (
        3041962,
        "f9ac389b0ce0e0a131bcbc37bec50c1f01d60d52a152dd08ca49cfa0b2927e97",
    ),
}
# Inclusive nearest-snapshot display bands. A value in the GIS attribute
# name measures uncalibrated radiocarbon years, not calendar years.
WINDOWS = [
    (-1000, -775, 2750),
    (-774, -475, 2500),
    (-474, -175, 2250),
    (-174, 25, 2050),
    (26, 200, 1900),
    (201, 425, 1750),
    (426, 500, 1500),
]
CALENDAR = {
    2750: -900,
    2500: -650,
    2250: -300,
    2050: -50,
    1900: 100,
    1750: 300,
    1500: 550,
}
BOUNDS = (3.75, 51.35, 6.75, 52.75)
WIDTH, HEIGHT = 3000, 1400
IDS = ("river-105", "river-724", "river-141", "river-151", "river-142", "river-1147")


def sources(folder):
    folder.mkdir(exist_ok=True, parents=True)
    for file, (key, digest) in SOURCES.items():
        target = folder / file
        if not target.exists():
            with requests.get(BASE + str(key), timeout=(25, 240)) as response:
                response.raise_for_status()
                if hashlib.sha256(response.content).hexdigest() != digest:
                    raise ValueError("Unexpected DANS response for " + file)
                target.write_bytes(response.content)
        if hashlib.sha256(target.read_bytes()).hexdigest() != digest:
            raise ValueError("Source digest mismatch for " + file)
    # Read the archive's own time-layer labels without needing an ArcGIS runtime.
    raw = (folder / "timeseries.lyr").read_bytes()
    text = " ".join(raw[i:].decode("utf-16le", errors="ignore") for i in (0, 1))
    dated = {
        int(k): int(y) * (-1 if era == "BC" else 1)
        for y, era, k in re.findall(
            r"cal BP\s*=\s*(\d+)\s+(AD|BC)\s*=\s*(\d+)\s+14C BP", text
        )
    }
    if any(dated.get(k) != y for k, y in CALENDAR.items()):
        raise ValueError("Unexpected source calendar legend")
    meta, _, wkb, columns = read(folder / "tydserie.shp")
    if meta["crs"] != "EPSG:28992" or len(wkb) != 6607:
        raise ValueError("Unexpected source grid")
    attrs = dict(zip(meta["fields"], columns, strict=True))
    return shapely.from_wkb(wkb), attrs


DX = 50
WEST, NORTH = 48000, 520000
SHAPE = (2400, 3700)
AFFINE = from_origin(WEST, NORTH, DX, DX)


def mask(polys):
    return rasterize(
        polys, transform=AFFINE, out_shape=SHAPE, dtype="uint8", all_touched=True
    ).astype(bool)


def adjacency(skeleton):
    w = skeleton.shape[1]
    val = skeleton.ravel()
    active = np.flatnonzero(val)
    graph = {int(p): set() for p in active}
    for offset in (1, w - 1, w, w + 1):
        ok = val[active + offset]
        if offset != 1 and offset != w:
            ok &= ~val[active + w] & ~val[active + offset - w]
        for p in active[ok].tolist():
            graph[p].add(p + offset)
            graph[p + offset].add(p)
    return graph


def trace(graph, a, b):
    line = [a, b]
    while len(graph[b]) == 2 and b != line[0]:
        a, b = b, next(c for c in graph[b] if c != a)
        line.append(b)
    return line


def centrelines(active):
    # Keep holes large enough to be distinct at this grid spacing.
    islands, _n = label(~active)
    area = np.bincount(islands.ravel())
    filled = active | (area[islands] < 18)
    del islands
    halfwidth = distance_transform_edt(filled).ravel()
    skel = skeletonize(filled)
    skel[0, :] = skel[-1, :] = False
    skel[:, 0] = skel[:, -1] = False
    graph = adjacency(skel)
    # Remove short terminal spurs, which form at bends and uneven edges.
    for _ in range(10):
        drop = set()
        for node, neighbours in graph.items():
            if len(neighbours) != 1:
                continue
            line = trace(graph, node, next(iter(neighbours)))
            end = line[-1]
            if len(graph[end]) > 2 and len(line) - 1 < max(8, 2.5 * halfwidth[end]):
                drop.update(line[:-1])
            elif len(graph[end]) == 1 and len(line) < 7:
                drop.update(line)
        if not drop:
            break
        for p in drop:
            for q in graph.pop(p):
                graph[q].discard(p)
    paths = []

    def consume(line):
        for u, v in pairwise(line):
            graph[u].discard(v)
            graph[v].discard(u)
        rows, cols = np.divmod(line, SHAPE[1])
        p = np.column_stack((WEST + (cols + 0.5) * DX, NORTH - (rows + 0.5) * DX))
        # Retain shared vertices when rounding the stair steps.
        if len(p) > 3:
            smooth = gaussian_filter1d(p, 1.05, axis=0, mode="nearest")
            smooth[[0, -1]] = p[[0, -1]]
            p = smooth
        result = np.asarray(shapely.LineString(p).simplify(25).coords)
        if len(result) > 1 and (
            len(result) > 2 or not np.array_equal(result[0], result[-1])
        ):
            paths.append(result)

    # Trace without changing vertex degrees until every branch is complete.
    edges = set()
    traced = []
    for node, adj in graph.items():
        if len(adj) == 2:
            continue
        for other in sorted(adj):
            if (node, other) not in edges:
                line = trace(graph, node, other)
                edges.add((node, other))
                edges.add((line[-1], line[-2]))
                traced.append(line)
    for line in traced:
        consume(line)
    for node, adj in graph.items():
        if adj:
            line = trace(graph, node, min(adj))
            consume(line)
    return paths


def projected(ll):
    return np.column_stack(transform("EPSG:4326", "EPSG:28992", *np.asarray(ll).T))


def degrees(xy):
    return np.column_stack(transform("EPSG:28992", "EPSG:4326", *np.asarray(xy).T))


def modern(pack):
    ids = (pack / "river-ids.tsv").read_text("ascii").splitlines()[1:]
    network = (pack / "river-network.tsv").read_text("ascii").splitlines()
    result = {}
    for key, line in zip(ids, network, strict=True):
        if key not in IDS:
            continue
        xy = np.fromstring(line.split("\t")[2].replace(",", " "), sep=" ").reshape(
            -1, 2
        )
        if (
            xy[:, 0].min() >= BOUNDS[2]
            or xy[:, 1].max() <= BOUNDS[1]
            or xy[:, 1].min() >= BOUNDS[3]
        ):
            continue
        g = shapely.LineString(projected(xy))
        if g.intersects(shapely.box(51000, 400000, 230000, 519500)):
            result.setdefault(key, []).append(g)
    if set(result) != set(IDS):
        raise ValueError("Expected six reference river identities in the delta")
    return result


def gate(paths, reference, system):
    # Find an upstream contact near the observed eastern edge of the
    # delta belts. Never infer a bridge to an arbitrary western outlet.
    if system == "river-105":
        search = shapely.box(194000, 421500, 221000, 434500)
    else:
        search = shapely.box(174000, 412000, 196000, 422000)
    lines = [g for g in reference if g.intersects(search)]
    if len(lines) != 1:
        raise ValueError("Ambiguous reference entry")
    line = lines[0]
    if line.coords[0][0] < line.coords[-1][0]:
        raise ValueError("Reference entry direction changed")
    ends, count = np.unique(
        np.vstack([p[[0, -1]] for p in paths]), axis=0, return_counts=True
    )
    for choice in (ends[count == 1], np.vstack(paths)):
        cand = choice[shapely.contains(search, shapely.points(choice))]
        nearby = shapely.distance(shapely.points(cand), line) < 1000
        if not nearby.any():
            continue
        candidates = cand[nearby]
        point = candidates[np.argmax(candidates[:, 0])]
        d = line.project(shapely.Point(point))
        # Retain a 230 m overlap with the reference upstream of the cut.
        approach = substring(line, max(0, d - 230), d)
        link = np.vstack([approach.coords[:], point])
        return line, d, link
    raise ValueError("No upstream approach within one kilometre for " + system)


def domain(base, paths, ref, out):
    clip = base.copy()
    seams = []
    # Use the full mapped domain, including former courses. Keep reference
    # stubs from resurfacing at small boundary notches, but restore the two
    # upstream approaches up to the actual intersection in this snapshot.
    suppress = []
    retain = []
    for key, lines in ref.items():
        if key in IDS[:2]:
            trunk, measure, link = gate(paths, lines, key)
            # In the oldest phase the approach passes the modern
            # Nederrijn split. Carry this short piece as a possible seam
            # and suppress the split itself, avoiding a stray modern stub.
            if key == "river-105":
                branch = ref["river-141"][0]
                contact = trunk.intersection(branch)
                if contact.geom_type != "Point":
                    raise ValueError("Unexpected Nederrijn branch layout")
                split = trunk.project(contact)
                if split < measure:
                    new_gate = split - 410
                    link = np.vstack(
                        (substring(trunk, new_gate - 230, measure).coords[:], link[-1])
                    )
                    measure = new_gate
            seams.append(link)
            retain.append(substring(trunk, 0, measure).buffer(180, cap_style="flat"))
            suppress.append(
                substring(trunk, measure, trunk.length).buffer(180, cap_style="flat")
            )
            suppress.extend(g.buffer(180) for g in lines if g is not trunk)
        else:
            suppress.extend(g.buffer(180) for g in lines)
    rasterize(suppress, out=clip, transform=AFFINE, default_value=255, all_touched=True)
    rasterize(retain, out=clip, transform=AFFINE, default_value=0, all_touched=True)
    grid = np.zeros((HEIGHT, WIDTH), np.uint8)
    reproject(
        clip,
        grid,
        src_transform=AFFINE,
        src_crs="EPSG:28992",
        dst_transform=from_bounds(*BOUNDS, WIDTH, HEIGHT),
        dst_crs="EPSG:4326",
        resampling=Resampling.nearest,
    )
    if set(np.unique(grid)) != {0, 255}:
        raise ValueError("Mask resampling failed")
    grid.tofile(out)
    return seams


def features(paths, later=None):
    for points in paths:
        path = shapely.segmentize(shapely.LineString(points), 180)
        xy = np.asarray(path.coords)
        # Use one illustrative width throughout. Belt width measures
        # cumulative occupation and cannot supply a bank-to-bank width.
        if later is None:
            yield "active", xy
            continue
        mid = 0.5 * (xy[:-1] + xy[1:])
        x = ((mid[:, 0] - WEST) / DX).astype(int)
        y = ((NORTH - mid[:, 1]) / DX).astype(int)
        status = later[y, x]
        breaks = np.r_[0, np.flatnonzero(status[1:] != status[:-1]) + 1, len(status)]
        for a, b in pairwise(breaks):
            yield "active" if status[a] else "possible", xy[a : b + 1]


def build(cache, pack):
    shapes, attrs = sources(cache)
    ref = modern(pack)
    base = mask(shapes).astype("uint8") * 255
    output = ["system\tfrom\tto\tstatus\twidth_m\tpoints"]
    masks = ["system\tfrom\tto\tw\ts\te\tn\tcols\trows\tfile\tids"]
    bounds = "\t".join(map(str, (*BOUNDS, WIDTH, HEIGHT)))
    previous = None
    for first, last, code in WINDOWS:
        activity = np.isin(attrs[f"T{code}"], [2, 7])
        active = mask(shapes[activity])
        later = None
        if code == 1500:
            # The next mapped phase is about 550 CE. Only confirm persistence
            # of the earlier paths. A later first appearance cannot add water.
            later = active
            if previous is None:
                raise ValueError("Missing earlier snapshot")
            paths, seams, filename = previous
        else:
            paths = centrelines(active)
            filename = f"rhine-domain-{code}.u8"
            seams = domain(base, paths, ref, pack / filename)
            previous = paths, seams, filename
        masks.append(f"rhine\t{first}\t{last}\t{bounds}\t{filename}\t{'|'.join(IDS)}")
        lengths = Counter()
        for state, points in [
            *features(paths, later),
            *(("possible", seam) for seam in seams),
        ]:
            coords = degrees(points)
            if not np.isfinite(coords).all():
                raise ValueError("Projection failed")
            text = " ".join(f"{x:.6f},{y:.6f}" for x, y in coords)
            output.append(f"rhine\t{first}\t{last}\t{state}\t100\t{text}")
            lengths[state] += shapely.LineString(points).length
        print(
            first,
            last,
            "branches",
            len(paths),
            "km",
            {k: round(v / 1000, 1) for k, v in lengths.items()},
            "approaches (m)",
            [int(np.linalg.norm(s[-1] - s[-2])) for s in seams],
            flush=True,
        )
    for name, lines in [("channels-dated.tsv", output), ("exclusion-dutch.tsv", masks)]:
        (pack / name).write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", required=True, type=Path)
    parser.add_argument("--pack", required=True, type=Path)
    args = parser.parse_args()
    build(args.cache, args.pack)
