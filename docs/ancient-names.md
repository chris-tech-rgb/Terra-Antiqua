# Historical geographic name records

[ancient_names.py](../tools/ancient_names.py) attaches sourced forms to mapped physical features in `objects.tsv`. A link identifies a gazetteer record for a natural feature. Ancient authors could give one name to multiple rivers, use different names for reaches, or understand a sea differently from its modern mapped extent. The links cannot establish the exact ancient geometry, what residents called a feature, which form was most common, or which name was in use in a particular year.

## Sources and scope

| Source | Retained records in the reference build | Basis |
| --- | ---: | --- |
| [Pleiades contributors](https://pleiades.stoa.org/downloads) | 439 | 179 with an attested form, 208 dated records with only romanization, 52 undated records with only romanization |
| [ToposText](https://topostext.org/TT-downloads) | 54 | Greek and Latin labels, undated |
| [GeoNames](https://www.geonames.org/export/) | 18 | Selected aliases explicitly flagged historical, undated |

Together these give 511 rows linked to 188 objects. Coverage is particularly strong around the Mediterranean and western Asia. Many features elsewhere have no matches. This is a filtered extract and crosswalk, with the original record URL in each row. The [Pleiades Dead Sea name record](https://pleiades.stoa.org/places/697709/asphaltitis-limne), [ToposText entry for the same water body](https://topostext.org/place/315355WAsp) and [GeoNames entry](https://www.geonames.org/295347/) illustrate the differences between the three evidence types.

### Pleiades

The script pins [the source revision](https://github.com/isawnyu/pleiades.datasets/tree/630a5de93c4f8ea317330957c7e5925dd21bfa67) and verifies hashes for the place table, place types, name table and Wikidata index. Copyright belongs to the individual contributors. Preserve attribution to Pleiades, the record URLs and [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/) when reusing the extract.

A shared Wikidata identifier must have a unique Pleiades alignment. The current English feature name must also occur as a complete sequence of words in the citation or description after case, accent and punctuation normalization. A separate list contains 26 individually reviewed identifier pairs. Those require the explicit English name in the description. The same physical-type and spatial checks apply to both paths.

Compatible types include natural seas, bays, straits, rivers, lakes, islands, peninsulas, mountains, capes, deltas and deserts. The filter excludes settlements, peoples, provinces, canals, unlocated or false places, and titles with question marks. The Pleiades geographic bounds must intersect or lie within 0.06 degrees of the Natural Earth feature for points, or 0.20 degrees for the other categories. This is a coarse sanity check after identification. A bounding box alone cannot assign a name to a feature. Ambiguous links to multiple local objects are discarded.

Only geographical names marked certain, accurate and complete are considered. The importer rejects question marks and starred reconstructions. It retains selected ancient language codes and some records without language tags, shown as `und`. An undated untagged entry must have Barrington Atlas provenance. Tagged ancient forms may have very broad record periods. A dated name must overlap 1000 BCE to 500 CE. Its complete source limits from `year_after_which` and `year_before_which` survive the selection, including limits outside the display range. The time bounds refer to the **name record**. Neither the age of a parent place nor a new date deduced from spelling is used.

### Additional aliases

[ToposText's November 2023 gazetteer](https://topostext.org/downloads/ToposTextGazetteer.jsonld) is provided as linked open data with attribution to ToposText under its [download terms](https://topostext.org/TT-downloads). Only individual labels and source links are extracted. The pinned file has two malformed entries, which are skipped during strict per-record JSON decoding. The importer checks the number skipped. Each candidate requires an accepted Pleiades alignment, compatible feature type, no conflicting Wikidata link and a nearby representative point within 0.25 degrees of a river or 0.06 degrees of another feature. The Dead Sea is explicitly allowed to be classified as a sea in ToposText and a lake in the terrain objects. The place period does not date a label.

The optional [GeoNames alternate names archive](https://download.geonames.org/export/dump/alternateNamesV2.zip) is licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) according to the [data dictionary](https://download.geonames.org/export/dump/readme.txt). The importer checks individually reviewed alternate name IDs for the historic flag and blank dates. It requires the same form, expected feature code and matching English name in the feature's RDF entry. The spatial check is 0.12 degrees, with a one-degree exception for the Danube outlet where branches spread across the delta. A historical flag carries no specific evidence of classical usage. Keep these forms undated.

## Layout and reproduction

The UTF-8 file has a header and eleven tab-separated columns.

| Columns | Meaning |
| --- | --- |
| `object_id` | Physical feature key in the input object index |
| `original`, `transliteration` | Supplied form and distinct romanizations, where available. Several romanizations share a field separated by a slash. Missing forms stay empty. |
| `language`, `context` | Source language tag or unknown, with provenance or a short description |
| `from_year`, `to_year` | Source limits with negative years for BCE, positive years for CE and no year zero. Empty fields mean unknown. |
| `kind` | `written` for a Pleiades attested form, `era` for a dated romanization alone, `alias` for other labels |
| `source`, `url`, `note` | Source, individual entry link and interpretive limitation |

The importer normalizes whitespace and removes duplicates by object, case-folded Unicode spelling, language and date limits. It retains separate forms with distinct periods. No spelling is generated by translation or back-transliteration.

Use Python 3.11 or newer, an existing physical object index, and the five [Natural Earth 1:10 million physical archives](place-names.md) for marine labels, regional points, regional polygons, lakes and rivers. Natural Earth provides its data in the [public domain](https://www.naturalearthdata.com/about/terms-of-use/). The code checks the input versions against the hashes in `place_names.py`. Local object keys use zero-based records for the polygon and point layers and Natural Earth's river numbers for natural river axes.

```sh
python -m pip install numpy pyogrio requests "shapely>=2"
python tools/ancient_names.py --objects ../Pack/objects.tsv --natural-earth ../TerraCache/names --cache ../TerraCache/ancient --geonames ../TerraCache/ancient/alternateNamesV2.zip --output ../Pack/attestations.tsv
```

Supply the GeoNames archive separately or omit `--geonames` to skip that source. Its distribution updates frequently. The reference archive SHA-256 is `7b41ecd967a0d46a5edd69c6e45e8c90e75f2fdd1f71b44b06ae035f67a78daf`. Preserve the matching cached RDF records for exact repeat builds. The importer downloads its pinned Pleiades and ToposText inputs into the cache and rejects changes. The multilingual output and input archives remain outside the source tree.
