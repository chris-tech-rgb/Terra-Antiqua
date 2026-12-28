"""Export two reviewable corridor samples from the 2024 Itiner-e release.

Source, licence, dates, attribution and exclusions are in docs/roads-and-voyages.md.
Requires only Python 3.10+ and the original, unedited GeoPackage.
"""
import argparse
import hashlib
import math
from pathlib import Path
import sqlite3
import struct

DIGEST = "1b9470aaec696b0827e7aecad20badc74df2652ae8a62464baea4f07ae4855e7"
APPIA = (14085, 14084, 14083, 14082, 14086, 14088, 14087, 14089,
         14090, 14091, 14093, 14092, 14485)
EARLY = (1815, 1816, 1818, 1819, 1820, 1821, 2194, 1813, 2191, 2193, 2192)
LATE = (1815, 1814, 1818, 1819, 1820, 1932, 1817, 2194, 1813, 2191, 2193, 2192)


def vertices(blob):
    """Pinned EPSG:3395 GeoPackage, a single XYZ linestring per feature."""
    if (blob[:4] != b"GP\x00\x05" or struct.unpack_from("<i", blob, 4)[0] != 3395
            or struct.unpack_from("<BII", blob, 56) != (1, 1005, 1)):
        raise ValueError("Unexpected projection or geometry")
    order, kind, n = struct.unpack_from("<BII", blob, 65)
    if (order, kind, len(blob)) != (1, 1002, 74 + 24*n) or n < 2:
        raise ValueError("Expected one XYZ line")
    return [(x, y) for x, y, _ in struct.iter_unpack("<3d", blob[74:])]


def geographic(x, y):
    a = 6378137.
    f = 1 / 298.257223563
    e = math.sqrt(f * (2 - f))
    phi = math.atan(math.sinh(y/a))
    for _ in range(10):
        phi = math.atan(math.sinh(y/a + e*math.atanh(e*math.sin(phi))))
    if abs(a*(math.asinh(math.tan(phi))-e*math.atanh(e*math.sin(phi)))-y) > 1e-7:
        raise ValueError("World Mercator round trip failed")
    return f"{math.degrees(x/a)},{math.degrees(phi)}"


def year(value):
    if value in (0, 9999, None):
        return 0
    if not -1000 <= value <= 500 or value != int(value):
        raise ValueError("Review segment date")
    return int(value)


def convert(source):
    if hashlib.sha256(source.read_bytes()).hexdigest() != DIGEST:
        raise ValueError("The published file has changed. Recheck identifiers and geometry.")
    result = ["model\tfid\tfrom\tuntil\tlocation\tpoints"]
    paths = {}
    db = sqlite3.connect(source.resolve().as_uri() + "?mode=ro&immutable=1", uri=True)
    db.row_factory = sqlite3.Row
    try:
        for sequence in (EARLY, LATE, APPIA):
            previous = None
            for fid in sequence:
                row = db.execute("SELECT * FROM itinere_roads_simplify WHERE fid=?", (fid,)).fetchone()
                path = vertices(row["geom"])
                if previous is not None and math.dist(previous, path[0]) > 1e-6:
                    raise ValueError(f"Source endpoints do not meet at {fid}")
                previous = path[-1]
                if fid in paths:
                    continue
                paths[fid] = path
                style = row["Segment_s"]
                if style not in ("Certain", "Conjectured"):
                    raise ValueError("Review the new location grade")
                start, stop = year(row["Lower_Date"]), year(row["Upper_Date"])
                model = "appia" if fid in APPIA else "desert"
                line = " ".join(geographic(*p) for p in path)
                result.append(f"{model}\t{fid}\t{start}\t{stop}\t{style}\t{line}")
    finally:
        db.close()
    if len(paths) != 27 or sum(map(len, paths.values())) != 1410:
        raise ValueError("Unexpected sample size")
    return "\n".join(result) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path, help="New output file, never overwritten")
    args = parser.parse_args()
    text = convert(args.source)
    with args.destination.open("x", encoding="utf-8", newline="\n") as stream:
        stream.write(text)
