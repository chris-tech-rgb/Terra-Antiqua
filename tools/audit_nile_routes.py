"""Recheck the Eastern Desert review against Terra Antiqua's pinned Itiner-e TSV.

Requires Python 3.10+. Reads one file, writes JSON to stdout. See docs/nile-journeys.md.
"""
import argparse
import csv
import hashlib
import json
import math
from collections import Counter, defaultdict
from pathlib import Path

NAMES = ("Coptos-Berenike", "Coptos-Myos Hormos", "Edfu Apollonopolis Magna-Berenike")
# H. Cuvigny, sections 122-136. Longitude then latitude, degrees minutes seconds.
STATIONS = (
    ("Phoinikon", (33, 7, 22), (25, 52, 57)),
    ("Didymoi", (33, 23, 40), (25, 45, 16)),
    ("Aphrodite of the Desert", (33, 37, 27), (25, 36, 21)),
    ("Kompasi", (33, 49, 8), (25, 23, 52)),
    ("Dios", (34, 2, 3), (25, 12, 52)),
    ("Xeron Pelagos", (34, 13, 50), (24, 55, 39)),
    ("Phalakron?", (34, 25, 40), (24, 44, 9)),
    ("Apollonos Hydreuma", (34, 44, 15), (24, 32, 6)),
)
# Harrell, Aswan item 5, degrees and decimal minutes.
ORIGINAL = (32 + 53.336 / 60, 24 + 1.300 / 60)
REBUILT = (32 + 53.054 / 60, 24 + 1.519 / 60)
SYENE = (32.89804, 24.081158)  # atlas settlement anchor, no departure gate specified
PHILAE_INDEX = (32.88414092882277, 24.0252586030107)  # Pleiades 786089 snapshot


def dms(d, m, s):
    return d + m / 60 + s / 3600


def distance(a, b):
    x, y, z, w = map(math.radians, (*a, *b))
    h = math.sin((w-y)/2)**2 + math.cos(y)*math.cos(w)*math.sin((z-x)/2)**2
    return 12742.0176 * math.asin(math.sqrt(min(1, h)))


def near_segment(p, a, b):
    """Local tangent-plane offset in km for short polyline edges, no snapping."""
    scale = math.cos(math.radians(p[1]))
    x, y = (a[0]-p[0])*scale, a[1]-p[1]
    dx, dy = (b[0]-a[0])*scale, b[1]-a[1]
    t = min(1, max(0, -(x*dx + y*dy)/(dx*dx + dy*dy or 1)))
    return math.hypot(x + t*dx, y + t*dy) * math.pi * 6371.0088 / 180


def load(path):
    edges = {}
    with path.open(encoding="utf-8-sig", newline="") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            if row["name"] not in NAMES:
                continue
            k = int(row["fid"])
            pts = [tuple(map(float, p.split(","))) for p in row["points"].split()]
            start, end = int(row["start"]), int(row["end"])
            if k in edges or len(pts)<2 or not start or not end or start>end:
                raise ValueError(f"Unexpected segment {k}")
            edges[k] = dict(group=NAMES.index(row["name"]), first=start, last=end,
                            status=row["location"], points=pts)
    if Counter(r["group"] for r in edges.values()) != {0:39, 1:14, 2:29}:
        raise ValueError("Unexpected inventory. Recheck IDs against the 2024 release.")
    return edges


def paths(edges, keys):
    graph = defaultdict(list)
    for k in sorted(keys):
        pts = edges[k]["points"]
        graph[pts[0]].append((pts[-1], k))
        graph[pts[-1]].append((pts[0], k))
    # These are stored network nodes near the town and harbour, not exact docks.
    a, b = edges[1815]["points"][0], edges[1915]["points"][-1]
    def visit(node, used, walk):
        if node == b:
            yield walk
            return
        for nxt, k in graph[node]:
            if nxt not in used:
                yield from visit(nxt, used | {nxt}, walk + [k])

    return sorted(visit(a, {a}, []), key=lambda x: (len(x), x))


def phases(edges):
    years = [y for y in range(-1000, 501) if y]
    windows = []
    for y in years:
        active = [k for k, r in edges.items() if r["first"] <= y <= r["last"]]
        if windows and windows[-1]["active"] == active:
            windows[-1]["end"] = y
            continue
        named = [k for k in active if edges[k]["group"] == 0]
        windows.append(dict(start=y, end=y, active=active, named=len(named),
                            walks=paths(edges, active), named_walks=paths(edges, named)))
    return windows


def analyse(path):
    edges = load(path)
    periods = phases(edges)
    out = {
        "sha256":hashlib.sha256(path.read_bytes()).hexdigest(),
        "groups":{n:dict(Counter(e["status"] for e in edges.values() if e["group"]==i))
                  for i,n in enumerate(NAMES)},
        "km":{"temple_transfer":distance(ORIGINAL, REBUILT),
              "index_to_rebuilt":distance(PHILAE_INDEX, REBUILT),
              "index_to_original":distance(PHILAE_INDEX, ORIGINAL),
              "syene_to_original":distance(SYENE, ORIGINAL),
              "early_gap":distance(edges[1921]["points"][-1], edges[1926]["points"][0]),
              "late_gap":distance(edges[1841]["points"][-1], edges[1890]["points"][0])},
        "periods": periods, "station_checks": []
    }
    for title, lon, lat in STATIONS:
        p = (dms(*lon), dms(*lat))
        item = dict(station=title, lon=p[0], lat=p[1])
        for y in (-100, 150):
            active = next(w["active"] for w in periods if w["start"] <= y <= w["end"])
            best = min((near_segment(p,a,b), k) for k in active
                       if edges[k]["group"]==0
                       for a,b in zip(edges[k]["points"],edges[k]["points"][1:]))
            item[str(y)] = dict(km=round(best[0],3), fid=best[1])
        out["station_checks"].append(item)
    assert sum(w["end"] - w["start"] + 1 - int(w["start"] < 0 < w["end"])
               for w in periods) == 1500
    assert not any(w["named_walks"] for w in periods)
    assert [(w["start"], w["end"], len(w["walks"])) for w in periods
            if w["walks"]] == [(100, 100, 4)]
    for window in periods:
        for walk in window["walks"]:
            assert all(edges[k]["status"] == "Conjectured" for k in walk)
            assert {1814, 1842} <= set(walk)
    return out


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("roads", type=Path, help="Path to road-network.tsv")
    print(json.dumps(analyse(parser.parse_args().roads), indent=2))
