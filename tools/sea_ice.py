"""Build March and September sea-ice fraction and land SWE reference grids."""

import argparse
import hashlib
import time
from pathlib import Path

import numpy as np
import requests
from scipy.interpolate import RegularGridInterpolator
from scipy.ndimage import distance_transform_edt

# NetCDF classic, range-pinned to the layouts and release bytes tested here.
LAB = "https://ccrlab21.aos.wisc.edu/~fenghe/pub/TraCE-21K-II.monthly.{}.nc"
GDEX = "https://tds.gdex.ucar.edu/thredds/fileServer/files/d651050/TraCE/TraCE-Main/atm/proc/tseries/monthly/"
BANDS = (3000, 2500, 2000, 1500)
RUNS = (
    ("33.03200-02401BP", "1880101-1960012"),
    ("34.02400-01401BP", "1960101-2060012"),
)
MONTHS = {3: "March", 9: "September"}
SHAS = {
    "ice-header": "4b0fc615e64298578a5f00f7be98155a3162bf463c3bb1aa796f78c6ad6b2730",
    "land-header": "7a8f2f668ab57fd5a6d1b6b1a7cfd6a27ada97ac592363f2b607f27bf32790a5",
    "coords-header": "462e97968683816ac067ba13027e81489f118ead7418301e518bea4977973125",
    "land-coords-header": "462e97968683816ac067ba13027e81489f118ead7418301e518bea4977973125",
    "3000": "680ca4394c73f296461fa1bbe3bb5b26922f08fee9719d33c6cf243dba83a4d0",
    "2500": "2b48fb87a902112f8fd02edd2b26f42cbf89fc0f20eb1325f492a0123fc81a9a",
    "2000": "e262cf2be7fe1f0c54ac24aed7f156a69664091a327aafbce13da78de724eb00",
    "1500": "31eaad5fa0670577bb3f7411674ac24b5a4e6c46e00bd2f438c4b9153ed6921c",
    "land-3000": "6b2ff9f3d1b1f5bdd7a2c38590f057033e0ca007d97aab7caef471af2f237471",
    "land-2500": "1f8b73a537599ebe66ebdbb464b61b0b1b1e6d355196bcd4eaa0f6d5c64ba7d3",
    "land-2000": "86f645dfaf9d2246f5bfa9e2627cb0b17e139e43085fe7064a306b21ad803979",
    "land-1500": "685a38f6fef071003870e7f8a18dedc3f608486cbeb472d4933f38ff83243991",
    "snow-330": "431c9dcfcf06e5e14362da82c1efbc6b3da665564c95a2e5ae106df7dba36920",
    "snow-341": "b6887cfee3690964d4650dbddbb57106f981171f362ba8a687789a5dacbe1c28",
    "area-0": "b1d535a1ae7c0d37d527a941c9011f813e863914f23f80320fe5b400c0b562fa",
    "area-1": "c25be98b3291d3a8481d991dc6da6545f740e1c82cc2253332748d8bc8cc99d0",
    "snow-3000": "70ad8aed7c68b672114ed83c39c0b6eabd0de1e85b4c434f86f370048ed4939c",
    "snow-2500": "f242de69bbc57034f90fe2f5d70e4ebec91f42f394f19fbd1473d02656c41451",
    "snow-2000": "cd21fba2028f042f7f0e7576423c37b5706184489a9acf255878a076a966506c",
    "snow-1500": "7b52baefcb7db2f06a728d2dcb8c5f0605276ea2ba4a3fa38e00cb4e2949cdfb",
    "original-33": "3c9804726fced639c07629b1553f791fc7b920660f67fbf1d98da37e966370d2",
    "original-34": "1b8288e6d4a1450b9c1efc56e7bb0478b2e4d151fb8af1b3a40fc23a67cdce39",
    "original-3000": "c28f6a5f45d4ca2b1b73f056813bb0082be06f2e1356ac0ef38024c901cb80f7",
    "original-2500": "531461c081625bcd5c404103c28a6dfa8cfa8f5f0c7161f0abfb5267a87fd5c3",
    "original-2000": "76117612d3c34ad93e161150975b7305c6a265e37153d86c132359ee381500f0",
    "original-1500": "5738f2371edb0e8fa69270992bcd89f021fa89cd5e5627551ae6776545acdafd",
}


def fetch(cache, key, url, start, size, total):
    path = cache / (key + ".bin")
    if path.is_file():
        data = path.read_bytes()
        if hashlib.sha256(data).hexdigest() != SHAS[key]:
            raise ValueError(f"Corrupt cached byte range: {path}")
        return data
    stop = start + size - 1
    for attempt in range(3):
        try:
            headers = {"Range": f"bytes={start}-{stop}", "Accept-Encoding": "identity"}
            with requests.get(
                url, headers=headers, timeout=(20, 120), stream=True
            ) as r:
                r.raise_for_status()
                if (
                    r.status_code != 206
                    or r.headers.get("Content-Range") != f"bytes {start}-{stop}/{total}"
                ):
                    raise ValueError(f"Server did not honor byte range for {key}")
                data = r.content
                if len(data) != size or hashlib.sha256(data).hexdigest() != SHAS[key]:
                    raise ValueError(f"Product changed: {key}")
                temp = path.with_suffix(".part")
                temp.write_bytes(data)
                temp.replace(path)
                return data
        except requests.RequestException:
            if attempt == 2:
                raise
            time.sleep(2**attempt)


def ccsmbands(data, step):
    # Classic records store a big-endian float32 field followed by metadata.
    return np.ndarray((1200, 48, 96), ">f", buffer=data, strides=(step, 384, 4))


def interpolate_pair(lat, lon, field, area):
    # Weight the two fields before taking the ratio, avoiding a cold or dry
    # coastal fringe from the complementary land or ocean component.
    x = np.arange(-179.5, 180.0, 1.0) % 360.0
    y = np.arange(89.5, -90.0, -1.0)
    pair = np.stack((field, area), axis=-1)
    # Collapse the geographic pole to one value. No extra observation is implied.
    south = np.broadcast_to(pair[0].mean(axis=0), (1, 96, 2))
    north = np.broadcast_to(pair[-1].mean(axis=0), (1, 96, 2))
    pair = np.concatenate((south, pair, north))
    sample = RegularGridInterpolator(
        (np.r_[-90.0, lat, 90.0], np.r_[lon, 360.0]),
        np.concatenate((pair, pair[:, :1]), axis=1),
    )
    return sample((y[:, None], x[None, :])).transpose(2, 0, 1)


def taper(x):
    t = np.clip(x, 0, 1)
    return t * t * (3 - 2 * t)


def gridded(lat, lon, field, area, alternate=None):
    aa, bb = interpolate_pair(lat, lon, field, area)
    if alternate is not None:
        ice, ocean = interpolate_pair(lat, lon, *alternate)
        # Only bridge holes that have marine support in the second simulation.
        # Taper over at most one native cell in display-grid coordinates.
        holes = (bb <= 1e-6) & (ocean > 1e-6)
        if holes.any():
            distance = distance_transform_edt(np.tile(~holes, (1, 3)))[:, 360:720]
            weight = taper(1 - distance / 4) * taper(1 - 2 * bb)
            weight[holes] = 1
            weight[ocean <= 1e-6] = 0
            # Cap the alternate support by the primary support in the overlap.
            # A mostly marine alternate pixel must not dominate the outer taper.
            scale = np.minimum(1, bb / np.maximum(ocean, 1e-6))
            scale[holes] = 1
            aa = (1 - weight) * aa + weight * scale * ice
            bb = (1 - weight) * bb + weight * scale * ocean
    value = np.divide(aa, bb, out=np.zeros_like(aa), where=bb > 1e-6)
    if not np.isfinite(value).all() or value.min() < 0 or value.max() > 1.01:
        raise ValueError("Unexpected normalized value")
    return np.rint(np.clip(value, 0, 1) * 255).astype("u1")


def ice_data(cache):
    coords = None
    for field, offset in (("ICEFRAC", 0), ("LANDFRAC", 68)):
        url = LAB.format(field)
        size = 4880019956 + offset
        header = fetch(
            cache,
            "land-header" if offset else "ice-header",
            url,
            0,
            1024 + offset,
            size,
        )
        if (
            not header.startswith(b"CDF\x01")
            or field.encode() not in header
            or b"ka BP" not in header
        ):
            raise ValueError("Unexpected TraCE-21K-II header")
        b = fetch(
            cache,
            "land-coords-header" if offset else "coords-header",
            url,
            794804 + offset,
            1152,
            size,
        )
        if coords is not None and coords != b:
            raise ValueError("Misaligned sea-ice and land grids")
        coords = b
    axes = np.frombuffer(coords, ">f8")
    lat, lon = axes[:48], axes[48:]
    if not (np.all(np.diff(lat) > 0) and np.allclose(lon, np.arange(96) * 3.75)):
        raise ValueError("Unexpected TraCE-21K-II coordinate values")
    return lat, lon


def get_ice(cache, bp):
    fields = []
    start = 795956 + 12 * (22000 - bp - 50) * 18440
    for var, offset, key in (("ICEFRAC", 0, str(bp)), ("LANDFRAC", 68, f"land-{bp}")):
        data = fetch(
            cache,
            key,
            LAB.format(var),
            start + offset,
            1200 * 18440,
            4880019956 + offset,
        )
        t = np.ndarray((1200,), ">d", buffer=data, offset=18432, strides=(18440,))
        if not np.allclose(
            t * 1000, -bp - 50 + np.arange(1200) / 12, rtol=0, atol=0.001
        ):
            raise ValueError("Unexpected TraCE-21K-II model age")
        fields.append(ccsmbands(data, 18440))
    sea, land = fields
    if (
        np.min(land) < 0
        or np.max(land) > 1
        or np.min(sea) < 0
        or np.max(sea + land) > 1.0001
    ):
        raise ValueError("Sea fraction is inconsistent with land")
    return sea, 1 - land


def original_months(data, bp):
    t = np.ndarray((1200,), ">d", buffer=data, offset=18468, strides=(18484,))
    date = np.ndarray((1200,), ">i", buffer=data, offset=18440, strides=(18484,))
    if not (
        np.array_equal((date // 100) % 100, np.arange(1200) % 12 + 1)
        and np.allclose(
            t * 1000, -bp - 50 + (np.arange(1200) + 1) / 12, rtol=0, atol=0.001
        )
    ):
        raise ValueError("Unexpected original TraCE months or ages")
    return ccsmbands(data, 18484)


def get_original(cache, bp, lat, lon):
    block = int(bp < 2400)
    run, time_id = RUNS[block]

    def url(field):
        return GDEX + f"{field}/trace.{run}.cam2.h0.{field}.{time_id}.nc"

    offset = 64 * block
    total = (177456564, 221818228)[block]
    # Check each source block independently. TraCE-I and II have different
    # land fractions even when the atmospheric coordinate axes are identical.
    header = fetch(
        cache, ("snow-330", "snow-341")[block], url("SNOWHLND"), 0, 24576, total
    )
    area = fetch(cache, f"area-{block}", url("LANDFRAC"), 0, 102400, total + 12)
    ice_size = (177456556, 221818224)[block]
    ice_shift = 68 * block - 8
    ice_header = fetch(
        cache, f"original-{33 + block}", url("ICEFRAC"), 0, 102400, ice_size
    )
    if b"Fraction of sfc area covered by sea-ice" not in ice_header:
        raise ValueError("Unexpected original TraCE ICEFRAC variable")
    if b"Water equivalent snow depth" not in header or b"LANDFRAC" not in area:
        raise ValueError("Unexpected TraCE land fields")
    for buf, shift in ((header, offset), (area, offset + 12), (ice_header, ice_shift)):
        for coordinate, pos in ((lat, 8388), (lon, 8980)):
            grid = np.frombuffer(buf, ">d", len(coordinate), offset=pos + shift)
            if not np.allclose(grid, coordinate):
                raise ValueError("Unexpected original TraCE grid")
    land = np.frombuffer(area, ">f", 4608, offset=10176 + offset).reshape(48, 96)
    start = (3200 if not block else 2400) - bp - 50
    b = fetch(
        cache,
        f"snow-{bp}",
        url("SNOWHLND"),
        10164 + offset + start * 12 * 18484,
        1200 * 18484,
        total,
    )
    snow = original_months(b, bp)
    if np.min(snow) < 0 or np.max(snow - land) > 0.001 or np.any(snow[:, land == 0]):
        raise ValueError("Snow depth is inconsistent with model land")
    raw = fetch(
        cache,
        f"original-{bp}",
        url("ICEFRAC"),
        10164 + ice_shift + start * 12 * 18484,
        1200 * 18484,
        ice_size,
    )
    sea = original_months(raw, bp)
    if np.min(sea) < 0 or np.max(land + sea) > 1.0001 or np.any(sea[:, land == 1]):
        raise ValueError("Original TraCE ICEFRAC is inconsistent with land")
    return snow, land, sea


def run(cache, output):
    cache.mkdir(parents=True, exist_ok=True)
    axes = ice_data(cache)
    stacks = {
        (material, month): [] for material in ("sea-ice", "snow") for month in MONTHS
    }
    for bp in BANDS:
        primary, ocean = get_ice(cache, bp)
        snow, land, alternate = get_original(cache, bp, *axes)
        for month in MONTHS:
            index = slice(month - 1, None, 12)
            stacks["sea-ice", month].append(
                gridded(
                    *axes,
                    primary[index].mean(axis=0, dtype="f8"),
                    ocean[index].mean(axis=0, dtype="f8"),
                    (alternate[index].mean(axis=0, dtype="f8"), 1 - land),
                )
            )
            stacks["snow", month].append(
                gridded(*axes, snow[index].mean(axis=0, dtype="f8"), land)
            )
    for (material, month), layers in stacks.items():
        target = output / material / (MONTHS[month] + ".rgba")
        target.parent.mkdir(parents=True, exist_ok=True)
        pixels = np.stack(layers, axis=2)
        if pixels.shape != (180, 360, 4) or pixels.dtype != np.uint8:
            raise ValueError("Invalid grid layout")
        temp = target.with_suffix(".part")
        temp.write_bytes(pixels.tobytes())
        temp.replace(target)
        print(material, target.name, hashlib.sha256(pixels).hexdigest())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    run(args.cache, args.output)
