"""Read-only checks for the CHELSA and TraCE reference grids. Requires NumPy."""

import argparse
from pathlib import Path

import numpy as np

AGES = (3000, 2500, 2000, 1500)
# These headerless reference products have no embedded ages. Use independent
# channel fingerprints from the published-source builds to detect permutations.
SAMPLES = {
    "temperature.i16": (288, 0, [-67, -75, -80, -78]),
    "warmest.i16": (288, 0, [96, 91, 89, 90]),
    "precipitation.i16": (288, 1, [515, 497, 490, 493]),
    "ice-march.rgba": (7, 185, [234, 235, 232, 233]),
    "ice-september.rgba": (1, 97, [237, 239, 238, 240]),
    "snow-march.rgba": (7, 270, [164, 174, 188, 255]),
    "snow-september.rgba": (7, 270, [156, 166, 180, 255]),
}


def check(ok, message):
    if not ok:
        raise ValueError(message)


def grid(path, shape, dtype="u1"):
    size = int(np.prod(shape)) * np.dtype(dtype).itemsize
    check(path.stat().st_size == size, f"{path.name}: expected {size} bytes")
    a = np.memmap(path, mode="r", dtype=dtype, shape=shape)
    if path.name in SAMPLES:
        y, x, fingerprint = SAMPLES[path.name]
        check(
            np.array_equal(a[y, x], fingerprint),
            f"{path.name}: unexpected reference values or age order at row {y}, column {x}",
        )
    return a


def climate(root):
    annual, warm, rain = (
        grid(root / f"{key}.i16", (2160, 4320, 4), "<i2")
        for key in ("temperature", "warmest", "precipitation")
    )
    coverage = grid(root / "coverage.u8", (2160, 4320))
    # coverage.u8 records the intersection of available variables. The original
    # temperature footprint comes from the CHELSA source extent in climate.py.
    lat = 90 - (np.arange(2160) + 0.5) / 12
    lon = (np.arange(4320) + 0.5) / 12 - 180
    valid_temp = np.broadcast_to((lat < 84)[:, None], coverage.shape)
    valid_rain = valid_temp & (lat[:, None] > -80)
    valid_rain[:, [4318, 4319, 0]] = False
    check(np.array_equal(coverage, valid_rain * 15), "Unexpected common footprint")
    check(annual.min() >= -1000 and warm.max() <= 700, "Temperature outside range")
    check(rain.min() >= 0, "Negative rainfall")
    for y in range(0, len(lat), 60):
        check(
            np.all(warm[y : y + 60] >= annual[y : y + 60]),
            "Quarter colder than annual mean",
        )
    for a in (annual, warm, rain):
        check(np.all(a[:72] == a[72]), "Invalid padding north of 84 N")
    check(np.all(rain[2040:] == rain[2039]), "Missing southern precipitation padding")
    check(
        np.all(rain[:, 0] == rain[:, 1]) and np.all(rain[:, -2:] == rain[:, -3:-2]),
        "Unexpected precipitation padding at 180 degrees",
    )

    print(
        "Supported cells per age, including marine cells. Rain is the old shared footprint."
    )
    for region, rows, cols in [
        ("Global", slice(None), slice(None)),
        ("North of 84 N", slice(0, 72), slice(None)),
        ("South of 80 S", slice(2040, None), slice(None)),
        ("Rain seam 80 S to 84 N", slice(72, 2040), [4318, 4319, 0]),
        ("Chukchi 64-69 N, 179 E to 179 W", slice(252, 312), abs(lon) > 179),
    ]:
        t = int(valid_temp[rows, cols].sum())
        p = int(valid_rain[rows, cols].sum())
        print(f"{region}: temperature {t:,}, rain {p:,}, added {t - p:,}")

    print(
        "Annual / warmest quarter in deg C by source cell, without local relief adjustment"
    )
    for i, j in [(2159, 2160), (72, 2160), (276, -1), (276, 0), (288, -1), (288, 0)]:
        check(valid_temp[i, j], "Temperature probe in padded rows")
        print(
            f"{lat[i]:+.4f}, {lon[j]:+.4f}: {(annual[i, j] / 10).tolist()} / {(warm[i, j] / 10).tolist()}"
        )
    check(np.all(warm[2159, 2160] < 0), "Unexpected southern pole warmth")
    for i in (276, 288):
        check(
            np.all(warm[i, [4318, 4319, 0]] > 42), "Chukchi summer data missing or cold"
        )
        # Mirror the display-only interpolation in landscape.h. The quantitative
        # precipitation footprint must remain unchanged.
        a, b = rain[i, [4317, 1]].astype("i4")
        bridge = np.stack(
            [a, (3 * a + b + 2) // 4, (a + b + 1) // 2, (a + 3 * b + 2) // 4, b]
        )
        check(
            np.all(np.abs(np.diff(bridge, axis=0)) <= (abs(b - a) + 3) // 4),
            "Nonuniform precipitation bridge",
        )


def seasons(root):
    fields = {
        key: grid(root / key, (180, 360, 4)).astype("i2")
        for key in SAMPLES
        if key.endswith(".rgba")
    }
    for name, a in fields.items():
        check(np.max(abs(a[21:26, -1] - a[21:26, 0])) <= 2, f"{name}: Chukchi seam")
    march, sep = fields["ice-march.rgba"], fields["ice-september.rgba"]
    # The primary simulation has no ocean support across this rectangle.
    # The original TraCE run supplies every sample in both months.
    for a, expected, month in (
        (march, [253, 253, 253, 253], "March"),
        (sep, [208, 220, 217, 213], "September"),
    ):
        check(
            np.array_equal(a[15, 215], expected),
            f"{month}: missing Barents fallback or unexpected age order",
        )
        region = a[14:18, 206:275]
        check(np.all(region > 0), f"{month}: missing Barents or Kara Sea samples")
        print(
            f"{month} sea ice at 74.5 N, 35.5 E (%): "
            f"{np.round(a[15, 215] * 100.0 / 255, 1).tolist()}"
        )
    for label, i, sign in [("Northern", 23, 1), ("Southern", 156, -1)]:
        m, s = march[i, 359], sep[i, 359]
        check(
            np.all(sign * (m - s) > 100),
            f"{label} hemisphere sea-ice cycle reversed or weak",
        )
        print(
            f"{label} sea ice at {89.5 - i:+.1f}, +179.5, March / September (%): "
            f"{np.round(m * 100.0 / 255, 1).tolist()} / {np.round(s * 100.0 / 255, 1).tolist()}"
        )
    check(
        np.all(
            fields["snow-march.rgba"][33, 225] > fields["snow-september.rgba"][33, 225]
        ),
        "Unexpected land snow cycle at 56.5 N, 45.5 E",
    )
    print(
        "Seasonal grids: 4 x 259,200 bytes. Land snow encodes SWE, not fractional cover."
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--climate", type=Path, required=True, help="Data/climate directory"
    )
    parser.add_argument(
        "--pack",
        type=Path,
        required=True,
        help="Directory with four seasonal edition grids",
    )
    args = parser.parse_args()
    print("RGBA reference order (years BP):", *AGES)
    try:
        climate(args.climate)
        seasons(args.pack)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"Check failed: {exc}\n")
    print("Reference checks passed.")


if __name__ == "__main__":
    main()
