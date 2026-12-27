"""Read-only terrain, overlay and --verify-zoom audit. No renderer is launched."""

import argparse
import hashlib
import math
import re
import sys
from collections import Counter
from itertools import pairwise
from pathlib import Path

import numpy as np
from PIL import Image

WORLD = 14400 * 7200
RANGES = (
    8400000,
    4500000,
    3300000,
    3100000,
    2300000,
    1850000,
    1750000,
    1200000,
    900000,
    450000,
    290000,
    270000,
    90000,
    35000,
    8500,
)
# src/verify.h writes camera poses rather than filenames in zoom.tsv.
VIEWS = {
    "river": (31.1, 27.1, 126000, 17),
    "pacific": (-135, 57.45, 2700000, 0),
    "icefields": (-132, 56.5, 730000, 0),
    "mountains": (-118.8, 51.5, 1100000, 0),
    **{f"range-{m}": (32.315, 30.8995, m, 0) for m in RANGES},
    "southern-cut": (32.572, 30.0595, 17000, 37),
    "bay": (139.83, 35.55, 90000, 21),
    "port": (139.85, 35.62, 16000, 23),
    "estuary": (4.02, 51.96, 50000, 30),
    "basin": (-112.15, 40.525, 16000, 47),
    "divide": (-79.71, 9.1, 150000, 20),
    "inlet": (151.18, -33.97, 32000, 22),
    "gulf": (54.99, 25.01, 55000, 18),
    "strait": (103.72, 1.24, 58000, 22),
}
REGIONS = {
    "nile": (3800 * 1950, False),
    "canopic": (1950 * 1770, False),
    "pearl": (3060 * 2700, True),
    "pharos": (1320 * 1080, True),
    "aegean": (4320 * 3780, True),
    "tyre": (1440 * 1440, True),
    "mobile": (2800 * 1740, False),
    "etna2": (4320 * 4320, True),
}


def inventories():
    # The full desktop configuration. Optional regional coverage is reported
    # separately, so a smaller installation can still be inspected.
    core = {
        "earth.i16": (WORLD, -12000, 9100),
        "changes.u8": (10797 * 5400, 0, 170),
        "rsl.i16": (1800 * 901 * 4, -32767, 32767),
        "waterways/waterways.u8": (WORLD, 0, 5),
        "waterways/distance.i8": (WORLD, -127, 127),
        "waterways/rivers.u8": (WORLD, 0, 255),
        "climate/coverage.u8": (4320 * 2160, 0, 15),
        "climate/temperature.i16": (4320 * 2160 * 4, -1000, 700),
        "climate/precipitation.i16": (4320 * 2160 * 4, 0, 32767),
        "climate/warmest.i16": (4320 * 2160 * 4, -1000, 700),
    }
    for age in range(1500, 3001, 250):
        core[f"vegetation/forest-{age}.u8"] = (648 * 510, 0, 255)
    for age in (1000, 2000, 3000):
        core[f"vegetation/biome-{age}.rgba"] = (720 * 360, 0, 2**32 - 1)
    local = {
        "longmu/height.i16": (1080 * 576, -32767, 32767),
        "longmu/surround.i16": (3600**2, -32767, 32767),
        "longmu/water.u8": (1080 * 576, 0, 1),
        "titicaca/bed.i16": (660 * 600, -32768, 0),
        "nubia/survey.i16": (1440 * 1980 * 4, -32767, 32767),
        "olympus.i16": (3600**2, -32767, 32767),
        "santorini.i16": (3600**2, -32767, 32767),
    }
    for tag, (n, height) in REGIONS.items():
        local[tag + ".rgba"] = (n, 0, 2**32 - 1)
        if height:
            local[tag + ".i16"] = (n, -32767, 32767)
    for age in range(1500, 3001, 50):
        local[f"ice/{age}.i16"] = (650 * 250, -32767, 32767)
    for age in range(1500, 3000, 100):
        local[f"baltic/{age}.u8"] = (3600**2, 0, 2)
    for name in ("mp", "ph", "rs", "mp_ph"):
        local[f"history/mobile-{name}.i16"] = (110691, -32767, 32767)
    for name in ("modern", "roman", "bronze"):
        local[f"history/ravenna-{name}.i16"] = (2160000, -32768, 32767)
    for step, west, east, south, north in (
        (30, -180, 180, -90, 90),
        (15, 0, 60, 15, 60),
    ):
        for x in range(west, east, 15):
            for y in range(south + 15, north + 1, 15):
                local[f"relief/{step}_{x}_{y}.i16"] = (
                    (54000 // step) ** 2,
                    -24000,
                    18200,
                )
    return core, local


def dtype(name):
    return np.dtype(
        {".i16": "<i2", ".i8": "i1", ".u8": "u1", ".rgba": "<u4"}[Path(name).suffix]
    )


def cell(x, y):
    return int((90 - y) * 40) * 14400 + int((180 + x) * 40)


def require(valid, message):
    if not valid:
        raise ValueError(message)


class Audit:
    def __init__(self, args):
        self.data = args.data
        self.edits = args.engineering or args.data / "engineering"
        self.screens = args.screens
        self.errors = []
        self.warnings = []
        self.notes = []
        self.images = []
        self.digests = {"Data": hashlib.sha256(), "Engineering": hashlib.sha256()}
        self.core, self.local = inventories()
        self.arrays = {}
        self.edited = Counter()
        self.loaded = Counter()
        self.discrepancies = []
        self.points = Counter()

    def check(self, label, fn, *args):
        try:
            return fn(*args)
        except (
            ValueError,
            OverflowError,
            OSError,
            IndexError,
            KeyError,
            TypeError,
            SyntaxError,
            Image.DecompressionBombError,
        ) as exc:
            self.errors.append(f"{label} - {exc}")
            return None

    def hash(self, group, name, data):
        h = self.digests[group]
        h.update(name.encode("utf-8") + b"\0" + hashlib.sha256(data).digest())

    def grid(self, root, name, spec):
        n, low, high = spec
        ty = dtype(name)
        path = root / name
        size = path.stat().st_size
        require(
            size == n * ty.itemsize, f"expected {n * ty.itemsize} bytes, found {size}"
        )
        a = np.memmap(path, mode="r", dtype=ty)
        self.hash("Data" if root == self.data else "Engineering", name, a)
        lo, hi = int(a.min()), int(a.max())
        require(low <= lo <= hi <= high, f"range {lo}..{hi} exceeds {low}..{high}")
        if lo == hi:
            self.warnings.append(f"{name} is constant at {lo}")
        if name == "changes.u8":
            for shift in range(0, 8, 2):
                require(not np.any(((a >> shift) & 3) == 3), "undefined change code 3")
        if name.endswith(".rgba"):
            if name.startswith("vegetation/"):
                require((a & 255).max() <= 28, "unknown biome")
            else:
                require((a & 255).max() <= 1, "non-binary reference water byte")
        if name.startswith("relief/") and "earth.i16" in self.arrays:
            sec, x, y = map(int, path.stem.split("_"))
            side = 54000 // sec
            ratio = side // 600
            z = self.arrays["earth.i16"].reshape(7200, 14400)
            anchor = z[
                (90 - y) * 40 : (105 - y) * 40 : 10,
                (180 + x) * 40 : (195 + x) * 40 : 10,
            ]
            sample = a.reshape(side, side)[
                ratio // 2 :: ratio * 10, ratio // 2 :: ratio * 10
            ]
            median = float(np.median(abs(sample * 0.5 - anchor)))
            self.discrepancies.append((median, name))
            if median > 150:
                self.warnings.append(
                    f"{name} median mismatch with global heights {median:.1f} m"
                )
        self.loaded[name.partition("/")[0]] += 1
        return a

    def base(self):
        tiles = sorted((self.data / "basin").glob("*.i16"))
        for tile in tiles:
            if not re.fullmatch(r"-?\d+_-?\d+", tile.stem):
                self.errors.append(f"Malformed basin tile {tile.name}")
                continue
            x, y = map(int, tile.stem.split("_"))
            if not (-180 <= x < 180 and -90 <= y < 90):
                self.errors.append(f"Out-of-range basin tile {tile.name}")
                continue
            self.local["basin/" + tile.name] = (1200**2, -32766, 32766)
        missing = []
        for name, spec in {**self.core, **self.local}.items():
            if name in self.local and not (self.data / name).is_file():
                missing.append(name)
                continue
            a = self.check(name, self.grid, self.data, name, spec)
            if a is not None and (
                name in self.core or name in ("nile.rgba", "longmu/water.u8")
            ):
                self.arrays[name] = a
        if missing:
            self.warnings.append(
                f"{len(missing)} optional desktop grids missing, including "
                + ", ".join(missing[:5])
            )
        if len(tiles) < 227:
            self.warnings.append(
                f"Only {len(tiles)} basin tiles found against the 227-tile desktop reference"
            )
        self.notes.append(
            f"Checked {sum(self.loaded.values())} source grids including {self.loaded['relief']} relief and {self.loaded['basin']} basin tiles."
        )
        if self.discrepancies:
            median, name = max(self.discrepancies)
            self.notes.append(
                f"Largest tile median difference at 3,600 global height samples per relief tile was {median:.1f} m in {name}."
            )
        for path in (
            "windows.tsv",
            "records.tsv",
            "sources.tsv",
            "field.tsv",
            "details.tsv",
            "language.tsv",
            "titicaca/levels.tsv",
        ):
            f = self.data / path
            if f.is_file() and f.stat().st_size:
                self.hash("Data", path, f.read_bytes())
            else:
                self.warnings.append(f"Missing or empty catalog {path}")
        if "earth.i16" in self.arrays:
            z = self.arrays["earth.i16"]
            self.notes.append(f"Original global relief spans {z.min()} to {z.max()} m.")

    def overlay(self, name, water, shore):
        path = self.edits / (name + ".edit")
        if name == "scope":
            n, low, high = WORLD, 1, 4
        else:
            spec = self.core.get(name, self.local.get(name))
            require(
                spec is not None
                and (
                    name.endswith((".i16", ".rgba"))
                    or name in ("waterways/waterways.u8", "waterways/distance.i8")
                ),
                "unrecognized target",
            )
            n, low, high = spec
        size = path.stat().st_size
        require(0 < size <= n * 8 and size % 8 == 0, f"invalid patch size {size}")
        rows = np.memmap(path, mode="r", dtype="<u4").reshape(-1, 2)
        self.hash("Engineering", name + ".edit", rows)
        k, v = rows.T
        require(k.max() < n, f"index {k.max()} outside {n} entries")
        require((k[1:] > k[:-1]).all(), "duplicate or unordered indices")
        if name.endswith((".i16", ".i8")):
            v = v.view("<i4")
        require(
            v.min() >= low and v.max() <= high,
            f"out-of-range replacement {v.min()}..{v.max()}",
        )
        if name == "scope":
            self.notes.append(
                f"Scope cells by fill, cut, mine and dam class are {np.bincount(v, minlength=5)[1:].tolist()}."
            )
            return
        target = self.data / name
        require(
            target.stat().st_size == n * dtype(name).itemsize, "source length mismatch"
        )
        old = np.memmap(target, mode="r", dtype=dtype(name))[k]
        require(
            not (old == v).any(),
            f"{(old == v).sum()} unchanged replacements, check source version",
        )
        if name.endswith(".rgba"):
            require(
                not np.any((old ^ v) & 0x00FFFF00),
                "historical interpretation bytes changed",
            )
            require((v & 255).max() <= 1, "non-binary reference water")
            self.edited["wetland alpha changes"] += int(
                np.count_nonzero((old ^ v) >> 24)
            )
            self.edited["regional mask rows"] += len(k)
        elif name.endswith(".i16"):
            require(not (old == -32768).any(), "edit on missing terrain")
            self.edited["heights"] += len(k)
        elif name.endswith("waterways.u8"):
            require(
                ((old == 0) & (v == 1)).all(), "expected dry land to ocean changes only"
            )
            water[k] = v
            self.edited["new water"] += len(k)
        else:
            require((old > v).all(), "shoreline shift away from water")
            if (v == 0).any():
                self.warnings.append(
                    f"{(v == 0).sum()} edited shoreline values land exactly on zero"
                )
            shore[k] = v
            self.edited["shore distances"] += len(k)

    def engineering(self):
        water = self.arrays.get("waterways/waterways.u8")
        shore = self.arrays.get("waterways/distance.i8")
        if water is not None:
            water = water.copy()
        if shore is not None:
            shore = shore.copy()

        def check_sign():
            return np.count_nonzero((shore < 0) != ((water == 1) | (water == 2)))

        paired = water is not None and shore is not None
        mismatch = check_sign() if paired else None
        if paired and (mismatch or (shore == 0).any()):
            self.errors.append(
                f"Original water grid has {mismatch} sign mismatches and {(shore == 0).sum()} zero distances"
            )
        paths = []
        for d in ("", "relief", "basin", "waterways"):
            paths.extend(sorted((self.edits / d).glob("*.edit")))
        found = {p.relative_to(self.edits).as_posix()[:-5] for p in paths}
        expected = {
            "scope",
            "earth.i16",
            "waterways/distance.i8",
            "waterways/waterways.u8",
        }
        expected.update(
            n
            for n in (
                "nile.rgba",
                "canopic.rgba",
                "pearl.i16",
                "pearl.rgba",
                "pharos.i16",
                "pharos.rgba",
            )
            if (self.data / n).is_file()
        )
        for target in sorted(expected - found):
            self.errors.append("Missing " + target + ".edit")
        for d in ("basin", "relief"):
            if self.loaded[d] and not any(name.startswith(d + "/") for name in found):
                self.warnings.append(f"No {d} edits found")
        for name in sorted(found):
            self.check(name + ".edit", self.overlay, name, water, shore)
        if self.edited["wetland alpha changes"]:
            for target in ("etna2.rgba", "mobile.rgba"):
                if (self.data / target).is_file() and target not in found:
                    self.warnings.append(f"Missing wetland patch for {target}")
        if not paired:
            self.warnings.append(
                "Combined shoreline check skipped because a source failed"
            )
            return
        mismatch = check_sign()
        if mismatch:
            self.errors.append(
                f"After edits, {mismatch} shoreline signs disagree with water classes"
            )
        for x, y, allowed in (
            (-140, 0, (1,)),
            (20, 22, (0,)),
            (51, 42, (2,)),
            (32.75, 23.1, (3, 5)),
            (108.085, 30.353, (3, 5)),
        ):
            if int(water[cell(x, y)]) not in allowed:
                self.errors.append(f"Unexpected water class near {x}, {y}")
        self.notes.append(
            f"Examined {len(paths)} patch files with these change counts, "
            + ", ".join(f"{k} {v:,}" for k, v in self.edited.items())
            + "."
        )
        self.notes.append(
            f"Water and shoreline classes disagree at {mismatch:,} locations after overlay."
        )

    def table(self, name):
        raw = (self.edits / name).read_bytes()
        self.hash("Engineering", name, raw)
        rows = raw.decode("utf-8-sig").splitlines()
        require(bool(rows), "empty table")
        if name == "names.tsv":
            require(
                rows.pop(0) == "category\tlon\tlat\trank\tenglish\tchinese\tkind",
                "unexpected label header",
            )
        kinds = Counter()
        count = 0
        for number, row in enumerate(rows, 1):
            fields = row.split("\t")
            width = {"names.tsv": 7, "canals.tsv": 4}.get(name, 3)
            require(
                len(fields) == width and all(s.strip() for s in fields),
                f"malformed row {number}",
            )
            if name == "names.tsv":
                cat, x, y, rank = fields[:4]
                require(
                    int(cat) in range(10) and int(rank) in range(5),
                    f"bad label rank at {number}",
                )
                require(
                    abs(float(x)) <= 180 and abs(float(y)) <= 90,
                    f"bad label coordinates at {number}",
                )
                kinds[int(cat)] += 1
                continue
            if name == "river-axes.tsv":
                require(
                    fields[1] in ("0", "1", "2") and fields[0].isascii(),
                    f"bad label or priority at {number}",
                )
                require(
                    "canal" not in fields[0].lower(),
                    f"canal in river layer at {number}",
                )
                kinds[int(fields[1])] += 1
            else:
                require(
                    fields[1].startswith(("https://", "http://")),
                    f"source URL absent at {number}",
                )
                if name == "canals.tsv":
                    require(0 < float(fields[2]) < 10000, f"invalid buffer at {number}")
            pts = [tuple(map(float, p.split(","))) for p in fields[-1].split()]
            minimum = 2 if name in ("river-axes.tsv", "canals.tsv") else 3
            require(len(set(pts)) >= minimum, f"degenerate geometry at {number}")
            last = None
            for x, y in pts:
                require(abs(x) <= 180 and abs(y) <= 90, f"bad coordinate at {number}")
                if name == "river-axes.tsv" and last is not None:
                    require(abs(x - last) < 180, f"dateline jump at {number}")
                last = x
            count += len(pts)
        if name == "names.tsv":
            require(len(kinds) == 10, "incomplete name categories")
        if name == "river-axes.tsv":
            require(len(kinds) == 3, "missing river priority")
            self.notes.append(
                f"River vertices {count:,} across {len(rows):,} paths. Counts by priority are {[kinds[k] for k in range(3)]}."
            )
        self.points[name] = len(rows)

    def hydro_notes(self):
        name = "hydro-notes.tsv"
        raw = (self.edits / name).read_bytes()
        self.hash("Engineering", name, raw)
        rows = raw.decode("utf-8-sig").splitlines()
        require(
            len(rows) > 1 and len(rows[0].split("\t")) == 10,
            "invalid note header or empty table",
        )
        for i, row in enumerate(rows[1:], 2):
            fields = row.split("\t")
            require(
                len(fields) == 10 and all(t.strip() for t in fields),
                f"incomplete note at line {i}",
            )
            x, y, r = map(float, fields[:3])
            first, last = map(int, fields[3:5])
            require(
                abs(x) <= 180 and abs(y) <= 90 and 0 < r <= 20040,
                f"invalid note position or radius on line {i}",
            )
            require(
                -1000 <= first <= last <= 500 and first != 0 and last != 0,
                f"invalid study dates on line {i}",
            )
            require(
                fields[9].startswith(("https://", "http://")),
                f"missing note URL on line {i}",
            )
        self.notes.append(
            f"Hydrology notes {len(rows) - 1} with location, time interval and source URL."
        )

    def references(self):
        self.check("hydro-notes", self.hydro_notes)
        for name in ("names.tsv", "river-axes.tsv"):
            self.check(name, self.table, name)
        for name in ("canals.tsv", "mines.tsv", "reclamation.tsv"):
            if (self.edits / name).exists():
                self.check(name, self.table, name)
        if "names.tsv" in self.points:
            self.notes.append(
                f"Geographic labels {self.points['names.tsv']:,} across ten categories."
            )
        for name, columns in (
            ("language.tsv", 2),
            ("sources.tsv", 7),
            ("sources.zh.tsv", 7),
        ):
            f = self.edits / name
            if not f.is_file():
                self.warnings.append(f"Missing supplementary catalog {name}")
                continue
            raw = f.read_bytes()
            self.hash("Engineering", name, raw)
            lines = raw.decode("utf-8-sig").splitlines()
            if len(lines) < 2 or any(len(s.split("\t")) != columns for s in lines):
                self.errors.append(f"Malformed supplementary catalog {name}")
        delta = self.grid(self.edits, "floodplains.u8", (WORLD, 0, 1))
        for x, y, v in (
            (31.1, 30.9, 1),
            (90, 23.3, 1),
            (-90.6, 30, 1),
            (113.4, 22.6, 1),
            (-50.5, -0.5, 1),
            (0, 0, 0),
            (-150, 12, 0),
        ):
            if delta[cell(x, y)] != v:
                self.errors.append(f"Delta control failed at {x}, {y}")
        n = int(delta.sum())
        if n != 164317:
            self.warnings.append(
                f"Delta cell count differs from the 164,317-cell reference, found {n:,}"
            )
        self.notes.append(
            f"Candidate delta cells {n:,}. Zero means no recorded intersection."
        )

    def capture(self, name, metrics):
        ms, level, deviation, white = metrics
        require(
            ms >= 0
            and 0 <= level <= 255
            and 0 <= deviation <= 128
            and white >= 0
            and white.is_integer(),
            "invalid metrics",
        )
        with Image.open(self.screens / (name + ".png")) as png:
            require(png.format == "PNG" and min(png.size) >= 64, "not a usable PNG")
            image = png.convert("RGB")
        w, h = image.size
        pixels = np.asarray(image)[h // 5 : 4 * h // 5, w // 5 : 4 * w // 5]
        lum = pixels @ np.array([0.2126, 0.7152, 0.0722])
        pale = pixels.min(axis=2) > 223
        mean, sd = float(lum.mean()), float(lum.std())
        self.images.append((name, w, h, mean, sd, pale.mean(), ms))
        if (
            abs(mean - level) > 0.002
            or abs(sd - deviation) > 0.002
            or int(pale.sum()) != white
        ):
            self.errors.append(
                f"{name}.png disagrees with zoom.tsv. Recomputed {mean:.4f}, {sd:.4f}, {pale.sum()} white pixels."
                + (
                    " Separate --verify and --verify-zoom captures."
                    if name in ("gulf", "river")
                    else ""
                )
            )
        if sd < 0.2 or pale.mean() >= 0.90:
            self.errors.append(
                f"{name} appears blank or nearly white, luma deviation {sd:.2f}, white {pale.mean():.1%}"
            )
        elif sd < 2:
            self.warnings.append(f"{name} has low contrast, deviation {sd:.2f}")
        # Detect dense bright patches rather than counting isolated snow pixels.
        ny, nx = pale.shape
        tiles = (
            pale[: ny // 24 * 24, : nx // 24 * 24]
            .reshape(ny // 24, 24, nx // 24, 24)
            .mean((1, 3))
        )
        row, col = np.unravel_index(tiles.argmax(), tiles.shape)
        if tiles[row, col] >= 0.95 or pale.mean() > 0.05:
            self.warnings.append(
                f"{name} bright patch near pixel ({w // 5 + 24 * col},{h // 5 + 24 * row}), 24 px block {tiles[row, col]:.0%} white, centre {pale.mean():.2%}. Check snow or cloud-like artifacts."
            )
        return image

    def zoom(self):
        header = "Longitude\tLatitude\tDistance\tTilt\tMilliseconds\tMean luma\tLuma deviation\tWhite pixels"
        rows = (self.screens / "zoom.tsv").read_text(encoding="utf-8-sig").splitlines()
        require(rows and rows[0] == header, "unexpected zoom.tsv header")
        lookup = {v: k for k, v in VIEWS.items()}
        shots = {}
        for number, row in enumerate(rows[1:], 2):
            try:
                vals = tuple(map(float, row.split("\t")))
                require(
                    len(vals) == 8 and all(map(math.isfinite, vals)),
                    f"invalid metrics at row {number}",
                )
                label = lookup.get(vals[:4])
                if label is None:
                    self.warnings.append(
                        f"Unrecognized verification pose at row {number}"
                    )
                    continue
                require(label not in shots, f"duplicate pose {label}")
                image = self.check(label, self.capture, label, vals[4:])
                shots[label] = image if label.startswith("range-") else None
            except ValueError as exc:
                self.errors.append(f"zoom.tsv row {number} - {exc}")
        for label in sorted(VIEWS.keys() - shots.keys()):
            self.errors.append(f"Missing zoom pose {label}")
        if not self.images:
            return
        dims = {(w, h) for _, w, h, *_ in self.images}
        if len(dims) > 1:
            self.warnings.append("Image sizes vary across the zoom run")
        slow = max(self.images, key=lambda row: row[-1])
        bright = max(self.images, key=lambda row: row[5])
        self.notes.append(
            f"Read {len(self.images)}/{len(VIEWS)} PNGs. Peak centre white fraction {bright[5]:.3%} in {bright[0]}. Slowest capture {slow[0]} took {slow[-1]:,.0f} ms."
        )
        self.notes.extend(
            [
                "",
                "| Adjacent distances (m) | RGB mean error | P95 | Peak block error |",
                "| --- | ---: | ---: | ---: |",
            ]
        )
        for far, near in pairwise(RANGES):
            if far / near > 1.15:
                continue
            frames = []
            for distance in (far, near):
                im = shots.get(f"range-{distance}")
                if im is None:
                    break
                w, h = im.size
                radius = 0.3 * near / distance
                crop = (
                    (0.5 - radius) * w,
                    (0.5 - radius) * h,
                    (0.5 + radius) * w,
                    (0.5 + radius) * h,
                )
                frames.append(
                    np.asarray(
                        im.resize((384, 216), Image.Resampling.BILINEAR, box=crop),
                        dtype="f",
                    )
                )
            if len(frames) != 2:
                continue
            diff = np.abs(frames[0] - frames[1]).mean(2)
            avg, p95, peak = (
                diff.mean(),
                np.percentile(diff, 95),
                diff.reshape(9, 24, 16, 24).mean((1, 3)).max(),
            )
            self.notes.append(
                f"| {far:,} to {near:,} | {avg:.2f} | {p95:.2f} | {peak:.2f} |"
            )
            if avg > 10 or p95 > 35 or peak > 60:
                self.warnings.append(
                    f"Check the layer transition between {far:,} and {near:,} m"
                )

    def run(self, baseline):
        self.check("Data", self.base)
        self.check("Edits", self.engineering)
        self.check("References", self.references)
        if self.screens:
            self.check("Screens", self.zoom)
        else:
            self.warnings.append("No --screens supplied. Image checks skipped.")
        hashes = [
            f"{group} SHA-256 {value.hexdigest()}"
            for group, value in self.digests.items()
        ]
        if baseline:
            before = self.check("Baseline", baseline.read_text, "utf-8-sig") or ""
            for label in hashes:
                if label not in before:
                    self.warnings.append(
                        label.split()[0]
                        + " inventory differs from baseline or baseline lacks a matching fingerprint"
                    )
        notes = [("- " + s if s and not s.startswith("|") else s) for s in self.notes]
        report = [
            "# Terrain audit",
            "",
            f"**Errors {len(self.errors)} | Warnings {len(self.warnings)}**",
            "",
            "## Measurements",
            "",
            *notes,
        ]
        for title, findings in (("Errors", self.errors), ("Review", self.warnings)):
            if findings:
                report.extend(
                    ["", f"## {title}", "", *["- " + t for t in findings[:20]]]
                )
                if len(findings) > 20:
                    report.append(
                        f"- {len(findings) - 20} more findings in this category"
                    )
        report.extend(
            [
                "",
                "## Fingerprints",
                "",
                *["- " + v for v in hashes],
                "",
                "Checks cover the listed local files and selected camera poses. Unflagged terrain may still contain modern features, misplaced channels, rendering gaps or unsupported historical detail.",
            ]
        )
        return "\n".join(report) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", required=True, type=Path)
    parser.add_argument("--engineering", type=Path, help="Defaults to Data/engineering")
    parser.add_argument(
        "--screens", type=Path, help="Existing zoom.tsv and matching PNGs"
    )
    parser.add_argument(
        "--baseline",
        type=Path,
        help="Previous Markdown report for fingerprint comparison",
    )
    parser.add_argument(
        "--report", type=Path, help="New Markdown file. By default write to stdout."
    )
    args = parser.parse_args()
    if args.report and (args.report.suffix.lower() != ".md" or args.report.exists()):
        parser.error("Choose a new .md report path")
    audit = Audit(args)
    result = audit.run(args.baseline)
    if args.report:
        with args.report.open("x", encoding="utf-8", newline="\n") as stream:
            stream.write(result)
    else:
        print(result, end="")
    return int(bool(audit.errors))


if __name__ == "__main__":
    sys.exit(main())
