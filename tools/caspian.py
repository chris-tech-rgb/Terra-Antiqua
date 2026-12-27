"""Generate Caspian corridor candidates and an independent shore audit."""

import argparse
import csv
import hashlib
import math
from pathlib import Path
from zipfile import ZipFile

import numpy as np
import shapely as sh
from channel_samples import SHA as MASK_SHA
from channel_scales import SHA256 as SUMMARY_SHA
from estuary_contacts import cell
from lake_contacts import Masks
from pyogrio.raw import read
from rasterio.io import MemoryFile
from rasterio.warp import transform
from scipy.ndimage import distance_transform_edt, label, map_coordinates
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import dijkstra
from shapely.ops import substring

EUROPE_SHA = "c730ccb4cbe21c1f03d006de4032a0dc69ade342de941d10aa1facab59019dbf"
BBOX = 45, 36, 57, 49
# Existing, 1-based, receiver-facing end. Do not infer flow from line order.
SOURCE_ROWS = {
    906: (
        "Volga",
        68,
        -1,
        "Western route beyond the original end follows the navigation cut.",
    ),
    909: ("Volga", 68, 0, "An alternative delta corridor leaves this axis upstream."),
    3968: ("Ural", 111, -1, "Southwestern routes cross GRWL canal pixels."),
    4595: ("Atrek", 490, -1, "Reference connection only. Discharge is variable."),
    6352: ("Kura", 747, 0, "Late modern lobe. Compare a separate clipped replacement."),
    7932: ("Sefid Rud", 1146, 0, "Existing endpoint is on the coastal shelf."),
}
REGIONAL = {
    202: (403166, "Terek", 1, "Northern branch. No breakout across the peninsula."),
    331: (404609, "Samur", 2, "Use mapped outlet. No seaward extension."),
    603: (407266, "Sulak", 2, "Lower reach to the bay. No modern direct sea outlet."),
}


def checked(path, expected):
    with path.open("rb") as f:
        if hashlib.file_digest(f, "sha256").hexdigest() != expected:
            raise ValueError(f"Unexpected product: {path.name}")
    return path


def point_index(p, scale):
    x, y = p
    if not (45 <= x < 57 and 36 < y <= 49):
        raise ValueError(f"Outside audit window: {p}")
    return int((49 - y) * scale), int((x - 45) * scale)


def inside(p):
    x, y = p
    return 45 <= x < 57 and 36 < y <= 49


def connected(mask):
    tags = label(mask)[0]
    k = tags[point_index((51, 42), mask.shape[1] // 12)]
    if k == 0:
        raise ValueError("Missing Caspian seed")
    return tags == k


def heights(data, pack, scale):
    grids = []
    for top in (60, 45):
        name = f"relief/{3600 // scale}_45_{top}.i16"
        z = np.memmap(data / name, "<i2", "c", shape=(15 * scale, 15 * scale))
        edit = pack / (name + ".edit")
        if edit.is_file():
            indices, values = np.fromfile(edit, "<u4").reshape(-1, 2).T
            z.ravel()[indices] = values.astype("<i2")
        grids.append(z)
    return np.concatenate(grids)[11 * scale : 24 * scale, : 12 * scale] * 0.5


class Shores:
    """Separate paired reference masks and terrain-only sensitivity tests."""

    def __init__(self, data, pack):
        self.masks = Masks(data, pack)
        self.z30 = heights(data, pack, 120)
        self.z15 = heights(data, pack, 240)
        far = self.masks.shore[41 * 40 : 54 * 40, 225 * 40 : 237 * 40] < 0
        near = (
            np.block(
                [
                    [self.masks.margins.tile(j * 360 + i) for i in range(225, 237)]
                    for j in range(41, 54)
                ]
            )
            < 0
        )
        self.core_far = connected(far)
        self.core_near = connected(near)
        self.low = connected(self.z15 <= -28)
        self.base = connected(
            (self.z30 <= -27.5) | np.repeat(np.repeat(far, 3, axis=0), 3, axis=1)
        )
        self.high = connected((self.z30 <= -22.5) | self.base)
        # Regional pre-screen only. Approximate easting scale at mid latitude.
        self.distance = distance_transform_edt(
            ~self.base, sampling=(111 / 120, 82 / 120)
        )

    def audit(self, p):
        a, b, c = [point_index(p, res) for res in (40, 120, 240)]
        f, n = self.masks.sample(p)
        return [
            f"{p[0]:.6f}",
            f"{p[1]:.6f}",
            round(f, 3),
            round(n, 3),
            int(self.core_far[a]),
            int(self.core_near[c]),
            self.z15[c],
            self.z30[b],
            int(self.low[c]),
            int(self.base[b]),
            int(self.high[b]),
            round(self.distance[b], 2),
        ]

    def check_source(self, g):
        for p in sh.segmentize(g, 0.0005).coords:
            if self.masks.wet[cell(*p)] in (3, 5):
                raise ValueError("Candidate crosses a screened impoundment")


def projected_route(mask, start, end):
    """Least-cost medial path entirely within the observed delta channel class."""
    y, x = np.minimum(start, end) - 56
    ymax, xmax = np.maximum(start, end) + 57
    water = mask[y:ymax, x:xmax] == 126
    water[[0, -1], :] = False
    water[:, [0, -1]] = False
    ii, jj = np.nonzero(water)
    index = np.full(water.shape, -1, dtype=int)
    index[ii, jj] = np.arange(len(ii))
    s, t = [index[a - y, b - x] for a, b in (start, end)]
    if s < 0 or t < 0:
        raise ValueError("An original Volga gate is not on mapped delta water")
    weight = 0.15 + 0.9 / distance_transform_edt(water)[water]
    u, v, w = [], [], []
    for dy, dx in ((0, 1), (1, 0), (1, 1), (1, -1)):
        neighbour = index[ii + dy, jj + dx]
        # Both side cells must be wet. This excludes ambiguous corner joins.
        valid = (neighbour >= 0) & water[ii + dy, jj] & water[ii, jj + dx]
        u.append(index[ii[valid], jj[valid]])
        v.append(neighbour[valid])
        w.append((weight[u[-1]] + weight[v[-1]]) * math.hypot(dx, dy))
    graph = csr_matrix(
        (np.concatenate(w), (np.concatenate(u), np.concatenate(v))),
        shape=(len(ii), len(ii)),
    )
    dist, prev = dijkstra(graph, indices=s, directed=False, return_predecessors=True)
    if not np.isfinite(dist[t]):
        raise ValueError("No uninterrupted Volga corridor")
    path = [t]
    while path[-1] != s:
        path.append(prev[path[-1]])
    return ii[path[::-1]] + y, jj[path[::-1]] + x


def volga(grwl, axis, shores):
    summary = checked(grwl / "GRWL_summaryStats_V01.02.zip", SUMMARY_SHA)
    mask = checked(grwl / "GRWL_mask_V01.01.zip", MASK_SHA)
    meta, fids, wkb, fields = read(summary, bbox=BBOX, return_fids=True)
    flag = dict(zip(fids, dict(zip(meta["fields"], fields))["lakeFlag"]))
    lines = dict(zip(fids, sh.from_wkb(wkb)))
    # Anchor in two published reaches. Stop at the bend before the long
    # straight section. Never search the mask for a convenient coastal pixel.
    if flag[16510] != 2 or flag[16497] != 2:
        raise ValueError("Unrecognized GRWL gate type")
    gates = np.array([lines[16510].coords[0], lines[16497].coords[-4]])
    with (
        ZipFile(mask) as z,
        MemoryFile(z.read("GRWL_mask_V01.01/NL39.tif")) as f,
        f.open() as tile,
    ):
        if tile.crs.to_epsg() != 32639 or tile.res != (30, 30):
            raise ValueError("Unexpected GRWL projection")
        t = tile.transform
        xy = np.column_stack(transform("EPSG:4326", tile.crs, *gates.T))
        nodes = [tile.index(x, y) for x, y in xy]
        values = tile.read(1)
        i, j = projected_route(values, *nodes)
        # Remove redundant collinear cell centres only. Do not smooth across banks.
        step = np.column_stack((np.diff(i), np.diff(j)))
        keep = np.r_[True, np.any(np.diff(step, axis=0) != 0, axis=1), True]
        ll = np.column_stack(
            transform(
                tile.crs,
                "EPSG:4326",
                t.c + 30 * (j[keep] + 0.5),
                t.f - 30 * (i[keep] + 0.5),
            )
        )
        line = sh.LineString(ll)
        junction = sh.intersection(line, axis)
        if junction.geom_type != "Point" or junction.is_empty:
            raise ValueError("Expected one physical crossing with the parent axis")
        branch = substring(line, line.project(junction), line.length)
        if not branch.is_simple or len(branch.coords) < 2:
            raise ValueError("Invalid Volga trace")
        # Independently re-probe the serialized path after coordinate rounding.
        rounded = sh.LineString(np.round(branch.coords, 6))
        sample = np.asarray(sh.segmentize(rounded, 0.00005).coords)
        x, y = np.array(transform("EPSG:4326", tile.crs, *sample.T))
        hits = values[((t.f - y) / 30).astype(int), ((x - t.c) / 30).astype(int)]
        if not np.all(hits == 126):
            raise ValueError("Rounded Volga centreline left the observed delta water")
    q = rounded.coords[-1]
    if not (
        shores.low[point_index(q, 240)]
        and shores.base[point_index(q, 120)]
        and shores.core_near[point_index(q, 240)]
    ):
        raise ValueError("Unconfirmed lower Volga receiving water")
    return rounded, len(i), len(hits), lines


def format_row(name, rank, g):
    coords = " ".join(f"{x:.6f},{y:.6f}" for x, y in g.coords)
    width = (-115, -63, -34)[rank]
    return [name, rank, coords, " ".join([str(width)] * len(g.coords))]


def write(path, rows):
    with path.open("w", encoding="utf-8", newline="") as f:
        csv.writer(f, delimiter="\t", lineterminator="\n").writerows(rows)


def shape(tokens):
    return sh.LineString(
        np.fromstring(tokens.replace(",", " "), sep=" ").reshape(-1, 2)
    )


def surface_check(root, audit, output):
    """Probe actual water_envelopes grids independently of raw DEM tests."""
    result = [
        [
            "grid",
            "level_m",
            "status",
            "feature",
            "name",
            "lon",
            "lat",
            "bed_cell_m",
            "bed_interpolated_m",
            "wet",
            "approx_gap_km",
        ]
    ]
    for filename, level in (("caspian-context.i16", -27.5), ("caspian.i16", -22.5)):
        bed = np.fromfile(root / filename, "<i2").reshape(1800, 1440) / 10
        valid = bed > -3200
        tags = label(valid & (bed <= level))[0]
        k = int(tags[960, 720])
        if not k or tags.max() != 1:
            raise ValueError("Unexpected disconnected Caspian surface")
        distance = distance_transform_edt(tags != k, sampling=(111 / 120, 82 / 120))
        weights = valid.astype(float)
        z = np.where(valid, bed, 0)
        for r in audit[1:]:
            if r[3] not in ("existing", "replacement", "added"):
                continue
            x, y = map(float, r[4:6])
            u, v = (x - 45) * 120, (50 - y) * 120
            j, i = int(v), int(u)
            pos = ([v - 0.5], [u - 0.5])
            weight = map_coordinates(weights, pos, order=1)[0]
            sample = map_coordinates(z, pos, order=1)[0] / weight if weight else None
            wet = int(sample is not None and sample <= level and tags[j, i] == k)
            result.append(
                [
                    filename,
                    level,
                    r[3],
                    r[1],
                    r[2],
                    r[4],
                    r[5],
                    bed[j, i] if valid[j, i] else "",
                    round(sample, 3) if sample is not None else "",
                    wet,
                    round(distance[j, i], 2),
                ]
            )
    write(output / "surface-audit.tsv", result)


def run(args):
    shores = Shores(args.data, args.pack)
    network = args.network or args.pack
    rows = (network / "river-network.tsv").read_text("ascii").splitlines()
    ids = (network / "river-ids.tsv").read_text("ascii").splitlines()
    if len(ids) != len(rows) + 1 or ids[0] != "id":
        raise ValueError("Misaligned input network and river IDs")
    audit = [
        [
            "input",
            "feature",
            "name",
            "status",
            "lon",
            "lat",
            "far",
            "near",
            "far4",
            "near4",
            "m15",
            "m30",
            "connected15_m28",
            "reference30_m27_5",
            "high30_m22_5",
            "approx_gap_km",
            "reason",
        ]
    ]
    # Enumerate both ends of every input row, including unnamed streams.
    # Reject changed networks until new or missing outlets have been reviewed.
    detected = set()
    for i, row in enumerate(rows, 1):
        coords = row.split("\t")[2].split()
        for end in (0, -1):
            p = tuple(map(float, coords[end].split(",")))
            if inside(p) and shores.distance[point_index(p, 120)] <= 40:
                detected.add((i, end))
    expected = {(i, feature[2]) for i, feature in SOURCE_ROWS.items()}
    if detected != expected:
        raise ValueError(f"Recheck outlet candidates: {sorted(detected ^ expected)}")
    print(f"Screened {2 * len(rows)} network ends, {len(detected)} close to the basin.")
    for i, (name, number, end, reason) in SOURCE_ROWS.items():
        fields = rows[i - 1].split("\t")
        if ids[i] != f"river-{number}" or fields[0] != name:
            raise ValueError(f"Changed river row {i}")
        p = shape(fields[2]).coords[end]
        audit.append(["network", i, name, "existing", *shores.audit(p), reason])
    additions = []
    keys = [["id"]]
    names = [
        ["id", "category", "lon", "lat", "en", "zh", "region", "aliases", "source"]
    ]
    branch, ncells, ntest, summary = volga(
        args.grwl, shape(rows[908].split("\t")[2]), shores
    )
    shores.check_source(branch)
    additions.append(format_row("Volga", 1, branch))
    keys.append(["river-68"])
    audit.append(
        [
            "GRWL",
            16497,
            "Volga",
            "added",
            *shores.audit(branch.coords[-1]),
            "Single generalized distributary proxy from an existing delta fork.",
        ]
    )
    for i, name, reason in [
        (16402, "Volga", "Navigation cut on the western route."),
        (16495, "Volga", "Overlaps the Staro-Igolkinsky fish passage."),
        (16519, "Volga", "Straight seaward tail in a fish-channel district."),
        (16483, "Ural", "Canal-class lower route."),
        (16455, "Ural", "Canal-class route."),
        (14842, "Terek", "Engineered outlet through peninsula."),
        (13722, "Kura", "Modern lobe developed after 1793."),
    ]:
        g = summary[i]
        p = min(
            [g.coords[0], g.coords[-1]],
            key=lambda p: shores.distance[point_index(p, 120)],
        )
        audit.append(["GRWL", i, name, "excluded", *shores.audit(p), reason])
    # Replace one existing network row separately, retaining its upstream data.
    kura = rows[6351].split("\t")
    for col in (2, 3):
        kura[col] = " ".join(kura[col].split()[6:])
    q = shape(kura[2]).coords[0]
    if q != (49.08115, 39.44453) or not shores.base[point_index(q, 120)]:
        raise ValueError("Kura clipping vertex no longer lies in the reference basin")
    audit.append(
        [
            "network",
            6352,
            "Kura",
            "replacement",
            *shores.audit(q),
            "Omit six seaward vertices. This is a display cutoff, not a dated shoreline.",
        ]
    )
    meta, features, wkb, values = read(
        checked(args.europe, EUROPE_SHA), bbox=BBOX, return_fids=True
    )
    cols = dict(zip(meta["fields"], values))
    for k, (fid, g) in enumerate(zip(features, sh.from_wkb(wkb), strict=True)):
        if cols["featurecla"][k] != "River":
            continue
        for part in sh.get_parts(sh.line_merge(g)):
            for end in (0, -1):
                p = part.coords[end]
                if not inside(p) or shores.distance[point_index(p, 120)] > 40:
                    continue
                name = cols["name"][k] or ""
                status = "not_selected"
                reason = (
                    "Regional endpoint only. No independently selected natural outlet."
                )
                if fid == 621:
                    reason = "Unnamed Araxes-side course lacks secure ancient identification."
                if fid == 142:
                    reason = "Seasonally discontinuous Zhem. No forced link."
                if fid in REGIONAL:
                    number, expected, rank, reason = REGIONAL[fid]
                    if not (
                        end == -1 and name == expected and cols["rivernum"][k] == number
                    ):
                        raise ValueError("Unexpected regional river geometry")
                    shores.check_source(part)
                    status = "added"
                    key = f"river-{number}"
                    keys.append([key])
                    additions.append(format_row(name, rank, part))
                    q = part.interpolate(0.5, normalized=True)
                    names.append(
                        [
                            key,
                            3,
                            f"{q.x:.7f}",
                            f"{q.y:.7f}",
                            name,
                            cols["name_zh"][k] or name,
                            "",
                            "",
                            "NE-R",
                        ]
                    )
                audit.append(
                    ["NE Europe", int(fid), name, status, *shores.audit(p), reason]
                )
    if len(additions) != 4 or len({row[0] for row in keys}) != 5:
        raise ValueError("Missing or duplicate regional axis")
    for row in additions + [kura]:
        if len(row[2].split()) != len(row[3].split()):
            raise ValueError("Width mismatch")
    args.output.mkdir(parents=True, exist_ok=True)
    write(args.output / "caspian.tsv", additions)
    write(args.output / "caspian-ids.tsv", keys)
    write(args.output / "caspian-objects.tsv", names)
    write(args.output / "kura-replacement.tsv", [kura])
    write(args.output / "audit.tsv", audit)
    if args.surfaces is not None:
        surface_check(args.surfaces, audit, args.output)
    print(
        f"{len(additions)} candidate axes and one replacement. {len(audit) - 1} audit records."
    )
    print(
        f"Volga: {ncells} observed channel cells before clipping, {ntest} wet verification samples after clipping."
    )
    print(f"Junction {branch.coords[0]}, exit {branch.coords[-1]}.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("data", "pack", "grwl", "europe", "output"):
        parser.add_argument("--" + key, type=Path, required=True)
    parser.add_argument(
        "--network",
        type=Path,
        help="Source network before any Caspian changes. Defaults to --pack.",
    )
    parser.add_argument(
        "--surfaces",
        type=Path,
        help="Optional folder containing water_envelopes output.",
    )
    run(parser.parse_args())
