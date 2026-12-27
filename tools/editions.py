"""Build, compare and switch local Terra Antiqua research editions offline."""

import argparse
import collections
import hashlib
import itertools
import json
import math
import os
import re
import shutil
import stat
import struct
import tempfile
import unicodedata
from pathlib import Path
from urllib.parse import urlsplit

MANIFEST = "manifest.json"
SCHEMA = "terra-antiqua-research-1"
OBJECTS = "id category lon lat en zh region aliases source"
NAMES = "object_id original transliteration language context from_year to_year kind source url note"
LAKES = "id from to level w s e n cols rows filename"
CHANNELS = "system from to status width_m points"
MASKS = "system from to w s e n cols rows file ids"
SEASONAL_GRIDS = {
    f"{field}-{month}.rgba"
    for field in ("ice", "snow")
    for month in ("march", "september")
}
CLIMATE_EXTENSION = {
    **{
        f"{field}-{month}.rgba": 360 * 180 * 4
        for field in ("snow-light", "near-ice")
        for month in ("march", "september")
    },
    "marine-gap.u8": 360 * 180,
    "shelf-support.u8": 1440 * 120,
}
DRAINAGE = {
    "drainage-lines.tsv": "row start end",
    "drainage-links.tsv": (
        "upstream downstream kind lon lat from to basis "
        "up_row up_vertex down_row down_vertex"
    ),
}
MARINE_PAIRS = {
    "seabed.tsv": "seabed-shapes.tsv",
    "plates.tsv": "plate-shapes.tsv",
}
MARINE_OBJECTS = "id class lon lat name aliases source url"
MARINE_SHAPES = "id kind path"
BOUNDARIES = {
    "dextral transform",
    "collision zone",
    "subduction zone",
    "extension zone",
    "sinistral transform",
    "spreading center",
    "inferred",
    "conflicting",
}
CORE = {
    "objects.tsv",
    "objects.bin",
    "objects-labels.tsv",
    "river-network.tsv",
    "river-ids.tsv",
}
HEADERS = {
    **DRAINAGE,
    **{key: MARINE_OBJECTS for key in MARINE_PAIRS},
    **{key: MARINE_SHAPES for key in MARINE_PAIRS.values()},
    "index-names.tsv": "id role form zh source url",
    "ice-notes.tsv": "id en zh",
    "lake-suggestions.tsv": "id lon lat coarse near",
    "surface-modes.tsv": "id from to mode feature source url",
    "estuaries.tsv": "id from to w s e n cols rows file",
    "harbour-stages.tsv": LAKES,
    "ports.tsv": "id lon lat start end en zh region aliases precision period period_zh text text_zh targets source url",
    "objects.tsv": OBJECTS,
    "supplementary-objects.tsv": OBJECTS,
    "research-objects.tsv": OBJECTS,
    "objects-labels.tsv": "id",
    "river-ids.tsv": "id",
    "river-network.tsv": None,
    "gauge-sources.tsv": "id source url",
    "object-links.tsv": "from relation to",
    "article-links.tsv": "id mention target",
    "attestations.tsv": NAMES,
    "witnesses.tsv": NAMES,
    "hydraulic.tsv": "object_id from_year to_year title title_zh body body_zh source url",
    "changes.tsv": "id targets lon lat distance first second title zh period period_zh text text_zh source url model",
    "basins.tsv": LAKES,
    "lakes-dated.tsv": LAKES,
    "directory-language.tsv": "key translation",
    "edition-sources.tsv": "status title period grid limits rights url",
    **{f"channels-{s}.tsv": CHANNELS for s in ("dated", "east", "other")},
    **{f"exclusion-{s}.tsv": MASKS for s in ("dutch", "east", "other")},
}
DEVICES = re.compile(r"(?i)(?:CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])")
KEY = re.compile(r"[A-Za-z0-9_.-]+")
NUMBER = re.compile(r"[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?")
LINK = re.compile(r"\[\[([A-Za-z0-9_.-]+)[:|]([^\[\]]+)\]\]")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def version(value):
    require(
        isinstance(value, str)
        and re.fullmatch(r"[a-zA-Z0-9_-]{1,128}", value)
        and not DEVICES.fullmatch(value),
        "Invalid edition version",
    )
    return value


def safe(path, directory=False):
    info = path.lstat()
    require(
        not getattr(info, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT
        and (stat.S_ISDIR(info.st_mode) if directory else stat.S_ISREG(info.st_mode)),
        f"Unexpected type or linked path: {path}",
    )
    return path


def exists(path):
    return os.path.lexists(path)


def file_hash(path):
    with safe(path).open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def integer(value):
    require(re.fullmatch(r"-?[0-9]{1,9}", value), f"Invalid integer {value[:50]!r}")
    return int(value)


def number(value):
    require(
        len(value) < 65 and NUMBER.fullmatch(value) and math.isfinite(float(value)),
        f"Invalid number {value[:50]!r}",
    )
    return float(value)


def coordinate(x, y):
    a, b = number(x), number(y)
    require(abs(a) <= 180 and abs(b) <= 90, "Outside WGS 84 bounds")
    return a, b


def years(left, right, required=False, screen=False):
    require(not required or left and right, "Missing year")
    pair = tuple(integer(v) if v else None for v in (left, right))
    require(
        0 not in pair and (None in pair or pair[0] <= pair[1]),
        "Invalid years or year zero",
    )
    if screen:
        require(
            all(y is None or -1000 <= y <= 500 for y in pair),
            "Year outside display interval",
        )
    return pair


def source_url(value):
    u = urlsplit(value)
    require(
        u.scheme in {"https", "http"}
        and value.startswith(("http://", "https://"))
        and u.hostname
        and not u.username
        and not u.password
        and "\\" not in value
        and not re.search(r"\s", value),
        "Invalid source URL",
    )
    _ = u.port


def name_key(value):
    return "".join(unicodedata.normalize("NFKC", value).casefold().split())


def han(ch):
    return unicodedata.name(ch, "").startswith(
        ("CJK UNIFIED IDEOGRAPH-", "CJK COMPATIBILITY IDEOGRAPH-")
    )


def rows(path, header):
    width = len(header.split()) if header else 4
    with safe(path).open("r", encoding="utf-8-sig") as f:
        if header:
            require(
                f.readline().rstrip("\n") == header.replace(" ", "\t"),
                f"{path.name}: wrong header",
            )
        for line_no, line in enumerate(f, 2 if header else 1):
            vals = line.rstrip("\n").split("\t")
            require(
                len(vals) == width and "\0" not in line,
                f"{path.name}:{line_no}: expected {width} fields",
            )
            yield line_no, vals


def binary_objects(path, expected):
    with safe(path).open("rb") as f:
        head = f.read(20)
        require(len(head) == 20, "Missing geometry header")
        magic, n, k, m, r = struct.unpack("<4s4I", head)
        size = 20 + 64801 * 4 + r * 4 + k * 32 + m * 8
        require(
            magic == b"TAO1"
            and n == expected
            and n
            and k
            and m
            and r
            and size == path.stat().st_size,
            "Invalid geometry header, count or size",
        )
        offsets = struct.unpack("<64801I", f.read(64801 * 4))
        require(
            offsets[0] == 0
            and offsets[-1] == r
            and all(a <= b for a, b in itertools.pairwise(offsets)),
            "Invalid geometry offsets",
        )
        require(
            all(i < k for (i,) in struct.iter_unpack("<I", f.read(4 * r))),
            "Invalid geometry reference",
        )
        owners = set()
        index = 0
        parts = f.read(32 * k)
        for owner, kind, first, count, w, s, e, north in struct.iter_unpack(
            "<4I4i", parts
        ):
            require(
                owner < n
                and kind <= 2
                and first == index
                and count >= (1, 2, 4)[kind]
                and -180000000 <= w <= e <= 180000000
                and -90000000 <= s <= north <= 90000000,
                "Invalid geometry part",
            )
            index += count
            owners.add(owner)
        require(
            index == m and len(owners) == n,
            "Missing geometry or invalid vertex offsets",
        )
        points = memoryview(f.read(8 * m))
        for _, kind, first, count, w, s, e, north in struct.iter_unpack("<4I4i", parts):
            for x, y in struct.iter_unpack(
                "<ii", points[first * 8 : (first + count) * 8]
            ):
                if not (
                    w <= x <= e
                    and s <= y <= north
                    or kind == 2
                    and x == y == -(1 << 31)
                ):
                    raise ValueError("Geometry point outside its bounds")


def marine_path(text, kind):
    # Arbitrarily long boundary records need no CSV field limit or vertex list.
    first = previous = None
    distinct = set()
    count = 0
    for token in re.finditer(r"[^ ]+", text):
        fields = token[0].split(",", 2)
        require(len(fields) == 2, "Expected a longitude,latitude pair")
        point = coordinate(*fields)
        if previous is None:
            first = point
        else:
            require(previous != point, "Repeated consecutive coordinates")
            require(abs(point[0] - previous[0]) < 180, "Unsplit antimeridian")
        previous = point
        if len(distinct) < 3:
            distinct.add(point)
        count += 1
    if kind == "point":
        require(count == 1, "Expected a single point")
    elif kind == "area":
        require(
            count >= 4 and first == previous and len(distinct) == 3,
            "Expected a closed ring with three distinct vertices",
        )
    else:
        require(len(distinct) >= 2, "Expected a non-degenerate line")


def route(text, widths=None):
    pts = text.split()
    require(len(pts) > 1, "Empty route")
    start = previous = None
    distinct = False
    for item in pts:
        a, b = item.split(",")
        point = coordinate(a, b)
        if previous is not None and widths is not None:
            require(abs(previous[0] - point[0]) < 180, "Unsplit network antimeridian")
        start = start or point
        distinct |= point != start
        previous = point
    require(distinct, "Degenerate route")
    if widths is not None:
        values = widths.split()
        require(
            len(values) == len(pts)
            and all(1 <= abs(integer(v)) <= 3500 for v in values),
            "Invalid vertex widths",
        )


class Index:
    def __init__(self, root, data):
        self.root = safe(root, True)
        self.data = safe(data, True) if data else None
        self.files = {name for name in HEADERS if exists(root / name)} | {"objects.bin"}
        seasonal = {name for name in SEASONAL_GRIDS if exists(root / name)}
        if seasonal:
            require(
                seasonal == SEASONAL_GRIDS,
                "Missing seasonal grids: "
                + ", ".join(sorted(SEASONAL_GRIDS - seasonal)),
            )
            for name in sorted(seasonal):
                require(
                    safe(root / name).stat().st_size == 360 * 180 * 4,
                    f"{name}: expected 259200 bytes",
                )
            self.files.update(seasonal)
        marine_context = {
            "marine-context.rgba": 360 * 180 * 4,
            "marine-trace.u8": 360 * 180,
        }
        if any(exists(root / key) for key in marine_context):
            require(
                exists(root / "marine-gap.u8"),
                "Marine provenance requires the seasonal extension",
            )
            for key, size in marine_context.items():
                require(
                    safe(root / key).stat().st_size == size,
                    "Invalid marine support grid",
                )
                self.files.add(key)
            data = (root / "marine-context.rgba").read_bytes()
            gaps = safe(root / "marine-gap.u8").read_bytes()
            require(
                len(gaps) == 360 * 180
                and all(
                    (a, b) in ((0, 0), (0, 255), (255, 0)) and a + b == 255 * g
                    for a, b, g in zip(data[1::4], data[2::4], gaps, strict=True)
                ),
                "Inconsistent marine support",
            )
        extra = {name for name in CLIMATE_EXTENSION if exists(root / name)}
        if extra:
            require(seasonal, "Climate extension requires the seasonal grids")
            require(
                extra == CLIMATE_EXTENSION.keys(),
                "Missing climate extension grids: "
                + ", ".join(sorted(CLIMATE_EXTENSION.keys() - extra)),
            )
            for name, size in CLIMATE_EXTENSION.items():
                require(
                    safe(root / name).stat().st_size == size,
                    f"{name}: expected {size} bytes",
                )
            self.files.update(extra)
        require(
            len(self.files.intersection(DRAINAGE)) in (0, len(DRAINAGE)),
            "Supply drainage-lines.tsv and drainage-links.tsv together",
        )
        require(
            CORE <= self.files,
            "Missing core files: " + ", ".join(sorted(CORE - self.files)),
        )
        for table, shapes in MARINE_PAIRS.items():
            require(
                (table in self.files) == (shapes in self.files),
                f"Supply {table} and {shapes} together",
            )
        self.marine = {}
        self.plate_areas = set()
        self.shape_paths = set()
        self.ids = {}
        self.physical = set()
        self.tides = []
        self.rivers = set()
        self.grids = {}
        self.channels = set()
        self.masks = set()
        self.stages = []
        self.modes = set()
        self.staged_ports = {}
        self.windows = {}
        self.counts = {}
        self.mentions = {}
        self.targets = set()
        self.gauges = set()
        self.ice_notes = set()
        self.labels = set()
        self.primary = {}
        self.name_forms = set()
        self.variants = set()
        self.paired_names = set()
        self.harbour_rows = []
        self.urls = set()

    def add(self, key, kind):
        require(
            KEY.fullmatch(key) and key not in self.ids,
            f"Invalid or duplicate object {key!r}",
        )
        self.ids[key] = kind

    def target(self, key):
        require(key in self.ids, f"Unknown object {key!r}")
        self.targets.add(key)

    def inline(self, text):
        for m in LINK.finditer(text):
            self.target(m[1])
            require(m[2].strip(), "Empty inline label")
        rest = LINK.sub("", text)
        require("[[" not in rest and "]]" not in rest, "Malformed article link")

    def base(self):
        # Dynamic evidence objects are read from the target base, never installed.
        data = self.data or self.root
        eng = data / "engineering" if self.data else data
        if exists(eng):
            safe(eng, True)
        hdr = "id lon lat span start end direct region title period kind text location source url"
        if exists(data / "records.tsv"):
            sites = []
            for _, a in rows(data / "records.tsv", hdr):
                self.add("site-" + a[0], 10)
                sites.append(a[0])
            if exists(data / "records.zh.tsv"):
                other = [a[0] for _, a in rows(data / "records.zh.tsv", hdr)]
                require(
                    sorted(sites) == sorted(other),
                    "Base record identifiers differ between languages",
                )
        path = eng / "hydro-notes.tsv"
        if exists(path):
            hdr = "lon lat radiusKilometers startYear endYear EnglishName EnglishNote ChineseName ChineseNote sourceURL"
            for line, a in rows(path, hdr):
                coordinate(a[0], a[1])
                years(a[3], a[4], required=True)
                key = f"study-{a[0]}-{a[1]}-{a[3]}"
                self.add(key if key not in self.ids else f"{key}-{line - 1}", 11)
        path = eng / "names.tsv"
        if exists(path):
            n = sum(1 for _ in rows(path, "category lon lat rank english chinese kind"))
            require(n == self.counts["objects-labels.tsv"], "Base label count mismatch")

    def grid(self, a, mask):
        i = 3 if mask else 4
        w, s = coordinate(*a[i : i + 2])
        e, n = coordinate(*a[i + 2 : i + 4])
        cols, lines = map(integer, a[i + 4 : i + 6])
        require(
            w < e and s < n and 1 < cols <= 8192 and 1 < lines <= 8192,
            "Invalid grid extent or dimensions",
        )
        name = a[i + 6]
        suffix = "u8" if mask else "i16"
        require(
            re.fullmatch(r"[A-Za-z0-9_-][A-Za-z0-9_.-]{0,150}\." + suffix, name)
            and not DEVICES.fullmatch(name.split(".")[0])
            and ".." not in name
            and name.lower() not in CLIMATE_EXTENSION
            and name.lower()
            not in {
                "floodplains.u8",
                "waterways.u8",
                "rivers.u8",
                "earth.i16",
                "relief.i16",
                "height.i16",
                "scope.u8",
            },
            f"Unsafe grid name {name!r}",
        )
        desc = (name, w, s, e, n, cols, lines)
        require(
            self.grids.setdefault(name.lower(), desc) == desc,
            "Conflicting grid references",
        )
        require(
            safe(self.root / name).stat().st_size == cols * lines * (1 if mask else 2),
            f"Wrong grid size {name}",
        )
        self.files.add(name)

    def marine_object(self, name, a):
        key, kind, lon, lat, label, aliases, source, _ = a
        require(
            key not in self.ids and key not in self.marine,
            f"Duplicate object {key!r}",
        )
        if name == "plates.tsv":
            require(
                re.fullmatch(r"plate-[A-Za-z0-9]+(?:-[A-Za-z0-9]+)*", key)
                and kind in ("Plate", "Diffuse zone"),
                "Invalid plate ID or class",
            )
        else:
            require(
                re.fullmatch(r"seabed-[1-9][0-9]*", key)
                and re.fullmatch(r"[A-Za-z][A-Za-z -]*", kind),
                "Invalid seabed ID or class",
            )
        coordinate(lon, lat)
        terms = [label, source] + (aliases.split("|") if aliases else [])
        require(
            all(v.isprintable() and v == v.strip() for v in a)
            and all(v and not re.search(r"[<>|]|\[\[|\]\]", v) for v in terms),
            "Invalid marine name, aliases or source",
        )
        # These names can be translated, but do not belong to objects.bin
        # or the legacy object relations and river ID index.
        self.marine[key] = name
        if "index-names.tsv" in self.files:
            self.primary[key] = label

    def marine_shape(self, name, a):
        key, kind, path = a
        if name == "seabed-shapes.tsv":
            require(
                self.marine.get(key) == "seabed.tsv"
                and kind in ("line", "area", "point"),
                "Unknown seabed feature or shape kind",
            )
        elif key == "boundary":
            require(kind in BOUNDARIES, "Invalid plate boundary type")
        else:
            require(
                self.marine.get(key) == "plates.tsv" and kind == "area",
                "Unknown plate or shape kind",
            )
            self.plate_areas.add(key)
        marine_path(path, kind)
        signature = (key, kind, hashlib.sha256(path.encode("utf-8")).digest())
        require(signature not in self.shape_paths, "Duplicate marine path")
        self.shape_paths.add(signature)

    def index_name(self, a):
        key, role, form, zh, source, url = a
        require(key in self.primary, f"Unknown named object {key!r}")
        require(role in ("title", "alias", "variant", "reference"), "Invalid name role")
        require(
            all(v.isprintable() and v == v.strip() for v in a)
            and not any(re.search(r"[<>{}\[\]|\x60\\]", v) for v in a[2:5])
            and not re.search(r"[<>{}|\x60]", url),
            "Names and citations must be plain text",
        )
        require(any(map(han, zh)), "Expected a Chinese name")
        require(any(c.isalnum() for c in source), "Missing source label")
        term = (key, name_key(zh))
        if role == "variant":
            require(not form, "A Chinese variant requires an empty form")
            require(
                term not in self.variants and term not in self.paired_names,
                "Duplicate Chinese variant",
            )
            self.variants.add(term)
            return

        if role in ("title", "reference"):
            require(form and form == self.primary[key], "Title must match primary name")
        else:
            require(
                any(c.isalpha() and not han(c) for c in form)
                and name_key(form) != name_key(self.primary[key]),
                "Expected a distinct foreign alias",
            )
        # More than one foreign spelling can have the same translation.
        identity = (key, name_key(form))
        require(identity not in self.name_forms, "Duplicate name form or title")
        require(term not in self.variants, "Duplicate Chinese variant")
        self.name_forms.add(identity)
        self.paired_names.add(term)

    def read(self, name, a):
        hdr = HEADERS[name]
        key = a[0]
        if hdr == OBJECTS:
            category = integer(a[1])
            coordinate(a[2], a[3])
            # The runtime constructs categories 10, 11 and 14 itself and
            # resolves those entries by base or change-table row number.
            require(
                (0 <= category <= 9 or category in (12, 13, 16))
                and not key.startswith(("site-", "study-"))
                and (a[4] or a[5])
                and a[8],
                "Invalid physical object",
            )
            if category == 16:
                require(
                    name == "research-objects.tsv",
                    "Ice records require a research point",
                )
                source_url(a[8])
                self.urls.add(a[8])
            self.add(key, category)
            if "index-names.tsv" in self.files:
                self.primary[key] = a[4]
        elif hdr == MARINE_OBJECTS:
            self.marine_object(name, a)
        elif hdr == MARINE_SHAPES:
            self.marine_shape(name, a)
        elif name == "index-names.tsv":
            self.index_name(a)
        elif hdr == "id":
            require(
                (
                    key in self.physical
                    or (name == "river-ids.tsv" and self.ids.get(key) == 3)
                ),
                f"Unknown physical ID {key!r}",
            )
            if name == "river-ids.tsv":
                require(self.ids[key] == 3, "Network requires a river ID")
                self.rivers.add(key)
        elif hdr is None:
            require(a[1] in ("0", "1", "2"), "Invalid network rank")
            route(a[2], a[3])
        elif name == "lake-suggestions.tsv":
            require(
                self.ids.get(key) == 2 and a[3] in ("0", "1") and a[4] == "1",
                "Invalid lake label alternative",
            )
            coordinate(a[1], a[2])
        elif name == "estuaries.tsv":
            first, last = years(a[1], a[2], True, True)
            require(
                KEY.fullmatch(key)
                and all(b < first or last < c for c, b in self.tides),
                "Invalid or overlapping tidal windows",
            )
            self.tides.append((first, last))
            self.grid([*a[:3], "0", *a[3:]], False)
        elif name == "surface-modes.tsv":
            stage = (key, *years(a[1], a[2], True, True))
            require(
                a[3]
                in {
                    "model",
                    "possible",
                    "unknown",
                    "exposure",
                    "highstand",
                    "reference",
                }
                and a[5]
                and stage not in self.modes,
                "Invalid surface mode",
            )
            self.target(a[4])
            self.modes.add(stage)
        elif name == "ports.tsv":
            require(
                key.startswith("port-")
                and a[9] in {"basin", "area", "site", "structure"},
                "Invalid harbour",
            )
            require(a[5] and a[10] and a[12] and a[15], "Missing harbour attribution")
            coordinate(a[1], a[2])
            years(a[3], a[4], True, True)
            self.add(key, 15)
            if "index-names.tsv" in self.files:
                self.primary[key] = a[5]
            self.windows[key] = (int(a[3]), int(a[4]), a[9])
            self.harbour_rows.append(a)
        elif name == "changes.tsv":
            for target in a[1].split("|"):
                self.target(target)
            coordinate(a[2], a[3])
            require(
                number(a[4]) > 0 and (a[5] or not a[6]) and all(a[7:15]),
                "Incomplete change record",
            )
            years(a[5], a[6], screen=True)
            require(re.fullmatch("[A-Za-z0-9_-]+", a[15]), "Invalid scene key")
            self.add(key, 14)
            self.inline(a[11])
            self.inline(a[12])
        elif name in {"article-links.tsv", "object-links.tsv"}:
            self.target(key)
            self.target(a[2])
            require(key != a[2] and a[1].strip(), "Invalid article link")
            if name == "article-links.tsv":
                require(
                    self.mentions.setdefault((key, a[1]), a[2]) == a[2],
                    "Ambiguous article mention",
                )
        elif hdr == NAMES:
            self.target(key)
            years(a[5], a[6])
            require(
                (a[1] or a[2]) and a[3] and a[7] and a[8], "Incomplete name evidence"
            )
            self.inline(a[10])
        elif name == "hydraulic.tsv":
            self.target(key)
            years(a[1], a[2])
            require(all(a[3:]), "Incomplete hydraulic record")
            self.inline(a[5])
            self.inline(a[6])
        elif name == "gauge-sources.tsv":
            self.target(key)
            require(
                a[1] and key not in self.gauges, "Missing or duplicate gauge citation"
            )
            self.gauges.add(key)
        elif hdr == LAKES:
            start, end = years(a[1], a[2], True, True)
            require(
                KEY.fullmatch(key)
                and (a[3] == "exposed" or -3276.7 <= number(a[3]) <= 3276.7),
                "Invalid basin or level",
            )
            # A named basin can already have a physical region ID. The
            # change article links it without adding a duplicate object.
            if "change-" + key in self.ids:
                self.target("change-" + key)
            elif name == "basins.tsv" and key not in self.ids:
                self.target("basin-" + key)
            else:
                self.target(key)
            if name == "harbour-stages.tsv":
                self.target("port-" + key)
                self.staged_ports["port-" + key] = (start, end, "basin")
                self.target("change-" + key)
            self.grid(a, False)
            self.stages.append((key, start, end))
        elif hdr in (CHANNELS, MASKS):
            require(KEY.fullmatch(key), "Invalid channel system")
            phase = (key, *years(a[1], a[2], True, True))
            if hdr == CHANNELS:
                require(
                    a[3] in {"active", "possible"} and 0 < number(a[4]) <= 4000,
                    "Invalid channel status or width",
                )
                route(a[5])
                self.channels.add(phase)
            else:
                self.grid(a, True)
                require(phase not in self.masks, "Duplicate exclusion phase")
                self.masks.add(phase)
                for target in a[10].split("|"):
                    require(target in self.rivers, f"Unmapped river {target!r}")
        elif name == "ice-notes.tsv":
            self.target(key)
            require(key not in self.ice_notes, f"Duplicate ice note for {key!r}")
            require(a[1].strip() and a[2].strip(), "Incomplete bilingual ice note")
            self.inline(a[1])
            self.inline(a[2])
            self.ice_notes.add(key)
        elif name == "directory-language.tsv":
            require(all(a) and key not in self.labels, "Invalid translation key")
            self.labels.add(key)
        elif name == "edition-sources.tsv":
            require(all(a), "Incomplete edition citation")
        if hdr and "url" in hdr.split():
            url = a[hdr.split().index("url")]
            source_url(url)
            self.urls.add(url)

    def table(self, name):
        if name not in self.files:
            return
        count = 0
        for line, a in rows(self.root / name, HEADERS[name]):
            try:
                self.read(name, a)
            except ValueError as exc:
                raise ValueError(f"{name}:{line}: {exc}") from exc
            count += 1
        self.counts[name] = count

    def drainage(self):
        # The graph points into the original zero-based route vertices. Keep
        # only reach endpoints in memory, including both ends of split rows.
        lines, links = "drainage-lines.tsv", "drainage-links.tsv"
        if lines not in self.files:
            return
        river_ids = [a[0] for _, a in rows(self.root / "river-ids.tsv", "id")]
        spans = collections.defaultdict(list)
        for line, a in rows(self.root / lines, HEADERS[lines]):
            r, i, j = map(integer, a)
            require(
                0 <= r < len(river_ids) and i != j and min(i, j) >= 0,
                f"{lines}:{line}: invalid row or reach",
            )
            spans[r].append((min(i, j), max(i, j), i, j, line))
        self.counts[lines] = sum(map(len, spans.values()))
        starts, ends = {}, {}
        successors = collections.defaultdict(list)
        degree = collections.Counter()
        for no, a in rows(self.root / "river-network.tsv", None):
            r = no - 1
            if r not in spans:
                continue
            vertices = a[2].split()
            previous = -1
            for lo, hi, i, j, line in sorted(spans[r]):
                require(
                    previous <= lo and hi < len(vertices),
                    f"{lines}:{line}: overlapping or out-of-bounds reach",
                )
                previous = hi
                p = starts[r, i] = coordinate(*vertices[i].split(","))
                q = ends[r, j] = coordinate(*vertices[j].split(","))
                successors[p].append(q)
                degree[q] += 1
        ready = [p for p in successors if not degree[p]]
        while ready:
            for q in successors.get(ready.pop(), ()):
                degree[q] -= 1
                if not degree[q]:
                    ready.append(q)
        require(not any(degree.values()), f"{lines}: cycle in directed reaches")

        contacts = collections.defaultdict(list)
        for line, a in rows(self.root / links, HEADERS[links]):
            up, down, kind, x, y, left, right, basis = a[:8]
            pos = coordinate(x, y)
            u, v, d, w = map(integer, a[8:])
            where = f"{links}:{line}"
            require(
                kind in ("tributary", "inlet", "outlet", "mouth")
                and basis in ("source", "topology", "dated")
                and up != down,
                f"{where}: invalid drainage relation",
            )
            if kind == "outlet":
                require(
                    (u, v) == (-1, -1) and self.ids.get(up) == 2,
                    f"{where}: expected a lake outlet",
                )
            else:
                require(
                    ends.get((u, v)) == pos and river_ids[u] == up,
                    f"{where}: wrong incoming river ID, endpoint or coordinates",
                )
            if kind in ("tributary", "outlet"):
                require(
                    starts.get((d, w)) == pos and river_ids[d] == down,
                    f"{where}: wrong outgoing river ID, endpoint or coordinates",
                )
            else:
                marine = down == "ocean" or (
                    down.startswith("marine-") and self.ids.get(down) in (0, 1)
                )
                receiver = marine if kind == "mouth" else self.ids.get(down) == 2
                require(
                    (d, w) == (-1, -1) and receiver,
                    f"{where}: invalid receiving lake or marine object",
                )
            if basis == "dated":
                window = years(left, right, required=True, screen=True)
                if "marine-19" in (up, down):
                    require(
                        ("caspian", *window) in self.stages,
                        f"{where}: no matching Caspian stage",
                    )
            else:
                require(not left and not right, f"{where}: unexpected dates")
                window = (-1000, 500)
            contacts[up, down, kind, pos].append((*window, line))
        self.counts[links] = sum(map(len, contacts.values()))
        for windows in contacts.values():
            last = -1001
            for start, end, line in sorted(windows):
                require(start > last, f"{links}:{line}: overlapping contact dates")
                last = end

    def scan(self):
        self.table("objects.tsv")
        self.physical = set(self.ids)
        binary_objects(self.root / "objects.bin", len(self.physical))
        for f in (
            "objects-labels.tsv",
            "supplementary-objects.tsv",
            "research-objects.tsv",
            "river-ids.tsv",
            "river-network.tsv",
        ):
            self.table(f)
        require(
            self.counts["river-network.tsv"] == self.counts["river-ids.tsv"],
            "Network row count mismatch",
        )
        self.base()
        self.table("ports.tsv")
        self.table("changes.tsv")
        for row in self.harbour_rows:
            self.inline(row[12])
            self.inline(row[13])
            for i in filter(None, row[14].split("|")):
                self.target(i)
        for name in HEADERS:
            if name not in self.counts and name not in DRAINAGE:
                self.table(name)
        # Seabed entries may have just a gazetteer anchor. Plates require
        # at least one area each, with any holes encoded as additional rings.
        require(
            len(self.plate_areas) == self.counts.get("plates.tsv", 0),
            "Missing plate area",
        )
        self.drainage()
        require(
            self.masks <= self.channels,
            f"Exclusion without matching channel phase {self.masks - self.channels}",
        )
        require(
            self.ice_notes
            == {key for key, category in self.ids.items() if category == 16},
            "Ice notes and ice record IDs do not match",
        )
        for key, window in self.staged_ports.items():
            require(
                self.windows.get(key) == window,
                "Harbour geometry and display window disagree",
            )
        for key, window in self.windows.items():
            if window[2] == "basin":
                require(key in self.staged_ports, "Missing basin geometry")
        last = {}
        require(self.modes <= set(self.stages), "Surface mode without matching stage")
        for key, l, r in sorted(self.stages):
            require(last.get(key, -1001) < l, f"Overlapping scenarios for {key}")
            last[key] = r
        events = collections.Counter()
        for _, l, r in self.stages:
            events[l] += 1
            events[r + 1] -= 1
        active = 0
        for y in sorted(events):
            active += events[y]
            require(active <= 8, "More than eight simultaneous lakes")
        details = {}
        for name in sorted(self.files):
            path = self.root / name
            info = {"bytes": path.stat().st_size, "sha256": file_hash(path)}
            if name in self.counts:
                info["rows"] = self.counts[name]
            details[name] = info
        return {
            "files": details,
            "source_urls": sorted(self.urls),
            "base_targets": sorted(
                k for k in self.targets if k.startswith(("study-", "site-"))
            ),
        }


def metadata(v, scope, sources, supersedes):
    version(v)
    require(
        isinstance(sources, list) and sources,
        "Supply at least one source or version note",
    )
    for label in [scope, *sources]:
        require(
            isinstance(label, str)
            and label.strip()
            and len(label) <= 2048
            and label.isprintable(),
            "Invalid scope or source description",
        )
    require(len(set(sources)) == len(sources), "Repeated source note")
    require(isinstance(supersedes, list), "Invalid supersession list")
    prior = {version(old).casefold() for old in supersedes}
    require(
        len(prior) == len(supersedes) and v.casefold() not in prior,
        "Self or duplicate supersession",
    )
    return {
        "schema": SCHEMA,
        "version": v,
        "scope": scope,
        "sources": sources,
        "supersedes": supersedes,
    }


def encode(record):
    return (
        json.dumps(record, indent=2, ensure_ascii=True, sort_keys=True, allow_nan=False)
        + "\n"
    ).encode("ascii")


def unique(fields):
    obj = {}
    for k, v in fields:
        require(k not in obj, f"Duplicate manifest key {k!r}")
        obj[k] = v
    return obj


def read_manifest(root):
    file = safe(safe(root, True) / MANIFEST)
    require(file.stat().st_size <= 16 * 1024 * 1024, "Oversized manifest")
    doc = json.loads(file.read_text("utf8"), object_pairs_hook=unique)
    require(
        isinstance(doc, dict) and doc.get("schema") == SCHEMA, "Unknown manifest format"
    )
    meta = metadata(
        doc.get("version"), doc.get("scope"), doc.get("sources"), doc.get("supersedes")
    )
    require(
        set(doc) == set(meta) | {"files", "source_urls", "base_targets"}
        and isinstance(doc["files"], dict),
        "Invalid manifest fields",
    )
    return doc


def check_lineage(home, doc):
    # A predecessor can be archived elsewhere. Follow declarations for
    # installed predecessors only. An alternative may share the same parent.
    if not home or not exists(home):
        return
    done = set()
    path = set()
    pending = [(doc["version"], doc)]
    while pending:
        name, item = pending.pop()
        token = name.casefold()
        if item is None:
            path.remove(token)
            done.add(token)
            continue
        require(token not in path, "Cyclic edition supersession")
        if token in done:
            continue
        path.add(token)
        pending.append((name, None))
        for old in item["supersedes"]:
            require(old.casefold() not in path, "Cyclic edition supersession")
            if exists(home / old):
                parent = read_manifest(home / old)
                require(parent["version"] == old, "Predecessor version mismatch")
                pending.append((old, parent))


def inspect(root, data, installed=None):
    doc = read_manifest(root)
    if installed:
        require(
            doc["version"] == installed, "Edition directory does not match its version"
        )
    computed = Index(root, data).scan()
    if installed:
        require(
            {f.name for f in root.iterdir()} == set(computed["files"]) | {MANIFEST},
            "Unexpected installed files",
        )
    for k, v in computed.items():
        if k == "files":
            for name in sorted(set(v) | set(doc[k])):
                require(
                    encode(v.get(name)) == encode(doc[k].get(name))
                    and name in v
                    and name in doc[k],
                    f"Manifest file mismatch: {name}",
                )
        else:
            require(v == doc[k], f"Manifest field mismatch: {k}")
    return doc


def write_atomic(path, body):
    if exists(path):
        safe(path)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as fp:
        temp = Path(fp.name)
        try:
            fp.write(body)
            fp.flush()
            os.fsync(fp.fileno())
        except BaseException:
            fp.close()
            temp.unlink(missing_ok=True)
            raise
    try:
        os.replace(temp, path)
    finally:
        temp.unlink(missing_ok=True)


def active(home):
    path = home / "current.txt"
    if not exists(path):
        return None
    raw = safe(path).read_text("ascii")
    return version(raw.removesuffix("\n"))


def overview(doc):
    files = doc["files"]
    total = sum(v["bytes"] for v in files.values())
    print(
        f"{doc['version']}: {len(files)} files, {total:,} bytes, {len(doc['source_urls'])} source URLs"
    )
    print("Scope:", doc["scope"])
    print("Sources:", " | ".join(doc["sources"]))
    print("Supersedes:", ", ".join(doc["supersedes"]) or "none")


def preview(home, data, doc):
    current = active(home)
    old = inspect(home / current, data, current) if current else {}
    print("Selected:", current or "base only", "->", doc["version"])
    overview(doc)
    a = old.get("files", {})
    b = doc["files"]
    for name in sorted(set(a) | set(b)):
        if a.get(name) == b.get(name):
            continue
        tag = "add" if name not in a else "remove" if name not in b else "change"
        before = a.get(name, {})
        after = b.get(name, {})
        print(
            f"{tag:6} {name}: {before.get('bytes', 0)} -> {after.get('bytes', 0)} bytes",
            end="",
        )
        if "rows" in before or "rows" in after:
            print(f", {before.get('rows', 0)} -> {after.get('rows', 0)} rows", end="")
        print()
    for field in ("scope", "sources", "supersedes", "source_urls", "base_targets"):
        if old and old[field] != doc[field]:
            print(f"Updated {field}")
    if a == b:
        print("No research file changes")


def install(home, data, root, doc):
    v = doc["version"]
    require(
        all(item.name.casefold() != v.casefold() for item in home.iterdir()),
        "Version exists. Choose a new version or use rollback.",
    )
    dest = home / v
    stage = Path(tempfile.mkdtemp(dir=home, prefix=".incoming-"))
    try:
        # Paths come exclusively from verified tables and fixed basenames.
        for name in doc["files"]:
            with safe(root / name).open("rb") as src, (stage / name).open("xb") as dst:
                shutil.copyfileobj(src, dst, 1024 * 1024)
        (stage / MANIFEST).write_bytes(encode(doc))
        inspect(stage, data, v)
        require(not exists(dest), "Installed version already exists")
        stage.rename(dest)
    finally:
        if stage.exists():
            shutil.rmtree(stage)


def run(args):
    cmd = args.command
    data = safe(args.data, True) if args.data else None
    home = None
    if data:
        home = data / "editions"
        if exists(home):
            safe(home, True)
    if cmd == "create":
        require(
            args.pack.resolve().parent.name.casefold() != "editions",
            "Create in a staging directory outside editions",
        )
        meta = metadata(
            args.version,
            args.scope,
            args.source or ["Embedded source tables and object provenance"],
            args.supersedes,
        )
        check_lineage(home, meta)
        doc = meta | Index(args.pack, data).scan()
        write_atomic(args.pack / MANIFEST, encode(doc))
        overview(doc)
        return
    if cmd in {"validate", "preview", "install"}:
        doc = inspect(args.pack, data)
        check_lineage(home, doc)
        if cmd == "preview":
            preview(home, data, doc)
            return
        overview(doc)
        if cmd == "validate":
            print("Validation passed")
            return
        v = doc["version"]
        home.mkdir(exist_ok=True)
        safe(home, True)
        install(home, data, args.pack, doc)
        print("Installed", v)
        if args.no_activate:
            return
    else:
        v = args.version or active(home)
        require(v, "No selected edition")
        version(v)
        doc = inspect(home / v, data, v)
        overview(doc)
        if cmd == "verify":
            print("Verification passed")
            return
    write_atomic(home / "current.txt", (v + "\n").encode("ascii"))
    print("Selected", v)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for cmd in ("create", "validate", "preview", "install", "verify", "rollback"):
        sub = commands.add_parser(cmd)
        if cmd in ("create", "validate", "preview", "install"):
            sub.add_argument("pack", type=Path)
        if cmd in ("create", "rollback", "verify"):
            sub.add_argument("--version", required=cmd != "verify")
        sub.add_argument(
            "--data", type=Path, required=cmd not in ("create", "validate")
        )
        if cmd == "create":
            sub.add_argument(
                "--scope",
                default="Physical geography and water history, 1000 BCE to 500 CE",
            )
            sub.add_argument(
                "--source", action="append", help="Source name and release, repeatable"
            )
            sub.add_argument(
                "--supersedes",
                action="append",
                default=[],
                help="Prior version, repeatable",
            )
        if cmd == "install":
            sub.add_argument("--no-activate", action="store_true")
    args = parser.parse_args()
    try:
        run(args)
    except (OSError, ValueError, struct.error, RecursionError) as exc:
        parser.exit(1, f"Edition error: {exc}\n")


if __name__ == "__main__":
    main()
