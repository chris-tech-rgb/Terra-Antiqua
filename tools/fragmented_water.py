"""Generalise fragmented reference pools near mapped engineering and mobile deltas."""

import argparse
from pathlib import Path

import numpy as np
from engineering import REGIONS, grid
from scipy import ndimage as nd


def build(data, edits):
    base = grid(data, "waterways/waterways.u8", "u1")
    delta = grid(edits, "floodplains.u8", "u1")
    for key, (west, _south, east, north, w, h, _unit) in REGIONS.items():
        file = data / (key + ".rgba")
        if not file.is_file():
            continue
        original = grid(data, file.name, "<u4", w, h)
        modified = original.copy()
        patch = edits / (file.name + ".edit")
        if patch.exists():
            entry = np.fromfile(patch, "<u4").reshape((-1, 2))
            modified.flat[entry[:, 0]] = entry[:, 1]
        if (modified >> 24).any():
            raise ValueError("Use only after the initial engineering pass")
        scale = w / (east - west)
        x = ((west + 180 + (np.arange(w) + 0.5) / scale) * 40).astype(int)
        y = ((90 - north + (np.arange(h) + 0.5) / scale) * 40).astype(int)
        surface = base[np.ix_(y, x)]
        unstable = delta[np.ix_(y, x)] != 0
        cut = (modified & 255) < (original & 255)
        width = max(3, round(0.013 * scale))
        influenced = nd.maximum_filter(cut, size=width * 14)
        if not (influenced.any() or unstable.any()):
            continue
        # An undated small pond on today's surface is insufficient evidence
        # for an ancient lake. Do not classify all small ponds as artificial.
        wet = (modified & 1) == 1
        local = nd.uniform_filter(wet.astype("f"), size=width * 2 + 1)
        broad = nd.maximum_filter(nd.minimum_filter(wet, size=width), size=width + 1)
        fringe = (~broad) & (surface == 0) & (influenced | unstable)
        changes = (wet[1:] != wet[:-1]).astype("f")
        fragmentation = nd.uniform_filter(changes, size=width * 3)
        repeated = np.pad(fragmentation * scale > 18, ((0, 1), (0, 0)), mode="edge")
        missing = wet & fringe & (influenced | repeated) & (local < 0.65)
        if not missing.any():
            continue
        # Red is reference water, green and blue are dated interpretations.
        # Preserve both historical channels. Alpha measures only display tint.
        modified[missing] &= np.uint32(0xFFFFFF00)
        tint = nd.gaussian_filter(
            nd.maximum_filter(missing, size=width).astype("f"), sigma=width * 0.43
        )
        alpha = np.rint(tint * 220).astype("u4")
        modified |= alpha << 24
        indices = np.flatnonzero(modified != original)
        print(
            key,
            "unresolved samples",
            int(missing.sum()),
            "records",
            len(indices),
            flush=True,
        )
        np.column_stack((indices, modified.flat[indices])).astype("<u4").tofile(patch)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--data", type=Path, required=True)
    parser.add_argument("--engineering", type=Path, required=True)
    args = parser.parse_args()
    build(args.data, args.engineering)
