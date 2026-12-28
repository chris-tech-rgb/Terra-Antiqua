"""Generate the road-name membership table from the 2024 Itiner-e static release.

Only explicit labels in the source Itinerary field are used. Source numeric
identifiers are associations for this release, not reader-facing titles.
"""

import argparse
import re
import sqlite3
from collections import defaultdict
from pathlib import Path

# Publications, text witnesses and the ambiguous composite field
# 'Itinerarium Antonini? Via Claudia Augusta' are withheld from this view.
SKIP = re.compile(r"Tabula Peutingeriana|Itinerarium|Ravenna|Rauennatis|Procopius|Eusebius|Stadiasmus")
TARGET = Path(__file__).resolve().parents[1] / "src" / "road_headings.inc"


def names(db):
    groups = defaultdict(list)
    distinct = set()
    raw = set()
    with sqlite3.connect(db.resolve().as_uri() + "?mode=ro", uri=True) as conn:
        query = "SELECT fid, Name, Itinerary FROM itinere_roads_simplify ORDER BY fid"
        for fid, name, field in conn.execute(query):
            if fid in (14768, 14769) or not field:
                continue
            for label in map(str.strip, field.split(",")):
                if SKIP.match(label):
                    continue
                raw.add(label)
                distinct.add(fid)
                # Four separate processional roads share this generic title.
                if label == "Sacred Way":
                    label += " · " + name
                groups[label].append(fid)
    if (len(raw), len(groups), len(distinct), sum(map(len, groups.values()))) != (65, 68, 975, 1036):
        raise ValueError("Unexpected source revision. Review group assignments.")
    lines = [
        "// Itiner-e static 2024, de Soto et al., CC BY 4.0, doi:10.5281/zenodo.17122148",
        "// Generated with tools/build_road_headings.py. Membership only, without geometry changes.",
    ]
    for label, fids in sorted(groups.items()):
        if any(c in label for c in ('"', '\\', '\n')) or len(fids) != len(set(fids)):
            raise ValueError("Invalid source heading")
        lines.append(f'    heading(L"{label}", {{')
        for i in range(0, len(fids), 12):
            lines.append("        " + ", ".join(map(str, fids[i:i+12])) + ",")
        lines.append("    });")
    return ("\n".join(lines) + "\n").encode("utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("geopackage", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    content = names(args.geopackage)
    if args.check:
        if TARGET.read_bytes() != content:
            raise SystemExit("Membership check failed")
    else:
        TARGET.write_bytes(content)
