"""Audit both languages of a full desktop --verify-catalogue export.

Use --baseline with a previous export for a layout-only change. The check
distinguishes reference coordinates formatted by the application from cited
elevations and other measurements. It cannot assess geographic truth.
"""
import argparse
import csv
from pathlib import Path
import re

from check_readings import table


COORDINATES = re.compile(r"\d{1,2}\.\d{3}°[NS]\s{3}\d{1,3}\.\d{3}°[EW]")
SLUG = re.compile(r"(?<![\w-])[a-z]+(?:-[a-z0-9]+)+(?![\w-])")


def rows(folder, name):
    with (folder / name).open(encoding="utf-8-sig", newline="") as stream:
        yield from csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE)


def audit(folder, lang, baseline=None):
    names = table(folder, f"names-{lang}.tsv")
    mapped = {
        key for key, item in names.items()
        if key != "region-725" and (int(item["category"]) < 30 or item["category"] == "40")
    }
    leads, metadata, pairs = set(), set(), set()
    count = links = 0
    for row in rows(folder, f"paragraphs-{lang}.tsv"):
        count += 1
        key, text = row["id"], row["text"].strip()
        if key not in names or not text or text.startswith("·") or text.endswith("·"):
            raise ValueError(f"{lang} missing entry, empty text or orphan separator at {key}")
        if any(slug in names for slug in SLUG.findall(text)):
            raise ValueError(f"{lang} check visible identifier in {key} at {row['paragraph']}")
        number = int(row["paragraph"])
        if number == 2:
            leads.add(key)
        if COORDINATES.search(text):
            if (key in metadata or key not in leads or number <= 2 or row["size"] != "12"
                    or not COORDINATES.match(text) or len(COORDINATES.findall(text)) != 1):
                raise ValueError(f"{lang} repeated or misplaced location at {key}")
            metadata.add(key)
    if leads != names.keys() or metadata != mapped:
        raise ValueError(f"{lang} check leads and locations {sorted(metadata ^ mapped)[:8]}")
    for row in rows(folder, f"links-{lang}.tsv"):
        origin, target = row["id"], row["target"]
        if origin not in names or target not in names or origin == target:
            raise ValueError(f"{lang} invalid jump {origin} to {target}")
        pairs.add((origin, target))
        links += 1
    print(f"{lang} {len(names)} entries, {count} paragraphs, {len(metadata)} locations, "
          f"{len(names) - len(mapped)} reference-only entries, {links} links.")
    if baseline:
        old = table(baseline, f"names-{lang}.tsv")
        previous = {(r["id"], r["target"]) for r in rows(baseline, f"links-{lang}.tsv")}
        missing = previous - pairs
        print(f"{lang} {len(pairs - previous)} new pairs, {len(missing)} lost pairs.")
        if missing or names.keys() != old.keys():
            raise ValueError("Review changed entry inventory or missing directed links")
    return names.keys()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("catalogue", type=Path)
    parser.add_argument("--baseline", type=Path)
    args = parser.parse_args()
    if audit(args.catalogue, "en", args.baseline) != audit(args.catalogue, "zh", args.baseline):
        raise ValueError("Language inventories disagree")
