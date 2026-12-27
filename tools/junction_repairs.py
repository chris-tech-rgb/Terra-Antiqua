"""Audit and stage narrowly supported natural river junctions for a local edition."""

import argparse
import csv
import hashlib
import json
import math
from collections import Counter, defaultdict
from dataclasses import dataclass
from itertools import permutations
from pathlib import Path
from zipfile import ZipFile

import numpy as np
import shapely as sh
from channel_scales import xyz
from estuary_contacts import raster
from inland_links import read_lines, shape_index, source
from junction_widths import reference
from lake_contacts import Margins
from rasterio.io import MemoryFile
from rasterio.warp import transform
from rasterio.windows import Window
from river_axes import LAKES, RESERVOIRS, RIVERS
from river_network import DEG, load
from scipy.ndimage import label
from scipy.spatial import cKDTree
from waterways import GDW, SOURCES, features

MASK = "GRWL_mask_V01.01.zip"
SUMMARY = "GRWL_summaryStats_V01.02.zip"
MASK_DIGEST = "7ee65a4b1d61faaf275f74920b8fc4587b49f845a066800e42ce413513bc5bfb"


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def metres(p):
    return np.array([math.cos(math.radians(p[1])), 1.0]) * DEG


def sample(path, reach):
    offsets = np.linalg.norm(np.diff(path, axis=0), axis=1)
    length = np.r_[0, np.cumsum(offsets)]
    return np.array([np.interp(reach, length, axis) for axis in path.T]).T


def unit(vec):
    return vec / max(1.0e-8, np.linalg.norm(vec))


def project(path, p):
    frame = metres(p)
    u = (path - p) * frame
    v = np.diff(u, axis=0)
    frac = np.clip(
        -np.sum(u[:-1] * v, axis=1) / np.maximum(1.0e-10, np.sum(v * v, axis=1)), 0, 1
    )
    offsets = u[:-1] + v * frac[:, None]
    dist = np.linalg.norm(offsets, axis=1)
    k = int(np.argmin(dist))
    f = float(frac[k])
    q = np.round(p + offsets[k] / frame, 6)
    for j in (k, k + 1):
        if np.linalg.norm((path[j] - q) * frame) < 1.5:
            f, q = float(j - k), path[j]
            break
    return float(np.linalg.norm((q - p) * frame)), k, f, q


@dataclass
class Link:
    tip: int
    receiver: int
    k: int
    f: float
    p: np.ndarray
    q: np.ndarray
    gap: float
    w0: int
    w1: int
    near_end: bool
    old_gap: float
    toward: float
    parallel: float
    method: str = ""
    ref: str = ""
    mask: str = ""
    direct: float = 0
    donor_support: float = 0
    receiver_support: float = 0

    @property
    def child(self):
        return self.tip // 2

    @property
    def kind(self):
        return "end-end" if self.near_end else "end-interior"

    @property
    def visible(self):
        return self.gap > 0.5 * (self.w0 + self.w1)

    @property
    def line(self):
        return sh.LineString([self.p, self.q])


class Net:
    def __init__(self, data, edition):
        self.path = edition / "river-network.tsv"
        self.idfile = edition / "river-ids.tsv"
        self.ids = self.idfile.read_text("ascii").splitlines()[1:]
        self.names, self.lines, self.widths = load([self.path])
        self.raw = self.path.read_text("ascii").splitlines()
        fields, self.old = read_lines(data / "engineering" / "river-axes.tsv", 3)
        self.base = len(fields)
        if (
            len(self.ids) != len(self.lines)
            or [tuple(x[:2]) for x in fields] != self.names[: self.base]
        ):
            raise ValueError("Channel and edition inventories do not match")
        self.shapes = np.array([sh.LineString(g) for g in self.lines])
        self.index = sh.STRtree(self.shapes)
        self.tips = np.vstack([r[[0, -1]] for r in self.lines])
        self.degree = Counter()
        for g in self.lines:
            self.degree.update(set(map(tuple, g)))
        self.loose = [
            i
            for i, p in enumerate(self.tips[: 2 * self.base])
            if self.degree[tuple(p)] == 1 and not self.shapes[i // 2].is_closed
        ]

    def arms(self, a):
        i, u = divmod(a.tip, 2)
        p, q = a.p, a.q
        frame = metres(p)
        child = (self.lines[i][:: 1 - 2 * u] - p) * frame
        host = (self.lines[a.receiver] - q) * frame
        before = np.vstack(([0, 0], host[a.k :: -1]))
        after = np.vstack(([0, 0], host[a.k + 1 :]))
        return [child] + [r for r in (before, after) if np.linalg.norm(r[-1]) > 0.001]

    def neighbours(self):
        # Query by local radius, then use distance to the actual closest segment.
        for t in self.loose:
            i, u = divmod(t, 2)
            p = self.tips[t]
            frame = metres(p)
            options = []
            for h in self.index.query(
                sh.Point(p), predicate="dwithin", distance=2100 / frame[0]
            ):
                j = int(h)
                if i == j:
                    continue
                d, k, f, q = project(self.lines[j], p)
                if d <= 2000:
                    options.append((d, j, k, f, q))
            if not options:
                yield t, None, []
                continue
            options.sort(key=lambda x: (x[0], x[1]))
            d, j, k, f, q = options[0]
            near_end = k + f in (0, len(self.lines[j]) - 1)
            old_gap = -1.0
            if j < self.base:
                old_point = np.asarray(self.old[i].coords[-u])
                old_gap = project(np.asarray(self.old[j].coords), old_point)[0]
            w0 = int(abs(self.widths[i][-u]))
            w1 = round(
                (1 - f) * abs(self.widths[j][k]) + f * abs(self.widths[j][k + 1])
            )
            segment = (self.lines[i][:: 1 - 2 * u] - p) * frame
            back = unit(sample(segment, 800))
            host = unit((self.lines[j][k + 1] - self.lines[j][k]) * frame)
            toward = -float(back @ unit((q - p) * frame))
            a = Link(
                t,
                j,
                k,
                f,
                p,
                q,
                d,
                w0,
                w1,
                near_end,
                old_gap,
                toward,
                abs(float(back @ host)),
            )
            yield t, a, options[1:]


class Screen:
    def __init__(self, data, water, canals):
        for name in (RIVERS, LAKES, GDW):
            if digest(water / name) != SOURCES[name][2]:
                raise ValueError("Unexpected source: " + name)
        streams, _, blocked = source(water / RIVERS)
        self.termini = defaultdict(set)
        for s in streams:
            for k in (0, -1):
                self.termini[tuple(np.round(s.geometry.coords[k], 5))].add(s.name)
        for row in canals.read_text("ascii").splitlines():
            xy = np.fromstring(row.split("\t")[3].replace(",", " "), sep=" ").reshape(
                -1, 2
            )
            blocked.append(sh.LineString(xy))
        self.canals = sh.STRtree(blocked)
        self.lakes = shape_index(features(water / LAKES, [])[0])
        self.reservoirs = shape_index(features(str(water / GDW) + RESERVOIRS, [])[0])
        pack = data / "engineering"
        self.wet = raster(data, pack, "waterways/waterways.u8", "u1")
        self.margin = Margins(pack / "lake-margins.bin")
        self.delta = np.memmap(
            pack / "floodplains.u8", dtype="u1", mode="r", shape=self.wet.shape
        )

    def screen(self, net, a, others):
        if a.gap < 0.1:
            return "on_segment"
        if (
            net.names[a.child][0] not in self.termini[tuple(a.p)]
            or a.near_end
            and net.names[a.receiver][0] not in self.termini[tuple(a.q)]
        ):
            return "cut_or_shifted_end"
        if a.old_gap < 0 or abs(a.gap - a.old_gap) > max(70, 0.45 * a.gap):
            return "no_source_agreement"
        if len(self.canals.query(a.line, predicate="dwithin", distance=0.003)):
            return "canal"
        if any(
            len(idx.query(a.line, predicate="dwithin", distance=0.0001))
            for idx in (self.lakes, self.reservoirs)
        ):
            return "lake_or_dam"
        for x, y in sh.get_coordinates(sh.segmentize(a.line, 0.0008)):
            k = int((90 - y) * 40), int((180 + x) * 40)
            if self.wet[k] in (1, 2, 3, 5) or self.margin.field(x, y) < 0:
                return "water_margin"
            if self.delta[k]:
                return "delta"
        if any(
            d <= a.gap * 1.3 + 35 and not np.array_equal(q, a.q)
            for d, _, _, _, q in others
        ):
            return "ambiguous_host"
        if a.toward < -0.04:
            return "backtracking"
        if net.shapes[a.child].intersects(net.shapes[a.receiver]):
            # Reject a nearby real crossing. A shared node far away along a braid
            # does not prove a confluence at this end either.
            return "already_intersects"
        for hit in net.index.query(a.line, predicate="intersects"):
            if hit not in (a.child, a.receiver):
                return "third_reach"
        if not sh.is_simple(
            sh.LineString(np.vstack((net.lines[a.child][:: 2 * (a.tip % 2) - 1], a.q)))
        ):
            return "loop"
        return ""


def angle_match(paths):
    angles = []
    for arm in paths:
        if np.linalg.norm(arm[1:], axis=1).max(initial=0) < 1050:
            return None
        x, y = sample(arm, 2400)
        if np.hypot(x, y) < 850:
            return None
        angles.append(np.degrees(np.arctan2(y, x)))
    if len(angles) != 3 or min(np.diff(np.sort(angles), append=min(angles) + 360)) < 26:
        return None
    return np.array(angles)


class Junctions:
    """Keep only unique matches to three ordinary river arms in GRWL."""

    def __init__(self, grwl):
        refs, shape = reference(grwl)
        self.nodes = []
        self.coords = []
        for q, block, widths in refs:
            paths = []
            for b in block:
                arc = sh.get_coordinates(shape[b // 2])[:: 1 - 2 * (b % 2)]
                paths.append((arc - arc[0]) * metres(q))
            angles = angle_match(paths)
            if angles is not None:
                self.coords.append(q)
                self.nodes.append((angles, block, widths))
        self.tree = cKDTree(xyz(np.array(self.coords)))

    def match(self, net, a):
        angles = angle_match(net.arms(a))
        if angles is None:
            return ""
        found = []
        center = xyz(a.q[None, :])[0]
        for i in self.tree.query_ball_point(center, 1800):
            observed, block, _w = self.nodes[i]
            for order in permutations(range(3)):
                mapped = observed[list(order)]
                errors = abs((angles - mapped + 180) % 360 - 180)
                if errors.max() > 36 or errors.mean() > 21:
                    continue
                if not any(
                    np.array_equal(np.roll(np.argsort(mapped), k), np.argsort(angles))
                    for k in range(3)
                ):
                    continue
                found.append(",".join(str(block[k] // 2) for k in order))
        return found[0] if len(found) == 1 else ""


def grid(p):
    x, y = p
    return (
        ("N" if y >= 0 else "S")
        + chr(65 + int(abs(y) // 4))
        + f"{int((180 + x) // 6) + 1:02d}"
    )


def evidence(net, rows, path):
    if digest(path) != MASK_DIGEST:
        raise ValueError("Unexpected GRWL mask revision")
    regions = defaultdict(list)
    for a in rows:
        cells = {grid(a.p), grid(a.q)}
        if len(cells) != 1:
            a.mask = "edge"
            continue
        regions[grid(a.p)].append(a)
    with ZipFile(path) as z:
        for name, items in sorted(regions.items()):
            file = "GRWL_mask_V01.01/" + name + ".tif"
            if file not in z.namelist():
                for a in items:
                    a.mask = "missing"
                continue
            with MemoryFile(z.read(file)) as mem, mem.open() as tile:
                for a in items:
                    river_evidence(net, a, tile)


def river_evidence(net, a, tile):
    # Sample each projected approach within one local window. All supported
    # samples must touch a single 8-connected component of ordinary river.
    paths = net.arms(a)
    frame = metres(a.p)
    parts = [np.linspace(a.p, a.q, 1 + max(2, math.ceil(a.gap / 20)))]
    for i, r in enumerate(paths):
        centre = a.q if i else a.p
        distance = min(900, float(np.linalg.norm(np.diff(r, axis=0), axis=1).sum()))
        parts.append(centre + sample(r, np.linspace(0, distance, 31)) / frame)
    x, y = transform("EPSG:4326", tile.crs, *np.vstack(parts).T)
    u, v = ~tile.transform * (np.asarray(x), np.asarray(y))
    x0, y0 = int(min(u)) - 4, int(min(v)) - 4
    x1, y1 = int(max(u)) + 5, int(max(v)) + 5
    if x0 < 0 or y0 < 0 or x1 > tile.width or y1 > tile.height:
        a.mask = "edge"
        return
    win = tile.read(1, window=Window(x0, y0, x1 - x0, y1 - y0))
    probes = np.column_stack((u - x0 - 0.5, v - y0 - 0.5))
    n = len(parts[0])
    j, k = np.nonzero((win != 255) & (win != 0))
    if len(j) and cKDTree(np.column_stack((k, j))).query(probes[:n])[0].min() < 2:
        a.mask = "conflict"
        return
    components, count = label(win == 255, structure=np.ones((3, 3)))
    a.mask = "dry"
    best = -1.0
    for block in range(1, count + 1):
        j, k = np.nonzero(components == block)
        if len(j) < 15:
            continue
        dist = cKDTree(np.column_stack((k, j))).query(probes)[0] * 30
        direct = float(np.mean(dist[:n] < 55))
        near = np.mean((dist[n:] < 125).reshape(-1, 31), axis=1)
        score = direct * 2 + near.min() + near.mean()
        if score > best:
            best = score
            a.direct = direct
            a.donor_support = float(near[0])
            a.receiver_support = float(min(near[1:]))
            a.mask = "river"


def qualify(net, a):
    if a.mask == "conflict":
        return "other_water"
    approach = net.arms(a)
    if len(approach) < 2:
        return "short_reach"
    if a.near_end:
        if len(approach) != 2 or net.degree[tuple(a.q)] != 1:
            return "compound_endpoint"
        if net.ids[a.child] != net.ids[a.receiver] or not net.ids[a.child]:
            return "distinct_terminals"
        reverse = unit(sample(approach[1], 800))
        backward = unit(sample(approach[0], 800))
        if (
            reverse @ backward > -0.50
            or reverse @ unit((a.q - a.p) * metres(a.p)) < 0.30
            or a.toward < 0.30
        ):
            return "opposed_flow"
    elif a.parallel > 0.975 or a.toward < 0.17:
        return "parallel_or_skew"
    if a.gap < 12 and a.old_gap < 12 and a.toward > 0.42:
        a.method = "source_seam"
    elif a.ref and a.gap < 1250 and a.toward > 0.22:
        a.method = "three_arms"
    elif (
        a.direct >= 0.95
        and min(a.donor_support, a.receiver_support) >= 0.67
        and a.toward > 0.34
    ):
        a.method = "continuous_river_mask"
    elif (
        a.gap <= min(380, 0.5 * (a.w0 + a.w1))
        and a.direct >= 0.94
        and a.toward > 0.35
        and a.receiver_support >= 0.67
        and a.donor_support >= 0.32
    ):
        a.method = "bank_mask_contact"
    else:
        return "insufficient_evidence"
    return ""


class Union:
    def __init__(self, n):
        self.roots = list(range(n))

    def root(self, x):
        while self.roots[x] != x:
            self.roots[x] = self.roots[self.roots[x]]
            x = self.roots[x]
        return x

    def join(self, a, b):
        left, right = self.root(a), self.root(b)
        if left != right:
            self.roots[right] = left

    def count(self):
        return len({self.root(i) for i in range(len(self.roots))})


def connectivity(lines):
    groups = Union(len(lines))
    degree = Counter()
    owners = {}
    for i, line in enumerate(lines):
        for p in set(map(tuple, line)):
            degree[p] += 1
            if p in owners:
                groups.join(i, owners[p])
            else:
                owners[p] = i
    return groups, degree


def certify(net, screen, tables):
    layers = {}
    pool = []
    for t, a, alternatives in net.neighbours():
        reason = screen.screen(net, a, alternatives) if a else "remote"
        layers[t] = [a, reason]
        if not reason:
            pool.append(a)
    print(len(pool), "eligible ends before independent checks", flush=True)
    refs = Junctions(tables / SUMMARY)
    for a in pool:
        a.ref = refs.match(net, a)
    votes = Counter(tuple(sorted(a.ref.split(","))) for a in pool if a.ref)
    evidence(net, pool, tables / MASK)
    good = []
    used = set()
    for a in pool:
        if a.ref and votes[tuple(sorted(a.ref.split(",")))] != 1:
            a.ref = ""
        reason = qualify(net, a)
        if not reason:
            if tuple(a.p) in used or tuple(a.q) in used:
                reason = "paired_or_duplicate"
            elif any(a.line.intersects(b.line) for b in good):
                reason = "competing_link"
            else:
                used.add(tuple(a.p))
                used.add(tuple(a.q))
                good.append(a)
        layers[a.tip][1] = reason
    return good, layers


def encode(name, path, widths):
    coords = " ".join(f"{x:.6f},{y:.6f}" for x, y in path)
    return "\t".join((*name, coords, " ".join(map(str, widths))))


def output_text(path, lines):
    path.write_text(
        "".join(line + "\n" for line in lines), encoding="ascii", newline="\n"
    )


def stage(net, good, layers, out):
    extra = []
    assigned = []
    inserted = defaultdict(dict)
    register = [
        (
            "row\tid\tchild_row\thost_row\tkind\tmethod\tfrom_lon\tfrom_lat\tto_lon\tto_lat"
            "\tgap_m\tdry_gap_m\twidth_start\twidth_end\tgrwl_fids\tmask\tmask_contact"
        )
    ]
    positions = ["host_row\tsegment\tfraction\tlon\tlat\twidth"]
    for a in good:
        j = a.receiver
        if 0 < a.f < 1:
            inserted[j][tuple(a.q)] = (a.k, a.f, a.q, -a.w1)
        path = np.vstack([a.p, a.q])
        tipwidth = a.w1 if a.near_end else max(1, min(a.w0, int(0.85 * a.w1)))
        extra.append(encode(net.names[a.child], path, [-a.w0, -tipwidth]))
        assigned.append(net.ids[a.child])
        register.append(
            "\t".join(
                map(
                    str,
                    [
                        len(net.raw) + len(extra),
                        assigned[-1],
                        a.child + 1,
                        j + 1,
                        a.kind,
                        a.method,
                        *a.p,
                        *a.q,
                        round(a.gap, 1),
                        round(max(0, a.gap - 0.5 * (a.w0 + a.w1)), 1),
                        a.w0,
                        tipwidth,
                        a.ref,
                        a.mask,
                        round(a.direct, 3),
                    ],
                )
            )
        )
    network = list(net.raw)
    for j, items in inserted.items():
        line = net.lines[j]
        width = net.widths[j]
        for k, f, q, w in sorted(items.values(), key=lambda v: v[:2], reverse=True):
            positions.append("\t".join(map(str, [j + 1, k, round(f, 10), *q, w])))
            line = np.insert(line, k + 1, q, axis=0)
            width = np.insert(width, k + 1, w)
        network[j] = encode(net.names[j], line, width)
    output_text(out / "junction-links.tsv", extra)
    output_text(out / "junction-ids.tsv", ["id", *assigned])
    output_text(out / "junction-register.tsv", register)
    output_text(out / "host-vertices.tsv", positions)
    output_text(out / "river-network.tsv", network + extra)
    output_text(out / "river-ids.tsv", ["id", *net.ids, *assigned])
    names, lines, widths = load([out / "river-network.tsv"])
    n = len(net.lines)
    if names[:n] != net.names or len(lines) != n + len(extra):
        raise ValueError("Original row order changed")
    for i in inserted:
        original = lines[i]
        scales = widths[i]
        for k, f, q, w in sorted(inserted[i].values(), key=lambda v: v[:2]):
            original = np.delete(original, k + 1, axis=0)
            scales = np.delete(scales, k + 1)
        if not np.array_equal(original, net.lines[i]) or not np.array_equal(
            scales, net.widths[i]
        ):
            raise ValueError("Host lost a station")
    old, _degree = connectivity(net.lines)
    new, degree2 = connectivity(lines)
    for i, a in enumerate(good, n):
        for j, p in [(a.child, lines[i][0]), (a.receiver, lines[i][-1])]:
            if not np.any(np.all(p == lines[j], axis=1)) or new.root(i) != new.root(j):
                raise ValueError("Unregistered junction")
    summary = {
        "network_sha256": digest(net.path),
        "source_rows": net.base,
        "input_rows": n,
        "output_rows": len(lines),
        "components_before": old.count(),
        "components_after": new.count(),
        "unshared_primary_ends_before": len(net.loose),
        "unshared_primary_ends_after": sum(
            degree2[tuple(net.tips[t])] == 1 for t in net.loose
        ),
        "host_stations_inserted": len(positions) - 1,
        "certified_by_method": Counter(a.method for a in good),
        "closed_by_type": Counter(a.kind for a in good),
        "certified_beyond_existing_half_widths": sum(a.visible for a in good),
        "certified_remaining_after": 0,
        "covered_distance_km": round(sum(a.gap for a in good) / 1000, 3),
    }
    counts = Counter()
    with (out / "ends.tsv").open("w", encoding="ascii", newline="") as h:
        writer = csv.writer(h, delimiter="\t", lineterminator="\n")
        writer.writerow(
            [
                "source_row",
                "side",
                "name",
                "id",
                "lon",
                "lat",
                "nearest_row_in_2km",
                "host",
                "kind",
                "gap_m",
                "source_gap_m",
                "widths_overlap",
                "mask",
                "mask_fraction",
                "grwl_fids",
                "after",
                "reason",
            ]
        )
        for t, (a, reason) in layers.items():
            row = t // 2
            done = degree2[tuple(net.tips[t])] > 1
            if not done:
                counts[reason] += 1
            fields = (
                [
                    a.receiver + 1,
                    net.names[a.receiver][0],
                    a.kind,
                    round(a.gap, 1),
                    round(a.old_gap, 1),
                    int(not a.visible),
                    a.mask,
                    round(a.direct, 3),
                    a.ref,
                ]
                if a
                else [""] * 9
            )
            writer.writerow(
                [
                    row + 1,
                    t % 2,
                    net.names[row][0],
                    net.ids[row],
                    *net.tips[t],
                    *fields,
                    "joined" if done else "unshared",
                    reason or a.method,
                ]
            )
    summary["unshared_classification"] = counts
    print(json.dumps(summary, indent=2), flush=True)
    (out / "summary.json").write_text(
        json.dumps(summary, indent=2) + "\n", encoding="ascii"
    )


def mid_reaches(args):
    """Stage a second independent pass, retaining the junction output intact."""
    from inland_links import Screen as Exclusions
    from inland_links import archives, clashes, locate, proposals

    out = args.out
    prior = json.loads((out / "summary.json").read_text(encoding="ascii"))
    if digest(args.edition / "river-network.tsv") != prior["network_sha256"]:
        raise ValueError("Rebuild junctions from the selected edition first")
    first = Net(args.data, out)
    previous = (args.edition / "river-ids.tsv").read_text("ascii").splitlines()[1:]
    if (
        len(first.lines) != prior["output_rows"]
        or first.ids[: len(previous)] != previous
    ):
        raise ValueError("Staged network is inconsistent with the edition")
    fields, original = read_lines(args.data / "engineering" / "river-axes.tsv", 3)
    streams, crossings, cuts = source(args.water / RIVERS)
    anchors, unplaced = locate(streams, fields, original, original)
    lineage = {slot.row: ax for ax in streams for slot in ax.slots}
    candidates = proposals(streams, crossings, anchors)
    checks = Exclusions(
        archives(args.water), cuts, args.canals, args.data / "engineering"
    )
    extra = []
    assigned = []
    rows = []
    shared = Counter()
    uncertified = ["row\tname\tid\tfirst_lon\tfirst_lat\tlast_lon\tlast_lat\tissue"]
    for i in unplaced:
        uncertified.append(
            "\t".join(
                map(
                    str,
                    [
                        i + 1,
                        first.names[i][0],
                        first.ids[i],
                        *first.lines[i][0],
                        *first.lines[i][-1],
                        "ambiguous_source_part",
                    ],
                )
            )
        )
    output_text(out / "mid-unresolved.tsv", uncertified)
    for item in candidates:
        a, b = item.ends
        if any(first.degree[tuple(anchors[t])] != 1 for t in (a, b)):
            continue
        i, j = a // 2, b // 2
        path = item.path
        coords = np.asarray(path.coords)
        step = np.diff(coords, axis=0)
        step[:, 0] *= np.cos(
            np.radians(np.mean([coords[:-1, 1], coords[1:, 1]], axis=0))
        )
        along = np.r_[0, np.cumsum(np.linalg.norm(step, axis=1) * DEG)]
        reason, _ = checks.test(item)
        cause = reason or "not_a_target_gap"
        gdw_ids = ""
        hit_ratio = 0.0
        method = ""
        if not np.array_equal(first.tips[[a, b]], anchors[[a, b]]):
            cause = "shifted_end"
        elif (
            lineage[i].fid != lineage[j].fid
            or first.ids[i] != first.ids[j]
            or first.names[i] != first.names[j]
        ):
            cause = "different_source"
        elif item.mode == "river" and reason == "no_reservoir" and along[-1] <= 70:
            # Both endpoints occur on the same continuous natural source
            # part. This restores its intervening arc after clipping roundoff.
            method = "original_arc"
        elif (item.mode == "centre" and reason == "no_single_dam") or (
            item.mode == "river" and reason == "partly_dry" and along[-1] < 800
        ):
            dams = checks.gdw.query(path, predicate="intersects")
            recent = [k for k in dams if checks.modern[k]]
            gdw_ids = "|".join(str(int(checks.ids[k])) for k in recent)
            if not recent or len(recent) != len(dams):
                cause = "missing_modern_date"
            elif item.mode == "river":
                method = "original_dam_arc"
            else:
                # The dated GDW footprint must explicitly cross the same
                # mapped NE impoundment as the source centre line.
                reservoirs = checks.reservoir.query(path, predicate="intersects")
                for k in reservoirs:
                    segment = checks.reservoir.geometries[k].intersection(path)
                    fraction = segment.length / path.length
                    hit_ratio = max(hit_ratio, fraction)
                    if fraction < 0.95:
                        continue
                    concordant = max(
                        segment.intersection(checks.gdw.geometries[h]).length
                        for h in recent
                    )
                    if concordant >= 0.02 * path.length:
                        method = "reservoir_axis"
                if not method:
                    cause = "reservoir_disagreement"
        if method:
            if any(
                checks.margins.field(x, y) < 0
                for x, y in sh.segmentize(path, 0.001).coords
            ):
                cause = "wet_display"
            elif clashes(
                path, first.shapes[first.index.query(path, predicate="intersects")]
            ):
                cause = "crosses_existing"
            else:
                cause = ""
                shared.update(item.ends)
        rows.append((item, cause, method, reason, gdw_ids, hit_ratio, along))
    header = (
        "row\tname\tid\tfirst_row\tlast_row\tsource_fid\tcentre_fid\tstart_lon\tstart_lat"
        "\tend_lon\tend_lat\tlength_km\toriginal_screen\tmethod\tgdw_ids\tne_coverage\tremaining"
    )
    log = [header]
    accepted = [header]
    methods = Counter()
    reasons = Counter()
    paths = [item.path for item, problem, *_ in rows if not problem]
    for item, cause, method, reason, gdw_ids, ratio, along in rows:
        a, b = item.ends
        i, j = a // 2, b // 2
        if not cause and (
            shared[a] > 1
            or shared[b] > 1
            or clashes(
                item.path,
                [g for g in paths if g is not item.path and g.intersects(item.path)],
            )
        ):
            cause = "competing_source"
        row_id = 0
        if not cause:
            start = abs(first.widths[i][-(a % 2)])
            stop = abs(first.widths[j][-(b % 2)])
            widths = -np.rint(np.interp(along, [0, along[-1]], [start, stop])).astype(
                int
            )
            extra.append(encode(first.names[i], item.path.coords, widths))
            assigned.append(first.ids[i])
            row_id = len(first.lines) + len(extra)
            methods[method] += 1
        else:
            reasons[cause] += 1
        record = [
            row_id,
            first.names[i][0],
            first.ids[i],
            i + 1,
            j + 1,
            item.axis.fid,
            item.centre_fid if item.centre_fid is not None else "",
            *anchors[a],
            *anchors[b],
            round(along[-1] / 1000, 4),
            reason,
            method if row_id else "",
            gdw_ids,
            round(ratio, 4),
            cause,
        ]
        line = "\t".join(map(str, record))
        log.append(line)
        if row_id:
            accepted.append(line)
    output_text(out / "mid-register.tsv", accepted)
    output_text(out / "mid-review.tsv", log)
    output_text(out / "mid-links.tsv", extra)
    output_text(out / "mid-ids.tsv", ["id", *assigned])
    full = out / "Complete"
    full.mkdir(exist_ok=True)
    output_text(full / "river-network.tsv", first.raw + extra)
    output_text(full / "river-ids.tsv", ["id", *first.ids, *assigned])
    final = Net(args.data, full)
    groups, _degree = connectivity(final.lines)
    for line in accepted[1:]:
        row, _name, ident, a, b, *_ = line.split("\t")
        for tip, host in ((0, a), (-1, b)):
            p = final.lines[int(row) - 1][tip]
            target = int(host) - 1
            if (
                not np.any(np.all(final.lines[target] == p, axis=1))
                or final.ids[target] != ident
            ):
                raise ValueError("Invalid same-river connection")
    report = {
        "reviewed": len(rows),
        "unresolved_source_rows": len(unplaced),
        "added": methods,
        "declined": reasons,
        "total_rows": len(final.lines),
        "components": groups.count(),
        "unshared_primary_ends": len(final.loose),
    }
    (out / "mid-summary.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="ascii"
    )
    print(json.dumps(report, indent=2))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("data", "edition", "water", "canals", "grwl", "out"):
        p.add_argument("--" + name, type=Path, required=True)
    p.add_argument(
        "--mid-reaches",
        action="store_true",
        help="Review remaining same-source gaps after the junction pass",
    )
    args = p.parse_args()
    if any(
        args.out.resolve().is_relative_to(x.resolve())
        for x in (args.data, args.edition)
    ):
        raise ValueError("Use a separate staging directory")
    args.out.mkdir(parents=True, exist_ok=True)
    if args.mid_reaches:
        mid_reaches(args)
        return
    net = Net(args.data, args.edition)
    screen = Screen(args.data, args.water, args.canals)
    good, layers = certify(net, screen, args.grwl)
    stage(net, good, layers, args.out)


if __name__ == "__main__":
    main()
