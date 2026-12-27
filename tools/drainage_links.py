"""Build reach directions from joined reference lines and independent outlet controls."""

import argparse
import csv
import hashlib
from collections import Counter, defaultdict
from itertools import pairwise
from pathlib import Path

import numpy as np
import shapely as sh
import shapely.ops
from river_axes import LAKES, RIVERS
from scipy.ndimage import label
from waterways import SOURCES, features

LINKS = "upstream downstream kind lon lat from to basis up_row up_vertex down_row down_vertex"
LINES = "row start end"
# These are pinned natural lake feature IDs in the installed gazetteer.
CLOSED = {
    "lake-1297",
    "lake-1346",
    "lake-1278",
    "lake-479",
    "lake-1291",
    "lake-473",
    "lake-1298",
    "lake-1290",
    "lake-1295",
    "lake-1303",
    "marine-19",
}
# Exclude interbasin or reversing connections, Ferenc canal, Shatt al-Hayy
# and a mislabelled Icelandic tributary in the reused number 303.
SKIP = {"river-353", "river-942", "river-1001", "river-143", "river-303-1002"}
# Exclude object-level assertions across cartographic name changes, unreliable
# labels or networks with alternative receiving rivers.
AMBIGUOUS = {
    "river-36",
    "river-276",
    "river-521",
    "river-348",
    "river-911",
    "river-100",
    "river-1018",
    "river-1130",
    "river-838",
    "river-634",
    "river-409",
    "river-404983",
    "river-1002",
    "river-419",
    "river-1106",
    "river-406587",
    "river-841",
    "river-883",
}
CASPIAN = {
    "river-68",
    "river-111",
    "river-490",
    "river-747",
    "river-1146",
    "river-403166",
    "river-404609",
    "river-407266",
}


def records(folder, name):
    with (folder / (name + ".tsv")).open(encoding="utf-8-sig") as f:
        yield from csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE)


def save(path, header, records):
    with path.open("w", encoding="utf8", newline="") as f:
        wr = csv.writer(f, delimiter="\t", lineterminator="\n")
        wr.writerow(header.split())
        wr.writerows(records)


def source(cache, name, fields):
    path = cache / name
    with path.open("rb") as f:
        if hashlib.file_digest(f, "sha256").hexdigest() != SOURCES[name][2]:
            raise ValueError(f"Unexpected source {name}")
    return features(path, fields)


def load(edition):
    objects = {}
    for stem in ("objects", "research-objects", "supplementary-objects"):
        if (edition / (stem + ".tsv")).exists():
            objects.update((v["id"], v) for v in records(edition, stem))
    ids = [r["id"] for r in records(edition, "river-ids")]
    vertices = []
    with (edition / "river-network.tsv").open(encoding="ascii") as f:
        for key, line in zip(ids, f, strict=True):
            if key not in objects or objects[key]["category"] != "3":
                raise ValueError(f"Unrecognized river ID {key}")
            xy = [tuple(map(float, z.split(","))) for z in line.split("\t")[2].split()]
            if len(xy) < 2 or any(len(pair) != 2 for pair in xy):
                raise ValueError("Invalid network coordinates")
            vertices.append(xy)
    return objects, ids, vertices


def excluded(edition, ids, vertices):
    # Retire an entire intersecting reach in the static graph. A replacement
    # channel is a separate reconstruction and has no matching network index.
    masks = defaultdict(list)
    for f in sorted(edition.glob("exclusion-*.tsv")):
        for r in records(edition, f.stem):
            path = edition / r["file"]
            if path.parent != edition or path.suffix != ".u8":
                raise ValueError("Unsafe phase mask")
            w, s, e, n = (float(r[k]) for k in ("w", "s", "e", "n"))
            cols, rows = int(r["cols"]), int(r["rows"])
            grid = np.fromfile(path, "u1").reshape(rows, cols)
            for k in r["ids"].split("|"):
                masks[k].append((grid, w, s, e, n, cols / (e - w), rows / (n - s)))
    for row, key in enumerate(ids):
        if key in SKIP:
            yield row
            continue
        for grid, w, s, e, n, dx, dy in masks[key]:
            line = sh.LineString(vertices[row])
            if not line.intersects(sh.box(w, s, e, n)):
                continue
            x, y = sh.get_coordinates(sh.segmentize(line, 0.4 / max(dx, dy))).T
            ok = (x >= w) & (x < e) & (y > s) & (y <= n)
            if grid[
                ((n - y[ok]) * dy).astype(int), ((x[ok] - w) * dx).astype(int)
            ].any():
                yield row
                break


def split(vertices):
    # End-to-end joins and explicit endpoint-to-interior nodes only.
    terminals = {q for line in vertices for q in (line[0], line[-1])}
    graph = defaultdict(list)
    for row, v in enumerate(vertices):
        for a, b in pairwise(i for i, q in enumerate(v) if q in terminals):
            graph[v[a]].append((row, a, b))
            graph[v[b]].append((row, b, a))
    return graph


def ocean_mask(data):
    wet = np.memmap(data / "waterways/waterways.u8", "u1", "c", shape=(7200, 14400))
    edit = data / "engineering/waterways/waterways.u8.edit"
    if edit.exists():
        k, v = np.fromfile(edit, "<u4").reshape(-1, 2).T
        wet.ravel()[k] = v.astype("u1")
    connected, _ = label(wet == 1)
    sea = connected[3600, 1200]
    if not sea:
        raise ValueError("Missing Pacific reference")
    return connected == sea


def shore_index(cache):
    lakes, (types,) = source(cache, LAKES, ["featurecla"])
    axes, (classes, nums) = source(cache, RIVERS, ["featurecla", "rivernum"])
    centers = defaultdict(list)
    original = defaultdict(set)
    for axis, cls, num in zip(axes, classes, nums, strict=True):
        if cls not in ("River", "Lake Centerline"):
            continue
        for part in sh.get_parts(sh.line_merge(axis)):
            for s in (part.coords[:], part.coords[::-1]):
                q = tuple(round(v, 5) for v in s[0])
                if cls == "River":
                    original[q].add(int(num))
                else:
                    centers[int(num)].append(
                        (sh.Point(s[0]), sh.ops.substring(sh.LineString(s), 0, 0.018))
                    )
    return sh.STRtree(lakes), types, centers, original


def lake_at(q, num, index, objects):
    lakes, types, centers, original = index
    pt = sh.Point(q)
    hits = set(lakes.query(pt, predicate="dwithin", distance=0.00004))
    # Confirm omitted tails by a same-number lake centerline with the same
    # source river terminal and an actual intersection with a natural lake.
    if num in original[q]:
        for t, g in centers[num]:
            if t.distance(pt) <= 0.001:
                for j in lakes.query(g, predicate="intersects"):
                    if lakes.geometries[j].intersection(g).length > 0.0001:
                        hits.add(j)
    if len(hits) != 1:
        return
    j = hits.pop()
    key = f"lake-{j}"
    if (
        types[j] in ("Lake", "Alkaline Lake")
        and key in objects
        and objects[key]["category"] == "2"
    ):
        return key


def caspian(edition):
    out = []
    for b in records(edition, "basins"):
        if b["id"] != "caspian":
            continue
        name = b["filename"]
        if name not in ("caspian.i16", "caspian-context.i16"):
            raise ValueError(name)
        w, s, e, n = (float(b[x]) for x in ("w", "s", "e", "n"))
        cols, rows = int(b["cols"]), int(b["rows"])
        g = np.fromfile(edition / name, "<i2").reshape(rows, cols)

        def wet(
            q, g=g, w=w, s=s, e=e, n=n, rows=rows, cols=cols, level=float(b["level"])
        ):
            x, y = q
            if not (w <= x < e and s < y <= n):
                return False
            i, j = (x - w) * cols / (e - w) - 0.5, (n - y) * rows / (n - s) - 0.5
            a, b = int(i), int(j)
            f = g[b : b + 2, a : a + 2]
            if f.shape != (2, 2) or np.any(f == -32768):
                return False
            return np.array([b + 1 - j, j - b]) @ f @ np.array(
                [a + 1 - i, i - a]
            ) <= round(level * 10)

        out.append((int(b["from"]), int(b["to"]), wet))
    return out


def classify(data, edition, cache, names, objects, ids, graph):
    sea = ocean_mask(data)
    index = shore_index(cache)
    land, _ = source(cache, "ne_10m_land.zip", [])
    coasts = sh.STRtree(sh.boundary(sh.get_parts(land)))
    archive = names / "ne_10m_geography_marine_polys.zip"
    with archive.open("rb") as stream:
        if (
            hashlib.file_digest(stream, "sha256").hexdigest()
            != "a2d3395904c41e718e02c3ec5bc988712164c524c236fad32d95d282ca303b2a"
        ):
            raise ValueError("Unexpected marine polygon archive")
    marine, _ = features(archive, [])
    areas = sh.STRtree(marine)
    stages = caspian(edition)
    lakes, marine_ends, dated = {}, {}, {}
    for q, occ in graph.items():
        if len(occ) != 1:
            continue
        r, _, _ = occ[0]
        k = ids[r]
        num = int(k.split("-")[1])
        if k in CASPIAN and 45 <= q[0] < 57 and 35 < q[1] <= 50:
            spans = sorted((a, b) for a, b, wet in stages if wet(q))
            if spans:
                lakes[q] = "marine-19"
                dated[q] = spans
                continue
        lake = lake_at(q, num, index, objects)
        if lake:
            lakes[q] = lake
            continue
        j, i = int((90 - q[1]) * 40), int((180 + q[0]) * 40) % 14400
        pt = sh.Point(q)
        if not sea[j, i]:
            if num not in index[3][q] or not sea[j - 2 : j + 3, i - 2 : i + 3].any():
                continue
            if not len(coasts.query(pt, predicate="dwithin", distance=0.00004)):
                continue
        keys = [f"marine-{f}" for f in areas.query(pt, predicate="within")]
        if "marine-19" in keys:
            continue
        found = [
            x for x in keys if x in objects and objects[x]["category"] in ("0", "1")
        ]
        marine_ends[q] = found[0] if len(found) == 1 else "ocean"
    return lakes, marine_ends, dated


def relief_control(grid, component, edges, vertices):
    # Require one low terminal at two scales. Check the longitudinal profile
    # back to every other tip. This control never creates a new connection.
    ends = [p for p in component if len(edges[p]) == 1]
    if len(ends) < 2 or any(isinstance(q, str) for q in ends):
        return

    def height(q, radius):
        x, y = q
        i, j = int((180 + x) * 40), int((90 - y) * 40)
        if min(i, j, 14399 - i, 7199 - j) < radius:
            return float("nan")
        return float(
            grid[j - radius : j + radius + 1, i - radius : i + radius + 1].min()
        )

    result = []
    for radius in (1, 2):
        levels = sorted((height(q, radius), q) for q in ends)
        if (
            not all(np.isfinite(z) for z, _ in levels)
            or levels[1][0] - levels[0][0] < 50
            or levels[-1][0] - levels[0][0] < 100
        ):
            return
        result.append(levels[0][1])
    if result[0] != result[1]:
        return
    root = result[0]
    stack = [root]
    paths = {root: (None, None)}
    while stack:
        a = stack.pop()
        for b, edge in edges[a]:
            if b not in paths:
                paths[b] = a, edge
                stack.append(b)
    for q in ends:
        if q == root:
            continue
        path = []
        while q != root:
            q, (r, i, j) = paths[q]
            path.extend(vertices[r][k] for k in range(j, i, 1 if i > j else -1))
        path.append(root)
        if len(path) < 6:
            return
        line = sh.LineString(path)
        if line.length < 0.25:
            return
        probes = sh.line_interpolate_point(
            line, np.linspace(0.02, 1, 50), normalized=True
        )
        z = np.array([height(pt, 1) for pt in sh.get_coordinates(probes)])
        if not np.isfinite(z).all():
            return
        profile = np.median(z.reshape(5, 10), axis=1)
        if profile[0] - profile[-1] < 25 or np.max(np.diff(profile)) > 30:
            return
    return root


def orient(graph, vertices, lakes, marine_ends, data):
    # Replace a contact vertex by its receiving lake for drainage inference
    # only. Preserve both original positions in the output.
    closed = {q for q, k in lakes.items() if k in CLOSED}

    def node(q):
        return q if q in closed else lakes.get(q, q)

    edges = defaultdict(list)
    for q, occ in graph.items():
        for r, i, j in occ:
            edges[node(q)].append((node(vertices[r][j]), (r, i, j)))
    sinks = set(marine_ends) | closed
    # Iterative Tarjan traversal. A non-bridge does not have a unique outlet side.
    seen, low = {}, {}
    controls = {}
    tips = {}
    oriented = []
    relief = np.memmap(data / "earth.i16", "<i2", "r", shape=(7200, 14400))
    relief_rows = set()
    for root in edges:
        if root in seen:
            continue
        bridges = []
        component = [root]
        stack = [(root, None, None, iter(edges[root]))]
        seen[root] = low[root] = len(seen)
        controls[root] = int(root in sinks)
        tips[root] = int(len(edges[root]) == 1 and root not in sinks)
        while stack:
            u, parent, back, it = stack[-1]
            nxt = next(it, None)
            if nxt is None:
                stack.pop()
                if parent is not None:
                    controls[parent] += controls[u]
                    tips[parent] += tips[u]
                    low[parent] = min(low[parent], low[u])
                    if low[u] > seen[parent]:
                        bridges.append((back, controls[u], tips[u], seen[u], len(seen)))
                continue
            v, arc = nxt
            if arc == back:
                continue
            if v in seen:
                low[u] = min(low[u], seen[v])
                continue
            seen[v] = low[v] = len(seen)
            component.append(v)
            controls[v] = int(v in sinks)
            tips[v] = int(len(edges[v]) == 1 and v not in sinks)
            r, i, j = arc
            stack.append((v, u, (r, j, i), iter(edges[v])))
        end = None
        if not controls[root]:
            if len(bridges) != len(component) - 1:
                continue
            end = relief_control(relief, component, edges, vertices)
            if end is None:
                continue
            controls[root] = 1
            tips[root] -= 1
        if not tips[root]:
            continue
        for (r, i, j), c, t, first, last in bridges:
            if end is not None:
                c = int(first <= seen[end] < last)
                t -= c
                relief_rows.add(r)
            # A single outlet side, or a completely resolved marine fork
            # with no free inland tips on its receiving side.
            if (not c and t) or (not (tips[root] - t) and controls[root] - c):
                oriented.append((r, i, j))
            elif (not (controls[root] - c) and tips[root] - t) or (not t and c):
                oriented.append((r, j, i))
    return sorted(oriented), relief_rows


# The receiving reach changes name or belongs to a delta, connector or
# composite channel. Contact is real but an object-level statement is unsafe.
CONTESTED = {
    ("river-12", "river-22"),
    ("river-21", "river-22"),
    ("river-973", "river-21"),
    ("river-973", "river-22"),
    ("river-303-1003", "river-208"),
    ("river-183", "river-10"),
    ("river-120", "river-62"),
    ("river-733", "river-62"),
    ("river-159", "lake-13"),
    ("lake-60", "river-159"),
    ("lake-21", "river-173"),
    ("river-173", "river-39"),
    ("river-1017", "marine-213"),
    ("lake-679", "river-2"),
    ("river-751", "lake-679"),
}


def relations(vertices, ids, graph, oriented, lakes, mouths, dated):
    incoming = defaultdict(list)
    outgoing = defaultdict(list)
    for r, i, j in oriented:
        incoming[vertices[r][j]].append((r, j))
        outgoing[vertices[r][i]].append((r, i))
    for q in graph:
        a, b = incoming[q], outgoing[q]
        pos = [f"{x:.6f}" for x in q]
        if q in lakes or q in mouths:
            if len(a) + len(b) != 1 or ids[(a or b)[0][0]] in AMBIGUOUS:
                continue
            line = (a or b)[0]
            river = ids[line[0]]
            receiver = lakes.get(q) or mouths.get(q)
            label = "inlet" if q in lakes else "mouth"
            for start, end in dated.get(q, [("", "")]):
                basis = (
                    "dated"
                    if start != ""
                    else ("source" if q in mouths or receiver in CLOSED else "topology")
                )
                if a:
                    yield river, receiver, label, *pos, start, end, basis, *line, -1, -1
                elif q in lakes:
                    yield (
                        receiver,
                        river,
                        "outlet",
                        *pos,
                        start,
                        end,
                        basis,
                        -1,
                        -1,
                        *line,
                    )
        elif len(b) == 1 and len(a) >= 2 and len(graph[q]) == len(a) + 1:
            rid = ids[b[0][0]]
            # One contact per distinct inflowing object. Two branches of one
            # name running into another can be a split read backwards.
            if len({ids[x[0]] for x in a}) != len(a):
                continue
            for entry in a:
                if ids[entry[0]] != rid and not AMBIGUOUS.intersection(
                    {ids[entry[0]], rid}
                ):
                    yield (
                        ids[entry[0]],
                        rid,
                        "tributary",
                        *pos,
                        "",
                        "",
                        "topology",
                        *entry,
                        *b[0],
                    )


def verify(output, ids, v, lakes, mouths, dated, denied):
    # Reopen the files as a consumer. Reach geometry must be a subset of the
    # original rows, and every join must reference the correct oriented end.
    start = set()
    end = set()
    seen = set()
    successors = defaultdict(list)
    degree = Counter()
    reaches = Counter()
    for row in records(output, "drainage-lines"):
        r, a, b = (int(row[k]) for k in LINES.split())
        if (
            r in denied
            or not 0 <= r < len(v)
            or a == b
            or not 0 <= min(a, b) < max(a, b) < len(v[r])
        ):
            raise ValueError("Invalid reach")
        for i in range(min(a, b), max(a, b)):
            if (r, i) in seen:
                raise ValueError("Duplicate or conflicting edge")
            seen.add((r, i))
        start.add((r, a))
        end.add((r, b))
        successors[v[r][a]].append(v[r][b])
        degree[v[r][b]] += 1
        reaches[r] += 1
    ready = [q for q in successors if not degree[q]]
    count = 0
    while ready:
        for z in successors[ready.pop()]:
            count += 1
            degree[z] -= 1
            if degree[z] == 0:
                ready.append(z)
    if count != sum(reaches.values()):
        raise ValueError("Directed cycle in line graph")
    pairs = set()
    seen = set()
    for row in records(output, "drainage-links"):
        key = tuple(row[k] for k in LINKS.split()[:7])
        if key in seen:
            raise ValueError("Duplicate object contact")
        seen.add(key)
        a, b, kind, x, y, f, t = key
        q = (float(x), float(y))
        if bool(f) != bool(t) or (f and (int(f), int(t)) not in dated[q]):
            raise ValueError("Bad scenario window")
        for prefix, river, tips, missing in (
            ("up", a, end, kind == "outlet"),
            ("down", b, start, kind in ("inlet", "mouth")),
        ):
            r, i = int(row[prefix + "_row"]), int(row[prefix + "_vertex"])
            if missing:
                if (r, i) != (-1, -1) or river != (
                    mouths if kind == "mouth" else lakes
                )[q]:
                    raise ValueError("Bad receiver")
            elif (r, i) not in tips or ids[r] != river or v[r][i] != q:
                raise ValueError("Contact does not use the indexed endpoint")
        pairs.add((a, b, kind))
    loops = [(a, b) for a, b, k in pairs if k == "inlet" and (b, a, "outlet") in pairs]
    print(
        "Checked", len(reaches), "network rows", len(loops), "inlet/outlet object pairs"
    )


def build(args):
    objects, ids, v = load(args.edition)
    graph = split(v)
    lakes, mouths, dated = classify(
        args.data, args.edition, args.cache, args.names, objects, ids, graph
    )
    denied = set(excluded(args.edition, ids, v))
    all_lines, relief = orient(graph, v, lakes, mouths, args.data)
    directed = [a for a in all_lines if a[0] not in denied]
    print("Relief-oriented rows", len(relief))
    links = sorted(
        row
        for row in relations(v, ids, graph, directed, lakes, mouths, dated)
        if row[:2] not in CONTESTED
    )
    args.output.mkdir(exist_ok=True, parents=True)
    save(args.output / "drainage-links.tsv", LINKS, links)
    save(args.output / "drainage-lines.tsv", LINES, directed)
    verify(args.output, ids, v, lakes, mouths, dated, denied)
    print(
        "Input",
        len(v),
        "rows",
        len(graph),
        "nodes",
        len(lakes),
        "lake anchors",
        len(mouths),
        "marine terminals",
    )
    print(
        "Directed",
        len(directed),
        "reaches",
        len({ids[i] for i, _, _ in directed}),
        "river IDs",
    )
    print("Links", len(links), Counter(r[2] for r in links))


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    for key in ("data", "edition", "cache", "names", "output"):
        p.add_argument("--" + key, type=Path, required=True)
    build(p.parse_args())
