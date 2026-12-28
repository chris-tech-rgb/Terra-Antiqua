# Itiner-e road network source and reproduction

The optional network describes a **regional, multi-period road inventory**. Coverage includes parts of Europe, North Africa and western Asia. The authors used the geographic extent around 150 CE to define the study area. A line in the inventory alone establishes neither traffic in 150 CE nor use in the selected year. The map extends the [two original corridor examples](roads-and-voyages.md) with [15 more comparisons](road-index.md) without inferring roads through gaps.

## Credit and files

Credit Pau de Soto, Adam Pažout, Tom Brughmans et al. (2025), [Itiner-e static version 2024](https://doi.org/10.5281/zenodo.17122148), and the per-segment contributors identified in the credit field. The [project](https://www.itiner-e.org/about) and [archived licence metadata](https://zenodo.org/records/17122148/export/json) specify [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Keep the source, attribution, licence and change notice with derivatives. This conversion selects fields, encodes unknown dates, omits Z, converts XY to geographic coordinates and rounds decimal degrees. Subsequent changes need their own notice.

Use the [archived GeoPackage](https://zenodo.org/api/records/17122148/files/itinere_roads.gpkg/content), [field dictionary](https://zenodo.org/api/records/17122148/files/Data%20field%20description.docx/content), [bibliography](https://zenodo.org/api/records/17122148/files/Itiner-e%20bibliography.bib/content) and [methods paper](https://doi.org/10.1038/s41597-025-06140-z). For an individual record, query `itinere_roads_simplify` in the original GeoPackage by `fid`. Consult `Descriptio`, `Bibliograp`, `Cons_per_e` and `Itinerary` there for additional context. The archive has 472 empty bibliography fields and some references are abbreviated. A map credit alone cannot establish the date of a road. The evolving web atlas can differ from this release.

## Rebuild and verify

Run in a staging directory with the repository checkout available, adjusting the script path as needed. Python 3.10 or later and the standard library suffice. Keep the two import scripts together.

```sh
python tools/build_road_network.py itinere_roads.gpkg road-network.tsv
python tools/build_road_network.py itinere_roads.gpkg road-network.tsv --check
```

The first command requires a new destination. The second rebuilds in memory and compares every byte without writing. The shared [source reader](../tools/build_roads.py) pins GeoPackage SHA-256 `1b9470aaec696b0827e7aecad20badc74df2652ae8a62464baea4f07ae4855e7`. A different data release needs a fresh review of identifiers, licence, dates, exceptional records, projection and counts. Compare the checks below before replacing a local data file. Keep a rollback copy outside the application directory. The generated data are local.

The test build produced 23,351,792 bytes with SHA-256 `9692a8d5239b381ffe5fef7989c29cfec57221accd557b55405e23ff60a2a43d`. Text uses UTF-8 without BOM and LF line endings. Eight tab-separated fields follow the header.

| Field | Interpretation |
| --- | --- |
| fid | Archived feature ID, 1 through 14,769. A different field, InLine_FID, starts at zero. Never assume a live atlas URL from either number. |
| start, end | Lower_Date and Upper_Date. Negative years are BCE, positive years CE. Zero means unknown. |
| location | Segment_s, the source assessment of the mapped course. |
| type | Source Type. There are 5,698 Main Road and 9,071 Secondary Road records before ferry exclusions. |
| name | Source Name. Endpoint labels may be modern locators or terrain descriptions. They do not establish ancient place names, traffic direction or unique routes. |
| credit | Source Citation followed by optional annotations separated by a spaced vertical bar. Two missing citations belong to temporary ferries and receive dataset credit. Trailing newlines in two names and three credits are removed. |
| points | Space-separated longitude,latitude pairs in source order. Rows can exceed 64 KiB. |

## Dates and position

| Source location | Both bounds | Start only | End only | Neither | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| Certain | 37 | 67 | 2 | 934 | 1,040 |
| Conjectured | 148 | 209 | 6 | 12,589 | 12,952 |
| Hypothetical | 3 | 13 | 2 | 759 | 777 |
| All source features | 188 | 289 | 10 | 14,282 | 14,769 |

* Certain denotes comparatively well-located sections. Conjectured denotes less well-localized alignments. Hypothetical includes unfixed tracks, unlocated courses and cases where existence itself is speculative. The archive explicitly describes 306 undated Hypothetical rows as straight conjectures by Joseph Lewis. They carry the `straight conjecture` annotation. No straight connector is computed here.
* **Exclude fids 14768 and 14769 from land roads.** The archive calls them Byzantium ferry and Abydos ferry and describes both as temporary. They are undated Conjectured records classified as Secondary Road. The file retains them with the `temporary ferry` tag for auditing. This leaves 14,767 road rows with 1,015,717 coordinate pairs. The 27 existing sample fids are included, leaving 14,740 additional road rows before date and position filters. Match by fid to avoid double drawing.
* The field dictionary describes zero as unknown. The methods paper also specifies 9999 for missing chronology. The file has 14,292 such lower bounds and 14,571 upper bounds. The importer treats zero, null and 9999 as unknowns. A single bound constrains only one side of the chronology. Missing dates cannot establish year-specific access. Even a paired interval can represent uncertain evidence.
* Credit annotations `before=N` and `after=N` preserve positive Low_Date_E and Up_Date_E allowances in years, respectively. They record possible earlier starts and later ends. There are 366 positive lower and 168 positive upper allowances on 429 distinct rows. Four lower allowances lack a lower date (4962, 4963, 5130, 14051). The importer never manufactures a date from these values or widens a window.
* Raw starts span 514 BCE to 700 CE and ends span 250 BCE to 725 CE. Nine starts and thirteen ends exceed 500 CE. No bound is clamped. The paper discusses the Appian Way in 312 BCE as the earliest dated road, yet 29 stored starts give 514 BCE with a 513-year allowance, and four give 500 BCE with a 100-year allowance. Retain these as source estimates. They cannot justify precise opening years. The archive also includes dates later than the paper's stated collection horizon.

## Date filters on land roads

After excluding the two ferries, 188 records have both limits, 299 have exactly one and 14,280 have neither. The table counts all location grades and includes the 27 curated rows once. It counts records before applying camera, layer and location filters. The display year has no year zero.

| Selected year | Within both limits | Outside a pair of limits | Meets one known limit | Outside one known limit |
| --- | ---: | ---: | ---: | ---: |
| 300 BCE | 1 | 187 | 46 | 253 |
| 1 CE | 68 | 120 | 58 | 241 |
| 150 CE | 132 | 56 | 202 | 97 |
| 500 CE | 12 | 176 | 281 | 18 |

For a known lower date, compare the selected year using an inclusive greater-than-or-equal test. For a known upper date, use an inclusive less-than-or-equal test. With **Cross-period roads** enabled a section outside either applicable limit uses the same background treatment as an undated section. The point reader distinguishes those cases. With **Single-limit emphasis** off, all one-sided records also use the background layer. With it on, a record becomes ochre only on the supported side of its date. **Hypothetical alignments** independently controls the visibility of source hypotheses. The [shared rules](roads-and-voyages.md#reading-the-additional-layers) cover both original examples and the entire reference network. No operation changes a source date or creates a connecting edge.

## Geometry and tests

Every source record has one XYZ line in a MultiLineString in WGS 84 / World Mercator (EPSG 3395). The conversion preserves all 1,015,723 ordered XY positions, including endpoints, with no extra simplification or snapping. The longest row has 3,471 vertices. The original layer already incorporates simplification. The exported extent is 9.4467460° W to 41.5737200° E and 22.6892124° N to 55.9766651° N.

Seven decimal places retain every consecutive vertex and every distinct pair of segment ends within each line. Six would collapse both ends of fids 8872, 9399, 9509 and 9981. The digits preserve geometry and convey no archaeological precision. A separate forward projection of all exported vertices gave maximum absolute projected-coordinate discrepancies below 0.006 m in X and 0.010 m in Y. All 27 sample geometries matched at seven decimals.

| Endpoint comparison | Distinct endpoint coordinates | Degree-one endpoints | Components |
| --- | ---: | ---: | ---: |
| Exact projected source doubles | 11,995 | 2,617 | 398 |
| Exported seven-decimal pairs | 10,410 | 760 | 14 |
| Exported pairs excluding both ferries | 10,410 | 761 | 15 |

The diagnostic compares endpoint coordinates only across all periods and grades. Small source numerical differences separate many exact doubles. Rounding can make very close endpoints coincide. A match to the paper's count of 14 components does not prove identical topology, contemporary connectivity or navigability. No interior crossing is promoted to a junction. No missing reach is repaired automatically. Display filters can separate additional stretches.
