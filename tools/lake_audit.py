"""Evaluate global inland shore risk from desktop inputs without launching a renderer."""

import argparse
import csv
import hashlib
from pathlib import Path

import numpy as np
from scipy.ndimage import distance_transform_cdt, maximum_filter

H, W = 7200, 14400
PERIODS = (3000, 2500, 2000, 1500)
CHUNK = 160000
# Search windows select informative examples, never exceptions to the rule.
WINDOWS = {
    "Northern plateau": (82.60, 35.53, 82.62, 35.55),
    "Western plateau": (79.90, 34.30, 79.93, 34.33),
    "North American Great Lakes": (-93, 41, -76, 49),
    "Western North America": (-125, 30, -110, 50),
    "Central Andes": (-75, -25, -64, -10),
    "East Africa": (28, -10, 40, 7),
    "Alpine region": (5, 44, 15, 48),
    "Western Mongolia": (88, 45, 100, 51),
    "Australia": (112, -43, 154, -12),
    "New Zealand": (165, -48, 179, -34),
    "Caspian margin": (46, 36, 55, 47),
}


class Inputs:
    def __init__(self, root, edits):
        self.root = root
        self.edits = edits
        self.counts = {}
        self.wet = self.read("waterways/waterways.u8", "u1")
        self.shore = self.read("waterways/distance.i8", "i1")
        self.z = self.read("earth.i16", "<i2")
        self.rsl = self.read("rsl.i16", "<i2", (901, 1800, 4))
        self.transition = self.read("changes.u8", "u1", (5400, 10797))
        if self.wet.max() > 5 or np.any(
            (self.shore < 0) != ((self.wet == 1) | (self.wet == 2))
        ):
            raise ValueError("Invalid class or shore sign in the active water overlay")
        if self.z.min() < -12000 or self.z.max() > 9100:
            raise ValueError("Invalid global elevations")

    def read(self, name, kind, shape=(H, W)):
        path = self.root / name
        if path.stat().st_size != int(np.prod(shape)) * np.dtype(kind).itemsize:
            raise ValueError(f"Source size mismatch in {name}")
        a = np.memmap(path, dtype=kind, mode="r", shape=shape)
        patch = self.edits / (name + ".edit")
        if patch.is_file():
            if patch.stat().st_size % 8:
                raise ValueError(f"Incomplete patch for {name}")
            k, v = np.fromfile(patch, dtype="<u4").reshape(-1, 2).T
            if a.dtype.kind == "i":
                v = v.view("<i4")
            limit = np.iinfo(a.dtype)
            if (
                np.any(k >= a.size)
                or np.any(k[1:] <= k[:-1])
                or np.any(v < limit.min)
                or np.any(v > limit.max)
            ):
                raise ValueError(f"Invalid patch for {name}")
            a = np.array(a)
            a.flat[k] = v
            self.counts[name] = len(k)
        return a

    def relief(self, x, y):
        # At global cell centres, the 30-second centre is exactly aligned.
        ox, oy = x // 600, y // 600
        key = f"relief/30_{ox * 15 - 180}_{90 - oy * 15}.i16"
        if not (self.root / key).is_file():
            return None
        tile = self.read(key, "<i2", (1800, 1800))
        return float(tile[3 * (y % 600) + 1, 3 * (x % 600) + 1]) * 0.5


def chessboard(mask):
    """Exact distance up to five cells. Longitude wraps, latitude does not."""
    if not mask.any():
        return np.full(mask.shape, 6, dtype=np.uint8)
    padded = np.pad(~mask, ((0, 0), (5, 5)), mode="wrap")
    d = distance_transform_cdt(padded, metric="chessboard")[:, 5:-5]
    return np.minimum(d, 6).astype(np.uint8)


def direct_checks(wet, sea, lake):
    """Brute-force independent checks on longitude seams, poles and the interior."""
    y, x = np.mgrid[0:H:107, 0:W:137]
    j = np.arange(0, H, 29)
    i = np.arange(0, W, 43)
    y = np.concatenate((y.ravel(), j, j, np.zeros_like(i), np.full_like(i, H - 1)))
    x = np.concatenate((x.ravel(), np.zeros_like(j), np.full_like(j, W - 1), i, i))
    dy, dx = np.mgrid[-5:6, -5:6]
    offsets = np.maximum(np.abs(dx), np.abs(dy))
    neighbourhood = wet[
        (y[:, None, None] + dy).clip(0, H - 1), (x[:, None, None] + dx) % W
    ]
    for cls, field in ((1, sea), (2, lake)):
        nearest = np.where(neighbourhood == cls, offsets, 6).min(axis=(1, 2))
        if np.any(nearest != field[y, x]):
            raise ValueError(f"Distance discrepancy at class {cls}")
    return len(x)


def marine_rule(ocean, lake):
    # Quantized coverage for a linearly filtered R8_UNORM texture.
    weight = np.maximum(6 - ocean.astype("i2"), 0).clip(0, 3) * 85
    weight[lake < ocean] = 0
    ties = lake == ocean
    weight[ties] = (weight[ties] + 1) // 2
    return weight.astype(np.uint8)


def legacy(wet):
    # Reproduce the former class-6 dilation and its nonwrapping edge guards.
    seed = wet == 2
    seed.flat[: W + 1] = False
    seed.flat[-W - 1 :] = False
    return (wet == 2) | ((wet == 0) & maximum_filter(seed, size=3, mode="constant"))


def smooth(lo, hi, x):
    f = np.clip((x - lo) / (hi - lo), 0, 1)
    return f * f * (3 - 2 * f)


def bilinear(grid, s, t, wrap=False, lut=None):
    h, w = grid.shape
    i = np.floor(s).astype("i4")
    j = np.floor(t).astype("i4")
    u = s - i
    v = t - j

    def get(x, y):
        raw = grid[y.clip(0, h - 1), x % w if wrap else x.clip(0, w - 1)]
        return lut[raw] if lut is not None else raw

    return (1 - v) * ((1 - u) * get(i, j) + u * get(i + 1, j)) + v * (
        (1 - u) * get(i, j + 1) + u * get(i + 1, j + 1)
    )


def relative_sea(data, x, y, frame):
    return bilinear(data.rsl[:, :, frame], x / 8, y / 8, True) * 0.01


def crossing(data, x, y, z, d, level, frame):
    # Sample the packed shelf classification exactly as unpacked SNORM signs.
    lut = np.array([0, 1, -1, 0])[np.arange(256) >> (frame * 2) & 3]
    ch = bilinear(data.transition, x * 0.75 - 0.5, y * 0.75 - 0.5, lut=lut)
    ch = np.where(x * 0.75 >= 10797, 0, ch)
    signed = np.clip((z - level) / 4.0, -1, 1)
    target = np.where(ch > 0, np.minimum(d, signed), np.maximum(d, signed))
    return d + (target - d) * smooth(0.045, 0.75, np.abs(ch)) * (
        1 - smooth(2.5, 4, np.abs(d))
    )


def pull(z, d, level):
    # Positive means lowering, negative means raising. Include a sea crossing.
    altered = level + np.maximum(z - level, 0) * smooth(-0.06, 1.5, d)
    return np.where(d < 0, z - level, np.where(d < 1.5, z - altered, 0.0))


def dry_centres(data, old, sea, lake, weight):
    # Include the entire unsaturated distance field. The shelf test can
    # move an initially dry sample into the 1.5-cell easing interval.
    yy, xx = np.nonzero((sea == 6) & ~old & (data.shore >= 0) & (data.shore < 127))
    near = lake[yy, xx] <= 2
    band = data.shore[yy, xx] < 48
    stats = []
    main = None
    for f, age in enumerate(PERIODS):
        offsets = np.empty(len(xx))
        changes = 0
        for start in range(0, len(xx), CHUNK):
            part = slice(start, start + CHUNK)
            x = xx[part] + 0.5
            y = yy[part] + 0.5
            z = data.z[yy[part], xx[part]]
            d = data.shore[yy[part], xx[part]] * (4.0 / 127.0)
            level = relative_sea(data, x, y, f)
            shift = crossing(data, x, y, z, d, level, f)
            changes += int(np.count_nonzero(shift < 0))
            offsets[part] = pull(z, shift, level)
        unprotected = np.count_nonzero((weight[yy, xx] > 0) & (np.abs(offsets) > 1))
        for group, idx in (("Near lake", near), ("Other inland", ~near)):
            delta = offsets[idx]
            stats.append(
                (
                    age,
                    group,
                    int(np.sum(band & idx)),
                    int((delta > 10).sum()),
                    int((delta > 100).sum()),
                    int((delta < -100).sum()),
                    float(delta.max(initial=0)),
                )
            )
        print(
            age,
            "BP",
            int(np.sum(offsets > 100)),
            "centres lowered over 100 m in model,",
            changes,
            "inferred water crossings",
        )
        if unprotected:
            raise ValueError(
                "Unexpected modern marine influence in isolated inland cells"
            )
        if age == 2000:
            main = offsets
    return stats, xx, yy, main


def edge_test(data, old, sea, weight):
    # Evaluate both limiting values at each boundary. All continuous inputs
    # (ground, coast, RSL and shelf fraction) are equal on the two sides.
    y, x = np.nonzero((sea == 6) & ~old & (data.shore >= 0) & (data.shore < 127))
    count = large = 0
    maximum = 0.0
    location = None
    for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        j = (y + dy).clip(0, H - 1)
        i = (x + dx) % W
        keep = old[j, i] & (data.shore[j, i] >= 0) & (sea[j, i] == 6)
        x0, y0 = x[keep], y[keep]
        x1, y1 = i[keep], j[keep]
        if not len(x0):
            continue
        xc = (x0 + 0.5 + 0.5 * dx) % W
        yc = y0 + 0.5 + 0.5 * dy
        z = 0.5 * data.z[y0, x0] + 0.5 * data.z[y1, x1]
        coast = (data.shore[y0, x0].astype("f8") + data.shore[y1, x1]) * (2.0 / 127.0)
        rsl = relative_sea(data, xc, yc, 2)
        d = crossing(data, xc, yc, z, coast, rsl, 2)
        step = np.abs(pull(z, d, rsl))
        count += len(step)
        large += int((step > 100).sum())
        if step.max() > maximum:
            n = np.argmax(step)
            maximum = step[n]
            location = (xc[n] / 40 - 180, 90 - yc[n] / 40)
        if np.any(weight[y0, x0]) or np.any(weight[y1, x1]):
            raise ValueError("Sea influence on an isolated inland boundary")
    return count, large, maximum, location


def probes(data, x, y, drop, lake, sea, weight):
    lon = (x + 0.5) / 40 - 180
    lat = 90 - (y + 0.5) / 40
    rows = []
    priority = np.where(lake[y, x] <= 2, 0, 1)
    for name, (w, s, e, n) in WINDOWS.items():
        ids = np.flatnonzero((lon >= w) & (lon < e) & (lat >= s) & (lat < n))
        if not len(ids):
            continue
        k = ids[np.argmax(np.abs(drop[ids]))]
        i, j = int(x[k]), int(y[k])
        ground = float(data.z[j, i])
        fine = data.relief(i, j)
        rsl = float(relative_sea(data, np.array(i + 0.5), np.array(j + 0.5), 2))
        d = float(data.shore[j, i]) * 4 / 127
        rows.append(
            [
                name,
                f"{lon[k]:.5f}",
                f"{lat[k]:.5f}",
                int(data.wet[j, i]),
                int(lake[j, i]),
                int(sea[j, i]),
                f"{d:.4f}",
                f"{ground:.1f}",
                f"{rsl:.2f}",
                f"{drop[k]:.2f}",
                int(weight[j, i]),
                "" if fine is None else f"{fine:.1f}",
                int(priority[k]),
            ]
        )
    return rows


def check_weights(wet, sea, lake, weight):
    counts = {}
    for label, select, goal in (
        ("Ocean centres", wet == 1, 255),
        ("Lake centres", wet == 2, 0),
        ("No ocean within five cells", sea == 6, 0),
        ("Lake closer than sea", lake < sea, 0),
        ("Nearer sea at 1-3 cells", (sea > 0) & (sea <= 3) & (sea < lake), 255),
        ("Nearer sea at four cells", (sea == 4) & (sea < lake), 170),
        ("Nearer sea at five cells", (sea == 5) & (sea < lake), 85),
    ):
        mismatch = int(np.count_nonzero(weight[select] != goal))
        counts[label] = (int(select.sum()), mismatch)
        if mismatch:
            raise ValueError(f"{label} mismatch at {mismatch} cells")
    for d in range(1, 6):
        ties = (sea == d) & (lake == d)
        error = int(np.count_nonzero(weight[ties] != (min(3, 6 - d) * 85 + 1) // 2))
        if error:
            raise ValueError(f"Incorrect mixed weights at distance {d}")
        counts[f"Equal distances of {d}"] = (int(ties.sum()), error)
    return counts


def audit(args):
    data = Inputs(args.data, args.engineering or args.data / "engineering")
    sea = chessboard(data.wet == 1)
    lake = chessboard(data.wet == 2)
    direct = direct_checks(data.wet, sea, lake)
    old = legacy(data.wet)
    model = marine_rule(sea, lake)
    tested = "independent model"
    if args.weight:
        if args.weight.stat().st_size != H * W:
            raise ValueError("Expected a headerless 14400 x 7200 R8 marine texture")
        candidate = np.memmap(args.weight, mode="r", dtype="u1", shape=(H, W))
        mismatches = int(np.count_nonzero(candidate != model))
        if mismatches:
            raise ValueError(
                f"Marine texture differs from reference at {mismatches} cells"
            )
        model = candidate
        tested = "matching exported texture"
    checks = check_weights(data.wet, sea, lake, model)
    stats, x, y, drop = dry_centres(data, old, sea, lake, model)
    count, large, maximum, location = edge_test(data, old, sea, model)
    samples = probes(data, x, y, drop, lake, sea, model)
    if not samples or location is None:
        raise ValueError("No inland controls found")
    output = args.report
    output.mkdir(exist_ok=True, parents=True)
    with (output / "lake-probes.csv").open("w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(
            [
                "search_window",
                "longitude",
                "latitude",
                "water_class",
                "lake_distance_capped_6",
                "ocean_distance_capped_6",
                "signed_distance_cells",
                "ground_m",
                "rsl_m",
                "old_lowering_m",
                "marine_byte",
                "relief_30s_m",
                "outside_2_cell_lake_window",
            ]
        )
        writer.writerows(samples)
    report = [
        "# Inland shore regression audit",
        "",
        (
            f"Compared the old global terrain formula with the marine weight rule ({tested}). "
            "These are predicted displacements at fixed coordinates. No camera, mesh, local scenario or display was measured."
        ),
        "",
        "## Global grid",
        "",
        (
            f"Read {W * H:,} cells. Active global patches contain {sum(data.counts.get(name, 0) for name in ('earth.i16', 'waterways/waterways.u8', 'waterways/distance.i8')):,} replacements. "
            f"The legacy rule assigned an inland datum to {old.sum():,} cells including {np.count_nonzero(data.wet == 2):,} mapped lake cells."
        ),
        "",
        (
            f"Evaluated {len(x):,} unprotected dry centres with unsaturated shore distances and no mapped ocean within five cells. "
            "Near lake means within two cells of class 2. Other inland positions may include subcell water, narrow inlets or classification errors."
        ),
        "",
        "| BP | Group | Initial band | Lowered >10 m | Lowered >100 m | Raised >100 m | Maximum lowering (m) |",
        "| ---: | --- | ---: | ---: | ---: | ---: | ---: |",
    ]
    for age, group, band, depressed, deep, raised, peak in stats:
        report.append(
            f"| {age} | {group} | {band:,} | {depressed:,} | {deep:,} | {raised:,} | {peak:,.1f} |"
        )
    report.extend(
        [
            "",
            (
                "Initial band counts use the unmodified 1.5-cell shore interval. Displacements also include the global shelf gate. "
                "The new weight is zero at all screened centres, so the marine term contributes zero displacement there under the specified rule."
            ),
            "",
            "## Dry land boundaries at 2000 BP",
            "",
            (
                f"At {large:,} of {count:,} screened dry boundary midpoints, the two limiting values of the former formula differ by over 100 m. "
                f"The largest modelled step is {maximum:,.1f} m near {location[0]:.5f}, {location[1]:.5f}. "
                "Each tested pair has zero marine influence on both sides under the new rule. "
                "These are analytic boundary limits, independent of the spacing of rendered vertices."
            ),
            "",
            "## Checks on the marine field",
            "",
            f"Verified capped distances against direct 11 by 11 searches at {direct:,} probes including longitude seams and pole rows.",
            "",
            f"Marine bytes SHA-256 `{hashlib.sha256(model).hexdigest()}`",
            "",
            "| Control | Cells | Mismatches |",
            "| --- | ---: | ---: |",
        ]
    )
    for name, (cells, errors) in checks.items():
        report.append(f"| {name} | {cells:,} | {errors:,} |")
    report.extend(
        [
            "",
            "## Probe locations at 2000 BP",
            "",
            (
                "The largest absolute modelled change in each search window is shown. "
                "Signed lowering is original height minus legacy result. The 30-second relief value gives local context. Both height grids use ETOPO."
            ),
            "",
            "| Window | Longitude | Latitude | Global ground (m) | Old lowering (m) | 30-second ground (m) |",
            "| --- | ---: | ---: | ---: | ---: | ---: |",
        ]
    )
    for row in samples:
        report.append(
            "| " + " | ".join(str(row[i]) for i in (0, 1, 2, 7, 9, 11)) + " |"
        )
    report.extend(
        [
            "",
            (
                "[Probe values](lake-probes.csv) include signed shore distance, water class and marine weight. "
                "This test does not establish lake levels, prove all shores correct or check the GPU implementation. "
                "Separate image and transect checks are necessary near mixed coastlines and regional boundaries."
            ),
        ]
    )
    (output / "lake-audit.md").write_text("\n".join(report) + "\n", encoding="utf-8")
    print("Report", output / "lake-audit.md")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", required=True, type=Path)
    parser.add_argument("--engineering", type=Path, help="Defaults to Data/engineering")
    parser.add_argument(
        "--report",
        type=Path,
        required=True,
        help="Output directory for the Markdown and CSV",
    )
    parser.add_argument(
        "--weight", type=Path, help="Optional R8_UNORM marine weight dump to compare"
    )
    args = parser.parse_args()
    audit(args)


if __name__ == "__main__":
    main()
