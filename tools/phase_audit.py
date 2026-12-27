"""Check every year in each local stage family and flag uncovered windows.
A data audit does not certify the ancient extent or a visible screen path.
"""

import argparse
import csv
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np
from scipy.ndimage import label

YEARS = tuple(range(-1000, 0)) + tuple(range(1, 501))


def rows(root, name):
    if (root / name).is_file():
        with (root / name).open(encoding="utf-8-sig") as f:
            yield from csv.DictReader(f, delimiter="\t")


def write(root, name, header, data):
    with (root / name).open("w", encoding="utf8", newline="") as f:
        writer = csv.writer(f, delimiter="\t")
        writer.writerow(header)
        writer.writerows(data)


def audit(root, out):
    out.mkdir(exist_ok=True, parents=True)
    modes = {
        (v["id"], v["from"], v["to"]): v["mode"]
        for v in rows(root, "surface-modes.tsv")
    }
    phases = defaultdict(dict)
    events = set()
    results = []
    flagged = []

    def window(row):
        lo, hi = int(row["from"]), int(row["to"])
        assert lo in YEARS and hi in YEARS and lo <= hi
        for y in (lo, hi):
            i = YEARS.index(y)
            events.update(YEARS[max(0, i - 1) : i + 2])
        return YEARS[YEARS.index(lo) : YEARS.index(hi) + 1]

    for table in ["basins.tsv", "lakes-dated.tsv", "harbour-stages.tsv"]:
        for v in rows(root, table):
            key = v["id"]
            a = np.fromfile(root / v["filename"], "<i2").reshape(
                int(v["rows"]), int(v["cols"])
            )
            mode = modes.get(
                (key, v["from"], v["to"]),
                "harbour" if table == "harbour-stages.tsv" else "model",
            )
            unknown = mode == "unknown"
            dry = v["level"] == "exposed"
            if unknown and not dry:
                raise ValueError("Unknown windows need a neutral substrate")
            if dry and mode not in ("unknown", "exposure"):
                raise ValueError("Unspecified exposed state")
            support = a != -32768
            wet = support & (False if dry else a <= round(float(v["level"]) * 10))
            _, count = label(wet)
            valid = int(support.sum())
            edge = int(wet[[0, -1]].sum() + wet[:, [0, -1]].sum())
            if (not count and not dry) or not valid or edge:
                flagged.append([key, v["from"], "Check edge or empty water"])
            # A quantized terrace at exactly the level used to cause a half-coloured block.
            at = int((a == round(float(v["level"]) * 10)).sum()) if not dry else 0
            results.append(
                (key, v["from"], v["to"], mode, valid, int(wet.sum()), at, count, edge)
            )
            for year in window(v):
                if year in phases[key]:
                    raise ValueError(f"Overlapping lake records for {key} {year}")
                phases[key][year] = mode
    for key, stages in phases.items():
        missing = [year for year in YEARS if year not in stages]
        if missing:
            flagged.append(
                [
                    key,
                    missing[0],
                    f"{len(missing)} years outside dated water. Review earlier terrain separately.",
                ]
            )
    active = defaultdict(Counter)
    signatures = Counter()
    for table in ["channels-dated.tsv", "channels-east.tsv", "channels-other.tsv"]:
        for row in rows(root, table):
            code = (row["system"], int(row["from"]), int(row["to"]))
            signatures[code] += 1
            for y in window(row):
                active[row["system"]][y] += 1
    for table in ["exclusion-dutch.tsv", "exclusion-east.tsv", "exclusion-other.tsv"]:
        for row in rows(root, table):
            key = row["system"]
            for y in window(row):
                if not active[key][y]:
                    flagged.append([key, y, "No active channel under exclusion"])
    for row in rows(root, "ports.tsv"):
        window({"from": row["start"], "to": row["end"]})
    write(
        out,
        "surfaces.tsv",
        [
            "id",
            "from",
            "to",
            "mode",
            "valid",
            "wet",
            "level_ties",
            "components",
            "edge_cells",
        ],
        results,
    )
    write(
        out,
        "year-tests.tsv",
        ["year", "boundary_neighbour", *phases, *active],
        (
            [
                y,
                int(y in events),
                *(d.get(y, "unmodelled") for d in phases.values()),
                *(d[y] for d in active.values()),
            ]
            for y in YEARS
        ),
    )
    write(out, "review.tsv", ["id", "year", "review"], flagged)
    write(
        out,
        "dated-rivers.tsv",
        ["id", "from", "to", "paths"],
        [(*k, n) for k, n in signatures.items()],
    )
    print(
        "Windows:",
        len(results),
        "years:",
        len(YEARS),
        "boundary probes:",
        len(events),
        "review notes:",
        len(flagged),
    )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("edition", type=Path)
    p.add_argument("output", type=Path)
    arg = p.parse_args()
    audit(arg.edition, arg.output)
