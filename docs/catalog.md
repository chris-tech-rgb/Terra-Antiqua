# Research catalog

`tools/catalog.cjs` creates local UTF-8 tables for the desktop viewer. It requires Node.js 20 or later with no third-party packages. The public build works offline with the two indexes in this repository. For the optional full build, use a trusted copy of the first web edition. The full build reads exactly `data/local.js`, `data/proxies.js`, `data/names.js` and `catalog.js` from the selected edition. It evaluates these scripts in a separate Node VM context to reuse their field translations, source links, classifications and chronology. Node VM separates globals and does not secure untrusted code.

## Public build

```sh
node tools/catalog.cjs --public "../Desktop/Data"
```

The standalone build writes `records.tsv`, `windows.tsv` and `details.tsv` for 79 studies and observations in English. It combines 44 editorial summaries and approximate regional anchors from [locations.tsv](locations.tsv) with the three Crete entries and 32 additional observations described below. [evidence.tsv](evidence.tsv) supplies the citation index. The remaining records are bibliographic references in the public edition. Their original multi-sample data are not bundled. Use a separate folder from any existing full catalog.

## Optional full build

Choose the web edition and an external data directory. These examples use relative paths from the repository root.

```sh
node tools/catalog.cjs "../WebEdition" "../Desktop/Data"
node tools/catalog.cjs "../WebEdition" "../Desktop/Data" "../Desktop/Data/catalog.zh.json" "../Inputs/sahara-sahel2011hydro.txt"
```

The first command generates the English tables. The second also generates the localized pair and includes the optional NOAA source file available below. Omit the last argument to leave out these 50 observations. The optional external JSON holds the additional Chinese phrases, numbered placeholders and translated Crete site descriptions used by the exporter. The deployed viewer only requires the resulting TSV files. The exporter does not change the original web edition or download data. Each run replaces the specified tables in the output directory. An English-only run leaves any previous translated files untouched, so rebuild both languages together when updating a multilingual installation.

## English evidence directory

[evidence.tsv](evidence.tsv) is a compact index of the supplied records. It retains the `id`, `region`, `title`, `period`, `kind`, `location`, `source` and `url` columns of `records.tsv`, in that order. The index uses author and year for citations with non-English or damaged titles. Three source downloads that rejected automated access point to the same studies through DOI links or an open full-text edition. The index is a documentation snapshot and is not needed by the viewer.

## Tables and dates

Every file begins with one header line. Fields are separated by tabs without quoting. Each physical line is one record. All tables use UTF-8 without a byte-order mark and LF line endings. Embedded line breaks and tabs are replaced with spaces.

| File | Columns |
| --- | --- |
| `records.tsv`, `records.zh.tsv` | `id, lon, lat, span, start, end, direct, region, title, period, kind, text, location, source, url` |
| `windows.tsv` | `id, start, end` |
| `details.tsv`, `details.zh.tsv` | `id, start, end, text` |

- `id` is a stable, case-sensitive identifier within this catalog. Records share IDs across languages. Coordinates are decimal degrees, east and north positive. `span` is the suggested viewing width in degrees of longitude.
- `direct=1` identifies a published sampling location or observation site. `direct=0` indicates a place, basin or other reference area. A direct location may group several samples at a shared position. The flag does not convey confidence.
- `start` and `end` are inclusive integer years. BCE years are negative and CE years positive. There is no year zero. Only the seven undated Tyre core locations have `0,0`. These pins have no single assigned age.
- For every ID present in `windows.tsv`, search those intervals for date matches. The main record gives the outer bounds only. Two separated sample dates do not imply observations between them. Without an indexed window, the main interval describes the time addressed by the study. Interpretive dates and uncertainties are explained in the text.
- Detail rows correspond to windows in exactly the same order. Keep duplicates and overlapping intervals. Multiple samples can share a rounded year, so a key based only on ID and dates cannot identify a unique sample. The table order within stations follows central date or the older end of a lake-status interval.
- For dated proxy rows in years before present (BP), the web edition rounds the age to the nearest year first. For rounded ages below 1950, the year is `1950 - age`. For ages at or above 1950, the year is `1949 - age`. The detail text retains the available source ages, including fractions. This calendar indexing does not refine the dating precision of the evidence.

## Coverage of the supplied edition

The original 557 records include 53 site studies, 497 proxy series and seven undated core pins. The two Tyre interpretations now have distinct entries and URLs, `tyre` and `tyre-old`. Three additional Cretan entries and 32 further coastal and inland observations bring the count to 593. With the optional 50 NOAA sites and samples this makes **643 records**. There are **9,800 windows** in each language, comprising 9,798 source readings and two proposed model dates.

| Family | Records | Windows | Interpretation |
| --- | ---: | ---: | --- |
| Sea level | 50 | 289 | Each indicator carries its own dating interval, local height, vertical range, source and row number. |
| Oxford lake status | 180 | 347 | Level and trend classifications describe broad, basin-specific intervals. |
| Hydroclimate | 197 | 9,022 | Separate precipitation or oxygen-isotope readings, with anomalies and missing reference levels identified. |
| Paired lake status | 70 | 140 | Two calibrated ages per basin and local relative indices. |
| Phalasarna staged uplift | 1 | 2 | The model tests two shocks in 66 and 365 CE. Both are hypotheses. |

Series overviews give up to three dated examples in chronological order, including the first and last observations. For series of more than three samples the middle example is the lower median row by date. All observations remain available in the detail tables. A small set of explicit station assignments in `fixGroups` repairs gaps in the original rectangular region filter, including Palmyra, An Nafud, Qaidam and the Lop basin. These assignments affect browsing only.

The archived data and methods are described by [NOAA/WDS and Kopp et al.](https://doi.org/10.25921/svvn-1n84), [HoloceneHydroclimate](https://lipdverse.org/project/holocenehydroclimate/), the [Oxford Lake Status Databank](https://www.ncei.noaa.gov/pub/data/paleo/paleolimnology/lakelevels/oxford/readme_oxford_lldb.txt) and [Hancock et al. on DAMP-21ka](https://doi.org/10.5194/cp-20-2663-2024). Follow the source column and URL for each location.

## Western Crete

- `phalasarna` locates the study area using the arcminute coordinates published by [Pirazzoli et al. (1992)](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Crete-Cyprus/Phalasarna-Pirazzoli1992.pdf#page=3). Table I lists six former shore marks at present elevations of 5.9 to 6.6 m. Only the highest has the calibrated interval 341–439 CE in that table.
- `crete-shaw` represents the single-event interpretation of [Shaw et al. (2008)](https://doi.org/10.1038/ngeo151). The regional marker uses the approximate Paleochora position reported as Pa by Ott et al. This location permits comparison with the Phalasarna record while avoiding a claim of exact coordinates for sample PAL 8.
- `phalasarna-ott` uses the published coordinates shared by the eight Ph samples in Table 1 of [Ott et al. (2021)](https://doi.org/10.1029/2020AV000315). The two-stage interpretation considers normal faulting and deformation after rupture. The radiocarbon dates alone cannot distinguish these scenarios. None of these records determines an uplift surface or a detailed shoreline.

## Additional lake and reef evidence

The following attributed extracts use the original authors’ values and units. The exporter selects rows, joins records by identifier, converts age ranges to calendar indexes and adds new explanatory summaries. These data retain their respective licenses.

- [Guillerm et al. (2024), Dead Sea lake level for the last 237 ka, data compilation](https://doi.org/10.1594/PANGAEA.964546), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Eight local estimates with central ages in the viewer span. Site coordinates come from the event table. Levels in the two elevation columns agree for these rows. The authors estimated age uncertainties from nearby radiocarbon dates. The zero error field at 2.370 ka BP is preserved without claiming annual precision.
- [Han (2019), Results of OSL dating of Dali Lake beach ridges](https://doi.org/10.1594/PANGAEA.905824) and [Han (2019), Elevations of beach ridges and corresponding lake areas and water volumes](https://doi.org/10.1594/PANGAEA.905823), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Join R9, R10 and R12 on Event and check the site and coordinates. These three measured-water ages fall in the selected period. The text preserves the separate dry and saturated alternatives. The elevation is the ridge crest.
- [Ahlborn et al. (2016), Age determination of Tangra Yumco lake sediments](https://doi.org/10.1594/PANGAEA.869941), [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). UIC3498 and UIC3518 record samples at two different lakes. Their elevations cannot measure the amplitude of lake-level rise.
- [Hallmann et al. (2017), Table S1, characteristics, elevations and ages of in situ Porites microatolls in French Polynesia](https://doi.org/10.1594/PANGAEA.883844), [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). Sixteen samples have central ages in the interval. All use the NGPF reference level without correcting for vertical land movements. The hash flag in the difference column identifies estimated offsets from nearby living corals. BOB-214 has no published sample position and uses the regional reference for Bora Bora.
- [Armitage et al. (2015), supplementary Table S1](https://pmc.ncbi.nlm.nih.gov/articles/PMC4507243/). NG32 and NG29 date two deposits on the Ngelewa ridge. Northern CH62 records delta deposition. No lake surface is fitted between them.
- [Piva et al. (2023)](https://doi.org/10.1038/s41598-023-42602-3) support the 232 ± 10 CE date for the Taupō eruption. The high stand after the outlet obstruction and the subsequent drainage are distinct events with less certain dates. See [Manville et al. (2007), Fig. 6](https://doi.org/10.1080/00288300709509826). The approximate marker follows the [New Zealand Department of Conservation lake directory](https://www.doc.govt.nz/globalassets/documents/science-and-technical/nzwetlands05.pdf#page=1).

For elapsed luminescence ages in ka at Lake Dali and the Ngelewa ridge, the index uses 2000 CE as a rounded reference for display. This is an editorial convention, not an exact collection date. The original elapsed ages and stated errors remain in the records. Ages explicitly given in ka BP use the 1950 reference.

### Optional Sahara and Sahel records

[Lézine, Hély, Grenier, Braconnot and Krinner (2011), NOAA/WDS Paleoclimatology, Sahara-Sahel Holocene Paleohydrological Database](https://doi.org/10.25921/qg69-f575), NOAA National Centers for Environmental Information, subset of dated materials within 2950–1500 cal BP. See also [the original paper](https://doi.org/10.1016/j.quascirev.2011.07.006). Use the original [fixed-width data file](https://www.ncei.noaa.gov/pub/data/paleo/paleolimnology/africa/sahara-sahel2011hydro.txt) as the final argument to the full build. It remains external.

Of 57 rows wholly within the interval, the importer sets aside five with location questions (Hv6923, Hv7373, Hv2876, Hv3762 and the unnumbered Serir Tibesti entry), plus the two distinct dates sharing AA17651. The remaining 50 are approximate site markers, with each dated sample kept separate. The source codes describe arid conditions, lakes, playas, marshes and river terraces. They cannot establish how long a local environment persisted.
