"""Build historical vegetation textures from the published Beyer and Zanon datasets."""

from __future__ import annotations

import argparse
import time
import zipfile
import zlib
from hashlib import sha256
from pathlib import Path

import numpy as np
import requests
from netCDF4 import Dataset

BEYER = "https://ndownloader.figshare.com/files/22659026"
ZANON = (
    "https://store.pangaea.de/Publications/Zanon-etal_2018/Forest-cover-pollen_maps.zip"
)
ARCHIVE_SIZE = 1_333_236_636
START = 1_010_718_423
STOP = 1_020_543_774  # Exclusive byte offset in LateQuaternary_Environment.nc
BYTES_SHA = "d4fbc62030fc09cd15ab95b411f082d0fa354c810e5dab44ac9d726e27583da3"
FOREST_SHA = "b7928ed2c92220080e1f17f213b0ba7f48f49ee311a0747d9f349bcbf9fd0c23"
AGES = (3000, 2000, 1000)
VARIABLES = ("biome", "lai", "npp")
# SHA-256 of the three slices after the native NetCDF reader decodes them.
DECODED = {
    "biome": "db0491d5645c6b423403f17776550505174129b0ccda315aa1c545e1f4f13c2d",
    "lai": "d23b9aaa6196fc888fa66bda34c22d80534d04ea4cc7b046c4738db148224a5f",
    "npp": "444c004c7594e3d6280792f7b3148aae50db500e6066389d7266038bce046121",
}


def fetch(path, url, size, digest, partial=False):
    """Cache verified input bytes. Never substitute an entire file for a range."""
    if path.is_file() and path.stat().st_size == size:
        data = path.read_bytes()
        if sha256(data).hexdigest() == digest:
            return data
    headers = {"Accept-Encoding": "identity"}
    if partial:
        headers["Range"] = f"bytes={START}-{STOP - 1}"
    for attempt in range(3):
        try:
            with requests.get(
                url, headers=headers, stream=True, timeout=(15, 100)
            ) as response:
                response.raise_for_status()
                if partial and (
                    response.status_code != 206
                    or response.headers.get("Content-Range")
                    != f"bytes {START}-{STOP - 1}/{ARCHIVE_SIZE}"
                ):
                    raise ValueError(
                        "Figshare did not serve the requested range. Use --beyer with the full file."
                    )
                data = response.content
            if len(data) != size or sha256(data).hexdigest() != digest:
                raise ValueError(f"Unexpected size or SHA-256 for {path.name}")
            path.write_bytes(data)
            return data
        except requests.RequestException:
            if attempt == 2:
                raise
            time.sleep(2**attempt)


def read_range(cache):
    """Read only the verified chunks for Figshare file 22659026."""
    data = fetch(
        cache / "22659026-vegetation.bin", BEYER, STOP - START, BYTES_SHA, partial=True
    )
    # The final time block of each field is stored as nine consecutive HDF5
    # chunks, ordered south to north and west to east. Reverse DEFLATE and
    # the byte shuffle. A different archive layout fails the checksum above.
    for offset in (0, 8_633_366, 4_275_878):
        result = np.empty((3, 300, 720), dtype="<f4")
        for y in range(0, 300, 100):
            for x in range(0, 720, 240):
                decoder = zlib.decompressobj()
                raw = decoder.decompress(memoryview(data)[offset:])
                if not decoder.eof or len(raw) != 24 * 100 * 240 * 4:
                    raise ValueError("Unexpected source chunk")
                offset = len(data) - len(decoder.unused_data)
                shuffled = np.frombuffer(raw, dtype="u1").reshape(4, -1)
                field = shuffled.T.copy().view("<f4").reshape(24, 100, 240)
                # Global time indices 68, 69 and 70 are 20, 21 and 22 in this block.
                result[:, y : y + 100, x : x + 240] = field[20:23]
        yield result


def read_full(filename):
    """Independent path for a complete, locally downloaded source file."""
    with Dataset(filename) as ds:
        ds.set_auto_maskandscale(False)
        if not np.array_equal(ds["time"][68:71], -np.array(AGES)):
            raise ValueError("Unexpected source ages")
        if not np.array_equal(
            ds["longitude"][:], np.arange(-179.75, 180, 0.5)
        ) or not np.array_equal(ds["latitude"][:], np.arange(-59.75, 90, 0.5)):
            raise ValueError("Unexpected global coordinates")
        for key in VARIABLES:
            yield np.asarray(ds[key][68:71], dtype="<f4")


def read_forests(cache):
    archive = cache / "Forest-cover-pollen_maps.zip"
    fetch(archive, ZANON, 45_833_169, FOREST_SHA)
    with zipfile.ZipFile(archive) as source:
        for age in range(1500, 3001, 250):
            name = f"Zanon_et_al_2018_maps/forest_cover/forest_cover_{age}.grd"
            with Dataset("forest.grd", memory=source.read(name)) as ds:
                ds.set_auto_maskandscale(False)
                if (
                    ds.node_offset != 1
                    or ds["z"].dimensions != ("lat", "lon")
                    or not np.allclose(
                        ds["lon"][:], -11 + (np.arange(648) + 0.5) / 12, rtol=0
                    )
                    or not np.allclose(
                        ds["lat"][:], 29 + (np.arange(510) + 0.5) / 12, rtol=0
                    )
                ):
                    raise ValueError(f"Unexpected grid for {name}")
                yield age, ds["z"][:]


def pack_biome(biome, leaf, production):
    if not np.array_equal(np.isfinite(leaf), np.isfinite(biome)) or not np.array_equal(
        np.isfinite(production), np.isfinite(biome)
    ):
        raise ValueError("The three masks disagree")
    known = np.isfinite(biome)
    if not np.isin(biome[known], np.arange(29)).all():
        raise ValueError("Unexpected biome classes")
    valid = known & (biome > 0)
    rgba = np.zeros((360, 720, 4), dtype=np.uint8)
    target = rgba[:300][::-1]
    target[valid, 0] = biome[valid].astype(np.uint8)
    for channel, values, top in [(1, leaf, 600), (2, production, 2500)]:
        if np.min(values[valid]) < 0 or np.max(values[valid]) > top:
            raise ValueError("Vegetation variable out of range")
        target[valid, channel] = np.rint(
            values[valid].astype(float) * 255 / top
        ).astype(np.uint8)
    target[valid, 3] = 255
    return rgba


def pack_forest(values):
    if values.shape != (510, 648):
        raise ValueError("Unexpected European grid shape")
    valid = np.isfinite(values)
    if np.min(values[valid]) < 0 or np.max(values[valid]) > 100:
        raise ValueError("Unexpected European forest percentage")
    result = np.full(values.shape, 255, dtype=np.uint8)
    result[valid] = np.rint(values[valid].astype(float) * 254 / 100).astype(np.uint8)
    return result[::-1].copy()


def extend_coasts(rgba):
    """Copy colour only, within two source cells, wrapping longitude."""
    height, width = rgba.shape[:2]
    result = rgba.copy()
    # Read donors exclusively from the original mask. Ties go north, then west.
    steps = sorted(
        (dy * dy + dx * dx, dy, dx)
        for dy in range(-2, 3)
        for dx in range(-2, 3)
        if 0 < dy * dy + dx * dx <= 4
    )
    y, x = np.nonzero(rgba[..., 3] == 0)
    for _, dy, dx in steps:
        donor_y = y + dy
        donor_x = (x + dx) % width
        keep = (donor_y >= 0) & (donor_y < height)
        keep[keep] &= rgba[donor_y[keep], donor_x[keep], 3] == 255
        result[y[keep], x[keep], :3] = rgba[donor_y[keep], donor_x[keep], :3]
        y, x = y[~keep], x[~keep]
    return result


def write_texture(path, image, count):
    payload = image.tobytes(order="C")
    path.write_bytes(payload)
    print(
        f"{path.name:18} {count:6} valid cells   SHA-256 {sha256(payload).hexdigest()}"
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument(
        "--output", type=Path, required=True, help="Target vegetation directory"
    )
    parser.add_argument(
        "--beyer",
        type=Path,
        help="Read a complete LateQuaternary_Environment.nc with NetCDF4 instead of using HTTP ranges",
    )
    args = parser.parse_args()
    for folder in (args.cache, args.output):
        folder.mkdir(parents=True, exist_ok=True)
    fields = tuple(read_full(args.beyer) if args.beyer else read_range(args.cache))
    for key, values in zip(VARIABLES, fields):
        if sha256(values.tobytes()).hexdigest() != DECODED[key]:
            raise ValueError(f"Source verification failed for {key}")
    for i, age in enumerate(AGES):
        rgba = pack_biome(*(field[i] for field in fields))
        padded = extend_coasts(rgba)
        valid = rgba[..., 3] == 255
        if not np.array_equal(padded[valid], rgba[valid]) or not np.array_equal(
            padded[..., 3], rgba[..., 3]
        ):
            raise ValueError("Coastal padding changed the source support")
        write_texture(args.output / f"biome-{age}.rgba", padded, valid.sum())
    for age, values in read_forests(args.cache):
        forest = pack_forest(values)
        write_texture(args.output / f"forest-{age}.u8", forest, (forest != 255).sum())


if __name__ == "__main__":
    main()
