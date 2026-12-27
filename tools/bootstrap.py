"""Prepare the standalone Terra Antiqua data directory from public sources.

Usage: python tools/bootstrap.py --cache ../TerraCache --output ../Data
See docs/bootstrap.md for provenance, size estimates and optional layers.
"""

import argparse
import hashlib
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from io import BytesIO
from pathlib import Path

import requests
from PIL import Image, ImageCms, JpegImagePlugin

TOOLS = Path(__file__).resolve().parent
NOAA = "https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/60s/60s_surface_elev_gtif/"
EARTH = "https://naturalearth.s3.amazonaws.com/10m_physical/"
FIGSHARE = "https://ndownloader.figshare.com/files/"
NASA = "https://assets.science.nasa.gov/content/dam/science/esd/eo/images/bmng/bmng-base/august/"

# Stored name, HTTPS source, bytes, SHA-256 of the original file. Source
# changes require review because a changed grid can silently shift coastlines.
SOURCES = (
    (
        "etopo.tif",
        NOAA + "ETOPO_2022_v1_60s_N90W180_surface.tif",
        465969062,
        "9d27d4b8ea8e76977e2988bca667d7c8fa68b927355feffcddd6b4875a7fd08e",
    ),
    (
        "ne_10m_land.zip",
        EARTH + "ne_10m_land.zip",
        3269070,
        "e547d749445eaa0964aba76738090ec88f5e63c4585122170f98c67a7ea922dc",
    ),
    (
        "ne_10m_lakes.zip",
        EARTH + "ne_10m_lakes.zip",
        2349685,
        "0803a06f9c3cb4671d89b68c48b142aad9366ba40f665245e12a913fbc61722a",
    ),
    (
        "SLW_mosaic.zip",
        FIGSHARE + "35772398",
        96911485,
        "ba39673960f00f83cb882b700aa53b6a55b22675517736fbf79026cb488b69b4",
    ),
    (
        "RSL_mosaic.zip",
        FIGSHARE + "35778239",
        292191618,
        "a52ece87e61d9ff8eac9f1bb12bd0b3a608ea8f33d215ac6e3e91f743ecc7640",
    ),
    (
        "world.200408.3x21600x10800_geo.tif",
        NASA + "world.200408.3x21600x10800_geo.tif",
        176483200,
        "37ab2edd75b035b56bf00ef9aae1aed8b92cc3e552bbc51445e43fc306aa6bff",
    ),
    (
        "world.200408.3x21600x21600.C1_geo.tif",
        NASA + "world.200408.3x21600x21600.C1_geo.tif",
        682800418,
        "d85ce0d1bb137f2e7568b80d72d0d33ebbfe383c3e221eb6021772a51bc164d9",
    ),
)


def matches(path, size, expected):
    if not path.is_file() or path.stat().st_size != size:
        return False
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest() == expected


def download(cache, source):
    name, url, size, digest = source
    path = cache / name
    if path.exists():
        if not matches(path, size, digest):
            raise ValueError(
                f"Source mismatch at {path}. Check its version or choose a new cache."
            )
        print("Verified", name, flush=True)
        return
    tmp = cache / (name + ".download")
    print(f"Fetching {name} ({size / 1e6:.1f} MB)", flush=True)
    for attempt in range(4):
        if matches(tmp, size, digest):
            break
        offset = tmp.stat().st_size if tmp.exists() else 0
        if offset >= size:
            offset = 0
        headers = {"Accept-Encoding": "identity"}
        if offset:
            headers["Range"] = f"bytes={offset}-"
        try:
            with requests.get(
                url, headers=headers, stream=True, timeout=(20, 120)
            ) as response:
                response.raise_for_status()
                if response.status_code == 206:
                    if (
                        response.headers.get("Content-Range")
                        != f"bytes {offset}-{size - 1}/{size}"
                    ):
                        raise ValueError(f"Unexpected partial response for {name}")
                elif response.status_code == 200:
                    offset = 0
                else:
                    raise ValueError(
                        f"Unexpected response for {name}: {response.status_code}"
                    )
                with tmp.open("ab" if offset else "wb") as target:
                    for chunk in response.iter_content(1024 * 1024):
                        target.write(chunk)
                        if target.tell() > size:
                            raise ValueError(f"Unexpected file length for {name}")
        except requests.RequestException:
            if attempt == 3:
                raise
            time.sleep(2**attempt)
            continue
        if tmp.stat().st_size == size:
            break
    if not matches(tmp, size, digest):
        raise ValueError(
            f"Failed to verify {name}. Check the source release and try a fresh cache."
        )
    tmp.replace(path)
    print("Verified", name, flush=True)


def run_tool(name, *args):
    print(f"Building with {name} {args[-1]}", flush=True)
    subprocess.run(
        [sys.executable, "-u", str(TOOLS / name), *map(str, args)], check=True
    )


def verify(output, base_only, mountains):
    raw = {
        "earth.i16": 14400 * 7200 * 2,
        "earth.u8": 14400 * 7200,
        "changes.u8": 10797 * 5400,
        "rsl.i16": 1800 * 901 * 4 * 2,
    }
    jpg = {"natural.jpg": (16384, 8192), "mediterranean.jpg": (8160, 6720)}
    if not base_only:
        raw["etna2.i16"] = 4320 * 4320 * 2
        raw["etna2.rgba"] = 4320 * 4320 * 4
        jpg["etna2.jpg"] = (7200, 7200)
    if mountains:
        raw["olympus.i16"] = raw["santorini.i16"] = 3600 * 3600 * 2
    for filename, length in raw.items():
        if (output / filename).stat().st_size != length:
            raise ValueError(f"Unexpected byte count for {filename}")
    Image.MAX_IMAGE_PIXELS = 200_000_000
    for filename, shape in jpg.items():
        with Image.open(output / filename) as im:
            if (
                im.format != "JPEG"
                or im.size != shape
                or im.mode != "RGB"
                or JpegImagePlugin.get_sampling(im) != 0
            ):
                raise ValueError(f"Unexpected RGB texture format for {filename}")
            icc = ImageCms.ImageCmsProfile(BytesIO(im.info["icc_profile"]))
            if "srgb" not in ImageCms.getProfileName(icc).lower():
                raise ValueError(f"Expected an sRGB texture for {filename}")
            im.load()
    print(f"Verified {len(raw)} grids and {len(jpg)} textures in {output}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--cache", type=Path, help="Seed or reuse a separate raw source cache"
    )
    parser.add_argument(
        "--output", type=Path, required=True, help="The application's Data directory"
    )
    parser.add_argument(
        "--base-only", action="store_true", help="Skip the extended Etna scene"
    )
    parser.add_argument(
        "--mountains",
        action="store_true",
        help="Also build Olympus and Santorini elevations",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify existing outputs without downloading or building",
    )
    args = parser.parse_args()
    output = args.output.expanduser().resolve()
    if args.check:
        verify(output, args.base_only, args.mountains)
        return
    if not args.cache:
        parser.error("Specify --cache to store the downloaded datasets")
    cache = args.cache.expanduser().resolve()
    if cache == output:
        parser.error("Choose different cache and output directories")
    if not __debug__ or os.environ.get("PYTHONOPTIMIZE"):
        parser.error("Use Python without optimization so source checks stay enabled")
    for path in (cache, output):
        path.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=3) as pool:
        list(pool.map(lambda item: download(cache, item), SOURCES))
    actions = ["world", "model"]
    if args.mountains:
        actions.append("mountains")
    for action in actions:
        run_tool(
            "terrain.py",
            "--source",
            cache,
            "--cache",
            cache,
            "--output",
            output,
            "--only",
            action,
        )
    textures = ["natural", "mediterranean"]
    if not args.base_only:
        textures.append("etna2")
    run_tool("natural.py", "--cache", cache, "--output", output, *textures)
    verify(output, args.base_only, args.mountains)


if __name__ == "__main__":
    main()
