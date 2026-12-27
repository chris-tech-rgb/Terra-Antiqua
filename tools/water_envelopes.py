"""Create reproducible scenarios, not inferred dates of shoreline events."""

import argparse
from pathlib import Path

import numpy as np
from basin_stages import terrain
from scipy.ndimage import binary_dilation, gaussian_filter, label


def fill(bed, level, seed, filename, root, halo=12):
    b = np.asarray(bed)
    components, _ = label((b > -3200) & (b <= level))
    assert components[seed], "Dry seed"
    wet = components == components[seed]
    assert not wet[[0, -1]].any() and not wet[:, [0, -1]].any()
    keep = binary_dilation(wet, iterations=halo)
    z = np.where(
        keep & (b > -3200), np.where(wet, b, np.maximum(level + 0.3, b)), -3276.8
    )
    np.rint(z * 10).astype("<i2").tofile(root / filename)
    print(filename, wet.sum(), "connected cells")
    return wet


def build(data, root):
    base = root / "basins.tsv"
    rows = base.read_text("utf8").splitlines()
    rows = [r for r in rows if r.split("\t")[0] not in ("lop", "caspian", "bodele")]
    modes = ["id\tfrom\tto\tmode\tfeature\tsource\turl"]

    def add(key, a, b, h, box, filename, mode, feature, source, doi):
        rows.append("\t".join(map(str, [key, a, b, h, *box, filename])))
        modes.append(
            "\t".join(
                map(str, [key, a, b, mode, feature, source, "https://doi.org/" + doi])
            )
        )

    bed = np.fromfile(root / "lop.i16", "<i2").reshape(1260, 1800) / 10.0
    box = (88, 38.5, 93, 42, 1800, 1260)
    core = (648, 882)
    # Sensitivity slices within the reconstructed floor, never published gauges.
    for h, name in [(787.5, "inner"), (789.5, "wider")]:
        fill(bed, h, core, "lop-" + name + ".i16", root)
    for a, b, h, n, mode in [
        (-1000, -451, 787.5, "lop-inner", "possible"),
        (-450, -203, 789.5, "lop-wider", "possible"),
        (-202, 149, 790.5, "lop", "model"),
        (150, 359, 790.5, "lop", "possible"),
        (360, 470, "exposed", "lop", "exposure"),
        (471, 500, "exposed", "lop", "unknown"),
    ]:
        ref = (
            ("Liu et al. (2016), YKD0301", "10.1016/j.quascirev.2016.07.016")
            if b < -202
            else (
                ("Mischke et al. (2017), figure 2", "10.1038/srep43102")
                if a == 150
                else ("Shao et al. (2022), table 1", "10.1016/j.ejrh.2022.101002")
            )
        )
        add("lop", a, b, h, box, n + ".i16", mode, "basin-lop", *ref)
    # Late shells constrain persistence somewhere in the basin without
    # dating an unbroken lake. Show the low connected floor as a possibility.
    b = np.fromfile(root / "bodele.i16", "<i2").reshape(1800, 2520) / 10.0
    seed = np.unravel_index(np.argmin(np.where(b > -3000, b, np.inf)), b.shape)
    lower = float(np.round(np.percentile(b[(b > -3000) & (b <= 185)], 25), 1))
    fill(b, lower, seed, "bodele-floor.i16", root)
    for a, e, h, n, mode in [
        (-1000, -551, "exposed", "bodele", "unknown"),
        (-550, -350, 185, "bodele", "model"),
        (-349, 500, lower, "bodele-floor", "possible"),
    ]:
        add(
            "bodele",
            a,
            e,
            h,
            (15, 15, 22, 20, 2520, 1800),
            n + ".i16",
            mode,
            "basin-bodele",
            "Armitage et al. (2015), CH62 and SUERC-18366",
            "10.1073/pnas.1417655112",
        )
    # The Northern Caspian shelf is shallow. Do not use global RSL or
    # the natural-lake polygons to determine this highstand. Bed and low
    # floodplain both come from the same relief grid, with an explicit seed.
    grid = np.vstack([terrain(data, 45, y)[:, :1440] for y in (60, 45)])[1200:3000]
    z = gaussian_filter(grid, 0.55)
    sea = fill(z, -22.5, (960, 720), "caspian.i16", root, 8)
    for x, y in [
        (47.55576, 45.76606),
        (48.62695, 46.08727),
        (51.72422, 46.94387),
        (49.3668, 39.35095),
        (49.9502, 37.44606),
    ]:
        print(x, y, sea[int((50 - y) * 120), int((x - 45) * 120)])
    add(
        "caspian",
        -50,
        50,
        -22.5,
        (45, 35, 57, 50, 1440, 1800),
        "caspian.i16",
        "highstand",
        "marine-19",
        "Leroy et al. (2022), section 3.1.1",
        "10.1016/j.geomorph.2022.108136",
    )
    # Intervening falls are too poorly resolved for an annual lake level.
    # Use a labelled sensitivity contour and a separate shallow margin.
    # Disallow disconnected salt depressions at the same elevation.
    fill(z, -27.5, (960, 720), "caspian-context.i16", root, 10)
    for a, b in [(-1000, -51), (51, 500)]:
        add(
            "caspian",
            a,
            b,
            -27.5,
            (45, 35, 57, 50, 1440, 1800),
            "caspian-context.i16",
            "reference",
            "marine-19",
            "Sensitivity contour, see limits in Leroy et al. (2022)",
            "10.1016/j.geomorph.2022.108136",
        )
    base.write_text("\n".join(rows) + "\n", encoding="utf8", newline="\n")
    (root / "surface-modes.tsv").write_text(
        "\n".join(modes) + "\n", encoding="utf8", newline="\n"
    )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("data", type=Path)
    p.add_argument("staging", type=Path)
    a = p.parse_args()
    build(a.data, a.staging)
