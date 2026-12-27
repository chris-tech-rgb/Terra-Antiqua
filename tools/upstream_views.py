"""Revisit unresolved contacts from upstream using the same source reach."""

import argparse
import csv
import math
from pathlib import Path


def table(path):
    with path.open(encoding="utf8") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def run(args):
    axes = args.network.read_text("utf8").splitlines()
    output = []
    for prefix in ("outlet", "lake-outlet"):
        audit = table(args.sources / (prefix + "-audit.tsv"))
        tips = (args.sources / (prefix + "-repairs.tsv")).read_text("utf8").splitlines()
        for r in audit:
            if not r["addition"]:
                continue
            index = int(r["addition"])
            case = prefix + "-repairs-" + str(index)
            if case not in args.cases:
                continue
            name, rank, points, widths = axes[int(r["row"]) - 1].split("\t")
            p = points.split()
            w = widths.split()
            sx, sy = float(r["lon"]), float(r["lat"])

            def distance(pair, sx=sx, sy=sy):
                a, b = map(float, pair.split(","))
                return 111195 * math.hypot(
                    (a - sx) * math.cos(math.radians(sy)), b - sy
                )

            if distance(p[0]) < distance(p[-1]):
                p.reverse()
                w.reverse()
            assert distance(p[-1]) < 5, (name, case)
            k = len(p) - 1
            while k > 0 and distance(p[k]) < args.metres:
                k -= 1
            _, _, extra, width = tips[index - 1].split("\t")
            assert distance(extra.split()[0]) < 5
            output.append(
                "\t".join(
                    [
                        name,
                        rank,
                        " ".join(p[k:] + extra.split()[1:]),
                        " ".join(w[k:] + width.split()[1:]),
                    ]
                )
            )
            print(case, name, round(distance(p[k])))
    args.output.write_text("\n".join(output) + "\n", encoding="utf8", newline="\n")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("network", type=Path)
    p.add_argument("sources", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("cases", nargs="+")
    p.add_argument("--metres", type=float, default=25000)
    run(p.parse_args())
