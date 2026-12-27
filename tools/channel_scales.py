"""Attach indicative channel scales to pre-screened valley axes, never new river geometry."""

import argparse
import hashlib
from pathlib import Path

import numpy as np
import shapely
from pyogrio.raw import read
from scipy.ndimage import gaussian_filter1d
from scipy.spatial import cKDTree

SHA256 = "78aa43a7104d24b1696e9b1547347eec13ba5d660aa990c1e7cea98e7ae70e4a"
EARTH = 6371000.0


def xyz(ll):
    lon, lat = np.radians(ll.T)
    return EARTH * np.column_stack(
        (np.cos(lat) * np.cos(lon), np.cos(lat) * np.sin(lon), np.sin(lat))
    )


def directions(points, ids):
    v = np.diff(points, axis=0)
    v[ids[1:] != ids[:-1]] = 0
    d = np.zeros_like(points)
    d[:-1] += v
    d[1:] += v
    return d / np.maximum(np.linalg.norm(d, axis=1), 1e-5)[:, None]


def run(axes, grwl, output, mask=None):
    if hashlib.sha256(grwl.read_bytes()).hexdigest() != SHA256:
        raise ValueError("Unexpected GRWL product")
    meta, _, wkb, columns = read(grwl)
    fields = dict(zip(meta["fields"], columns))
    # Require a clear main-stem flag. Unknown or fractional flags, canals,
    # tidal waters and lakes must not supply a channel scale.
    widths = fields["width_med_"]
    keep = (
        (fields["lakeFlag"] == 0)
        & (widths >= 30)
        & (widths < 3500)
        & (fields["nSegPx"] >= 10)
    )
    lines = shapely.segmentize(shapely.from_wkb(wkb[keep]), 0.0035)
    pts, ids = shapely.get_coordinates(lines, return_index=True)
    m = xyz(pts)
    tangent = directions(m, ids)
    index = cKDTree(m)
    rows = axes.read_text(encoding="utf8").splitlines()
    parsed = [row.split("\t") for row in rows]
    shapes = [
        np.fromstring(row[-1].replace(",", " "), sep=" ").reshape(-1, 2)
        for row in parsed
    ]
    lengths = np.array(list(map(len, shapes)))
    if len(rows) != 9237 or lengths.min() < 2:
        raise ValueError("Use the full screened linework")
    nodes = xyz(np.concatenate(shapes))
    heading = directions(nodes, np.repeat(np.arange(len(rows)), lengths))
    dist, near = index.query(nodes, workers=3)
    parallel = np.abs(np.sum(heading * tangent[near], axis=1))
    mapped = widths[keep][ids[near]]
    use = (parallel > 0.76) & (dist < np.minimum(2350, 1100 + mapped * 1.85))
    if mask is not None:
        from channel_samples import adjust

        mapped = adjust(mask, pts[near], tangent[near], mapped, use)
    supported = 0
    total = 0
    cursor = 0
    records = []
    for row, n in zip(parsed, lengths):
        subset = slice(cursor, cursor + n)
        cursor += n
        ok = use[subset]
        # Reject a single unsupported crossing or an isolated match on a long reach.
        if n > 2:
            ok = ok & (np.convolve(ok.astype(int), np.ones(3), mode="same") >= 2)
        elif not ok.all():
            ok = np.zeros(n, dtype=bool)
        supported += bool(ok.any())
        total += ok.sum()
        fallback = (115.0, 63.0, 34.0)[int(row[1])]
        scale = np.full(n, fallback)
        if ok.any():
            x = np.r_[
                0, np.cumsum(np.linalg.norm(np.diff(nodes[subset], axis=0), axis=1))
            ]
            w = mapped[subset][ok]
            fit = np.interp(x, x[ok], w)
            k = np.searchsorted(x[ok], x).clip(0, len(w) - 1)
            distance = np.minimum(
                abs(x - x[ok][k]), abs(x - x[ok][np.maximum(0, k - 1)])
            )
            support = np.clip(1 - distance / 5500, 0, 1)
            scale = np.exp(np.log(fallback) * (1 - support) + support * np.log(fit))
            scale = np.exp(gaussian_filter1d(np.log(scale), 1.1, mode="nearest"))
        # Sign encodes matched vs transitional or fallback. It is not an error bar.
        values = np.where(ok, 1, -1) * np.rint(scale).astype(int)
        records.append(" ".join(map(str, values)))
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("w", encoding="ascii", newline="\n") as out:
        for row, values in zip(rows, records):
            out.write(row + "\t" + values + "\n")
    print(
        f"{len(lines)} reference reaches, {supported}/{len(rows)} axes with matched sections, {total}/{cursor} matched vertices"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("axes", type=Path)
    parser.add_argument("grwl", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--mask", type=Path)
    args = parser.parse_args()
    run(args.axes, args.grwl, args.output, args.mask)
