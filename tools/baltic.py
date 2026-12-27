"""Build 15 Stockholm and Lake Malaren water masks from the SGU shoreline model."""

import argparse
import hashlib
import json
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
import requests
from rasterio.features import rasterize
from rasterio.transform import from_bounds

API = (
    "https://api.sgu.se/oppnadata/strandforskjutningsmodell/ogc/features/v1/collections"
)
AGES = range(1500, 2901, 100)
BOUNDS = (14.5, 58.0, 19.5, 60.5)
WIDTH, HEIGHT = 3600, 3600
TRANSFORM = from_bounds(*BOUNDS, WIDTH, HEIGHT)
# The feature collection includes a variable response timestamp. Pin the
# resulting cell classes instead. See docs/baltic.md for the conversion.
DIGESTS = {
    1500: "d68042ed9e9e5781ac27b9f13b4a6e76f6ada936bd00b76daf9ae6c97760aad4",
    1600: "7799ff4537e1094a6adf69de18af01195dfd31f178edbbcdd7876d13d7da81d6",
    1700: "2e64876dd88e0dd9994e59594a9de381971878bcb6f670ad7fb1476b17b516c6",
    1800: "a88efce4de48d70b0a1091ee83f72360b8fe2a82f15e7218999abe9367b801c7",
    1900: "9ffadce36d437174ad5af7c477441634e5415a992edc3e8934db7c510ea1e1a0",
    2000: "da7ee7292879edc51b1940395351fa7c5f53976514d9f06e97be553764b36ac6",
    2100: "56172521b7169a7d7d179a5f67794fb3dee70e4bf1fc00cc3ff2d4e9fe135a04",
    2200: "2364ebd3d6d5c42e415561f8786a6d6e1681afbce3d7a1b4f0da189120c70211",
    2300: "395890364f4e5f676cc634706c592410b883c482d75263e392592775e467f66f",
    2400: "3760e8923f38215c8cec70db1a07184022f3963723ac5ca014ddcbfc7263f085",
    2500: "2eea3425e12daf711c233718e5a826df086b3272bea143d91960f90c3a105df1",
    2600: "9898c8e55d26076847d4fd4702b73627ff8f789d131a4ac23db677d94a384330",
    2700: "eb7eebeaccab8d41b463b492bbec1559beaf2c3ecbc1dfe1131d0e852f87192e",
    2800: "777ac6a2517d2bfe4b02dba0a1fc05a57deca1bf1d592e5b2cd7a45ace8c434a",
    2900: "436ff16e0174d2f20dbe6a36c220118d1d0764645711d335f0e77b8006ee039c",
}


def read_features(payload, age):
    data = json.loads(payload)
    features = data["features"]
    if (
        data["type"] != "FeatureCollection"
        or not features
        or len(features) != data["numberMatched"]
        or len(features) != data["numberReturned"]
        or any(link["rel"] == "next" for link in data["links"])
    ):
        raise ValueError(f"Expected a complete single response for {age} BP")
    ids = set()
    shapes = {1: [], 4: []}
    for feature in features:
        props = feature["properties"]
        geometry = feature["geometry"]
        if (
            props["bp"] != str(age)
            or props["year"] != 1950 - age
            or props["code"] not in shapes
            or feature["id"] in ids
            or geometry["type"] not in ("Polygon", "MultiPolygon")
        ):
            raise ValueError(f"Unexpected source record at {age} BP")
        ids.add(feature["id"])
        shapes[props["code"]].append(geometry)
    if not all(shapes.values()):
        raise ValueError(f"Missing water class at {age} BP")
    return shapes


def fetch(cache, age):
    path = cache / f"baltic-{age}.json"
    if path.is_file():
        return read_features(path.read_bytes(), age)
    collection = "bp1000-1900" if age < 2000 else "bp2000-2900"
    # The service ignores bare bp=... parameters. Use an explicit CQL2
    # expression on the string field bp and check every returned age.
    query = {
        "bbox": ",".join(f"{v:g}" for v in BOUNDS),
        "limit": 10000,
        "filter": f"bp='{age}'",
        "filter-lang": "cql2-text",
    }
    for attempt in range(4):
        try:
            r = requests.get(
                f"{API}/{collection}/items", params=query, timeout=(25, 150)
            )
            r.raise_for_status()
            shapes = read_features(r.content, age)
            tmp = path.with_suffix(".download")
            tmp.write_bytes(r.content)
            tmp.replace(path)
            return shapes
        except (requests.RequestException, json.JSONDecodeError):
            if attempt == 3:
                raise
            time.sleep(2**attempt)


def paint(polygons):
    return rasterize(
        ((polygon, 1) for polygon in polygons),
        out_shape=(HEIGHT, WIDTH),
        transform=TRANSFORM,
        all_touched=False,
        fill=0,
        dtype="uint8",
    ).view(bool)


def verify(grid, age):
    if grid.shape != (HEIGHT, WIDTH) or grid.dtype != np.uint8:
        raise ValueError(f"Incorrect shape or sample type at {age} BP")
    counts = np.bincount(grid.ravel(), minlength=3)
    if len(counts) != 3 or not counts.all():
        raise ValueError(f"Unexpected water classes at {age} BP")
    # Test one open Baltic location and one inland location.
    for lon, lat, expected in [(18.91, 58.9, 1), (16.5, 60.0, 0)]:
        x = int((lon - BOUNDS[0]) * 720)
        y = int((BOUNDS[3] - lat) * 1440)
        if grid[y, x] != expected:
            raise ValueError(f"Unexpected class at {lon} E, {lat} N, {age} BP")
    digest = hashlib.sha256(grid).hexdigest()
    if digest != DIGESTS[age]:
        raise ValueError(
            f"Grid changed at {age} BP. Verify the source release and rasterisation."
        )
    print(age, "BP", *counts, digest, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--cache", type=Path)
    parser.add_argument("--workers", type=int, default=2, choices=range(1, 5))
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if args.check:
        for age in AGES:
            data = np.fromfile(args.output / f"{age}.u8", dtype="u1")
            verify(data.reshape(HEIGHT, WIDTH), age)
        return
    if not args.cache or args.cache.resolve() == args.output.resolve():
        parser.error("Use --cache with a separate cache directory")
    for folder in (args.output, args.cache):
        folder.mkdir(parents=True, exist_ok=True)

    def build(age):
        shapes = fetch(args.cache, age)
        sea = paint(shapes[1])
        lakes = paint(shapes[4])
        # The SGU marine polygons take priority where both describe water.
        grid = np.zeros((HEIGHT, WIDTH), dtype="u1")
        grid[lakes] = 2
        grid[sea] = 1
        print(
            age,
            "features",
            len(shapes[1]),
            len(shapes[4]),
            "overlap",
            np.count_nonzero(sea & lakes),
            flush=True,
        )
        verify(grid, age)
        tmp = args.output / f"{age}.working"
        grid.tofile(tmp)
        tmp.replace(args.output / f"{age}.u8")

    with ThreadPoolExecutor(args.workers) as pool:
        list(pool.map(build, AGES))


if __name__ == "__main__":
    main()
