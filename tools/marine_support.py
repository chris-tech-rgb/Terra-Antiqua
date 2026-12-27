"""Track marine model provenance and sub-byte ice signals without editing concentrations."""

import argparse
from pathlib import Path

import numpy as np
import sea_ice as ice
import snow_support as snow
from scipy.ndimage import distance_transform_edt


def model_weights(lat, lon, f, g):
    # Decompose the original numerator and denominator, including its taper.
    holes = (f <= 1e-6) & (g > 1e-6)
    distance = distance_transform_edt(np.tile(~holes, (1, 3)))[:, 360:720]
    w = ice.taper(1 - distance / 4) * ice.taper(1 - 2 * f)
    w[holes] = 1
    w[g <= 1e-6] = 0
    factor = np.minimum(1, f / np.maximum(g, 1e-6))
    factor[holes] = 1
    first, second = (1 - w) * f, w * factor * g
    total = first + second
    other = np.divide(second, total, out=np.zeros_like(total), where=total > 1e-6)
    gap = (f <= 1e-6) & (g <= 1e-6)
    # Repeat the one-pass neighbourhood for a binary support test.
    support = np.where(f > 1e-6, f, g)
    support[gap] = 0
    nearby = np.zeros_like(f)
    dy, dx = np.diff(lat).min(), np.diff(lon).min()
    for j in range(-3, 4):
        for i in range(-3, 4):
            weight = 1 - (i / dx) ** 2 - (j / dy) ** 2
            if weight <= 0 or (not i and not j):
                continue
            src = slice(max(0, -j), min(180, 180 - j))
            dst = slice(max(0, j), min(180, 180 + j))
            nearby[dst] += weight * np.roll(support[src], i, axis=1)
    neighbour = gap & (nearby > 1e-6)
    # The last channel is the interpolated ocean footprint of contributing runs.
    footprint = (1 - other) * f + other * g
    return np.stack((other, neighbour, gap & ~neighbour, footprint), axis=-1), w, factor


def build(cache, edition, output):
    if output.resolve() == edition.resolve():
        raise ValueError("Write to a separate staging folder")
    output.mkdir(exist_ok=True, parents=True)
    lat, lon = ice.ice_data(cache)
    flags = np.zeros((180, 360), dtype="u1")
    contexts = None
    for idx, bp in enumerate(ice.BANDS):
        primary, support = ice.get_ice(cache, bp)
        _, land, alternate = ice.get_original(cache, bp, lat, lon)
        if not np.all(support == support[:1]):
            raise ValueError("Changing marine support inside an epoch")
        for m, month in enumerate(ice.MONTHS):
            select = slice(month - 1, None, 12)
            pa = primary[select].mean(axis=0, dtype="f8")
            aa = alternate[select].mean(axis=0, dtype="f8")
            p, f = ice.interpolate_pair(lat, lon, pa, support[0])
            a, g = ice.interpolate_pair(lat, lon, aa, 1 - land)
            info, w, scale = model_weights(lat, lon, f, g)
            data = np.rint(info * 255).astype("u1")
            if contexts is not None and not np.array_equal(data, contexts):
                raise ValueError("Per-epoch ocean masks needed")
            contexts = data
            n = (1 - w) * p + w * scale * a
            d = (1 - w) * f + w * scale * g
            concentration = np.divide(n, d, out=np.zeros_like(d), where=d > 1e-6)
            baseline = np.rint(concentration * 255).astype("u1")
            result, gap, reference = snow.adjacent(
                lat, lon, (primary, support[0], alternate, 1 - land), month
            )
            suffix = ice.MONTHS[month].lower() + ".rgba"
            for name, field in (("ice-", baseline), ("near-ice-", result)):
                packed = np.fromfile(edition / (name + suffix), dtype="u1").reshape(
                    180, 360, 4
                )
                if not np.array_equal(field, packed[..., idx]) or not np.array_equal(
                    reference, baseline
                ):
                    raise ValueError("Mismatched source model or pack " + name + suffix)
            if gap.tobytes() != (edition / "marine-gap.u8").read_bytes() or np.any(
                result[data[..., 2] > 0]
            ):
                raise ValueError("Unexpected ice in an unsupported cell")
            flags |= ((concentration > 0) & (baseline == 0)).astype("u1") << (
                idx + 4 * m
            )
            print(bp, month, "OK")
    (output / "marine-context.rgba").write_bytes(contexts.tobytes())
    (output / "marine-trace.u8").write_bytes(flags.tobytes())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("cache", "edition", "output"):
        parser.add_argument("--" + key, type=Path, required=True)
    args = parser.parse_args()
    build(args.cache, args.edition, args.output)
