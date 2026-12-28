"""Build the optional, local Terra Antiqua settlement index from Pleiades exports."""

import argparse
import csv
import gzip
import hashlib
import io
import json
import math
import os
import re
import unicodedata
import zipfile
from collections import Counter, defaultdict
from pathlib import Path
from tempfile import NamedTemporaryFile

HEADER = "id\ttitle\taliases\tlon\tlat\tphases\tperiods\tradius_m"
SETTLEMENTS = {"settlement", "fortified-settlement"}
ADMISSIBLE = SETTLEMENTS | {
    "archaeological-site",
    "urban",
    "port",
    "harbor",
    "acropolis",
    "tell",
}
# Reviewed exceptions in the 21 December 2026 snapshot. See settlement-index.md.
WITHHELD = {
    "50273",  # Sisupalgarh: source point conflicts with the published site survey.
    "668575405",  # Reccopolis: its stated foundation in 578 falls outside the timeline.
    "668367",  # Sergilla: the source period starts before its stated foundation.
    "50124",  # Matara: coin hoard at a modern locality.
    "678059",  # Bersabe: names overlap a distinct site in the south.
    "207273",
    "207395",
    "651422974",
    "462435",  # Villa or palace.
    "716520",
    "727130",
    "442716",
    "589817",
    "912934",  # Mixed sanctuary/cave evidence.
    "697643",
    "857032",  # Military sites.
    "678175",
    "109254",
    "138496",
    "413145",
    "423076",
    "874299",  # Stations.
}
# Correspondences with the independent curated records. Do not use title matching
# alone, e.g. there are several distinct places with the name Alexandria.
CURATED = {
    "520985": "Byzantion",
    "77402394": "Istanbul",
    "433032": "Pompeii",
    "330553536": "Chysauster",
    "393480": "Ravenna",
    "727070": "Alexandria",
    "423025": "Rome",
    "432754": "Capua",
    "433143": "Tarracina",
    "786010": "Coptos",
}
TITLE_REJECT = re.compile(
    r"(?i)[?*\[\]]|^(unnamed\b|unidentified\b|unknown\b|place near\b|unlocated\b)"
)
POINT_TYPES = {"representative", "central_point"}


def records(archive, stem):
    with archive.open(f"data/gis/{stem}.csv") as source:
        yield from csv.DictReader(
            io.TextIOWrapper(source, encoding="utf-8-sig", newline="")
        )


def places(path):
    """Stream the daily Pleiades pretty-printed JSON graph, one top-level place at a time."""
    with gzip.open(path, "rt", encoding="utf-8") as f:
        first = f.read(1 << 20)
        start = re.search(r'"@graph"\s*:\s*\[', first)
        if not start:
            raise ValueError("Missing JSON graph header")
        data = first[start.end() :].lstrip()
        pos = 0
        decoder = json.JSONDecoder()
        while True:
            try:
                place, end = decoder.raw_decode(data, pos)
            except json.JSONDecodeError:
                extra = f.read(1 << 20)
                if not extra or len(data) - pos > 32 << 20:
                    raise
                data = data[pos:] + extra
                pos = 0
                continue
            yield place
            if len(data) - end < 32:
                data = data[end:] + f.read(1 << 20)
                end = 0
            sep = re.compile(r"\s*([,\]])\s*").match(data, end)
            if not sep:
                raise ValueError("Expected another Pleiades place")
            pos = sep.end()
            if sep[1] == "]":
                if (data[pos:] + f.read()).strip() != "}":
                    raise ValueError("Unexpected data after graph")
                return


def year(text):
    if re.fullmatch(r"\d+ BC", text):
        return -int(text.split()[0])
    if re.fullmatch(r"AD \d+", text):
        return int(text.split()[1])
    raise ValueError(f"Unknown calendar value {text!r}")


def clean(text):
    text = re.sub(r"[\u200e\u200f\u202a-\u202e\u2066-\u2069\ufeff]", "", text)
    return unicodedata.normalize("NFC", " ".join(text.replace("|", " ").split()))


def lookup_forms(place):
    seen = {clean(place["title"]).casefold()}
    forms = []
    for name in sorted(place["names"], key=lambda n: n["id"]):
        if (
            name["nameType"] not in {"geographic", "associated_modern"}
            or name["associationCertainty"] != "certain"
            or name["transcriptionAccuracy"] != "accurate"
            or name["transcriptionCompleteness"] != "complete"
        ):
            continue
        for text in (name.get("romanized"), name.get("attested")):
            for part in re.split("[,;]", text or ""):
                form = clean(part)
                if (
                    form
                    and form.casefold() not in seen
                    and not TITLE_REJECT.search(form)
                    and not re.search("[<>]", form)
                ):
                    forms.append(form)
                    seen.add(form.casefold())
    return "|".join(forms)


def merged(periods):
    """Keep source gaps. The application has no year zero."""
    result = []
    for a, b in sorted(periods):
        a, b = max(-1000, a), min(500, b)
        if result and a <= (1 if result[-1][1] == -1 else result[-1][1] + 1):
            result[-1] = (result[-1][0], max(b, result[-1][1]))
        else:
            result.append((a, b))
    return result


def ranges(periods):
    return ";".join(f"{a},{b}" for a, b in sorted(periods))


def location_options(place, periods):
    for loc in place["locations"]:
        geometry = loc.get("geometry") or {}
        roles = set(loc["locationType"]) - {""}
        features = set(loc["featureType"]) - {""}
        radius = loc.get("accuracy_value") or 0
        if (
            geometry.get("type") != "Point"
            or not roles
            or not roles <= POINT_TYPES
            or loc["associationCertainty"] != "certain"
            or not 0 < radius <= 100
            or "settlement-modern" in features
            or (features and not features & SETTLEMENTS and features != {"unknown"})
        ):
            continue
        lon, lat = geometry["coordinates"][:2]
        if not (-180 <= lon <= 180 and -90 <= lat <= 90):
            raise ValueError(loc["uri"])
        spans = set()
        for attestation in loc["attestations"]:
            if attestation["confidence"] != "confident":
                continue
            a, b = periods[attestation["timePeriod"]]
            if a < 500 and b > -1000 and a < b and a and b and b < 1700:
                spans.add((a, b))
        if spans:
            yield (radius, loc["uri"], lon, lat, spans)


def select(place, periods, same_as, precise):
    pid = place["id"]
    types = set(place["placeTypes"])
    title = clean(place["title"])
    if pid in CURATED:
        return "curated"
    if pid in WITHHELD:
        return "individual review"
    if pid in same_as:
        return "possible same-as"
    if types - ADMISSIBLE:
        return "mixed or ambiguous type"
    if place["review_state"] != "published" or "(cc-by)" not in place["rights"]:
        return "publication or rights"
    if not title or TITLE_REJECT.search(title):
        return "ambiguous heading"
    options = sorted(location_options(place, periods))
    if not options:
        return "no qualifying dated point"
    radius, uri, lon, lat, spans = options[0]
    if uri not in precise:
        raise ValueError(f"GIS and JSON location mismatch: {uri}")
    # Never transfer dates from a different coordinate to the selected point.
    for _, _, x, y, times in options[1:]:
        if (x, y) == (lon, lat):
            spans.update(times)
        elif (
            math.hypot((x - lon) * math.cos(math.radians(lat)), y - lat) * 111200 > 1000
        ):
            return "divergent coordinates"
    return (
        pid,
        title,
        lookup_forms(place),
        str(lon),
        str(lat),
        ranges(merged(spans)),
        ranges(spans),
        f"{radius:g}",
    )


def build(archive, graph):
    periods = {
        r["key"]: (year(r["lower_bound"]), year(r["upper_bound"]))
        for r in records(archive, "time_periods")
    }
    same = set()
    for row in records(archive, "connections"):
        if row["connection_type"] == "same_as":
            same.update([row["place_id"], row["connects_to"].rsplit("/", 1)[-1]])
    precise = {
        row["uri"]
        for row in records(archive, "location_points")
        if row["location_precision"] == "precise"
        and row["association_certainty"] == "certain"
    }
    points = defaultdict(list)
    reasons = Counter()
    total = 0
    for place in graph:
        total += 1
        if not SETTLEMENTS.intersection(place["placeTypes"]):
            continue
        row = select(place, periods, same, precise)
        if isinstance(row, str):
            reasons[row] += 1
        else:
            points[float(row[3]), float(row[4])].append(row)
    accepted = []
    for rows in points.values():
        if len(rows) == 1:
            accepted.extend(rows)
        else:
            reasons["shared coordinates"] += len(rows)
    print(
        "All places",
        total,
        "settlement candidates",
        sum(reasons.values()) + len(accepted),
    )
    print("Excluded", dict(sorted(reasons.items())))
    print(
        "Accepted",
        len(accepted),
        "discontinuous windows",
        sum(";" in r[5] for r in accepted),
    )
    return sorted(accepted, key=lambda r: int(r[0]))


def save(rows, target):
    for row in rows:
        pid, _, _, _, _, windows, periods, _ = row
        if not pid.isdigit() or pid in CURATED or pid in WITHHELD:
            raise ValueError(f"Invalid index identity {pid}")
        original = [tuple(map(int, p.split(","))) for p in periods.split(";")]
        if ranges(merged(original)) != windows:
            raise ValueError(f"Inconsistent phases for {pid}")
    if not rows or len(rows) != len({r[0] for r in rows}):
        raise ValueError("Missing or duplicate place IDs")
    text = HEADER + "\n" + "".join("\t".join(row) + "\n" for row in rows)
    if [tuple(line.split("\t")) for line in text.splitlines()[1:]] != rows:
        raise ValueError("Invalid TSV fields")
    with NamedTemporaryFile(dir=target.parent, delete=False) as f:
        f.write(text.encode("utf-8"))
    try:
        os.replace(f.name, target)
    except OSError:
        Path(f.name).unlink(missing_ok=True)
        raise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gis", type=Path, help="pleiades_gis_data.zip")
    parser.add_argument(
        "graph", type=Path, help="Same-date pleiades-places-YYYYMMDD.json.gz"
    )
    parser.add_argument("output", type=Path, help="Output settlement-index.tsv")
    args = parser.parse_args()
    if args.output.resolve() in {args.gis.resolve(), args.graph.resolve()}:
        parser.error("The destination must differ from the inputs")
    for path in (args.gis, args.graph):
        with path.open("rb") as f:
            print(path.name, hashlib.file_digest(f, "sha256").hexdigest())
    with zipfile.ZipFile(args.gis) as archive:
        save(build(archive, places(args.graph)), args.output)


if __name__ == "__main__":
    main()
