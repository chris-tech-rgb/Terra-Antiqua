"""Inventory directory eligibility and test global inland anchors without rendering."""

import argparse
import csv
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np
import shapely as sh
from estuary_contacts import raster
from lake_audit import bilinear, chessboard, marine_rule, smooth
from lake_contacts import Margins

CATEGORIES = (
    "Oceans and seas",
    "Bays, straits and fjords",
    "Natural lakes",
    "Rivers and falls",
    "Islands and archipelagos",
    "Peninsulas, coasts and capes",
    "Mountain ranges",
    "Plateaus, plains and hills",
    "Valleys and basins",
    "Deserts, deltas and wetlands",
    "Evidence",
    "Water study",
    "Waterworks",
    "Landscape",
    "Geographic changes",
    "Ancient harbours",
)
BREAK = -2147483648


def rows(root, name, optional=False):
    path = root / (name + ".tsv")
    if optional and not path.exists():
        return []
    with path.open(encoding="utf-8-sig") as f:
        return [r.rstrip("\r\n").split("\t") for r in f.readlines()[1:] if r.strip()]


def save(path, columns, records):
    with path.open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(columns.split())
        writer.writerows(records)


def ids(root, name):
    return [v[0] for v in rows(root, name)]


class Directory:
    def __init__(self, pack, data):
        self.objects = {}
        self.notes = defaultdict(set)
        self.links = defaultdict(set)
        self.work = Counter()
        self.testimony = Counter()
        self.stages = defaultdict(list)
        self.bad = []

        def insert(key, kind, x, y, en, source, group):
            if not key or not 0 <= int(kind) < len(CATEGORIES) or key in self.objects:
                raise ValueError("Invalid or duplicate ID: " + key)
            x, y = float(x), float(y)
            if not (-180 <= x <= 180 and -90 <= y <= 90):
                raise ValueError(key)
            self.objects[key] = (int(kind), x, y, en, source, group)

        for group in ("objects", "supplementary-objects", "research-objects"):
            for r in rows(pack, group, group != "objects"):
                insert(*r[:5], r[8], group)
            if group == "objects":
                self.physical = list(self.objects)
        for r in rows(data, "records", True):
            insert("site-" + r[0], 10, r[1], r[2], r[8], r[0], "records")
        for i, r in enumerate(rows(pack, "hydro-notes", True), 1):
            key = f"study-{r[0]}-{r[1]}-{r[3]}"
            if key in self.objects:
                key += "-" + str(i)
            insert(key, 11, r[0], r[1], r[5], r[9], "hydro-notes")
        for r in rows(pack, "ports", True):
            insert(r[0], 15, r[1], r[2], r[5], r[9], "ports")
        for r in rows(pack, "changes", True):
            insert(r[0], 14, r[2], r[3], r[7], r[15], "changes")

        def link(a, b, source):
            if a not in self.objects or b not in self.objects:
                self.bad.append((a, b, source))
            elif a != b:
                self.links[a].add(b)
                self.links[b].add(a)

        for group in ("object-links", "article-links"):
            for a, _, b in rows(pack, group, True):
                link(a, b, group)
        for group, fields in (
            ("ports", [12, 13]),
            ("hydraulic", [5, 6]),
            ("changes", [11, 12]),
            ("witnesses", [10]),
            ("attestations", [10]),
        ):
            for r in rows(pack, group, True):
                key = r[0]
                if key not in self.objects:
                    self.bad.append((key, key, group))
                if group == "hydraulic":
                    self.work[key] += 1
                if group in ("witnesses", "attestations"):
                    self.testimony[key] += 1
                if group in ("ports", "changes"):
                    for b in r[14 if group == "ports" else 1].split("|"):
                        if b:
                            link(key, b, group)
                for j in fields:
                    for k in re.findall(r"\[\[([^:|\]]+)[:|]", r[j]):
                        link(key, k, group)
        self.dated = Counter()
        for group in ("channels-dated", "channels-east"):
            for r in rows(pack, group, True):
                change = "change-" + r[0]
                rivers = [k for k in self.links[change] if self.objects[k][0] == 3]
                if len(rivers) == 1:
                    self.dated[rivers[0]] += 1
                else:
                    self.dated[change] += 1
        modes = {tuple(r[:3]): r[4] for r in rows(pack, "surface-modes", True)}
        for group in ("basins", "lakes-dated", "harbour-stages"):
            for r in rows(pack, group, True):
                k = modes.get(
                    tuple(r[:3]), "port-" + r[0] if group == "harbour-stages" else r[0]
                )
                if k not in self.objects and "basin-" + k in self.objects:
                    k = "basin-" + k
                if k not in self.objects:
                    self.bad.append((r[0], k, group))
                else:
                    self.stages[k].append("/".join(r[1:4]))


class Shapes:
    def __init__(self, path, physical):
        blob = path.read_bytes()
        sig, n, parts, points, count = struct.unpack_from("<4s4I", blob)
        if (
            sig != b"TAO1"
            or n != len(physical)
            or len(blob) != 20 + 64801 * 4 + 4 * count + parts * 32 + points * 8
        ):
            raise ValueError("Spatial header does not match object table")
        offsets = np.frombuffer(blob, "<u4", 64801, 20)
        refs = np.frombuffer(blob, "<u4", count, 20 + 64801 * 4)
        start = 20 + 64801 * 4 + 4 * count
        meta = np.frombuffer(blob, "<i4", parts * 8, start).reshape(-1, 8)
        coords = np.frombuffer(blob, "<i4", points * 2, start + parts * 32).reshape(
            -1, 2
        )
        if (
            offsets[0] != 0
            or offsets[-1] != count
            or np.any(offsets[1:] < offsets[:-1])
            or refs.max() >= parts
        ):
            raise ValueError("Invalid spatial references")
        self.counts = defaultdict(Counter)
        self.channels = Counter()
        self.areas = defaultdict(list)
        self.unindexed = set()
        actual = np.bincount(refs, minlength=parts)
        for j, (row, kind, at, num, *_) in enumerate(meta):
            if not (
                0 <= row < n
                and 0 <= kind < 3
                and 0 <= at
                and num > 0
                and int(at) + int(num) <= points
            ):
                raise ValueError("Invalid geometry part")
            key = physical[row]
            self.counts[key][int(kind)] += 1
            if not actual[j]:
                self.unindexed.add(key)
            xy = coords[at : at + num]
            if kind == 1:
                self.channels[(key, xy.tobytes())] += 1
            if kind == 2:
                self.areas[key].append(xy)

    def polygons(self, key):
        for xy in self.areas[key]:
            outer, *holes = [
                r[r[:, 0] != BREAK] / 1e6
                for r in np.split(xy, np.flatnonzero(xy[:, 0] == BREAK))
            ]
            if len(outer) < 4:
                continue
            poly = sh.Polygon(outer, holes=holes)
            if poly.is_valid and poly.area > 0:
                yield poly


def crosswalk(pack, out, book, shapes):
    name_ids = ids(pack, "objects-labels")
    names = rows(pack, "names")
    old = Counter(name_ids)
    labels = []
    for i, (r, k) in enumerate(zip(names, name_ids, strict=True), 1):
        issue = (
            "unknown_id"
            if k not in book.objects
            else "different_category"
            if int(r[0]) != book.objects[k][0]
            else ""
        )
        if issue:
            book.notes[k].add(issue)
        labels.append((i, k, r[0], r[6], r[4], r[1], r[2], r[3], issue))
    save(out / "labels.tsv", "row id category kind en lon lat rank issue", labels)
    mapped = ids(pack, "river-ids")
    routes = Counter(mapped)
    raw = (pack / "river-network.tsv").read_text("ascii").splitlines()
    channels = []
    for i, (line, k) in enumerate(zip(raw, mapped, strict=True), 1):
        name, rank, xy, w = line.split("\t")
        coords = np.fromstring(xy.replace(",", " "), sep=" ").reshape(-1, 2)
        if (
            not np.isfinite(coords).all()
            or (abs(coords) > [180, 90]).any()
            or len(w.split()) != len(coords)
            or len(coords) < 2
        ):
            raise ValueError(f"Invalid reach {i}")
        token = (k, np.rint(coords * 1e6).astype("<i4").tobytes())
        ok = shapes.channels[token] > 0
        if ok:
            shapes.channels[token] -= 1
        issue = ""
        if k not in book.objects:
            issue = "unknown_id"
        elif book.objects[k][0] != 3:
            issue = "not_river"
        elif not ok:
            issue = "no_exact_pick_line"
        if issue:
            book.notes[k].add(issue)
        channels.append(
            (i, k, name, rank, len(coords), *coords[0], *coords[-1], int(ok), issue)
        )
    save(
        out / "channels.tsv",
        "row id name rank stations from_lon from_lat to_lon to_lat pick_match issue",
        channels,
    )
    for (k, _), n in shapes.channels.items():
        if n > 0:
            book.notes[k].add("extra_pick_line")
    return (
        old,
        routes,
        Counter(r[-1] for r in channels if r[-1]),
        sum(bool(r[-1]) for r in labels),
    )


class Fields:
    def __init__(self, data, pack):
        self.shore = raster(data, pack, "waterways/distance.i8", "i1")
        wet = raster(data, pack, "waterways/waterways.u8", "u1")
        self.marine = marine_rule(chessboard(wet == 1), chessboard(wet == 2))
        self.margins = Margins(pack / "lake-margins.bin")

    def sample(self, xy):
        x, y = xy.T
        u, v = (x + 180) * 40 - 0.5, (90 - y) * 40 - 0.5
        coarse = bilinear(self.shore, u, v)
        sea = bilinear(self.marine, u, v, True) / 255
        raw = np.fromiter(
            (self.margins.field(a, b) for a, b in xy), dtype=float, count=len(x)
        )
        weight = (1 - smooth(0.65, 1.5, abs(coarse) * 4 / 127)) * (
            1 - smooth(0, 0.5, sea)
        )
        near = coarse + weight * (raw * (127 / 384) - coarse)
        return np.column_stack((coarse, raw, near, sea))


def proposal(poly, surface, old, needs_coarse):
    w, s, e, n = poly.bounds
    if e - w > 180:
        return None
    x, y = np.meshgrid(np.linspace(w, e, 15)[1:-1], np.linspace(s, n, 15)[1:-1])
    test = np.round(np.column_stack((x.ravel(), y.ravel())), 7)
    test = test[sh.contains_xy(poly, *test.T)]
    if not len(test):
        return None
    levels = surface.sample(test)
    far, fine, near, marine = levels.T
    usable = (near < -0.15) & (fine < 0) & (marine < 0.5)
    if needs_coarse:
        usable &= far < 0
    if not usable.any():
        return None
    sx = np.cos(np.radians(old[1]))
    distance = np.linalg.norm((test - old) * [sx, 1], axis=1) * 111.195
    score = (
        (far < -0.15) * 5000
        + np.minimum(-near, 15)
        + 0.6 * np.minimum(-far, 10)
        - np.minimum(5, distance * 0.01)
    )
    score[~usable] = -np.inf
    best = int(np.argmax(score))
    return float(score[best]), *test[best], int(far[best] < 0), 1, float(distance[best])


def lakes(book, shapes, surface, out):
    keys = [k for k, v in book.objects.items() if v[0] == 2]
    keys.sort(key=lambda k: tuple(np.floor(book.objects[k][1:3])))
    xy = np.array([book.objects[k][1:3] for k in keys])
    values = surface.sample(xy)
    status = {}
    log = []
    suggestions = []
    for k, (x, y), (coarse, fine, near, marine) in zip(keys, xy, values, strict=True):
        name = book.objects[k][3]
        unnamed = int(name.startswith("Unnamed ") or not name)
        far = bool(marine < 0.5 and coarse < 0)
        close = bool(marine < 0.5 and near < 0)
        polys = list(shapes.polygons(k))
        in_shape = any(poly.covers(sh.Point(x, y)) for poly in polys)
        candidate = None
        if k not in book.stages and (not far or not close) and polys:
            for poly in polys:
                if in_shape and not poly.covers(sh.Point(x, y)):
                    continue
                option = proposal(poly, surface, np.array([x, y]), far or close)
                if option and (not candidate or option[0] > candidate[0]):
                    candidate = option
        if candidate:
            _score, a, b, wet1, wet2, _shift = candidate
            suggestions.append((k, f"{a:.7f}", f"{b:.7f}", wet1, wet2))
        if k in book.stages:
            reason = "dated_override"
        elif not polys:
            reason = "unverified_point"
        else:
            if not in_shape:
                book.notes[k].add("outside_pick_polygon")
            if not far:
                book.notes[k].add("coarse_not_lake")
            if not close:
                book.notes[k].add("near_not_lake")
            if marine >= 0.5:
                book.notes[k].add("marine_weight")
            reason = (
                "both_wet"
                if far and close
                else "near_only"
                if close
                else "coarse_only"
                if far
                else "neither_wet"
            )
        status[k] = (reason, unnamed, bool(candidate))
        log.append(
            (
                k,
                name,
                unnamed,
                x,
                y,
                int(in_shape),
                round(coarse, 4),
                round(fine, 4),
                round(near, 4),
                round(marine, 5),
                int(far),
                int(close),
                reason,
                round(candidate[-1], 3) if candidate else "",
            )
        )
    save(
        out / "lake-anchors.tsv",
        "id en unnamed lon lat anchor_in_pick coarse_signed raw_fine near_signed marine coarse near state suggestion_km",
        log,
    )
    save(out / "lake-suggestions.tsv", "id lon lat coarse near", suggestions)
    counts = Counter(a for a, b, c in status.values())
    counts["suggestions"] = len(suggestions)
    counts["suggestions_both"] = sum(x[3] for x in suggestions)
    counts["neither_after_suggestions"] = sum(
        state == "neither_wet" and not alt for state, _, alt in status.values()
    )
    counts["neither_after_suggestions_named"] = sum(
        state == "neither_wet" and not anon and not alt
        for state, anon, alt in status.values()
    )
    print("Lake probes", dict(counts), flush=True)
    return status, counts


def pathway(book, key, kind, physical, routes, shapes):
    if kind == 2:
        if key in book.stages:
            return "dated_surface"
        if key not in physical and (key.startswith("basin-") or key == "water-fucino"):
            return "directory_only"
        return "inland_anchor" if key in physical else "inland_point"
    if kind == 3 and routes[key]:
        return "channel"
    if kind < 10:
        if kind == 3:
            return "fixed_point"
        return "anchor_and_viewport" if shapes.counts[key][2] else "fixed_point"
    if kind in (10, 11):
        return "evidence_window"
    if kind == 12 and book.work[key]:
        return "works_window"
    if kind == 15:
        return "harbour_window"
    return "directory_only"


def fingerprints(data, pack):
    paths = [
        (data, "records.tsv"),
        (data, "waterways/distance.i8"),
        (data, "waterways/waterways.u8"),
    ]
    paths.extend(
        (pack, f + ".tsv")
        for f in [
            "objects",
            "supplementary-objects",
            "research-objects",
            "hydro-notes",
            "ports",
            "changes",
            "object-links",
            "article-links",
            "hydraulic",
            "witnesses",
            "attestations",
            "surface-modes",
            "basins",
            "lakes-dated",
            "harbour-stages",
            "names",
            "objects-labels",
            "river-ids",
            "river-network",
            "channels-east",
            "channels-dated",
        ]
    )
    paths.extend(
        (pack, f)
        for f in (
            "objects.bin",
            "lake-margins.bin",
            "waterways/distance.i8.edit",
            "waterways/waterways.u8.edit",
        )
    )
    result = {}
    for root, f in paths:
        if not (root / f).is_file():
            continue
        with (root / f).open("rb") as stream:
            result[("data/" if root == data else "pack/") + f] = hashlib.file_digest(
                stream, "sha256"
            ).hexdigest()
    return result


def inventory(data, pack, out):
    if any(out.is_relative_to(p) or p.is_relative_to(out) for p in (data, pack)):
        raise ValueError("Use a separate output directory")
    out.mkdir(parents=True, exist_ok=True)
    inputs = fingerprints(data, pack)
    book = Directory(pack, data)
    shapes = Shapes(pack / "objects.bin", book.physical)
    old, routes, channel_faults, label_faults = crosswalk(pack, out, book, shapes)
    status, lake_counts = lakes(book, shapes, Fields(data, pack), out)
    by_category = Counter()
    by_path = Counter()
    anonymous = Counter()
    issues = Counter()
    tests = {"named": Counter(), "unnamed": Counter()}
    features = []
    physical = set(book.physical)
    unmatched = Counter()
    for (key, _), n in shapes.channels.items():
        unmatched[key] += n
    for k, (kind, x, y, en, source, group) in book.objects.items():
        cat = CATEGORIES[kind]
        by_category[cat] += 1
        anon = int(not en or en.startswith("Unnamed "))
        if anon:
            anonymous[cat] += 1
        branch = pathway(book, k, kind, physical, routes, shapes)
        by_path[branch] += 1
        notes = book.notes[k]
        parts = shapes.counts[k]
        if k in physical and not sum(parts.values()):
            notes.add("no_pick_part")
        if k in shapes.unindexed:
            notes.add("unindexed_part")
        if kind == 3 and not routes[k]:
            notes.add("no_routed_axis")
        if kind == 2:
            state, _, proposal = status[k]
            tests["unnamed" if anon else "named"][state] += 1
            if state == "unverified_point":
                notes.add("no_verified_polygon")
        else:
            state, proposal = "", False
        issues.update(notes)
        features.append(
            (
                k,
                kind,
                cat,
                en,
                anon,
                x,
                y,
                group,
                source,
                int(k in physical),
                parts[0],
                parts[1],
                parts[2],
                old[k],
                routes[k],
                unmatched[k],
                book.dated[k],
                len(book.links[k]),
                "|".join(sorted(book.links[k])),
                book.testimony[k],
                book.work[k],
                "|".join(book.stages[k]),
                state,
                int(proposal),
                branch,
                "unknown",
                "|".join(sorted(notes)),
            )
        )
    save(
        out / "features.tsv",
        "id category group en unnamed lon lat table source physical pick_points pick_lines pick_polygons former_labels channel_rows unmatched_pick_lines dated_channel_rows linked_count linked_ids testimony works surface_stages global_state suggested candidate_path placement issues",
        features,
    )
    save(out / "unresolved-links.tsv", "id target table", book.bad)
    summary = {
        "directory": len(features),
        "physical": len(physical),
        "categories": by_category,
        "unnamed": anonymous,
        "paths": by_path,
        "issues_by_id": issues,
        "unresolved_links": len(book.bad),
        "former_labels": {
            "rows": sum(old.values()),
            "ids": len(old),
            "issues": label_faults,
        },
        "channel_rows": sum(routes.values()),
        "channel_ids": len(routes),
        "channel_issues_by_row": channel_faults,
        "unmatched_pick_lines": sum(unmatched.values()),
        "lakes": lake_counts,
        "lake_groups": tests,
        "placement": "unknown",
        "inputs_sha256": inputs,
    }
    if fingerprints(data, pack) != inputs:
        raise ValueError("Source edition changed during inventory. Run again.")
    (out / "summary.json").write_text(
        json.dumps(summary, indent=2, sort_keys=True) + "\n", encoding="utf8"
    )
    lines = [
        "# Worldwide directory inventory",
        "",
        f"Checked {len(features):,} directory IDs including {len(physical):,} physical index rows. Placement on a particular screen remains unknown.",
        "",
        "| Category | All IDs | Unnamed |",
        "|---|---:|---:|",
    ]
    lines.extend(
        f"| {cat} | {by_category[cat]:,} | {anonymous[cat]:,} |" for cat in CATEGORIES
    )
    lines.extend(
        [
            "",
            "## Crosswalks",
            "",
            f"- {sum(old.values()):,} former label rows refer to {len(old):,} IDs, with {label_faults:,} ID or category issues.",
            f"- {sum(routes.values()):,} network rows refer to {len(routes):,} IDs. {channel_faults['unknown_id'] + channel_faults['not_river']:,} rows lack a valid river ID.",
            f"- {channel_faults['no_exact_pick_line']:,} validly mapped rows lack an exact pick-line match. {sum(unmatched.values()):,} pick lines remain unmatched. Vertex edits alone can prevent a match.",
            f"- {issues['no_routed_axis']:,} river or falls IDs lack a current network row. These include points and intentionally omitted routes.",
            f"- {len(book.bad):,} unresolved related-object links or stage targets.",
            "",
            "## Inland anchor probes",
            "",
            "| State | Named | Unnamed |",
            "|---|---:|---:|",
        ]
    )
    for state in sorted(set(tests["named"]) | set(tests["unnamed"])):
        lines.append(
            f"| {state} | {tests['named'][state]:,} | {tests['unnamed'][state]:,} |"
        )
    lines.extend(
        [
            "",
            f"Proposed {lake_counts['suggestions']:,} alternative label anchors inside matching indexed polygons. {lake_counts['suggestions_both']:,} pass both global probes. Always recheck current water, year and viewport before placement.",
            "",
            f"{lake_counts['neither_after_suggestions']:,} static lake IDs including {lake_counts['neither_after_suggestions_named']:,} named IDs have no wet anchor in either probe after the search.",
            "",
            "A failed anchor probe only describes the static global fields at that coordinate. Other points, dated surfaces and local studies can change the result. See features.tsv for candidate paths, lake-anchors.tsv for signed values and summary.json for input hashes.",
            "",
        ]
    )
    (out / "report.md").write_text("\n".join(lines), encoding="utf8")
    print("\n".join(lines))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for flag in ("data", "pack", "out"):
        parser.add_argument("--" + flag, required=True, type=Path)
    args = parser.parse_args()
    inventory(args.data.resolve(), args.pack.resolve(), args.out.resolve())
