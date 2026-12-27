"""Generalised, screened inland margin support for close views."""

from argparse import ArgumentParser
from pathlib import Path
from struct import pack

import numpy as np
import shapely
from rasterio.features import rasterize
from rasterio.transform import from_origin
from scipy.ndimage import distance_transform_cdt, gaussian_filter
from waterways import SOURCES, fetch, polygons

N = 240
SIDE = 24
PAD = 14


def build(cache, output):
    layers = polygons({name: fetch(cache, name) for name in SOURCES})[1:]
    regions = []
    for shapes, value in layers:
        # Deliberately discard fine present-day shoreline engineering.
        reduced = shapely.simplify(shapes, 0.0015, preserve_topology=False)
        regions.append((reduced, shapely.STRtree(reduced), int(value == 2)))
    # Store signed samples only around the retained water bodies, indexed by
    # degree tile then by tenth of a degree. Missing blocks mean dry support.
    tiles = {}
    for top in range(90, -90, -4):
        for west in range(-180, 180, 4):
            extra = PAD / N
            bb = shapely.box(
                west - extra, top - 4 - extra, west + 4 + extra, top + extra
            )
            batches = [(shapes[tree.query(bb)], flag) for shapes, tree, flag in regions]
            if not any(len(group) and flag for group, flag in batches):
                continue
            layers_here = [
                (poly, flag)
                for group, flag in batches
                for poly in group
                if not poly.is_empty
            ]
            if not layers_here:
                continue
            mask = rasterize(
                layers_here,
                out_shape=(4 * N + 2 * PAD,) * 2,
                transform=from_origin(west - extra, top + extra, 1 / N, 1 / N),
                dtype="uint8",
            )
            if not mask.any():
                continue
            if mask.all():
                grid = np.full((4 * N, 4 * N), -127, "i1")
            else:
                # Rounded support on the reference mesh. Elevations and dated
                # inundation models are kept independent from these samples.
                dist = distance_transform_cdt(mask == 0) - distance_transform_cdt(
                    mask != 0
                )
                z = np.clip(dist - np.sign(dist) * 0.5, -9.0, 9.0).astype("f4")
                field = gaussian_filter(z, 0.98)[PAD:-PAD, PAD:-PAD]
                grid = np.clip(np.rint(field * 16), -127, 127).astype("i1")
            for y in range(4):
                for x in range(4):
                    frame = grid[y * N : (y + 1) * N, x * N : (x + 1) * N]
                    if frame.min() == 127:
                        continue
                    blocks = (
                        frame.reshape(10, SIDE, 10, SIDE)
                        .transpose(0, 2, 1, 3)
                        .reshape(100, -1)
                    )
                    data = bytearray()
                    for i in np.where(blocks.min(axis=1) < 127)[0]:
                        if blocks[i].max() == -127:
                            data.append(int(i) + 100)
                        else:
                            data.append(int(i))
                            data.extend(blocks[i].tobytes())
                    tiles[(90 - top + y) * 360 + west + 180 + x] = data
        if (90 - top) % 20 == 0:
            print("Latitude", top, "tiles", len(tiles), flush=True)
    index = np.zeros(64801, "<u4")
    for i, blob in tiles.items():
        index[i + 1] = len(blob)
    output.parent.mkdir(exist_ok=True, parents=True)
    with output.open("wb") as f:
        f.write(pack("<4sI", b"TAL1", N))
        f.write(index.cumsum(dtype="<u4").tobytes())
        for key in sorted(tiles):
            f.write(tiles[key])
    print(len(tiles), "tiles", output.stat().st_size, "bytes")


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("cache", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    build(args.cache, args.output)
