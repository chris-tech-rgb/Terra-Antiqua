"""Restore supported inland breaks in an existing schematic channel layer."""

import argparse
import hashlib
import json
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from itertools import pairwise
from pathlib import Path

import numpy as np
import shapely
from lake_contacts import Margins
from pyogrio.raw import read
from river_axes import LAKES, NAMES, RESERVOIRS, RIVERS, SKIP, ascii_name
from shapely.ops import substring, unary_union
from waterways import GDW, SOURCES, features, polygons


@dataclass
class Axis:
    number: int
    name: str
    geometry: object
    rank: int
    fid: int
    slots: list = field(default_factory=list)


@dataclass
class Span:
    start: float
    end: float
    row: int
    ends: tuple


@dataclass
class Proposal:
    mode: str
    axis: Axis
    ends: tuple
    path: object
    centre_fid: int | None = None


def read_lines(file, count):
    rows = [r.split("\t") for r in file.read_text("ascii").splitlines()]
    if not rows or any(len(r) != count for r in rows):
        raise ValueError("Wrong column count")
    lines = [
        shapely.LineString(
            np.fromstring(r[2].replace(",", " "), sep=" ").reshape(-1, 2)
        )
        for r in rows
    ]
    if count == 4 and any(
        len(row[3].split()) != len(g.coords) for row, g in zip(rows, lines)
    ):
        raise ValueError("Inconsistent scale count")
    return rows, np.asarray(lines)


def source(cache):
    data, attr = features(
        cache, ["scalerank", "featurecla", "name", "rivernum", "name_en"]
    )
    streams = []
    crossings = []
    cuts = []
    for fid, (rank, kind, original, num, english) in enumerate(zip(*attr, strict=True)):
        label = ascii_name(NAMES.get(num) or english or original or "Unnamed river")
        if num in SKIP or kind == "Canal" or "canal" in label.lower():
            cuts.append(data[fid])
            continue
        if kind not in ["River", "Lake Centerline"]:
            continue
        for geom in shapely.get_parts(shapely.line_merge(data[fid])):
            if num == 229 and geom.bounds[3] < 31.4:
                continue
            ax = Axis(
                int(num), label, geom, 0 if rank <= 3 else 1 if rank <= 6 else 2, fid
            )
            (streams if kind == "River" else crossings).append(ax)
    return streams, crossings, cuts


def locate(streams, fields, old, current):
    # Match each fragment to one source part using both ends, label,
    # priority and the length of the original pre-fit part.
    tree = shapely.STRtree([s.geometry for s in streams])
    unresolved = []
    ends = np.array([[g.coords[0], g.coords[-1]] for g in old])
    anchors = np.array([[g.coords[0], g.coords[-1]] for g in current])
    if not np.array_equal(ends, anchors):
        raise ValueError("Channel and source terminals disagree")
    hits, ids = tree.query(
        shapely.points(ends[:, 0]), predicate="dwithin", distance=0.000035
    )
    options = defaultdict(list)
    for row, aid in zip(hits, ids):
        ax = streams[aid]
        if ax.name != fields[row][0] or ax.rank != int(fields[row][1]):
            continue
        pts = shapely.points(ends[row])
        if shapely.distance(ax.geometry, pts[1]) > 0.000035:
            continue
        a, b = shapely.line_locate_point(ax.geometry, pts)
        if abs(abs(b - a) - old[row].length) > 0.0006 or abs(a - b) < 0.0000001:
            continue
        order = 0 if a < b else 1
        options[row].append(
            (
                aid,
                Span(
                    min(a, b),
                    max(a, b),
                    int(row),
                    (int(row) * 2 + order, int(row) * 2 + 1 - order),
                ),
            )
        )
    for row, g in enumerate(old):
        if len(options[row]) != 1:
            unresolved.append(row)
            continue
        aid, slot = options[row][0]
        streams[aid].slots.append(slot)
    for ax in streams:
        ax.slots.sort(key=lambda x: x.start)
    print("Unresolved source parts", len(unresolved), flush=True)
    return anchors.reshape(-1, 2), unresolved


def segment(g, a, b):
    a, b = max(0, a), max(0, b)
    if abs(a - b) < 1e-9:
        return [g.interpolate(a).coords[0]]
    return substring(g, a, b).coords[:]


def proposal(mode, ax, first, last, coords, anchors):
    p = np.asarray(coords, dtype=float)
    p[0] = anchors[first]
    p[-1] = anchors[last]
    p = np.round(p, 5)
    p = p[np.r_[True, np.any(np.diff(p, axis=0) != 0, axis=1)]]
    if len(p) < 2 or first // 2 == last // 2 or np.array_equal(p[0], p[-1]):
        return None
    geom = shapely.LineString(p)
    if not geom.is_simple or max(np.abs(np.diff(p[:, 0]))) > 180:
        return None
    return Proposal(mode, ax, (first, last), geom)


def proposals(streams, crossings, anchors):
    tails = defaultdict(list)
    result = []
    for ax in streams:
        if not ax.slots:
            continue
        g = ax.geometry
        for left, right in pairwise(ax.slots):
            if right.start <= left.end:
                continue
            points = segment(g, left.end, right.start)
            item = proposal("river", ax, left.ends[1], right.ends[0], points, anchors)
            if item:
                result.append(item)
        if g.is_closed:
            continue
        for tail, terminal, d in [
            (ax.slots[0].start, ax.slots[0].ends[0], 0),
            (ax.slots[-1].end, ax.slots[-1].ends[1], g.length),
        ]:
            path = segment(g, tail, d)
            if len(path) == 1:
                path = [tuple(anchors[terminal]), *path]
            tails[ax.number].append((ax, terminal, path))
    # A cross-reservoir centre line needs two unique continuations of the
    # same numbered source river. Do not match generic names by proximity.
    for ax in crossings:
        chain = ax.geometry.coords[:]
        ends = []
        for coord in [chain[0], chain[-1]]:
            hits = [
                (src, k, p)
                for src, k, p in tails[ax.number]
                if np.linalg.norm(np.subtract(coord, p[-1])) <= 0.0006
            ]
            if len(hits) != 1:
                break
            ends.append(hits[0])
        if len(ends) != 2 or ends[0][0].name != ends[1][0].name:
            continue
        (parent, a, left), (_, b, right) = ends
        item = proposal("centre", parent, a, b, left + chain + right[::-1], anchors)
        if item:
            item.centre_fid = ax.fid
            result.append(item)
    # A source multipart split may leave two records just short of their
    # common node. Preserve the paired source tails and roundoff only.
    for parts in tails.values():
        for i, (src, a, left) in enumerate(parts):
            for nxt, b, right in parts[i + 1 :]:
                if src.name != nxt.name or src.fid != nxt.fid or src is nxt:
                    continue
                if np.linalg.norm(np.subtract(left[-1], right[-1])) > 0.00018:
                    continue
                if (
                    max(
                        np.linalg.norm(anchors[t] - end[-1])
                        for t, end in ((a, left), (b, right))
                    )
                    > 0.000025
                ):
                    continue
                # A tiny multipart seam needs two aligned, uncut source
                # ends. Avoid joining adjacent arms of a bifurcation.
                headings = []
                for source_axis, side in [(src, left[-1]), (nxt, right[-1])]:
                    g = source_axis.geometry
                    first = side == g.coords[0]
                    u = np.subtract(side, g.coords[1 if first else -2])
                    headings.append(u / max(np.linalg.norm(u), 1.0e-12))
                gap = anchors[b] - anchors[a]
                if (
                    headings[0] @ headings[1] > -0.5
                    or headings[0] @ gap < 0
                    or headings[1] @ gap > 0
                ):
                    continue
                item = proposal(
                    "junction", src, a, b, [anchors[a], anchors[b]], anchors
                )
                if item:
                    result.append(item)
    return result


def shape_index(values):
    geoms = np.array(values)
    bad = ~shapely.is_valid(geoms)
    geoms[bad] = shapely.make_valid(geoms[bad])
    return shapely.STRtree(geoms)


def archives(cache):
    files = {}
    for name, (_, size, digest) in SOURCES.items():
        p = cache / name
        if not p.is_file() and name.startswith("ne_"):
            p = cache.parent / name
        with p.open("rb") as stream:
            if (
                p.stat().st_size != size
                or hashlib.file_digest(stream, "sha256").hexdigest() != digest
            ):
                raise ValueError("Check original archive " + name)
        files[name] = p
    return files


class Screen:
    def __init__(self, files, cuts, canals, pack):
        layers = polygons(files)
        self.retained = shape_index(np.concatenate([g for g, c in layers if c == 2]))
        self.removed = shape_index(np.concatenate([g for g, c in layers if c == 3]))
        bodies, (kind,) = features(files[LAKES], ["featurecla"])
        self.natural = shape_index(bodies[kind != "Reservoir"])
        self.reservoir = shape_index(bodies[kind == "Reservoir"])
        barriers = str(files[GDW]) + "!GDW_v1_0_shp/GDW_barriers_v1_0.shp"
        names = ["GDW_ID", "DAM_TYPE", "LAKE_CTRL", "YEAR_DAM", "PRE_YEAR", "YEAR_SRC"]
        meta, _, _, data = read(barriers, columns=names, read_geometry=False)
        if list(meta["fields"]) != names:
            raise ValueError("Unrecognised GDW fields")
        code, dam, ctrl, year, before, origin = data
        bodies, (keys,) = features(str(files[GDW]) + RESERVOIRS, ["GDW_ID"])
        order = np.argsort(code)
        take = order[np.searchsorted(code[order], keys)]
        if not np.array_equal(code[take], keys):
            raise ValueError("Could not join GDW IDs")
        regular = ((dam == "Dam") & ~np.isin(ctrl, ["Yes", "Maybe", "Enlarged"]))[take]
        modern = (
            (year >= 1800)
            & (year <= 2024)
            & (before == -99)
            & np.isin(origin, ["GRanD", "Estimated", "JRC-GSW", "NID", "Other"])
        )[take]
        self.gdw = shape_index(bodies[regular])
        self.ids = keys[regular]
        self.modern = modern[regular]
        self.protected = shape_index(bodies[~regular])
        for line in canals.read_text("ascii").splitlines():
            points = np.fromstring(
                line.split("\t")[3].replace(",", " "), sep=" "
            ).reshape(-1, 2)
            cuts.append(shapely.LineString(points))
        self.cuts = shapely.STRtree(cuts)
        self.margins = Margins(pack / "lake-margins.bin")

    def test(self, item):
        path = item.path
        if len(self.cuts.query(path, predicate="dwithin", distance=0.002)):
            return "canal", []
        for tree in [self.protected, self.natural, self.retained]:
            if len(tree.query(path, predicate="intersects")):
                return "lake", []
        if item.mode == "junction":
            if any(
                len(tree.query(path, predicate="dwithin", distance=0.0001))
                for tree in [self.gdw, self.reservoir, self.removed]
            ):
                return "wet_junction", []
            if any(self.margins.field(x, y) < 0 for x, y in path.coords):
                return "wet_display", []
            return "", []
        explicit = self.gdw.query(path, predicate="intersects")
        ne = self.reservoir.query(path, predicate="intersects")
        if not len(explicit) and not len(ne):
            return "no_reservoir", []
        # The river class is independent evidence of a natural drainage.
        # A lake centre line needs positive evidence for modern removal.
        if item.mode == "centre":
            if not self.modern[explicit].any():
                return "undated_centre", []
            ids = self.removed.query(path, predicate="intersects")
            cover = self.removed.geometries[ids]
        else:
            cover = np.concatenate(
                [self.gdw.geometries[explicit], self.reservoir.geometries[ne]]
            )
        if not len(cover):
            return "no_removal", []
        # Limit overlay work on very large sinuous reservoir outlines.
        # The clip rectangle stays outside every possible terminal test.
        if item.mode == "river" and shapely.get_num_coordinates(cover).sum() > 4000:
            x0, y0, x1, y1 = path.bounds
            local = shapely.clip_by_rect(
                cover, x0 - 0.001, y0 - 0.001, x1 + 0.001, y1 + 0.001
            )
            if shapely.is_valid(local).all() and not shapely.is_empty(local).any():
                cover = local
        wet = cover[0] if len(cover) == 1 else unary_union(cover)
        uncovered = path.difference(wet)
        if item.mode == "centre":
            if uncovered.length > 0.09 * path.length or any(
                part.length > 0.012 for part in shapely.get_parts(uncovered)
            ):
                return "partly_dry_centre", []
            if (
                max(
                    (
                        path.intersection(self.gdw.geometries[k]).length
                        for k in explicit
                        if self.modern[k]
                    ),
                    default=0,
                )
                < 0.65 * path.length
            ):
                return "no_single_dam", []
        elif uncovered.length > 0.00009:
            # The source clips used a 0.00002 degree clearance. At grazing
            # angles its along-channel projection can exceed a dozen metres.
            if uncovered.length > 0.0015:
                return "partly_dry", []
            samples = shapely.get_coordinates(shapely.segmentize(uncovered, 0.00002))
            if not shapely.dwithin(wet, shapely.points(samples), 0.000035).all():
                return "partly_dry", []
        if any(
            self.margins.field(x, y) < 0
            for x, y in shapely.segmentize(path, 0.001).coords
        ):
            return "wet_display", []
        return "", [int(v) for v in sorted(self.ids[explicit])]


def clashes(line, others):
    # Touching at the intended endpoints is allowed. A line crossing or
    # coinciding with a pre-existing channel is ambiguous.
    ends = shapely.MultiPoint([line.coords[0], line.coords[-1]])
    for other in others:
        common = other.intersection(line)
        if common.length > 0 or any(
            ends.distance(shapely.Point(xy)) > 0.0000001
            for xy in shapely.get_coordinates(common)
        ):
            return True
    return False


def screen(items, masks, current):
    index = shapely.STRtree(current)
    used = Counter()
    candidates = []
    stats = Counter()
    for count, item in enumerate(items):
        if count % 1500 == 0:
            print("Screening", count, flush=True)
        cause, ids = masks.test(item)
        if not cause:
            hits = index.query(item.path, predicate="intersects")
            if item.mode == "junction" and len(hits) != 2:
                cause = "busy_junction"
            if clashes(item.path, current[hits]):
                cause = "crossing"
        if cause:
            stats[cause] += 1
        else:
            used.update(item.ends)
            candidates.append((item, ids))
    index = shapely.STRtree([item.path for item, ids in candidates])
    chosen = []
    for i, (item, ids) in enumerate(candidates):
        if any(used[k] > 1 for k in item.ends):
            stats["branch"] += 1
            continue
        hits = index.query(item.path, predicate="intersects")
        if clashes(item.path, index.geometries[hits[hits != i]]):
            stats["crossing"] += 1
            continue
        chosen.append((item, ids))
    return chosen, stats


def output_file(chosen, rows, stats, filename):
    report = []
    result = []
    for item, ids in chosen:
        a, b = item.ends
        vertices = np.asarray(item.path.coords)
        widths = []
        rank = item.axis.rank
        for i in (a, b):
            row = rows[i // 2]
            widths.append(abs(int(row[3].split()[-(i % 2)])))
        coords = " ".join(f"{x:.5f},{y:.5f}" for x, y in vertices)
        xy = np.radians(vertices)
        distance = np.diff(xy, axis=0)
        length = 6371 * np.hypot(
            distance[:, 0] * np.cos(0.5 * (xy[1:, 1] + xy[:-1, 1])), distance[:, 1]
        )
        s = np.r_[0, length.cumsum()]
        # All signs are negative. Blend toward the schematic scale away from
        # the terminal samples, even if those samples have measured support.
        base = (115, 63, 34)[rank]
        shape = np.interp(s, [0, s[-1]], np.log(widths))
        weight = np.clip(1 - np.minimum(s, s[-1] - s) / 5.5, 0, 1)
        scales = -np.rint(np.exp(weight * shape + (1 - weight) * np.log(base))).astype(
            int
        )
        values = " ".join(map(str, scales))
        result.append(f"{item.axis.name}\t{rank}\t{coords}\t{values}\n")
        report.append(
            {
                "name": item.axis.name,
                "mode": item.mode,
                "river_id": item.axis.number,
                "source_fid": item.axis.fid,
                "centre_fid": item.centre_fid,
                "gdw": ids,
                "km": round(float(s[-1]), 4),
                "rows": [a // 2 + 1, b // 2 + 1],
                "terminals": [a % 2, b % 2],
            }
        )
    if not result:
        raise ValueError("No qualifying channel links")
    stats["accepted"] = dict(Counter(r["mode"] for r in report))
    stats["length_km"] = round(sum(r["km"] for r in report), 2)
    stats["n_river_ids"] = len({r["river_id"] for r in report})
    stats["examples"] = {
        n: sum(r["name"] == n for r in report)
        for n in ("Rhone", "Durance", "Po", "Adige")
    }
    print(json.dumps(stats, indent=2))
    print("Centres", [r["name"] for r in report if r["mode"] == "centre"])
    stats["links"] = report
    filename.parent.mkdir(parents=True, exist_ok=True)
    filename.write_text("".join(result), encoding="ascii", newline="\n")
    filename.with_suffix(".json").write_text(
        json.dumps(stats, indent=1) + "\n", encoding="ascii"
    )


def build(args):
    pack = args.data / "engineering"
    if args.output.resolve().is_relative_to(args.data.resolve()):
        raise ValueError("Use a staging directory outside the installed data")
    files = archives(args.water)
    rows, old = read_lines(pack / "river-axes.tsv", 3)
    shaped, current = read_lines(pack / "channel-form.tsv", 4)
    if [r[:2] for r in rows] != [r[:2] for r in shaped]:
        raise ValueError("Unexpected channel order")
    streams, crossings, cuts = source(files[RIVERS])
    anchors, unresolved = locate(streams, rows, old, current)
    items = proposals(streams, crossings, anchors)
    print("Proposals", Counter(i.mode for i in items), flush=True)
    masks = Screen(files, cuts, args.canals, pack)
    chosen, declined = screen(items, masks, current)
    stats = {
        "channel_sha256": hashlib.sha256(
            (pack / "channel-form.tsv").read_bytes()
        ).hexdigest(),
        "rows": len(rows),
        "unresolved": len(unresolved),
        "proposals": dict(Counter(i.mode for i in items)),
        "declined": dict(declined),
        "links_total": len(chosen),
    }
    output_file(chosen, shaped, stats, args.output)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("data", "water", "canals", "output"):
        parser.add_argument("--" + arg, type=Path, required=True)
    build(parser.parse_args())
