"""Compare two channel networks without inferring flow direction or joining gaps."""

import argparse
import csv
import json
from collections import Counter
from pathlib import Path

import numpy as np
import shapely as geom
from river_network import load

DEG = 6371008.8 * np.pi / 180
LIMIT = 5000
BANDS = [0.5, 30, 100, 250, 1000, 2500, LIMIT]
# Numerical tolerance only, much smaller than a stored coordinate increment.
EPS = 1e-5


def table(path, fields, records):
    with path.open("w", encoding="utf8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(fields.split())
        w.writerows(records)


def scan(folder, output, tag):
    names, lines, widths = load([folder / "river-network.tsv"])
    head, *ids = (folder / "river-ids.tsv").read_text(encoding="ascii").splitlines()
    n = len(lines)
    if head != "id" or len(ids) != n or not all(ids):
        raise ValueError("The reach register is incomplete")
    sizes = np.array([len(line) for line in lines])
    points = np.concatenate(lines)
    scales = abs(np.concatenate(widths))
    last = np.cumsum(sizes) - 1
    first = last + 1 - sizes
    owner = np.repeat(np.arange(n), sizes)
    endpoints = np.stack((first, last), axis=1).ravel()
    tip = points[endpoints].copy()
    tip[:, 0] = (tip[:, 0] + 180) % 360 - 180
    tip[:, 0] = np.round(tip[:, 0], 6)
    # Join only stored consecutive samples. Unwrap each segment separately
    # to avoid connecting a seam crossing across the whole map.
    k = np.flatnonzero(owner[1:] == owner[:-1])
    a, b = points[k].copy(), points[k + 1].copy()
    wrap = abs(b[:, 0] - a[:, 0]) > 180
    b[:, 0] += np.where(wrap, np.sign(a[:, 0] - b[:, 0]) * 360, 0)
    v = b - a
    mid = np.deg2rad((a[:, 1] + b[:, 1]) / 2)
    lengths = DEG * np.hypot(v[:, 0] * np.cos(mid), v[:, 1])
    longest = np.maximum.reduceat(lengths, first - np.arange(n))
    duplicates = np.bincount(owner[k], weights=lengths == 0, minlength=n).astype(int)
    wraps = np.bincount(owner[k], weights=wrap, minlength=n).astype(int)
    # Keep each whole line continuous across the antimeridian for simplicity tests.
    turns = np.zeros(len(points), dtype=int)
    turns[k[wrap] + 1] = np.sign(a[wrap, 0] - points[k[wrap] + 1, 0]).astype(int)
    turns = np.cumsum(turns)
    unwrapped = points[:, 0] + 360 * (turns - np.repeat(turns[first], sizes))
    paths = geom.linestrings(np.column_stack([unwrapped, points[:, 1]]), indices=owner)
    simple = geom.is_simple(paths)
    valid = geom.is_valid(paths)
    closed = np.all(tip[::2] == tip[1::2], axis=1)
    table(
        output / f"{tag}-axes.tsv",
        "row id name stations length_km largest_step_m duplicate_steps seam_steps simple valid closed",
        (
            (
                i + 1,
                ids[i],
                names[i][0],
                sizes[i],
                round(total / 1000, 4),
                round(longest[i], 2),
                duplicates[i],
                wraps[i],
                int(simple[i]),
                int(valid[i]),
                int(closed[i]),
            )
            for i, total in enumerate(np.add.reduceat(lengths, first - np.arange(n)))
        ),
    )
    # Use a rectangular latitude-aware search, with explicit copies on the
    # opposite side of the date line. Distance is computed after retrieval.
    lat_radius = LIMIT / DEG
    lon_radius = lat_radius / np.maximum(1e-7, np.cos(np.radians(tip[:, 1])))
    pad = lon_radius.max() + 1e-7
    west = np.where(np.minimum(a[:, 0], b[:, 0]) < -180 + pad)[0]
    east = np.where(np.maximum(a[:, 0], b[:, 0]) > 180 - pad)[0]
    orig = np.r_[np.arange(len(k)), west, east]
    start = a[orig].copy()
    start[len(k) : len(k) + len(west), 0] += 360
    start[len(k) + len(west) :, 0] -= 360
    tree = geom.STRtree(geom.linestrings(np.stack([start, start + v[orig]], axis=1)))
    query = geom.box(
        tip[:, 0] - lon_radius,
        tip[:, 1] - lat_radius,
        tip[:, 0] + lon_radius,
        tip[:, 1] + lat_radius,
    )
    t, s = tree.query(query)
    keep = owner[k[orig[s]]] != t // 2
    t, s = t[keep], s[keep]
    edge = orig[s]
    m = DEG * np.column_stack([np.cos(np.radians(tip[t, 1])), np.ones(len(t))])
    dp = (tip[t] - start[s]) * m
    dv = v[edge] * m
    frac = np.clip(
        np.sum(dp * dv, axis=1) / np.maximum(np.sum(dv * dv, axis=1), 1e-20), 0, 1
    )
    dist = np.linalg.norm(dp - dv * frac[:, None], axis=1)
    at = k[edge]
    hosts = owner[at]
    host_end = ((at == first[hosts]) & (frac < 1e-9)) | (
        (at + 1 == last[hosts]) & (frac > 1 - 1e-9)
    )
    exact = dist <= EPS
    attached = np.zeros(2 * n, bool)
    attached[t[exact]] = True
    shared = np.zeros(2 * n, bool)
    shared[t[exact & host_end]] = True
    interior = np.zeros(2 * n, bool)
    interior[t[exact & ~host_end]] = True
    # Stable ties use row and segment number. This ordering is for reporting only.
    order = np.lexsort((at, hosts, dist, t))
    nearest = np.full(2 * n, -1, dtype=int)
    unique = np.r_[True, np.diff(t[order]) != 0]
    nearest[t[order[unique]]] = order[unique]
    found = (nearest >= 0) & (dist[nearest] <= LIMIT)
    # Width reachability is a separate diagnostic. A wide second-nearest
    # channel may cover the gap even if the closest axis is narrow.
    radii = (scales[endpoints[t]] + scales[at] * (1 - frac) + scales[at + 1] * frac) / 2
    bridged = np.zeros(2 * n, bool)
    bridged[t[(dist <= LIMIT) & (dist <= radii)]] = True
    unmatched = ~attached
    gaps = unmatched & found
    exact_nodes = {tuple(p) for p in tip[attached]}
    loose_nodes = {tuple(p) for p in tip[unmatched]}
    degree_counts = Counter(Counter(map(tuple, tip)).values())
    result = {
        "rows": n,
        "station_count": len(points),
        "segments": len(k),
        "invalid_lines": int(sum(~valid)),
        "non_simple_lines": int(sum(~simple)),
        "duplicate_steps": int(duplicates.sum()),
        "closed_lines": int(sum(closed)),
        "seam_steps": int(wrap.sum()),
        "largest_step_m": round(float(longest.max()), 1),
        "steps_over_25km": int(sum(lengths > 25000)),
        "steps_over_100km": int(sum(lengths > 100000)),
        "ends": 2 * n,
        "distinct_endpoint_coordinates": len(exact_nodes) + len(loose_nodes),
        "endpoint_multiplicities": dict(sorted(degree_counts.items())),
        "exact_shared_end": int(shared.sum()),
        "exact_interior_only": int((interior & ~shared).sum()),
        "both_end_and_interior": int((shared & interior).sum()),
        "connected_ends": int(attached.sum()),
        "connected_coordinates": len(exact_nodes),
        "unmatched_ends": int(unmatched.sum()),
        "unmatched_coordinates": len(loose_nodes),
        "unmatched_beyond_5km": int(sum(unmatched & ~found)),
        "possible_width_overlap": int(sum(gaps & bridged)),
        "unmatched_within_m": {},
        "outside_width_within_m": {},
    }
    for distance in BANDS:
        within = gaps & (dist[nearest] <= distance)
        result["unmatched_within_m"][str(distance)] = int(within.sum())
        result["outside_width_within_m"][str(distance)] = int((within & ~bridged).sum())
    if result["connected_ends"] + result["unmatched_ends"] != 2 * n:
        raise ValueError("Incomplete terminal audit")

    def records():
        for ix, p in enumerate(tip):
            i = ix // 2
            mode = (
                "unmatched"
                if not attached[ix]
                else ("shared_end" if shared[ix] else "interior")
            )
            row = [
                i + 1,
                ids[i],
                names[i][0],
                "first" if ix % 2 == 0 else "last",
                *p,
                mode,
                int(shared[ix]),
                int(interior[ix]),
            ]
            if not found[ix]:
                yield [*row, "beyond_5000m", *([""] * 10)]
                continue
            z = nearest[ix]
            h = hosts[z]
            x, y = start[s[z]] + frac[z] * v[edge[z]]
            note = (
                "exact"
                if attached[ix]
                else ("width_overlap" if bridged[ix] else "review")
            )
            yield [
                *row,
                note,
                h + 1,
                ids[h],
                names[h][0],
                "end" if host_end[z] else "interior",
                at[z] - first[h] + 1,
                round((x + 180) % 360 - 180, 7),
                round(y, 7),
                round(float(dist[z]), 4),
                round(float(radii[z]), 2),
                round(float(dist[z] - radii[z]), 2),
            ]

    headings = "row id name end lon lat topology shares_endpoint touches_interior screen neighbour_row neighbour_id neighbour_name target segment target_lon target_lat gap_m half_width_sum_m clearance_m"
    table(output / f"{tag}-ends.tsv", headings, records())
    table(
        output / f"{tag}-gaps.tsv",
        headings,
        (row for row in records() if row[6] == "unmatched"),
    )
    print(tag, json.dumps(result), flush=True)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ("before", "after", "output"):
        parser.add_argument("--" + option, type=Path, required=True)
    args = parser.parse_args()
    args.output.mkdir(exist_ok=False, parents=True)
    results = {
        tag: scan(path, args.output, tag)
        for tag, path in (("before", args.before), ("after", args.after))
    }
    (args.output / "summary.json").write_text(
        json.dumps(results, indent=2) + "\n", encoding="ascii"
    )

    def compare(key):
        return results["before"][key], results["after"][key]

    report = [
        "# Global river continuity screen",
        "",
        "The before and after columns refer to the two input editions in command order. All distances are in metres. Every row and both of its ends are included. No flow direction is assumed.",
        "",
        "| Check | Before | After |",
        "|---|---:|---:|",
    ]
    for key in (
        "rows",
        "station_count",
        "segments",
        "invalid_lines",
        "non_simple_lines",
        "duplicate_steps",
        "closed_lines",
        "seam_steps",
        "largest_step_m",
        "steps_over_25km",
        "steps_over_100km",
        "ends",
        "distinct_endpoint_coordinates",
        "exact_shared_end",
        "exact_interior_only",
        "both_end_and_interior",
        "connected_ends",
        "unmatched_ends",
        "unmatched_beyond_5km",
        "possible_width_overlap",
    ):
        before, after = compare(key)
        report.append(f"| {key.replace('_', ' ')} | {before} | {after} |")
    report += [
        "",
        "The following thresholds are cumulative. The last two columns omit any endpoint already within the combined schematic half-widths of a different reach.",
        "",
        "| Radius | All before | All after | Outside widths before | Outside widths after |",
        "|---:|---:|---:|---:|---:|",
    ]
    for radius in BANDS:
        vals = [
            str(v[str(radius)])
            for key in ("unmatched_within_m", "outside_width_within_m")
            for v in compare(key)
        ]
        report.append(f"| {radius} | " + " | ".join(vals) + " |")
    report += [
        "",
        "## Interpretation",
        "",
        "The axes tables list each row with its largest consecutive sample spacing, simple geometry and validity checks. Long spacing describes generalisation. It does not imply a missing segment. Self intersections require local inspection.",
        "",
        "The ends tables include all tips. The gaps tables contain all unmatched tips, including those with no other reach within 5 km. Original row and target segment numbers are one-based. The first and last labels denote storage order. Matches exclude the entire source row. A shared end takes precedence when a tip also touches the interior of another reach. The both count is a subset of shared ends.",
        "",
        "An indexed segment query includes date-line copies and local longitude scaling. Distances use the tangent plane at each endpoint and a mean Earth radius. A numerical tolerance of 0.00001 m identifies coincident tips or points on a segment. This tolerates arithmetic noise only. Exact ties in the nearest result use source row order.",
        "",
        "The 0.5 m band highlights coordinate rounding, 30 and 100 m are useful at channel scale, 250 m to 1 km show local separations and larger bands are for regional triage. Width overlap is a proxy for drawn contact with any nearby line. The reported clearance uses the nearest centreline and can differ from that proxy. Neither test measures actual bank geometry.",
        "",
        "Counts refer to ends, not independent breaks. A reciprocal pair may appear twice. Springs, mouths, lakes, deltas, dead ends and close parallel rivers can all be unmatched. Stored reference axes exclude runtime shoreline contacts, dated overrides, suppression and view filtering. The two editions contain different reach counts. These figures cannot establish how many new hydrological links exist or which way water flows. No automatic joins are proposed.",
    ]
    (args.output / "summary.md").write_text("\n".join(report) + "\n", encoding="utf8")


if __name__ == "__main__":
    main()
