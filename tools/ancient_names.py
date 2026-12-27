"""Match historical gazetteer name records to physical objects, without moving them."""

import argparse
import csv
import hashlib
import json
import re
import unicodedata
import xml.etree.ElementTree as ET
from collections import Counter, defaultdict
from pathlib import Path
from zipfile import ZipFile

import pyogrio
import requests
import shapely
from place_names import FILES

HEADER = "object_id original transliteration language context from_year to_year kind source url note"
REV = "630a5de93c4f8ea317330957c7e5925dd21bfa67"
ROOT = f"https://raw.githubusercontent.com/isawnyu/pleiades.datasets/{REV}/data"
FILES_P = {
    "gis/names.csv": "9fc4b0d38342c710902dd2722ac236633235ad712281c2765c47115e722052a4",
    "gis/places.csv": "74f14a7993a9d2406a933117a70c7d8974cb96e313f9d35bd6b4a8334b600583",
    "gis/places_place_types.csv": "72e4cf5edf9cd568918aba45e1b26e61ad96d214f0382a4f2c45c6a7b1bf0ca8",
    "indexes/wikidata.json": "08a8c6993ea21dc47cd2c306d385cbb61cbbd05460c3a7dd84983f93ef0843df",
}
TOPOS = "https://topostext.org/downloads/ToposTextGazetteer.jsonld"
TOPOS_SHA = "6653c0e4ca59f6a31a62824718101e7af471f5537006928da33f0d23190e2012"
LANG = {"", "grc", "la", "hbo", "akk", "cana", "peo", "sa", "xur", "egy", "cop"}
TYPES = {
    "marine": {"water-open", "strait", "bay", "gulf"},
    "river": {"river"},
    "lake": {"lake"},
    "region": {"island", "archipelago", "peninsula", "mountain", "desert", "delta"},
    "point": {"cape", "mountain"},
}
# Independently reviewed explicit modern identifiers in the place description.
# These are place crosswalks only. No historical spellings are supplied here.
REVIEWED = {
    "marine-11": "50178",
    "marine-36": "20618",
    "marine-71": "148089",
    "region-165": "462311",
    "region-235": "59697",
    "region-252": "177544",
    "region-437": "50257",
    "region-445": "216830",
    "region-448": "266046",
    "region-449": "265966",
    "region-535": "472014",
    "region-536": "472063",
    "region-654": "20487",
    "region-671": "59983",
    "region-851": "20429",
    "region-974": "149334673",
    "point-103": "39399",
    "river-19": "727087",
    "river-1064": "138607",
    "river-1069": "109147",
    "river-723": "256010",
    "river-747": "884173",
    "river-892": "236348",
    "river-597": "383708",
    "lake-1": "638897",
    "lake-535": "177555",
}
# Link only specific historic alternate-name records to individually checked
# geographic features. No modern political or populated-place records.
GEO = {
    "351036": ("river-4", "H.STM", "7996037 7996038"),
    "295347": ("lake-1297", "H.LK", "17270947"),
    "1227604": ("region-648", "T.ISL", "8159530"),
    "791630": ("river-25", "H.STM", "488761 8006477 8006478"),
    "57661": ("point-103", "T.CAPE", "7947824"),
    "565888": ("river-231", "H.STM", "328968 328974"),
    "1567570": ("marine-12", "H.SEA", "20381631 20381632 20381633"),
    "235616": ("marine-25", "H.GULF", "1765775"),
    "350155": ("marine-22", "H.SEA", "7947814"),
    "363196": ("marine-301", "H.SEA", "256029 1626820 20365661"),
}


def fetch(cache, url, digest=None, name=None):
    path = cache / (name or url.rsplit("/", 1)[1])
    if not path.exists():
        r = requests.get(url, timeout=(20, 150))
        r.raise_for_status()
        if digest and hashlib.sha256(r.content).hexdigest() != digest:
            raise ValueError(f"Source changed: {url}")
        path.write_bytes(r.content)
    if digest and hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"Check the cached source {path.name}")
    return path


def normal(value):
    s = unicodedata.normalize("NFKD", value).casefold()
    return " ".join(
        re.sub(
            r"\W+", " ", "".join(c for c in s if not unicodedata.combining(c))
        ).split()
    )


def contains(term, text):
    return " " + normal(term) + " " in " " + normal(text) + " "


def table(file, separator=","):
    with file.open(encoding="utf-8-sig", newline="") as f:
        yield from csv.DictReader(f, delimiter=separator)


def geometry(folder, objects):
    result = {}
    for cat in TYPES:
        stem, digest = FILES[cat]
        file = folder / f"ne_10m_{stem}.zip"
        if hashlib.sha256(file.read_bytes()).hexdigest() != digest:
            raise ValueError(f"Unexpected Natural Earth source: {file.name}")
        meta, _, wkb, fields = pyogrio.raw.read(file)
        cols = dict(zip((s.lower() for s in meta["fields"]), fields, strict=True))
        for i, g in enumerate(shapely.from_wkb(wkb)):
            if cat == "river" and cols["featurecla"][i] != "River":
                continue
            oid = f"{cat}-{cols['rivernum'][i] if cat == 'river' else i}"
            if oid not in objects:
                continue
            result[oid] = (g, cols["wikidataid"][i] or "")
    return result


def crosswalk(cache, objects, shapes):
    types = defaultdict(set)
    for r in table(cache / "places_place_types.csv"):
        types[r["place_id"]].add(r["place_type"])
    places = {r["id"]: r for r in table(cache / "places.csv")}
    source = json.loads((cache / "wikidata.json").read_bytes())
    wikis = {k.rsplit("/", 1)[-1]: v for k, v in source.items()}
    matches = defaultdict(list)
    for oid, (shape, qid) in sorted(shapes.items()):
        cat = oid.partition("-")[0]
        english = objects[oid]["en"]
        if oid in REVIEWED:
            pid = REVIEWED[oid]
            if not contains(english, places[pid]["description"]):
                continue
        elif qid in wikis:
            link = wikis[qid]
            ids = {s.rsplit("/", 1)[-1] for s in link["alignments"]}
            if len(ids) != 1:
                continue
            pid = ids.pop()
            if pid not in places:
                continue
            if not contains(
                english, link["citation_detail"] + " " + places[pid]["description"]
            ):
                continue
        else:
            continue
        place = places[pid]
        if not TYPES[cat].intersection(types[pid]) or types[pid].intersection(
            {
                "settlement",
                "settlement-modern",
                "people",
                "province",
                "unlocated",
                "false",
                "canal",
            }
        ):
            continue
        if "?" in place["title"] or not place["bounding_box_wkt"]:
            continue
        # A representative point is often far from a winding river. The
        # bounding geometry can span its independently mapped source and mouth.
        box = shapely.from_wkt(place["bounding_box_wkt"]).envelope
        if shape.distance(box) > (0.06 if cat == "point" else 0.20):
            continue
        matches[pid].append(oid)
    return {pid: ids[0] for pid, ids in matches.items() if len(ids) == 1}


def pleiades(cache, links):
    for r in table(cache / "names.csv"):
        pid = r["place_id"]
        if pid not in links or r["name_type"] != "geographic":
            continue
        if (
            r["association_certainty"],
            r["transcription_accuracy"],
            r["transcription_completeness"],
        ) != ("certain", "accurate", "complete"):
            continue
        lang = r["language_tag"]
        if lang not in LANG:
            continue
        start, end = r["year_after_which"], r["year_before_which"]
        if (start and int(start) > 500) or (end and int(end) < -1000):
            continue
        if not lang and (
            (end and int(end) > 1000)
            or (
                not start
                and not end
                and not r["provenance"].startswith("Barrington Atlas")
            )
        ):
            continue
        original = r["attested_form"].strip()
        forms = dict.fromkeys(r[f"romanized_form_{i}"].strip() for i in range(1, 4))
        latin = " / ".join(f for f in forms if f and f != original)
        if not (original or latin) or any(c in original + latin for c in "?*"):
            continue
        kind = "written" if original else "era" if start or end else "alias"
        note = (
            "Name record bounds. Usage within them is unresolved."
            if start or end
            else "Undated name record."
        )
        if not original:
            note += " Romanization only."
        yield (
            links[pid],
            original,
            latin,
            lang or "und",
            r["provenance"],
            start,
            end,
            kind,
            "Pleiades",
            r["uri"],
            note,
        )


def topostext(file, links, shapes):
    # The published file contains two malformed records. Decode complete
    # individual entries and require the pinned number of parse failures.
    chunks = re.split(
        r'(?m)^    (?=\{"@id": "https://topostext.org/place/)', file.read_text("utf8")
    )
    malformed = 0
    decoder = json.JSONDecoder()
    allowed = {
        "river": "river",
        "island": "region",
        "mountain": "region",
        "sea/strait": "marine",
        "lake": "lake",
        "cape": "point",
    }
    for chunk in chunks[1:]:
        try:
            rec = decoder.raw_decode(chunk)[0]
        except json.JSONDecodeError:
            malformed += 1
            continue
        ids = {
            link["identifier"].rstrip("/").rsplit("/", 1)[1]
            for link in rec.get("links", [])
            if link.get("type") == "closeMatch"
        }
        matches = {links[pid] for pid in ids if pid in links}
        if len(matches) != 1:
            continue
        oid = matches.pop()
        shape, qid = shapes[oid]
        if any(s.startswith("Q") and s != qid for s in ids):
            continue
        kind = rec["types"][0]["sourceLabel"]
        if allowed.get(kind) != oid.split("-")[0] and not (
            oid == "lake-1297" and kind == "sea/strait"
        ):
            continue
        point = shapely.Point(*rec["geometry"]["geometries"][0]["coordinates"])
        if shape.distance(point) > (0.25 if kind == "river" else 0.06):
            continue
        for form in rec["names"]:
            if form.get("lang") not in ("grc", "la") or not form.get("toponym"):
                continue
            yield (
                oid,
                form["toponym"],
                "",
                form["lang"],
                "Ancient-language gazetteer label",
                "",
                "",
                "alias",
                "ToposText",
                rec["@id"],
                "Undated form. The place record's period does not date the spelling.",
            )
    if malformed != 2:
        raise ValueError("Unexpected ToposText record boundaries")


def historic(cache, archive, objects, shapes):
    # Select explicit alternate-name IDs with the historic flag. A language
    # tag or a similar Roman spelling alone is insufficient.
    forms = {}
    wanted = {s.encode("ascii") for _, _, ids in GEO.values() for s in ids.split()}
    with ZipFile(archive) as z, z.open("alternateNamesV2.txt") as source:
        for line in source:
            if line.partition(b"\t")[0] not in wanted:
                continue
            row = line.decode("utf8").rstrip("\r\n").split("\t")
            if len(row) == 10 and row[7] == "1" and not row[8] and not row[9]:
                forms[row[0]] = row
            if len(forms) == len(wanted):
                break
    for gid, (oid, code, ids) in GEO.items():
        if oid not in shapes:
            continue
        url = f"https://sws.geonames.org/{gid}/about.rdf"
        item = ET.parse(fetch(cache, url, name=f"{gid}.rdf")).getroot()
        feature = item.find(".//{*}featureCode")
        if feature is None or not any(
            v.endswith("#" + code) for v in feature.attrib.values()
        ):
            continue
        if not contains(objects[oid]["en"], item.findtext(".//{*}name")):
            continue
        point = shapely.Point(
            float(item.findtext(".//{*}long")), float(item.findtext(".//{*}lat"))
        )
        if shapes[oid][0].distance(point) > (1 if oid == "river-25" else 0.12):
            continue
        variants = {n.text for n in item.findall(".//{*}alternateName")}
        for key in ids.split():
            if key not in forms:
                continue
            _, place, lang, text = forms[key][:4]
            if place == gid and text in variants:
                yield (
                    oid,
                    text,
                    "",
                    lang,
                    f"Historical alternate name {key}",
                    "",
                    "",
                    "alias",
                    "GeoNames",
                    f"https://www.geonames.org/{gid}/",
                    "Historical flag only. No date or evidence of use in the selected year.",
                )


def write(output, records):
    output.parent.mkdir(parents=True, exist_ok=True)
    unique = set()
    report = Counter()
    for row in records:
        row = tuple(" ".join(s.split()) for s in row)
        if (
            len(row) != 11
            or not (row[1] or row[2])
            or not row[9].startswith("https://")
        ):
            raise ValueError("Invalid name record")
        if "0" in row[5:7] or (row[5] and row[6] and int(row[5]) > int(row[6])):
            raise ValueError("Invalid name chronology")
        unique.add(row)
    keys = set()
    lines = [HEADER.replace(" ", "\t")]
    for row in sorted(
        unique,
        key=lambda x: (x[0], x[7] == "alias", not x[1], x[8] != "Pleiades", x[1:]),
    ):
        oid, orig, trans, lang, _, start, end, kind, source = row[:9]
        key = (
            oid,
            unicodedata.normalize("NFC", orig or trans).casefold(),
            lang,
            start,
            end,
        )
        if key in keys:
            continue
        keys.add(key)
        lines.append("\t".join(row))
        report[source, kind] += 1
    if not keys:
        raise ValueError("No matched records")
    output.write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")
    print(
        len(keys), "name records on", len({r[0] for r in keys}), "objects", dict(report)
    )


def run(args):
    csv.field_size_limit(8 << 20)
    cache = args.cache
    cache.mkdir(parents=True, exist_ok=True)
    for path, digest in FILES_P.items():
        fetch(cache, f"{ROOT}/{path}", digest)
    objects = {r["id"]: r for r in table(args.objects, "\t")}
    shapes = geometry(args.natural_earth, objects)
    links = crosswalk(cache, objects, shapes)
    rows = list(pleiades(cache, links))
    rows.extend(topostext(fetch(cache, TOPOS, TOPOS_SHA), links, shapes))
    if args.geonames:
        rows.extend(historic(cache, args.geonames, objects, shapes))
    write(args.output, rows)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("objects", "cache", "natural-earth", "output"):
        parser.add_argument("--" + arg, type=Path, required=True)
    parser.add_argument("--geonames", type=Path, help="Optional alternateNamesV2.zip")
    run(parser.parse_args())
