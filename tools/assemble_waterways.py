"""Assemble the screened channel edition without modifying any source table."""

import argparse
import math
from itertools import pairwise
from pathlib import Path

NETWORK = "river-network.tsv"
IDS = "river-ids.tsv"
OBJECTS = "research-objects.tsv"
OBJECT_HEADER = "id\tcategory\tlon\tlat\ten\tzh\tregion\taliases\tsource"


def require(valid, message):
    if not valid:
        raise ValueError(message)


def table(path, header=None):
    rows = path.read_text(encoding="utf8").splitlines()
    if header:
        require(rows and rows.pop(0) == header, f"Wrong header in {path}")
    columns = len(header.split("\t")) if header else 4
    require(
        all(s and len(s.split("\t")) == columns for s in rows),
        f"Invalid fields in {path}",
    )
    return rows


def parse(row):
    name, rank, path, values = row.split("\t")
    points = path.split()
    widths = list(map(int, values.split()))
    require(
        name and rank in ("0", "1", "2") and len(points) == len(widths) >= 2,
        "Invalid reach",
    )
    require(all(1 <= abs(v) <= 3500 for v in widths), "Invalid reach width")
    return name, rank, points, widths


def fork(host, tip):
    """Insert only a sample on the Volga. Keep the published branch start verbatim."""
    name, rank, points, widths = parse(host)
    require(name == "Volga" and tip not in points, "Unexpected Volga host")
    x, y = map(float, tip.split(","))
    require((x, y) == (48.532258, 46.200950), "Review the changed Volga fork")
    scale = math.cos(math.radians(y))
    nearest = []
    lonlat = [tuple(map(float, p.split(","))) for p in points]
    for i, ((a, b), (c, d)) in enumerate(pairwise(lonlat)):
        dx, dy = (c - a) * scale, d - b
        if dx or dy:
            t = ((x - a) * scale * dx + (y - b) * dy) / (dx * dx + dy * dy)
            if 0 < t < 1:
                nearest.append(
                    (math.hypot((x - a) * scale - t * dx, y - b - t * dy), i, t)
                )
    error, i, t = min(nearest)
    require(error * 111195 < 0.2, "Volga branch does not meet the existing centreline")
    points.insert(i + 1, tip)
    widths.insert(i + 1, -int(abs(widths[i]) * (1 - t) + abs(widths[i + 1]) * t))
    return "\t".join([name, rank, " ".join(points), " ".join(map(str, widths))])


def build(junctions, outlets, caspian, objects, tail_objects, output):
    rows = table(junctions / NETWORK)
    keys = table(junctions / IDS, "id")
    require(len(rows) == len(keys) == 16450, "Use the complete junction stage")
    require(
        keys[908] == "river-68" and keys[6351] == "river-747",
        "Unexpected source ordering",
    )
    (replacement,) = table(caspian / "kura-replacement.tsv")
    require(
        parse(rows[6351])[:2] == parse(replacement)[:2] == ("Kura", "2"),
        "Unexpected Kura host",
    )
    rows[6351] = replacement
    for folder, lines, ids, size in (
        (outlets, "outlet-repairs.tsv", "outlet-ids.tsv", 85),
        (outlets, "lake-outlet-repairs.tsv", "lake-outlet-ids.tsv", 37),
        (caspian, "caspian.tsv", "caspian-ids.tsv", 4),
    ):
        extra = table(folder / lines)
        extra_keys = table(folder / ids, "id")
        require(
            len(extra) == len(extra_keys) == size,
            f"Unpaired or changed rows in {lines}",
        )
        if lines == "caspian.tsv":
            require(
                extra_keys[0] == keys[908] and parse(extra[0])[0] == "Volga",
                "Wrong fork",
            )
            rows[908] = fork(rows[908], parse(extra[0])[2][0])
        rows.extend(extra)
        keys.extend(extra_keys)
    for row in rows:
        parse(row)
    records = table(objects, OBJECT_HEADER)
    new = table(caspian / "caspian-objects.tsv", OBJECT_HEADER)
    require(
        [row.split("\t")[0] for row in new] == keys[-3:],
        "Unexpected Caspian object order",
    )
    records.extend(new)
    if tail_objects:
        records.extend(table(tail_objects, OBJECT_HEADER))
    require(
        len({row.split("\t")[0] for row in records}) == len(records), "Duplicate object"
    )
    output.mkdir(exist_ok=False, parents=True)
    for name, content in (
        (NETWORK, rows),
        (IDS, ["id", *keys]),
        (OBJECTS, [OBJECT_HEADER, *records]),
    ):
        (output / name).write_bytes(("\n".join(content) + "\n").encode("utf8"))
    print(
        f"Built {len(rows)} reaches, {len(keys)} aligned IDs and {len(records)} research objects"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ("junctions", "outlets", "caspian", "objects", "output"):
        parser.add_argument("--" + option, type=Path, required=True)
    parser.add_argument("--tail-objects", type=Path)
    build(**vars(parser.parse_args()))
