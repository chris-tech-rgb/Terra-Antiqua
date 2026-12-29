# Settlement index

The optional local index supplies 4,438 source records from the [Pleiades gazetteer](https://pleiades.stoa.org/). It is strongest in Europe, North Africa and western Asia, with additional locations in central and southern Asia. A point means that Pleiades associates this site with a period covering the selected year. It cannot establish continuous occupation, the name in a given year, the size of a town or its population. A gap leaves the question open.

The separate curated settlements keep their own evidence, names and phases. A Pleiades ID identifies one source place even where multiple places have the same title. Titles and alternate forms serve search and identification in the library. They can include modern survey localities. Keep stable identifiers internal. Only attested names belong on the globe. Show a symbol and use a generic site description on selection where an ancient name is not established.

## Sources and reproduction

Credit the Pleiades creators and contributors, Ancient World Mapping Center and Institute for the Study of the Ancient World. The index is an adapted, filtered extract of records licensed under [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). A place's canonical URL is `https://pleiades.stoa.org/places/{id}`. Its location, name and source records identify individual contributors, associated evidence, and coordinate providers. A modern map or survey may be the positional reference for an ancient feature.

Use Python 3.11 or later and the standard library. Supply both the [GIS ZIP](https://atlantides.org/downloads/pleiades/gis/) and the matching [full published JSON graph](https://atlantides.org/downloads/pleiades/json/). The [download guide](https://pleiades.stoa.org/downloads) explains the daily rolling snapshots and [numbered archives](https://doi.org/10.5281/zenodo.1193921). Keep the exact input files locally for reproducibility. The script never fetches or publishes them.

```text
python tools/build_settlement_index.py pleiades_gis_data.zip pleiades-places-20261221.json.gz settlement-index.tsv
```

Run in staging before installation. Review the exception IDs, current curated sites and exclusion counts with every update. Compare old and new IDs, period ranges, coordinates, and reading links. Keep the previous file for rollback.

21 December 2026 snapshot, SHA-256

| File | Digest |
|---|---|
| GIS ZIP | `308f553b80493e694ffd35e6f38a7c5bcfa7a8d5457a2de91a39edc4b1f14d50` |
| Full JSON GZIP | `898d6af6490ddc51095111b0f60ae2aec9bb6c1700960349671f1f4de55ce35d` |
| Generated UTF-8 TSV | `a80659734fbf378fd3ceb0f629b8da4f0da424eba89b15b6b0d87d565bbc2364` |

## Selection and chronology

- Require a published `settlement` or `fortified-settlement` place. The allowlist of compatible additional types is in the script. Exclude ambiguous headings, incompatible features, associated modern locations, mixed modern settlement types, known curated matches, and both sides of possible `same_as` relationships.
- Require a source point identified as representative or central, with a certain place association and a positive nominal horizontal accuracy radius up to 100 m. Check the selected location URI against precise points in the GIS table. A point with unspecified feature type can qualify through the parent settlement and its representative role. The radius is the source's coordinate metadata. A small radius cannot resolve a disputed identification or delimit an ancient settlement.
- For alternative qualifying points, prefer the smallest nominal radius, breaking ties by source URI. Withhold positions differing from the chosen point by over about 1 km. This screening rule avoids merging conflicting positions. Only combine periods at the exact same point. Exclude collisions of identical coordinates across accepted places.
- Resolve each location's own `confident` time-period assertions from JSON against `time_periods.csv`. The outer bounds in GIS alone would bridge some gaps. Leave out inferred and weaker assertions, missing dates and intervals that only touch the timeline at its endpoint. Use signed BCE/CE years without year zero. Combine overlapping or immediately consecutive years after clipping to 1000 BCE through 500 CE. Shared endpoints can show records from adjacent periods. Boundaries are catalogue conventions, so abrupt changes in marker counts do not measure actual growth or decline.
- Retain search forms from accurate, complete geographic and associated-modern names with certain links. These can represent related localities and transliterations. No source title, alternative name or coordinate radius supplies an ancient phase name, status or footprint.

The eight tab-separated columns are `id`, `title`, `aliases` (pipe-separated), `lon`, `lat` (WGS84), `phases`, `periods` and `radius_m`. Both time columns contain semicolon-separated pairs of signed integers such as `-330,-30;300,500`. The first gives inclusive visibility windows. The second preserves the corresponding distinct unclipped source spans. Different period terms can have identical numerical bounds. See the original location for the term, attribution and its dating context.

## Snapshot checks

Of 42,464 published places, 13,328 have a settlement type. The filters apply in order, counting each withheld candidate once.

| Outcome | Places |
|---|---:|
| Curated match, including modern Istanbul | 10 |
| Held for individual evidence issues | 22 |
| Possible identity overlap | 81 |
| Mixed or unsupported types | 2,693 |
| Different publication or license terms | 1 |
| Ambiguous heading | 1,115 |
| No qualifying dated point | 4,879 |
| Divergent qualifying coordinates | 89 |
| Included | 4,438 |

The 22 exceptions include potential station, villa, sanctuary and military-site conflations. [Reccopolis](https://pleiades.stoa.org/places/668575405) has a stated foundation in 578 CE even though its broad source period overlaps the display. [Matara](https://pleiades.stoa.org/places/50124) describes a coin hoard. The longitude in [Sisupalgarh's source record](https://pleiades.stoa.org/places/50273) differs by nearly five degrees from the [archaeological inventory](https://ignca.gov.in/asi_reports/orkhurda282.pdf#page=1). The generator withholds these cases without relocating them or inferring settlement dates. This review samples the evidence. Other conflicting identifications may remain in the source.

The resulting 4,438 IDs have distinct coordinates and 5,542 additional lookup forms. The 9,625 source spans yield 4,526 display windows. There are 86 two-window sites and one three-window site. Before viewport or density filtering, the index includes 46 sites in 1000 BCE, 1,901 in 100 BCE, 3,600 in 57 CE and 2,642 in 500 CE. These figures exclude the curated records.

- [Ora, 59954](https://pleiades.stoa.org/places/59954) can be found as Hora. Its periods are 330 to 30 BCE and 300 to 640 CE. Check visibility in 100 BCE, the gap in 57 CE, then visibility again in 333 CE.
- [Biskupin, 20410](https://pleiades.stoa.org/places/20410) is indexed for 750 to 550 BCE. [Jaffna, 50011](https://pleiades.stoa.org/places/50011) is indexed from 300 CE to the end of the timeline. Each remains searchable outside the displayed period.

## Selection and close placements

The local release has 26 pairs with overlapping periods and reported anchors less than 100 m apart. Related-article links expose both source records. A short distance is not an identity decision. The selected marker gets priority and its source coordinates remain unchanged. At broad scales, competing markers are thinned in screen space. Use the directory or zoom for a particular site. The **Undetermined** filter includes this set, which supplies no comparable area measurements. Source precision is the position precision, not a settlement radius.

Survey serials remain in the source archive and internal lookup fields. Seven serial-only headings receive a generic site title, and survey suffixes are suppressed on ten others. Reference names are for the directory. The map shows a symbol and a generic description on focus unless a separate dated reading supports an ancient name. The curated set remains distinct. Report counts as records, not as a count of unique historical towns.

## The curated Malatya exception

The counts above describe the unmodified extract. During loading, the entry for Melitene moves to the curated set after source validation. Its key remains available. [Melid and the later town](oasis-settlements.md#the-malatya-plain) have distinct coordinates and phases. The remaining 4,437 imported entries have 4,524 map windows, 86 discontinuous sequences and 3,599 eligible points in 57 CE. The time limits in the source file remain available for auditing.

**Locate** preserves the date. On a dated site the primary view button keeps the chosen year within a supported window. Outside those windows it offers a labelled example from the nearest phase. A tie goes to the earlier one. An individual phase can be selected below. These actions have no effect on the occupation dates or gaps.
