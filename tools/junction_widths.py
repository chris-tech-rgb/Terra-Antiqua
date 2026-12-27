"""Constrain widths at unambiguous three-arm GRWL matches, preserving all paths."""

import argparse
import hashlib
from collections import Counter, defaultdict
from itertools import permutations
from pathlib import Path

import numpy as np
import shapely as geom
from channel_scales import SHA256, xyz
from pyogrio.raw import read
from river_network import DEG, load
from scipy.spatial import cKDTree


def metric(q):
    return np.array([np.cos(np.deg2rad(q[1])), 1.0]) * DEG


def heading(path):
    d = (path - path[0]) * metric(path[0])
    distance = np.linalg.norm(d, axis=1)
    if distance.max() < 1300:
        return np.nan
    k = np.argmax(distance >= 3200) if distance.max() >= 3200 else np.argmax(distance)
    return np.degrees(np.arctan2(d[k, 1], d[k, 0]))


def reference(path):
    if hashlib.sha256(path.read_bytes()).hexdigest() != SHA256:
        raise ValueError("Unexpected GRWL release")
    meta, _, wkb, values = read(path)
    fields = dict(zip(meta["fields"], values))
    width = fields["width_med_"]
    shape = geom.from_wkb(wkb)
    ok = (
        (fields["lakeFlag"] == 0)
        & (fields["nSegPx"] >= 10)
        & (width >= 30)
        & (width < 3500)
        & (geom.get_type_id(shape) == 1)
    )
    # Check endpoint degree before screening out unsuitable reaches.
    pts, ids = geom.get_coordinates(shape, return_index=True)
    starts = np.r_[0, np.cumsum(np.bincount(ids))]
    ends = pts[np.column_stack([starts[:-1], starts[1:] - 1]).ravel()]
    tree = cKDTree(xyz(ends))
    neighbours = tree.query_ball_tree(tree, 85)
    matches = []
    for i, block in enumerate(neighbours):
        if (
            len(block) != 3
            or min(block) != i
            or any(neighbours[k] != block for k in block)
        ):
            continue
        ids = np.array(block) // 2
        if len(set(ids)) != 3 or not ok[ids].all():
            continue
        matches.append((ends[block].mean(axis=0), block, width[ids]))
    return matches, shape


def candidates(lines, widths):
    # A terminal over a host bank is eligible only if the existing half
    # widths already touch. No endpoint is ever shifted to a new coordinate.
    ends = np.vstack([line[[0, -1]] for line in lines])
    tree = geom.STRtree(
        geom.linestrings(
            np.concatenate(lines),
            indices=np.repeat(np.arange(len(lines)), list(map(len, lines))),
        )
    )
    owners = defaultdict(list)
    for tip, p in enumerate(ends):
        owners[tuple(p)].append(tip)
    for tips in owners.values():
        if len(tips) not in (1, 3):
            continue
        p = ends[tips[0]]
        frames = metric(p)
        if frames[0] < 30000:
            continue
        refs = [
            (
                tip // 2,
                0 if tip % 2 == 0 else len(lines[tip // 2]) - 1,
                1 - 2 * (tip % 2),
            )
            for tip in tips
        ]
        hosts = []
        for row in tree.query(geom.Point(p), predicate="dwithin", distance=0.0021):
            if any(row == a[0] for a in refs):
                continue
            a = (lines[row] - p) * frames
            v = np.diff(a, axis=0)
            t = np.clip(
                -np.sum(a[:-1] * v, axis=1) / np.maximum(1.0e-8, np.sum(v * v, axis=1)),
                0,
                1,
            )
            dist = np.linalg.norm(a[:-1] + v * t[:, None], axis=1)
            k = int(dist.argmin())
            f = t[k]
            contact = (
                abs(widths[row][k]) * (1 - f)
                + abs(widths[row][k + 1]) * f
                + abs(widths[refs[0][0]][refs[0][1]])
            ) / 2
            if 0 < k + f < len(a) - 1 and dist[k] <= min(60, contact):
                hosts.append((int(row), float(k + f)))
        if len(refs) + 2 * len(hosts) != 3:
            continue
        if hosts:
            refs += [(*hosts[0], sign) for sign in (-1, 1)]
        yield p, refs


def origin(line, x):
    i = int(x)
    return line[i] if i == x else line[i] + (x - i) * (line[i + 1] - line[i])


def direction(line, x, sign):
    k = int(np.floor(x) + 1 if sign > 0 else np.ceil(x) - 1)
    return heading(np.vstack([origin(line, x), line[k::sign]]))


def match(lines, widths, grwl):
    refs, shape = reference(grwl)
    tree = cKDTree(xyz(np.array([p for p, _, _ in refs])))
    choices = defaultdict(list)
    votes = Counter()
    for p, arms in candidates(lines, widths):
        near = tree.query_ball_point(xyz(p[None, :])[0], 5000)
        if not near:
            continue
        angles = np.array([direction(lines[i], x, s) for i, x, s in arms])
        if (
            not np.isfinite(angles).all()
            or np.min(np.diff(np.sort(angles), append=min(angles) + 360)) < 32
        ):
            continue
        for b in near:
            q, block, w = refs[b]
            observed = np.array(
                [
                    heading(geom.get_coordinates(shape[j // 2])[:: 1 - 2 * (j % 2)])
                    for j in block
                ]
            )
            if (
                not np.isfinite(observed).all()
                or np.min(np.diff(np.sort(observed), append=min(observed) + 360)) < 32
            ):
                continue
            for order in permutations(range(3)):
                mapped = observed[list(order)]
                errors = abs((angles - mapped + 180) % 360 - 180)
                if errors.max() > 33 or errors.mean() > 20:
                    continue
                seq = np.argsort(mapped)
                if not any(
                    np.array_equal(np.roll(seq, j), np.argsort(angles))
                    for j in range(3)
                ):
                    continue
                votes[b] += 1
                choices[tuple(p)].append((b, arms, w[list(order)], q, errors))
    return [
        (p, *options[0][1:])
        for p, options in choices.items()
        if len(options) == 1 and votes[options[0][0]] == 1
    ]


def run(network, grwl, output):
    if network.resolve() == output.resolve():
        raise ValueError("Use a separate output")
    labels, lines, widths = load([network])
    votes = match(lines, widths, grwl)
    controls = defaultdict(list)
    log = ["lon\tlat\tref_lon\tref_lat\trows\twidths_m\tangular_errors_deg"]
    for p, arms, observed, q, errors in votes:
        # The central receiver sample spans two different reaches. Use
        # a geometric mean there, preserving separate approach estimates.
        for (i, x, s), target in zip(arms, observed):
            controls[i].append((x, s, target))
        log.append(
            "\t".join(
                [
                    *(f"{t:.6f}" for t in (*p, *q)),
                    " ".join(str(i + 1) for i, x, s in arms),
                    " ".join(str(int(w)) for w in observed),
                    " ".join(f"{e:.2f}" for e in errors),
                ]
            )
        )
    rows = network.read_text(encoding="ascii").splitlines()
    inserted = changed = 0
    for i, ctrl in controls.items():
        line, w = lines[i], widths[i]
        dist = np.r_[0, np.cumsum(np.linalg.norm(np.diff(xyz(line), axis=0), axis=1))]
        stations = np.arange(len(line))
        pos = set(stations.astype(float))
        at = defaultdict(list)
        # Do not carry one adjustment across another junction.
        for x, s, target in ctrl:
            at[x].append(target)
        for x, s, target in ctrl:
            start = np.interp(x, stations, dist)
            pos.add(x)
            for delta in (450, 1600, 3500, 6500, 9000):
                d = start + s * delta
                if d <= 0 or d >= dist[-1] or np.min(abs(dist - d)) < 60:
                    continue
                k = float(np.interp(d, dist, stations))
                if not any((x - j) * (k - j) <= 0 and x != j for j in at):
                    pos.add(k)
        newcoords = []
        newwidths = []
        for k in sorted(pos):
            d = np.interp(k, stations, dist)
            old = np.interp(k, stations, abs(w))
            good = int(k) == k and w[int(k)] > 0
            inferred = False
            if k in at:
                result = np.exp(np.log(at[k]).mean())
                inferred = True
            else:
                result = old
                # Smoothstep taper: full reach scale near the confluence,
                # fading into the existing profile over the next kilometres.
                for x, s, target in sorted(ctrl, key=lambda t: abs(t[0] - k)):
                    if (k - x) * s <= 0 or any((x - j) * (k - j) < 0 for j in at):
                        continue
                    delta = abs(d - np.interp(x, stations, dist))
                    t = np.clip((delta - 1800) / 7200, 0, 1)
                    strength = 1 - t * t * (3 - 2 * t)
                    if good and delta > 1000:
                        strength *= max(0, 1 - (delta - 1000) / 3000)
                    if strength > 0:
                        result = np.exp(
                            (1 - strength) * np.log(old) + strength * np.log(target)
                        )
                        inferred = True
                    break
            width = round(result)
            if not good or (inferred and width != int(old)):
                width = -width
            if k != int(k):
                inserted += 1
            elif width != w[int(k)]:
                changed += 1
            a, b = origin(line, k)
            newcoords.append(f"{a:.6f},{b:.6f}")
            newwidths.append(str(width))
        rows[i] = "\t".join([*labels[i], " ".join(newcoords), " ".join(newwidths)])
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(("\n".join(rows) + "\n").encode("ascii"))
    output.with_suffix(".junctions.tsv").write_bytes(
        ("\n".join(log) + "\n").encode("ascii")
    )
    check, updated, values = load([output])
    if check != labels:
        raise ValueError("Changed network row order")
    for p, arms, _, _, _ in votes:
        # A bank contact is evidence only at the current schematic scale.
        # Reject narrower proposals that would reopen an existing contact.
        if arms[1][0] == arms[2][0]:
            a, b = arms[0][0], arms[1][0]
            da, db = [
                np.linalg.norm((updated[i] - p) * metric(p), axis=1) for i in (a, b)
            ]
            if db.min() > 0.5 * (
                abs(values[a][da.argmin()]) + abs(values[b][db.argmin()])
            ):
                raise ValueError("Width change would break existing contact")
    for i in controls:
        before, after = lines[i], updated[i]
        if not np.array_equal(before[[0, -1]], after[[0, -1]]):
            raise ValueError("Changed endpoint")
        if (
            geom.hausdorff_distance(geom.LineString(before), geom.LineString(after))
            > 1e-6
        ):
            raise ValueError("Off-axis sample")
    print(
        f"Matched {len(votes)} junctions, {len(controls)} rows, {inserted} added samples, {changed} revised widths"
    )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    for arg in ("network", "grwl", "output"):
        p.add_argument(arg, type=Path)
    args = p.parse_args()
    run(args.network, args.grwl, args.output)
