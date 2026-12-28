"""Check bilingual opening and target tables exported by --verify-catalogue.

Only structural failures are automatic. A short entry or a different translation
is a prompt for review, never evidence of a geographical error.
"""
import argparse
import csv
from pathlib import Path
import re


def table(folder, filename):
    entries = {}
    with (folder / filename).open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            key = row["id"]
            if not key or key in entries or None in row or None in row.values():
                raise ValueError(f"Missing, duplicate or malformed row {key} in {filename}")
            entries[key] = row
    if not entries:
        raise ValueError(f"No rows in {filename}")
    return entries


def verify(folder):
    openings = [table(folder, f"openings-{lang}.tsv") for lang in ("en", "zh")]
    links = [table(folder, f"targets-{lang}.tsv") for lang in ("en", "zh")]
    keys = openings[0].keys()
    if any(d.keys() != keys for d in openings + links):
        raise ValueError("Language inventories or target tables disagree")
    follow_up = []
    for key in sorted(keys):
        articles = [op[key] for op in openings]
        if articles[0]["category"] != articles[1]["category"]:
            raise ValueError(f"Category mismatch for {key}")
        reasons = []
        for i, row in enumerate(articles):
            intro = row["first_paragraph"].strip()
            if not intro or not row["title"].strip() or re.search(r"\[\[|\]\]|\{\d+\}|\ufffd", intro):
                raise ValueError(f"Missing text or unresolved markup for {key}")
            if intro == row["title"] or intro.startswith(("http", "doi:")):
                reasons.append("Review title or source appearing as lead")
            if i and not re.search(r"[\u3400-\u9fff]", intro):
                reasons.append("Check local-language text")
            targets = set(links[i][key]["targets"].split())
            if key in targets or not targets <= keys or links[i][key]["unlinked_relations"].strip():
                raise ValueError(f"Invalid targets or omitted relationship for {key}")
        if set(links[0][key]["targets"].split()) != set(links[1][key]["targets"].split()):
            reasons.append("Review language-specific links")
        if articles[0]["first_paragraph"].startswith("This region extends around "):
            reasons.append("Sparse regional description")
        if reasons:
            follow_up.append([key, " / ".join(reasons), articles[0]["title"], articles[1]["title"]])
    return len(keys), follow_up


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("catalogue", type=Path)
    args = parser.parse_args()
    count, review = verify(args.catalogue)
    with (args.catalogue / "opening-review.tsv").open("w", encoding="utf-8-sig", newline="") as output:
        writer = csv.writer(output, delimiter="\t", lineterminator="\n")
        writer.writerow(["id", "reason", "english_title", "localized_title"])
        writer.writerows(review)
    print(f"{count} bilingual entries. {len(review)} editorial prompts.")
