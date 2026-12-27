"""Build bilingual physical-feature label anchors from Natural Earth 1:10m."""

import argparse
import hashlib
import math
import re
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np
import pyogrio
import shapely

# Zero-based records below are specific to the pinned shapefiles.
FILES = {
    "marine": (
        "geography_marine_polys",
        "a2d3395904c41e718e02c3ec5bc988712164c524c236fad32d95d282ca303b2a",
    ),
    "point": (
        "geography_regions_points",
        "2cf54b21fc684f0f7023886379c7ae9c5c716d8bd4c3ead19050f3a7f53e4f7d",
    ),
    "region": (
        "geography_regions_polys",
        "cb7b9db200284ed1551f20eacc7f3333e9b5f311c19f7cb2670694529f688682",
    ),
    "lake": (
        "lakes",
        "0803a06f9c3cb4671d89b68c48b142aad9366ba40f665245e12a913fbc61722a",
    ),
    "river": (
        "rivers_lake_centerlines",
        "ded71b01870855ccfe19b51f2ec14c9bb48fae23c0e9f3c11974d426433b5c38",
    ),
    "land": (
        "land",
        "e547d749445eaa0964aba76738090ec88f5e63c4585122170f98c67a7ea922dc",
    ),
}
HEADER = "category\tlon\tlat\trank\tenglish\tchinese\tkind"
GROUPS = [
    "ocean|sea",
    "gulf|bay|strait|sound|channel|lagoon|fjord|inlet|estuary",
    "lake|alkaline lake",
    "river|waterfall|seasonal river",
    "island|island group",
    "peninsula|cape|coast|isthmus|subcontinent",
    "mountains",
    "plateau|plain|lowland|foothills|shield",
    "valley|basin|depression|gorge|corridor",
    "desert|tundra|delta|wetlands|reef|steppe|salt pan|natural region",
]
CATEGORY = {kind: i for i, kinds in enumerate(GROUPS) for kind in kinds.split("|")}
TYPES = {"range/mtn": "mountains", "river (intermittent)": "seasonal river"}

# Reject engineered lakes and mixed, doubtful or temporally misleading shapes.
# Some large, independently natural lakes with regulated outlets are retained.
OMIT_LAKES = {
    47,
    78,
    114,
    154,
    160,
    161,
    303,
    304,
    305,
    319,
    461,
    462,
    463,
    488,
    518,
    519,
    520,
    591,
    597,
    643,
    649,
    682,
    700,
    715,
    757,
    786,
    985,
    1032,
    1280,
    1288,
    1296,
    1299,
    1305,
    1318,
    1319,
    1343,
    1344,
    1347,
    1348,
}
# Avoid political areas, cultural regions, unsupported name matches and
# regional aggregates that duplicate more specific geographic features.
OMIT_REGIONS = {
    300,
    326,
    348,
    349,
    350,
    351,
    566,
    598,
    699,
    734,
    895,
    906,
    911,
    913,
    948,
    949,
    973,
    992,
    993,
    1014,
    1021,
    1022,
    1024,
    1025,
    1026,
    1041,
    1042,
}
REGION_KIND = {
    72: "island group",
    83: "salt pan",
    84: "salt pan",
    85: "mountains",
    159: "peninsula",
    320: "salt pan",
    340: "mountains",
    360: "peninsula",
    363: "natural region",
    483: "mountains",
    504: "corridor",
    518: "island group",
    519: "peninsula",
    522: "peninsula",
    639: "foothills",
    644: "depression",
    645: "wetlands",
    681: "depression",
    682: "natural region",
    683: "steppe",
    701: "natural region",
    705: "peninsula",
    706: "natural region",
    709: "shield",
    710: "shield",
    720: "steppe",
    725: "subcontinent",
    732: "peninsula",
    736: "natural region",
    851: "peninsula",
    885: "reef",
}
# Use a supplied variant for records with a misleading translated field.
RAW_REGION = {281, 347, 487, 583, 618, 727, 924}
ARTIFICIAL = re.compile(
    r"\b(?:reservoir|dam|canal|kanal|csatorna|presa|res)\b", re.IGNORECASE
)
# Cartographic priorities, not statements of ancient importance.
GLOBAL = {
    "Andes",
    "Himalayas",
    "Sahara",
    "Rocky Mountains",
    "Gobi Desert",
    "Greenland",
    "Tibetan Plateau",
    "Amazon basin",
    "Mediterranean Sea",
}
MAJOR = {
    "Nile",
    "Amazon",
    "Yangtze",
    "Congo",
    "Mississippi",
    "Ganges",
    "Indus",
    "Danube",
    "Yellow River",
    "Mekong",
    "Volga",
    "Paraná River",
    "Brahmaputra",
    "Euphrates",
    "Tigris",
    "Niger",
    "Irtysh",
    "Lena",
    "Ob",
    "Mackenzie",
    "Yenisei",
    "Yenisey",
    "Zambezi",
    "Yukon",
    "Missouri",
    "Amur",
}
REGIONAL = {
    "Lake Chad",
    "Aegean Sea",
    "Adriatic Sea",
    "Ionian Sea",
    "Nile Delta",
    "Taurus Mountains",
    "Crete",
    "Cyprus",
    "Peloponnese",
    "Anatolia",
    "Negev",
    "Sicily",
    "Sea of Marmara",
    "Dead Sea",
    "Lake Titicaca",
    "Sea of Galilee",
    "Lake Taupo",
    "Aral Sea",
    "Cape of Good Hope",
    "Tiber",
}


def load(folder, key):
    basename, checksum = FILES[key]
    path = folder / f"ne_10m_{basename}.zip"
    if hashlib.sha256(path.read_bytes()).hexdigest() != checksum:
        raise ValueError(f"Unexpected archive version: {path}")
    ds, ids, binary, columns = pyogrio.raw.read(str(path), return_fids=True)
    if ds["crs"] != "EPSG:4326" or not np.array_equal(ids, np.arange(len(ids))):
        raise ValueError(f"Unexpected projection or record numbering: {path}")
    fields = [name.lower() for name in ds["fields"]]
    for i, g in enumerate(shapely.from_wkb(binary)):
        if not g.is_empty:
            yield (
                i,
                g if g.is_valid else shapely.make_valid(g),
                dict(zip(fields, (col[i] for col in columns))),
            )


def describe(key, i, row):
    kind = row["featurecla"].lower()
    raw = row["name"] or ""
    en = row["name_en"] or raw
    zh = row["name_zh"] or ""
    if not en:
        return
    if key == "marine":
        if kind == "river" or i in (31, 257, 259, 288, 289, 290):
            return
        if en == "Caspian Sea":
            kind = "lake"
        elif en.startswith("Lake "):
            kind = "lagoon"
        elif i in (85, 203):
            kind = "estuary"
        elif i == 210:
            kind = "strait"
    elif key == "region":
        if i in OMIT_REGIONS:
            return
        kind = REGION_KIND.get(i, kind)
        if kind == "pen/cape":
            kind = "cape" if re.search("Cape |Promontory| Point", en) else "peninsula"
        if i in RAW_REGION:
            en = raw.title() if raw.isupper() else raw
        if i in (287, 936, 937):
            zh = ""
        if i == 241:
            en = en.title()
        if kind == "island group" and (
            en.endswith(" Island")
            or i in {919, 979, 986, 988, 989, 990, 1018, 1019}
            or 955 <= i <= 971
        ):
            kind = "island"
    elif key == "lake":
        if i in OMIT_LAKES or kind == "reservoir" or row["dam_name"] or row["year"] > 0:
            return
        if re.search(r"\bLake\b", raw) and raw.isascii():
            en = raw
        if i == 483:
            en = "Lake Titicaca"
        if i == 1346:
            # Remove the modern directional qualifier in both languages.
            en = en.removeprefix("South ")
            zh = zh[1:] if zh and len(zh) == 3 else ""
        if en.endswith(" Bay"):
            kind = "bay"
        elif en.endswith(" Lagoon"):
            kind = "lagoon"
        elif en.endswith(" Channel"):
            kind = "channel"
    elif key == "river":
        if i in {921, 985}:
            return
        if i == 302:
            en = raw
        if i == 1061:
            zh = ""
        if i in (696, 720):
            en = "Yellow River"
    kind = TYPES.get(kind, kind)
    if kind not in CATEGORY or ARTIFICIAL.search(en + " " + raw):
        return
    en = " ".join(en.split())
    en = en[:1].upper() + en[1:]
    zh = " ".join(zh.split()) or en
    return kind, en, zh


def priority(key, kind, en, scale, size):
    if kind == "ocean" or en in GLOBAL:
        return 0
    if key == "river":
        if en in MAJOR and size > 360:
            return 1
        if size >= 600 or (size >= 250 and scale <= 3) or en in REGIONAL:
            return 2
        return 3 if size >= 170 and scale <= 7 else 4
    if en in REGIONAL:
        return 2
    if key == "lake":
        if size >= 190 and scale <= 1:
            return 1
        if size >= 95 and scale <= 4:
            return 2
        return 3 if size >= 32 and scale <= 6 else 4
    if key == "point":
        return 3 if scale <= 4 else 4
    if scale <= 1:
        return 1
    if scale <= 3:
        return 2
    return 3 if scale <= 5 else 4


def area_anchor(g, kind, land):
    # Some geographic label polygons include extensive open water. Choose
    # an interior point on the appropriate side of the reference coast.
    polys = [p for p in shapely.get_parts(g) if p.geom_type == "Polygon" and p.area > 0]
    if not polys:
        return None
    p = max(polys, key=lambda a: a.area)
    x0, y0, x1, y1 = p.bounds
    center = p.centroid
    xs = np.linspace(x0, x1, 20)[1:-1]
    ys = np.linspace(y0, y1, 20)[1:-1]
    grid = shapely.points(np.vstack([a.ravel() for a in np.meshgrid(xs, ys)]).T)
    options = np.concatenate(([center, p.representative_point()], grid))
    shapely.prepare(p)
    inside = options[shapely.contains(p, options)]
    if not len(inside):
        return None
    category = CATEGORY[kind]
    if category in (0, 1, 4, 5, 6, 7, 8, 9) and kind not in {
        "reef",
        "island group",
        "coast",
        "lagoon",
        "estuary",
    }:
        dry = np.zeros(len(inside), dtype=bool)
        for index in land.query(p):
            dry |= shapely.contains(land.geometries[index], inside)
            if dry.all():
                break
        valid = inside[dry if category >= 4 else ~dry]
        if len(valid):
            inside = valid
        elif kind == "island":
            # Very small islands can be absent from the land reference.
            inside = inside[:2]
    # Prefer an interior position reasonably close to the polygon centre.
    return inside[np.argmin(shapely.distance(inside, center))]


def river_labels(g, water):
    for line in shapely.get_parts(shapely.line_merge(g)):
        if line.geom_type != "LineString":
            continue
        xy = np.asarray(line.coords)
        dx, dy = np.diff(xy, axis=0).T
        total = np.cumsum(np.hypot(dx * np.cos(np.deg2rad(xy[1:, 1])), dy) * 111.2)
        size = total[-1]
        if size < 15:
            continue
        # Use actual line vertices. Avoid reference lake and reservoir water.
        span = np.r_[0, total]
        keep = np.ones(len(xy), dtype=bool)
        keep[water.query(shapely.points(xy), predicate="intersects")[0]] = False
        if len(xy) > 3:
            keep[[0, -1]] = False
        if not keep.any():
            continue
        n = min(10, max(1, round(size / 850)))
        for target in (np.arange(n) + 0.5) * size / n:
            index = np.argmin(np.where(keep, np.abs(span - target), np.inf))
            yield shapely.Point(xy[index]), size


def distance(a, b):
    x, y = a
    u, v = b
    d = abs(u - x)
    return 111.2 * math.hypot(
        min(d, 360 - d) * math.cos(math.radians((v + y) / 2)), v - y
    )


def produce(folder, land_folder):
    land = shapely.STRtree(
        [
            poly
            for _, geom, _ in load(land_folder, "land")
            for poly in shapely.get_parts(geom)
            if poly.area > 0
        ]
    )
    shapely.prepare(land.geometries)
    lakes = list(load(folder, "lake"))
    water = shapely.STRtree([g for _, g, _ in lakes])
    rows = []
    for key in ("marine", "point", "region", "lake", "river"):
        for i, g, row in lakes if key == "lake" else load(folder, key):
            info = describe(key, i, row)
            if info is None:
                continue
            kind, en, zh = info
            if key == "river":
                positions = river_labels(g, water)
            else:
                pt = g if key == "point" else area_anchor(g, kind, land)
                if pt is None:
                    continue
                size = 111.2 * math.sqrt(g.area * math.cos(math.radians(pt.y)))
                positions = [(pt, size)]
            for pt, size in positions:
                if not g.covers(pt):
                    raise ValueError(f"Anchor outside source geometry for {en}")
                rank = priority(key, kind, en, int(row["scalerank"]), size)
                rows.append((rank, -size, CATEGORY[kind], en, zh, kind, pt.x, pt.y))
    seen = defaultdict(list)
    taken = set()
    staged = []
    for rank, _, category, en, zh, kind, x, y in sorted(rows):
        previous = seen[(category, en.casefold())]
        if previous and min(distance((x, y), p) for p in previous) < (
            520 if kind in {"river", "seasonal river"} else 230
        ):
            continue
        if (round(x, 6), round(y, 6)) in taken:
            continue
        taken.add((round(x, 6), round(y, 6)))
        if previous and rank == 1 and category == 3:
            rank = 2
        previous.append((x, y))
        # Retain enough significant digits for exact source vertices.
        staged.append(
            (rank, f"{category}\t{x:.17g}\t{y:.17g}\t{rank}\t{en}\t{zh}\t{kind}")
        )
    for _, label in sorted(staged, key=lambda k: k[0]):
        yield label


def check(text):
    header, *lines = text.splitlines()
    if len(lines) != 3121:
        raise ValueError(f"Unexpected label count: {len(lines)}")
    if header != HEADER:
        raise ValueError("Unexpected place name schema")
    categories = Counter()
    ranks = Counter()
    names = set()
    fallback = 0
    for row in lines:
        cat, x, y, rank, en, zh, kind = row.split("\t")
        if (
            CATEGORY[kind] != int(cat)
            or not -180 <= float(x) <= 180
            or not -90 <= float(y) <= 90
        ):
            raise ValueError(f"Invalid position or category for {en}")
        if not en or not zh or ARTIFICIAL.search(en):
            raise ValueError(f"Unscreened name: {en}")
        names.add(en)
        categories[int(cat)] += 1
        ranks[int(rank)] += 1
        fallback += en == zh
    if set(categories) != set(range(10)) or set(ranks) != set(range(5)):
        raise ValueError("Missing category or priority")
    if names.intersection(
        {
            "Null Island",
            "Lake Nasser",
            "Lake Havasu",
            "Lake Dunstan",
            "Salton Sea",
            "IJsselmeer",
        }
    ):
        raise ValueError("Artificial feature was retained")
    required = {
        "Nile",
        "Lake Victoria",
        "Mediterranean Sea",
        "Andes",
        "Yellow River",
        "Aegean Sea",
        "Dead Sea",
        "Nile Delta",
        "Casiquiare",
        "Himalayas",
        "Aral Sea",
        "Lake Titicaca",
        "Pacific Ocean",
    }
    if required - names:
        raise ValueError(f"Missing geographic names: {required - names}")
    print(
        len(lines),
        "anchors,",
        len(names),
        "distinct English names,",
        fallback,
        "same-language labels",
    )
    print("By category", sorted(categories.items()))
    print("By priority", sorted(ranks.items()))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "--source", type=Path, help="Directory with five Natural Earth 1:10m zip files"
    )
    p.add_argument("--land", type=Path, help="Directory containing ne_10m_land.zip")
    p.add_argument("--output", type=Path, required=True, help="TSV file path")
    p.add_argument("--check", action="store_true")
    args = p.parse_args()
    if args.check:
        check(args.output.read_text("utf-8"))
        return
    if args.source is None:
        p.error("--source is required to build the inventory")
    data = "\n".join([HEADER, *produce(args.source, args.land or args.source)]) + "\n"
    check(data)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data.encode("utf-8"))


if __name__ == "__main__":
    main()
