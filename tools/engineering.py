"""Prepare private sparse engineering corrections. Original terrain files are never rewritten."""

import argparse
import json
import math
from collections import Counter
from pathlib import Path

import numpy as np
import shapely as sh
from pyogrio.raw import read
from rasterio.features import rasterize
from rasterio.transform import from_bounds
from rasterio.warp import transform
from scipy import ndimage as nd
from waterways import dam_inventory

FILL, CUT, MINE, DAM = 1, 2, 3, 4
REGIONS = {
    "nile": (29.2, 30, 33, 31.95, 3800, 1950, 0),
    "canopic": (29.9, 30.95, 30.55, 31.54, 1950, 1770, 0),
    "pearl": (112.9, 21.90, 113.75, 22.65, 3060, 2700, 0.1),
    "pharos": (29.76, 31.12, 29.98, 31.30, 1320, 1080, 0.1),
    "aegean": (26.7, 37.2, 27.9, 38.25, 4320, 3780, 0.1),
    "tyre": (35.14, 33.21, 35.26, 33.33, 1440, 1440, 0.1),
    "mobile": (-88.7, 30.03, -87.3, 30.9, 2800, 1740, 0),
    "etna2": (14.25, 37.2, 15.45, 38.4, 4320, 4320, 0.2),
}


def features(folder):
    # The selected classes describe built uses on mapped reclaimed land.
    # Do not reverse the entire area of reclaimed wetland or aquaculture.
    layer = folder / "Global fill" / "landuse" / "landuse.shp"
    if layer.exists():
        meta, _, wkb, values = read(str(layer), columns=["class"])
        assert meta["crs"] == "EPSG:3395"
        for category, raw in zip(values[0], wkb):
            if category not in ("comm", "indus", "transp", "resid", "public"):
                continue
            parts = sh.get_parts(sh.from_wkb(raw))

            # Invert the ellipsoidal Mercator, not the spherical web variant.
            def to_degrees(xy):
                return np.column_stack(
                    transform("EPSG:3395", "EPSG:4326", xy[:, 0], xy[:, 1])
                )

            parts = sh.transform(parts, to_degrees)
            print(category, len(parts), flush=True)
            for geom in parts:
                yield geom, FILL
    # At a mixed lake / cut, use the full centreline solely to remove
    # narrow modern cuts. Broad or independently mapped water is protected
    # again per tile. Other waterways retain the stricter inventory.
    used = set()
    for cache in sorted((folder / "canal-cache").glob("selected_*.json")):
        for way in json.loads(cache.read_text(encoding="utf8"))["elements"]:
            fid = way["id"]
            if fid not in (5038117, 925360882, 411577627) or fid in used:
                continue
            used.add(fid)
            axis = sh.LineString([(pt["lon"], pt["lat"]) for pt in way["geometry"]])
            yield axis.buffer(0.005, quad_segs=4), CUT
    for file, kind in (("reclamation", FILL), ("canals", CUT), ("mines", MINE)):
        with (folder / (file + ".tsv")).open(encoding="utf-8-sig") as f:
            for line in f:
                fields = line.rstrip().split("\t")
                points = [tuple(map(float, p.split(","))) for p in fields[-1].split()]
                if kind == CUT:
                    lat = np.mean([p[1] for p in points])
                    scale = max(0.2, math.cos(math.radians(lat)))
                    strip = sh.LineString([(x * scale, y) for x, y in points]).buffer(
                        float(fields[2]) / 111195, quad_segs=3
                    )
                    yield (
                        sh.transform(strip, lambda xy, scale=scale: xy / [scale, 1]),
                        CUT,
                    )
                else:
                    yield sh.Polygon(points), kind


def grid(path, name, kind, w=14400, h=7200):
    return np.memmap(path / name, dtype=kind, mode="r", shape=(h, w))


def emit(out, name, offset, indices, values):
    if not len(indices):
        return
    file = out / (name + ".edit")
    file.parent.mkdir(exist_ok=True, parents=True)
    with file.open("ab") as f:
        data = np.empty((len(indices), 2), dtype="<u4")
        data[:, 0] = indices + offset
        data[:, 1] = values.astype(np.int32).view(np.uint32)
        data.tofile(f)


def read_study(args):
    features_and_kind = list(features(args.study))
    polygons = np.array([x[0] for x in features_and_kind], dtype=object)
    kinds = np.array([x[1] for x in features_and_kind], np.uint8)
    print("Inputs", Counter(map(int, kinds)), flush=True)
    archive = args.study.parent / "waterways" / "GDW_v1_0_shp.zip"
    reservoirs, _ = dam_inventory(archive)
    # Require an overlap with the atlas exclusion. Never use a barrier
    # coordinate as the extent of a dam or an instruction to drain a lake.
    return polygons, kinds, sh.STRtree(polygons), sh.STRtree(reservoirs)


def surface(args):
    dest = args.out
    if dest.exists() and any(dest.rglob("*.edit")):
        raise ValueError("Use a fresh output directory")
    dest.mkdir(exist_ok=True, parents=True)
    geoms, classes, index, reservoirs = read_study(args)
    world = grid(args.data, "earth.i16", "<i2")
    water = grid(args.data, "waterways/waterways.u8", "u1")
    edge = grid(args.data, "waterways/distance.i8", "i1")
    counts = Counter()
    coverage = np.zeros((7200, 14400), dtype="u1")

    def run(name, bounds, w, h, unit, shape=None, offset=0):
        west, _south, east, north = bounds
        frame = sh.box(*bounds)
        rows = index.query(frame)
        width = w / (east - west)
        matrix = from_bounds(*bounds, w, h)
        world_grid = name == "earth.i16"
        x = np.clip(
            ((west + (np.arange(w) + 0.5) / width + 180) * 40).astype(int), 0, 14399
        )
        y = np.clip(
            ((90 - north + (np.arange(h) + 0.5) / width) * 40).astype(int), 0, 7199
        )
        source = water[np.ix_(y, x)]
        ocean = edge[np.ix_(y, x)]
        dry = (source == 0) | (source == 3) | (source == 4) | (source == 5)
        ids = np.zeros((h, w), np.uint8)
        fraction = None
        for kind in [MINE, CUT, FILL]:
            selection = rows[classes[rows] == kind]
            if not len(selection):
                continue
            shapes = geoms[selection]
            if kind == FILL:
                # Keep subcell islands from claiming an entire coarse pixel.
                factor = 4 if width < 160 else 1
                mask = rasterize(
                    shapes,
                    out_shape=(h * factor, w * factor),
                    transform=from_bounds(*bounds, w * factor, h * factor),
                    dtype="uint8",
                )
                if factor > 1:
                    fraction = mask.reshape(h, factor, w, factor).sum(
                        axis=(1, 3), dtype="uint8"
                    )
                    mask = fraction >= 5
                keep = (mask > 0) & (ocean < 85) & ((source == 0) | (source == 1))
            else:
                mask = rasterize(
                    shapes, out_shape=(h, w), transform=matrix, dtype="uint8"
                )
                keep = (mask > 0) & dry
                if kind == CUT:
                    keep &= (source == 0) & (ocean > 0)
            ids[keep] = kind
        # Impounded surfaces at confirmed dams sometimes retain a flat tabletop
        # above a neighbouring lower outlet. Never modify an unscreened lake.
        if width >= 100 and (source == 3).any():
            imp = reservoirs.query(frame)
            if len(imp):
                mask = rasterize(
                    reservoirs.geometries[imp],
                    out_shape=(h, w),
                    transform=matrix,
                    dtype="uint8",
                )
                ids[(mask > 0) & (source == 3) & (ids == 0)] = DAM
        if not ids.any() and (not world_grid or fraction is None or not fraction.any()):
            return
        regional = shape is not None
        if regional:
            img = np.memmap(
                args.data / (shape + ".rgba"), dtype="<u4", mode="r", shape=(h, w)
            )
            # Historical interpretation bytes still override the reference channel.
            flag = np.array(img)
            watermask = (img & 255) > 0
            # A modern cut cannot justify removal of a natural broad water body.
            large_water = nd.minimum_filter(watermask, size=max(3, int(width * 0.012)))
            protected = nd.maximum_filter(large_water, size=max(3, int(width * 0.014)))
            cut = (ids == CUT) & ~protected
            flag[cut] &= np.uint32(0xFFFFFF00)
            # Preserve connected open water, avoid isolated reclaimed cells.
            near_sea = nd.binary_propagation(
                watermask & (source == 1), mask=watermask | (ids == FILL)
            )
            flag[(ids == FILL) & near_sea] |= 1
            k = np.flatnonzero(flag != img)
            emit(dest, shape + ".rgba", 0, k, flag.flat[k])
            counts["regional mask"] += len(k)
        if world_grid and fraction is not None:
            # A subcell fill signal can only move an existing tidal edge.
            # Restore land area in the support of the nearest interface.
            # Never isolate a square "sea" in an inland harbour.
            frac = np.where(
                (ocean < 52) & ((source == 0) | (source == 1)), fraction / 16.0, 0
            ).astype("f")
            amount = nd.gaussian_filter(frac, 0.60)
            change = np.minimum(36, np.rint(amount * 53)).astype("i2")
            change[(ocean > 44) | (ocean < -30) | ((source != 0) & (source != 1))] = 0
            s = np.clip(ocean.astype("i2") - change, -127, 127)
            open_sea = nd.binary_propagation(
                (source == 1) & (ocean < 0),
                mask=(s < 0) & ((source == 0) | (source == 1)),
            )
            s[(s < 0) & ~open_sea & (ocean >= 0)] = 1
            s[(s == 0) & (ocean > 0)] = 1
            b = np.flatnonzero((s < 0) & (ocean >= 0) & open_sea)
            k = np.flatnonzero(s != ocean)
            emit(dest, "waterways/distance.i8", offset, k, s.flat[k])
            emit(dest, "waterways/waterways.u8", offset, b, np.ones_like(b))
            counts["new water cells"] += len(b)
            counts["adjusted shoreline samples"] += len(k)
            coverage[offset // 14400 : offset // 14400 + h][s != ocean] = FILL
        if not unit:
            return
        raw = (
            world[offset // 14400 : offset // 14400 + h]
            if world_grid
            else grid(args.data, name, "<i2", w, h)
        )
        z = raw.astype(np.float32) * unit
        ok = raw != -32768
        edited = z.copy()
        for kind in (FILL, CUT, MINE, DAM):
            target = (ids == kind) & ok
            if not target.any():
                continue
            # An outer ring provides undisturbed elevations. Do not move
            # the whole study footprint or treat its edge as a scarp.
            if kind == FILL:
                edited[target] = np.minimum(edited[target], 0)
                continue
            radius = max(2, round(width * (0.014 if kind == CUT else 0.022)))
            source_area = dry & ok & (ids == 0)
            if kind == CUT:
                source_area &= z > 0
            if kind == DAM:
                source_area &= (z > 0) & (source == 0)
            # Normalised support, with no implicit sample from a missing tile.
            k = 2 * radius + 1
            mass = nd.uniform_filter(source_area.astype(np.float32), k, mode="constant")
            mean = nd.uniform_filter(z * source_area, k, mode="constant") / np.maximum(
                0.01, mass
            )
            valid = target & (mass > 0.17)
            if kind == CUT:
                # Also taper the flanking spoil ridge when both banks are
                # present. A cut and its excavated material are a linked pair.
                # The wider collar is a reconstruction kernel, not a survey.
                distance = nd.distance_transform_edt(~target)
                reach = max(1.0, width * 0.010)
                blend = np.clip(1 - distance / reach, 0, 1)
                blend = blend * blend * (3 - 2 * blend)
                collar = (blend > 0) & dry & ok & (source == 0) & ((ids == 0) | target)
                support = source_area & (distance > reach * 0.69)
                kernel = 2 * radius * 2 + 1
                mass = nd.uniform_filter(support.astype("f"), kernel, mode="constant")
                ref = nd.uniform_filter(
                    z * support, kernel, mode="constant"
                ) / np.maximum(0.01, mass)
                valid = collar & (mass > 0.19) & (np.abs(z - ref) < 100)
                edited[valid] += (blend * np.clip(ref - z, -35, 75))[valid]
                ids[valid] = CUT
            if kind == MINE:
                sq = nd.uniform_filter(
                    z * z * source_area, k, mode="constant"
                ) / np.maximum(0.01, mass)
                deviation = np.sqrt(np.maximum(0, sq - mean * mean))
                delta = mean - z
                limit = np.maximum(18.0, 2.25 * deviation)
                valid &= (np.abs(delta) > limit) & (ocean > 0)
                weight = np.clip((np.abs(delta) - limit) / np.maximum(limit, 1), 0, 1)
                edited[valid] += (delta * weight * 0.76)[valid]
            if kind == DAM:
                # Only a local positive step above the exterior lowland qualifies.
                valid &= (z > mean + 8) & (z - mean < 160)
                edited[valid] -= 0.6 * (z[valid] - mean[valid] - 8)
        adjusted = np.rint(edited / unit).clip(-32767, 32767).astype("<i2")
        changed = (adjusted != raw) & ok
        key = np.flatnonzero(changed)
        emit(dest, name, offset, key, adjusted.flat[key])
        for tag, code in (
            ("excavation", CUT),
            ("filled coast", FILL),
            ("mine relief", MINE),
            ("impoundment", DAM),
        ):
            counts[tag] += int((changed & (ids == code)).sum())
        mark = changed | ((ids == FILL) & (ocean >= 0)) | ((ids == CUT) & regional)
        jj, ii = np.nonzero(mark)
        coverage[y[jj], x[ii]] = ids[jj, ii]

    for j in range(0, 7200, 240):
        top = 90 - j / 40
        run("earth.i16", (-180, top - 6, 180, top), 14400, 240, 1, offset=j * 14400)
    print("Global", counts, flush=True)
    for label, (w, s, e, n, nx, ny, unit) in REGIONS.items():
        if (args.data / (label + ".rgba")).exists():
            run(label + ".i16", (w, s, e, n), nx, ny, unit, shape=label)
    print("Regional", counts, flush=True)
    for folder in ("basin", "relief"):
        tiles = sorted((args.data / folder).glob("*.i16"))
        for number, tile in enumerate(tiles):
            fields = list(map(int, tile.stem.split("_")))
            if folder == "basin":
                x, y = fields
                bounds = (x, y, x + 1, y + 1)
                size = 1200
                unit = 0.2
            else:
                seconds, x, y = fields
                bounds = (x, y - 15, x + 15, y)
                size = 15 * 3600 // seconds
                unit = 0.5
            if len(index.query(sh.box(*bounds))) or len(
                reservoirs.query(sh.box(*bounds))
            ):
                run(folder + "/" + tile.name, bounds, size, size, unit)
            if number % 40 == 0:
                print(folder, number, len(tiles), counts, flush=True)
    ids = np.flatnonzero(coverage)
    emit(dest, "scope", 0, ids, coverage.flat[ids])
    print("Changed vicinity cells", len(ids), "Totals", counts, flush=True)
    (dest / "audit.txt").write_text(str(dict(counts)) + "\n", encoding="ascii")


if __name__ == "__main__":
    cli = argparse.ArgumentParser()
    for flag in ("data", "study", "out"):
        cli.add_argument("--" + flag, type=Path, required=True)
    surface(cli.parse_args())
