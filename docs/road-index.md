# Roads in the Roman world

In **Maps → Human geography → Roads**, choose **Compare** in the compact map key. The directory lists 17 comparison pages and one gateway to the wider road inventory. **By name** opens the separate road-name index. **Sea voyages** opens a separate list of [reported voyages](sea-records.md). Selecting a page preserves the view and date. Use its view buttons to frame the geometry or change the year.

For the Eastern Desert comparison, see [the water stations and three connecting road groups](nile-journeys.md#where-the-mapped-records-join). Open **Coptos to Berenike**. Its original comparison dates retain cross-period references. Three additional buttons select **99**, **100** or **101 CE** and hide those references. Their counts of 17, 22 and 21 refer to the 39 segments indexed under this road alone. The result below them uses all 82 segments of the three groups. Only at 100 CE do four combinations meet at the recorded endpoints. All four use conjectured lines. The display describes the date coverage of this edition and cannot date an opening or closure.

The atlas checks the installed groups before offering that comparison. When the required segments or results differ, the ordinary road page remains available without the three extra controls. Under **Water stations and forts**, follow a name to its sources. **Locate** reveals a temporary marker on eight pages. The two wells near Berenike have textual descriptions only. Returning to the road dismisses the marker.

## Scope

The [Itiner-e static release](https://zenodo.org/records/17122148) supplies the same 14,767 land records as the previous build. No source polylines have been added, moved or joined. Two temporary ferry links are excluded. The [methods paper](https://pmc.ncbi.nlm.nih.gov/articles/PMC12592351/) and [local processing notes](road-network-source.md) explain the uneven evidence. A numbered period is an inclusive source interval. A repair or milestone date need not be a construction date.

The two earlier studies retain their own controls and geometry. The 15 new comparisons group 240 segments from 27 literal headings. They include all 174 remaining records with two numeric limits, giving all 188 two-limit records a comparison page. Missing positions stay missing. A route name may describe the direction of a fragment that stops short of one or both named places.

## Comparison dates

The last two columns count only records whose two dates bracket the sample, inclusive. Counts include all location classes. Changing a location filter can change the number of lines drawn. Several rows share a date limit, so a count can change without evidence for abandonment or rerouting.

| Study | Segments | First sample | Second sample | First count | Second count |
|---|---:|---|---|---:|---:|
| Coptos to Berenike | 39 | 100 BCE | 150 CE | 16 | 21 |
| Edfu to Berenike | 29 | 100 BCE | 150 CE | 19 | 18 |
| Kaine to Mons Porphyrites | 24 | 50 CE | 250 CE | 14 | 12 |
| Kaine to Mons Claudianus | 8 | 125 CE | 200 CE | 8 | 4 |
| Edfu towards Marsa Nakari | 6 | 100 BCE | 100 CE | 6 | 1 |
| Myos Hormos towards Berenike | 1 | 150 CE | 300 CE | 1 | 0 |
| Marsa Nakari towards Berenike | 2 | 150 CE | 300 CE | 2 | 0 |
| Deir Abu Shaar to Myos Hormos | 6 | 125 CE | 150 CE | 3 | 6 |
| Julias towards Paneas | 1 | 100 CE | 200 CE | 0 | 1 |
| East of the Sea of Galilee | 8 | 180 CE | 250 CE | 4 | 8 |
| Zoara and the Moab ascents | 11 | 175 CE | 225 CE | 3 | 0 |
| Miletus to Didyma | 7 | 300 BCE | 150 CE | 1 | 0 |
| Via Belgica · Meuse crossing | 38 | 150 CE | 450 CE | 33 | 0 |
| Lower Rhine · Alphen to Vechten | 54 | 100 CE | 150 CE | 6 | 12 |
| Vechten towards Rijswijk | 6 | 150 CE | 250 CE | 1 | 0 |

The [Eastern Desert quarry study](https://doi.org/10.1177/03075133241273454), [southern Golan study](https://doi.org/10.1080/03344355.2024.2327802), [southern Moab study](https://doi.org/10.1080/00310328.2022.2050093), [Miletus and Didyma study](https://doi.org/10.3764/aja.122.1.0101), [Via Belgica project](https://www.viabelgica.nl/en/over/about-via-belgica/) and [lower Rhine study](https://doi.org/10.1016/j.quascirev.2016.12.003) provide context. Compare the Eastern Desert routes with [Pliny, Natural History VI](https://penelope.uchicago.edu/Holland/pliny6.html). None of these texts independently fixes every mapped vertex. For example, a river-induced relocation east of De Meern cannot be identified with a particular change of colour in the network.

## Roads by name

The source has a second field, Itinerary, which can contain both road names and texts that mention them. Selecting **By name** opens 67 groups, including Via Egnatia, Watling Street, Via Domitia, Via Flaminia and the broader Via Appia network. **View grouped road** frames the recorded portions, highlights their source geometry and retains the current year. Scroll down to open individual sections or related comparisons. On the map, selecting one section returns to that section's own source information. Use Back to regain the group.

The grouping uses 65 literal road designations in the [2024 GeoPackage](https://zenodo.org/records/17122148), covering 975 different land segments. The 1,036 assignments overlap. Omit text witnesses, ancient source references, Patara inscription numbers and one uncertain composite. Do not collapse variant spellings such as Via Julia Augusta and Via Iulia Augusta into a single route. The four different Sacred Ways are listed by their separate endpoints. Hodos Myshormitike finds the existing Coptos to Myos Hormos article directly. The remaining 67 groups have their own pages covering 961 distinct segments. A road-name grouping may overlap earlier studies. In particular, the full Appian heading includes segments beyond the focused Rome to Capua comparison.

Reproduce the membership file with Python 3.10 or later using the unchanged static archive. The check compares every generated assignment. The source attribution and reuse terms are in the [source notes](road-network-source.md).

    python tools/build_road_headings.py itinere_roads.gpkg --check

## Index and interpretation

From the Itiner-e overview, open either of the two additional indexes for fragment labels. These two lists are also available in **Human geography**. The index unit is a literal source heading. Modern place words are retained for lookup. No historic road name or connection is inferred from a match.

| Treatment after reserving the original 27 segments | Literal headings | Segments |
|---|---:|---:|
| Grouped into 15 comparison pages | 27 | 240 |
| At least one single-limit record, with possible undated companions | 144 | 415 |
| Undated reference only | 5,703 | 13,733 |
| Map only, without a dedicated heading | 303 | 352 |

Headings containing digits, doubtful punctuation, incomplete names and generic connector or road-system descriptions are held out of the named index. Their source lines and credits remain in the map. This conservative screen can withhold legitimate numbered names. Map-only records open the source overview with the chosen segment's metadata. For named rows, clicking a stroke opens the relevant study with the chosen segment's grade, limits and selected year. The reading does not change during playback.

Combined length sums every original polyline, including branches and competing versions. Gaps contribute no length. The approximation uses the atlas sphere and a local tangent distance for each pair of successive points. It is not a travel distance. Connectivity counts group exact shared endpoints within a page, ignoring direction. Nearby endpoints, interior crossings and the coastline are never snapped together.

A view action for a new group enables cross-period context. Groups containing single-limit lines also turn on **Single-limit emphasis**. The hypothesis switch is left alone unless the user explicitly chooses to view a wholly hypothetical group. Undated groups retain the selected year. The [transport controls](roads-and-voyages.md) explain drawing and visibility. The same filters govern the Appian and desert examples. Viewing the Appian section turns on both shared controls. Viewing the desert example preserves those settings.

Run the desktop verification switches `--verify-route-index`, `--verify-transport` and `--verify-sea-records` with the source inventory and local language table. The route test confirms one mapping per accepted source segment, checks two-limit coverage, resolves bilingual place references and exercises every new comparison at both years.
