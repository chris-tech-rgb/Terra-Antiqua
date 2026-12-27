"""Prepare the optional Hasterok et al. (2022) modern tectonic reference."""

import argparse
import csv
import hashlib
import io
import re
import time
from collections import Counter, defaultdict
from pathlib import Path
from zipfile import ZipFile

import numpy as np
import requests
import shapely as sh
from pyogrio.raw import read
from scipy.spatial import cKDTree

DATASET = "https://doi.org/10.5281/zenodo.6586972"
ARCHIVE = "https://zenodo.org/records/6586972/files/global_tectonics.zip?download=1"
SIZE = 1_172_436_637
# The two ranges cover the ZIP directory and the two shapefiles with sidecars.
BLOCKS = (
    (
        "end.bin",
        SIZE - 131072,
        131072,
        "40c643469d18e9f3daaa1d0f61f9973f28f04aa0fb7923ec7c26cb48ed01c9d5",
    ),
    (
        "members.bin",
        3241491,
        2428509,
        "3f0bd59f3d402bb4434c7c62322214c9bb591a33ac4c2542ad52de862a9127ed",
    ),
)
PLATE = ["id", "class", "lon", "lat", "name", "aliases", "source", "url"]
SHAPE = ["id", "kind", "path"]
GRID = 1e-8
EXPECTED = {
    "dextral transform": 131,
    "sinistral transform": 64,
    "collision zone": 115,
    "subduction zone": 101,
    "extension zone": 81,
    "spreading center": 59,
    "inferred": 17,
    "conflicting": 3,
}


def block(cache, name, offset, length, digest):
    path = cache / name
    if path.exists():
        data = path.read_bytes()
    else:
        span = f"{offset}-{offset + length - 1}"
        for attempt in range(3):
            try:
                with requests.get(
                    ARCHIVE,
                    headers={"Range": "bytes=" + span, "Accept-Encoding": "identity"},
                    timeout=(12, 75),
                    stream=True,
                ) as resp:
                    resp.raise_for_status()
                    if (
                        resp.status_code != 206
                        or resp.headers.get("Content-Range") != f"bytes {span}/{SIZE}"
                    ):
                        raise ValueError(
                            "The server did not return the requested ZIP range"
                        )
                    data = resp.content
                break
            except requests.RequestException:
                if attempt == 2:
                    raise
                time.sleep(2**attempt)
    if len(data) != length or hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"Source range changed or corrupt: {name}")
    if not path.exists():
        temp = path.with_suffix(".part")
        temp.write_bytes(data)
        temp.replace(path)
    return data


class PartialArchive(io.RawIOBase):
    """Expose only the verified pages, never zero-fill a missing range."""

    def __init__(self, cache):
        self.blocks = [(b[1], block(cache, *b)) for b in BLOCKS]
        self.pos = 0

    def seekable(self):
        return True

    def seek(self, n, whence=0):
        self.pos = (0, self.pos, SIZE)[whence] + n
        if self.pos < 0:
            raise OSError("Invalid ZIP offset")
        return self.pos

    def tell(self):
        return self.pos

    def read(self, n=-1):
        stop = SIZE if n < 0 else min(SIZE, self.pos + n)
        if self.pos >= stop:
            return b""
        for start, buf in self.blocks:
            if start <= self.pos and stop <= start + len(buf):
                content = buf[self.pos - start : stop - start]
                self.pos = stop
                return content
        raise OSError("ZIP entry extends beyond verified archive pages")


def inputs(cache):
    cache.mkdir(exist_ok=True, parents=True)
    with PartialArchive(cache) as data, ZipFile(data) as archive:
        for layer in ("plates", "boundaries"):
            for ext in ("shp", "dbf", "prj", "cpg", "shx"):
                fname = layer + "." + ext
                raw = archive.read("plates&provinces/" + fname)
                target = cache / fname
                if not target.is_file() or target.read_bytes() != raw:
                    target.write_bytes(raw)


def features(cache, name, n):
    meta, _, raw, cols = read(cache / (name + ".shp"))
    if len(raw) != n or meta["crs"] != "EPSG:4326":
        raise ValueError("Unexpected inventory or source coordinate system")
    for geom, values in zip(sh.from_wkb(raw), zip(*cols, strict=True), strict=True):
        yield geom, dict(zip(meta["fields"], values, strict=True))


def polygons(g):
    if g.is_empty:
        return
    if g.geom_type == "Polygon":
        yield g
    elif g.geom_type in ("MultiPolygon", "GeometryCollection"):
        for part in g.geoms:
            yield from polygons(part)


def rings(geometry):
    # Only the two polar caps and the broad Eurasian polygon need chart
    # cuts. These joins are never published as tectonic linework.
    for part in polygons(sh.set_precision(geometry, GRID)):
        west, _, east, _ = part.bounds
        if east - west < 175:
            yield sh.normalize(part)
        else:
            for left in (-180, -60, 60):
                slab = sh.box(left, -90, left + 120, 90)
                for piece in polygons(sh.intersection(part, slab, grid_size=GRID)):
                    yield sh.normalize(piece)


def xyz(xy):
    lon, lat = np.deg2rad(xy).T
    return np.column_stack(
        (np.cos(lat) * np.cos(lon), np.cos(lat) * np.sin(lon), np.sin(lat))
    )


def anchor(geometry, pieces):
    # Search the entire unsplit unit. Chord distance on the unit sphere
    # treats +180 and -180 as neighbours and longitudes converge at the poles.
    edges = sh.get_coordinates(sh.segmentize(geometry.boundary, 0.1))
    edges = edges[(abs(edges[:, 0]) < 179.99) & (abs(edges[:, 1]) < 89.99)]
    tree = cKDTree(xyz(edges))

    def choose(xy):
        xy = np.round(xy, 8)
        xy = xy[(abs(xy[:, 1]) <= 85) & (abs(xy[:, 0]) < 180)]
        support = np.zeros(len(xy), dtype=bool)
        for part in pieces:
            support |= sh.contains_xy(part, *xy.T)
        candidates = xy[support]
        if not len(candidates):
            raise ValueError("No interior anchor")
        distance, _ = tree.query(xyz(candidates))
        return candidates[distance.argmax()]

    seeds = [np.array([part.representative_point().coords[0] for part in pieces])]
    for part in pieces:
        w, s, e, n = part.bounds
        xx, yy = np.meshgrid(np.arange(w + 0.5, e, 1.0), np.arange(s + 0.5, n, 1.0))
        seeds.append(np.column_stack((xx.ravel(), yy.ravel())))
    q = choose(np.concatenate(seeds))
    # Keep the old candidate during refinement of small domains.
    for step in (0.125, 0.015625, 0.001953125):
        lon, lat = q
        delta = np.arange(-9, 10) * step
        x = (lon + delta / np.cos(np.deg2rad(lat)) + 180) % 360 - 180
        xx, yy = np.meshgrid(x, lat + delta)
        q = choose(np.column_stack((xx.ravel(), yy.ravel())))
    return q


def path(g):
    pts = np.round(sh.get_coordinates(g), 8)
    # Drop only consecutive repeated coordinates after decimal serialization.
    pts = pts[np.r_[True, np.any(np.diff(pts, axis=0) != 0, axis=1)]]
    return " ".join(f"{x:.8f},{y:.8f}" for x, y in pts)


def make_plates(cache):
    groups = defaultdict(list)
    for g, r in features(cache, "plates", 280):
        name = " ".join(r["subplate"].split())
        groups[r["plate_type"], name].append((g, r))
    if Counter(key[0] for key in groups) != {
        "rigid plate": 16,
        "microplate": 54,
        "deformation zone": 73,
    }:
        raise ValueError("Unit counts changed")
    items = []
    shapes = []
    originals = {}
    for (kind, name), group in sorted(groups.items()):
        diffuse = kind == "deformation zone"
        slug = re.sub("[^a-z0-9]+", "-", name.lower().replace("'", "")).strip("-")
        key = ("plate-zone-" if diffuse else "plate-") + slug
        title = (
            name
            + {
                "rigid plate": " Plate",
                "microplate": " Microplate",
                "deformation zone": " Deformation Zone",
            }[kind]
        )
        codes = sorted({r["plate_code"] for _, r in group})
        numbers = sorted({int(r["plate_id"]) for _, r in group})
        credit = (
            "Hasterok et al. (2022), v1, plate_id "
            + "/".join(map(str, numbers))
            + ", adapted, CC BY 4.0"
        )
        if key in originals:
            raise ValueError("Plate key collision")
        geo = sh.union_all([p for g, _ in group for p in polygons(sh.make_valid(g))])
        pieces = sorted(rings(geo), key=lambda g: g.bounds)
        x, y = anchor(geo, pieces)
        originals[key] = geo
        items.append(
            (
                key,
                "Diffuse zone" if diffuse else "Plate",
                f"{x:.8f}",
                f"{y:.8f}",
                title,
                "|".join([*codes, name]),
                credit,
                DATASET,
            )
        )
        for part in pieces:
            for ring in (part.exterior, *part.interiors):
                shapes.append((key, "area", path(ring)))
    return sorted(items), sorted(shapes, key=lambda r: r[0]), originals


def make_boundaries(cache):
    # A numeric source feature ID can be repeated for a different geometry.
    # Only merge exact duplicate paths, including reversed copies.
    margins = defaultdict(set)
    for geom, row in features(cache, "boundaries", 571):
        for part in sh.get_parts(geom):
            if part.geom_type != "LineString":
                raise ValueError("Unexpected boundary")
            margins[sh.normalize(part).wkb].add(row["type"])
    lines = []
    for key, kinds in margins.items():
        kind = next(iter(kinds)) if len(kinds) == 1 else "conflicting"
        lines.append(("boundary", kind, path(sh.from_wkb(key))))
    return lines


def write(file, header, items):
    with file.open("w", encoding="utf8", newline="") as fp:
        wr = csv.writer(fp, delimiter="\t", lineterminator="\n")
        wr.writerow(header)
        wr.writerows(items)


def readback(file, header):
    with file.open(encoding="utf8", newline="") as fp:
        data = csv.reader(fp, delimiter="\t")
        if next(data) != header:
            raise ValueError(file)
        for row in data:
            if len(row) != len(header):
                raise ValueError(file)
            yield row


def validate(output, originals):
    areas = {}
    lines = Counter()
    vertices = Counter()
    unique = set()
    for key, kind, text in readback(output / "plate-shapes.tsv", SHAPE):
        coords = np.array([tuple(map(float, t.split(","))) for t in text.split()])
        if (
            len(coords) < 2
            or coords.shape[1] != 2
            or not np.isfinite(coords).all()
            or np.any(abs(coords) > [180, 90])
            or np.any(abs(np.diff(coords[:, 0])) >= 180)
            or np.any(np.all(np.diff(coords, axis=0) == 0, axis=1))
            or text in unique
        ):
            raise ValueError("Invalid coordinates, repeated path or date-line crossing")
        unique.add(text)
        if key == "boundary":
            lines[kind] += 1
            vertices["boundaries"] += len(coords)
            continue
        if (
            key not in originals
            or kind != "area"
            or len(coords) < 4
            or not np.array_equal(coords[0], coords[-1])
        ):
            raise ValueError("Invalid ring identity or closure")
        ring = sh.Polygon(coords)
        if not ring.is_valid or not ring.area:
            raise ValueError(f"Invalid ring in {key}")
        areas[key] = areas[key].symmetric_difference(ring) if key in areas else ring
        vertices["rings"] += 1
        vertices["polygon points"] += len(coords)
    if lines != EXPECTED or set(areas) != set(originals):
        raise ValueError("Incomplete plate coverage")
    for latitude, target in (
        (0, "plate-pacific"),
        (89.95, "plate-north-american"),
        (-89.95, "plate-antarctic"),
    ):
        for longitude in (-179.95, 179.95):
            pt = sh.Point(longitude, latitude)
            if [k for k, v in areas.items() if v.contains(pt)] != [target]:
                raise ValueError("Unexpected plate at the date line")
    seen = set()
    for k, group, x, y, title, aliases, credit, url in readback(
        output / "plates.tsv", PLATE
    ):
        point = sh.Point(float(x), float(y))
        if (
            k in seen
            or k not in areas
            or not areas[k].contains(point)
            or not originals[k].contains(point)
        ):
            raise ValueError("Invalid or duplicate interior anchor " + k)
        if (
            not title
            or not aliases
            or any(a.isdecimal() for a in aliases.split("|"))
            or not credit
            or url != DATASET
            or group not in ("Plate", "Diffuse zone")
        ):
            raise ValueError("Metadata mismatch")
        seen.add(k)
    delta = sum(originals[k].symmetric_difference(v).area for k, v in areas.items())
    if seen != set(areas) or delta > 0.0001:
        raise ValueError("Geometry changed during serialization")
    print(f"{len(areas)} units, {sum(lines.values())} margins, {dict(vertices)}")
    print("Typed paths", dict(lines))
    print("Absolute area change in square degrees", delta)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    inputs(args.cache)
    plates, regions, originals = make_plates(args.cache)
    margins = make_boundaries(args.cache)
    args.output.mkdir(parents=True, exist_ok=True)
    write(args.output / "plates.tsv", PLATE, plates)
    write(args.output / "plate-shapes.tsv", SHAPE, regions + margins)
    validate(args.output, originals)


if __name__ == "__main__":
    main()
