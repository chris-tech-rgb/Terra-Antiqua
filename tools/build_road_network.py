"""Export the static 2024 Itiner-e GeoPackage for the optional road layer.

Download the archive identified in docs/road-network-source.md. This importer
preserves source features, including the two temporary ferries for auditing.
The output is a display reference, not a routable graph. Python 3.10+.
"""
import argparse
from collections import Counter, defaultdict
from contextlib import closing
import hashlib
import math
from pathlib import Path
import sqlite3

from build_roads import DIGEST, geographic, vertices

HEADER = "fid\tstart\tend\tlocation\ttype\tname\tcredit\tpoints\n"
FERRIES = {14768: "Byzantium ferry", 14769: "Abydos ferry"}
STRAIGHT = "Straight line conjecture by Joseph Lewis"


def integer(value):
    """The archived methods and the field dictionary use different null codes."""
    if value in (None, 0, 9999):
        return 0
    if not math.isfinite(value) or int(value) != value:
        raise ValueError("Unexpected fractional or non-finite date")
    return int(value)


def field(text):
    # Two names and three credits have an extra line feed in the archive.
    text = text.rstrip("\r\n")
    if not text.strip() or any(c in text for c in "\t\r\n\0|"):
        raise ValueError("Review empty text or embedded delimiters")
    return text


def credit(row):
    """Keep the archive credit separate from tagged, optional source annotations."""
    fid = row["fid"]
    if fid in FERRIES:
        if (row["Name"] != FERRIES[fid] or row["Citation"] is not None
                or row["Descriptio"] != "temporary"):
            raise ValueError(f"Review ferry {fid}")
        return "Itiner-e 2024 | temporary ferry"
    parts = [field(row["Citation"])]
    for key, column in (("before", "Low_Date_E"), ("after", "Up_Date_E")):
        error = integer(row[column])
        if error < 0:
            raise ValueError(f"Invalid date allowance at {fid}")
        if error:
            parts.append(f"{key}={error}")
    if row["Descriptio"] == STRAIGHT:
        if row["Segment_s"] != "Hypothetical":
            raise ValueError(f"Review straight conjecture {fid}")
        parts.append("straight conjecture")
    return " | ".join(parts)


def topology(edges):
    """Count endpoint coincidences only. No tolerance, line splitting or repair."""
    adjacent = defaultdict(list)
    for start, end in edges:
        adjacent[start].append(end)
        adjacent[end].append(start)
    terminals = sum(len(neighbours) == 1 for neighbours in adjacent.values())
    unseen = set(adjacent)
    components = 0
    while unseen:
        stack = [unseen.pop()]
        components += 1
        while stack:
            for point in adjacent[stack.pop()]:
                if point in unseen:
                    unseen.remove(point)
                    stack.append(point)
    return len(adjacent), terminals, components


def convert(source):
    if hashlib.sha256(source.read_bytes()).hexdigest() != DIGEST:
        raise ValueError("Expected the published 2024 GeoPackage. Review any new version first.")
    output = [HEADER]
    grades, dates, types = Counter(), Counter(), Counter()
    original, displayed = [], []
    vertex_count = 0
    west, south, east, north = 180., 90., -180., -90.
    url = source.resolve().as_uri() + "?mode=ro&immutable=1"
    with closing(sqlite3.connect(url, uri=True)) as db:
        db.row_factory = sqlite3.Row
        rows = db.execute("SELECT * FROM itinere_roads_simplify ORDER BY fid")
        for expected, row in enumerate(rows, 1):
            fid, grade, road_type = row["fid"], row["Segment_s"], row["Type"]
            start, end = integer(row["Lower_Date"]), integer(row["Upper_Date"])
            if fid != expected or (start and end and start > end):
                raise ValueError(f"Review identifier or dates at {fid}")
            grades[grade] += 1
            types[road_type] += 1
            dates[bool(start), bool(end)] += 1
            xy = vertices(row["geom"])
            original.append((xy[0], xy[-1]))
            points = []
            for x, y in xy:
                lon, lat = map(float, geographic(x, y).split(","))
                if not (-180 <= lon <= 180 and -90 <= lat <= 90):
                    raise ValueError(f"Invalid geographic position at {fid}")
                west, south = min(west, lon), min(south, lat)
                east, north = max(east, lon), max(north, lat)
                point = f"{lon:.7f},{lat:.7f}"
                if points and point == points[-1]:
                    raise ValueError(f"Collapsed consecutive vertices at {fid}")
                points.append(point)
            vertex_count += len(points)
            if points[0] == points[-1]:
                raise ValueError(f"Collapsed segment at {fid}")
            displayed.append((points[0], points[-1]))
            columns = (str(fid), str(start), str(end), grade, road_type,
                       field(row["Name"]), credit(row), " ".join(points))
            output.append("\t".join(columns) + "\n")
    if (len(output) != 14770 or vertex_count != 1015723
            or grades != {"Certain": 1040, "Conjectured": 12952, "Hypothetical": 777}
            or types != {"Main Road": 5698, "Secondary Road": 9071}
            or dates != {(True, True): 188, (True, False): 289,
                         (False, True): 10, (False, False): 14282}):
        raise ValueError("Source census mismatch")
    print(f"{len(original)} features, {vertex_count} vertices")
    print(f"Bounds (W S E N) {west:.7f} {south:.7f} {east:.7f} {north:.7f}")
    print("Endpoint nodes / degree-one nodes / components")
    print("Exact source XY", *topology(original))
    print("Seven decimal places", *topology(displayed))
    print("Excluding temporary ferries", *topology(
        pair for fid, pair in enumerate(displayed, 1) if fid not in FERRIES))
    return "".join(output).encode("utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--check", action="store_true", help="Compare an existing file without writing")
    args = parser.parse_args()
    data = convert(args.source)
    if args.check:
        if args.destination.read_bytes() != data:
            raise ValueError("Local road network differs from the rebuilt reference")
    else:
        with args.destination.open("xb") as stream:
            stream.write(data)
    print("SHA-256", hashlib.sha256(data).hexdigest())


if __name__ == "__main__":
    main()
