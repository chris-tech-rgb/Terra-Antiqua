"""Compare paired Terra Antiqua --verify-motion outputs. Pure Python 3.11+."""

from argparse import ArgumentParser
from collections import defaultdict
from csv import DictReader
from pathlib import Path
from statistics import mean, median, quantiles


def load(folder):
    device = (folder / "device.txt").read_text(encoding="utf-8").splitlines()
    paths = defaultdict(list)
    with (folder / "samples.tsv").open(encoding="utf-8", newline="") as table:
        for row in DictReader(table, delimiter="\t"):
            name = row.pop("path")
            if int(row["step"]) != len(paths[name]):
                raise ValueError(f"Non-sequential path {name}")
            paths[name].append({key: float(value) for key, value in row.items()})
    if len(paths) != 10 or sum(map(len, paths.values())) != 624:
        raise ValueError("Incomplete benchmark")
    if [line.split()[0] for line in device[2:] if " settled " in line] != list(paths):
        raise ValueError("Missing settled camera and pick check")
    return device, paths


def metrics(rows):
    total = [r["total"] for r in rows]
    gpu = [r["gpu"] for r in rows if r["gpu"] >= 0]
    p95 = quantiles(total, n=100, method="inclusive")[94]
    return [
        f"{median(total):.1f}",
        f"{p95:.1f}",
        f"{max(total):.1f}",
        str(sum(t > 50 for t in total)),
        *(
            f"{mean(r[k] for r in rows):.2f}"
            for k in ("input", "region", "drainage", "overlay", "present")
        ),
        f"{mean(gpu):.2f}" if gpu else "unavailable",
    ]


def compare(before, after):
    dev, old = load(before)
    now, new = load(after)
    if dev[:2] != now[:2] or list(old) != list(new):
        raise ValueError("Device, size, DPI or paths differ")
    print(*dev[:2], sep="\n")
    report = [
        "path | run | p50 | p95 | max | over 50 | input | paging | rivers | UI | present | GPU"
    ]
    report.append(" | ".join(["---"] * 12))
    changes = 0
    for path in old:
        for a, b in zip(old[path], new[path], strict=True):
            if any(abs(a[k] - b[k]) > 1e-6 for k in ("lon", "lat", "dist")):
                raise ValueError(f"Different camera at {path} step {a['step']}")
            changes += a["labels"] != b["labels"]
        for key, data in (("before", old), ("after", new)):
            report.append(" | ".join([path, key, *metrics(data[path])]))
    print("\n".join(report))
    print("Frames with different label counts", changes)
    print(
        "Time in ms. Component columns show means. GPU overlaps submission and present."
    )
    print(
        "Hidden swap chain. Monitor latency and individual input devices are outside this test."
    )


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args()
    compare(args.before, args.after)
