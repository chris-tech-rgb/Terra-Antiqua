# Eastern roads and the chronology of hydraulic works

The eastern collection adds 532 comparative studies with 700 individually drawn lines. **33** concern road evidence, **67** are organized around a recorded journey, **292** reconstruct possible corridors and **140** test gaps and alternatives as a separate opt-in model. Even where a road survives, these sketches generalize the terrain between local anchors. Counts include competing reconstructions, episodes on shared paths and adapted archive sections. The categories describe what underpins a study. They cannot be converted into confidence scores or a total length of newly discovered roads.

## Browse and compare

On the Roads map, choose All evidence. Under Map labels, open the overlays tab, then find Road comparisons and Eastern roads. Browse by region opens the guide without moving the camera. Each regional page has links to the individual studies with dates. A dated study has separate buttons to view its first evidence year and to keep the current year. The latter enables cross-period reference. Each reference-only study retains the year and has no dated mode. To compare the footprints, add Alexander separately from the People picker. A route in the same valley as a person is not an identification of the route that person took.

The independent source switches are Itiner-e, Hellenistic routes and Eastern roads. Existing installations with both old source layers off keep eastern roads off. The road layer on other map modes and the human overlays master retain their own state. The strict road filter excludes inferred corridors. Turquoise dashes identify eastern comparisons matching the selected period. Pale strokes preserve context when enabled, including tracks outside the evidence window. Near model water the display warns about intersections with a dotted line at close range. Evidence dates do not establish opening, closure, use in each intervening year, or the availability of a connected through route.

| Field notes | Studies | Strokes | Road evidence | Itineraries | Reconstructions | Models |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [Mesopotamia and the Zagros](eastern-mesopotamia.md) | 113 | 168 | 14 | 13 | 51 | 35 |
| [Iranian plateau and the eastern valleys](eastern-iran.md) | 150 | 191 | 11 | 8 | 88 | 43 |
| [Arabian caravan routes and the Hauran](eastern-arabia.md) | 47 | 56 | 5 | 0 | 29 | 13 |
| [Egypt, Sinai and the oases](eastern-egypt.md) | 81 | 90 | 2 | 17 | 44 | 18 |
| [Caucasus and Armenian highlands](eastern-caucasus.md) | 44 | 57 | 1 | 7 | 26 | 10 |
| [Anatolia to Egypt and Mesopotamia](eastern-levant.md) | 51 | 75 | 0 | 16 | 14 | 21 |
| [From Media to the Indus](eastern-highlands.md) | 24 | 33 | 0 | 4 | 20 | 0 |
| [Caspian coast and highland approaches](eastern-caspian.md) | 14 | 20 | 0 | 1 | 13 | 0 |
| [Approaches to the Persian Gates](eastern-gates.md) | 8 | 10 | 0 | 1 | 7 | 0 |

## Modelled roads

On **Roads → All evidence**, switch **Modelled roads** on to see blue dots for land comparisons and more widely spaced pink dots for approaches near uncertain crossings or ancient shores. Both are undated. This setting is initially off, including on upgrades. It is independent of **Cross-period roads**, **Eastern roads** and the source hypotheses from Itiner-e. On another base map first enable roads in Human geography. **Well located only** suppresses the dots and their hit targets. Reset restores the default. The legend opens the model index.

**Browse models** opens a list without moving the map. From a model article choose **View model** to frame the link with the current source settings or **With approaches** to enable the appropriate source layer (Eastern roads or Hellenistic routes) and cross-period reference and widen the frame. Both keep the year. The ordinary source articles remain linked. The model contributes no date, itinerary stage, crossing site or excavated road. In the small plans gold denotes the selection.

| Comparison across periods | Original controls only | Also including the models |
| --- | ---: | ---: |
| Strokes | 560 | 700 |
| Components | 122 | 45 |
| Largest component | 128 | 563 |
| Isolated strokes | 52 | 20 |
| Isolates in the two catalogues Mesopotamia and Iranian plateau | 17 | 3 |
| Strokes with a source window in 331 BCE | 38 | 38 |

The 140 undated comparisons have two independent controls on source strokes. The first 40 included the [Palmyra alternatives](eastern-mesopotamia.md#the-palmyra-gaps). The next 38 added 32 distinct inner spans and six links between separate studies. The [four-region review](#four-region-review) adds another 62. The three approaches outside Fort 4 remain isolated in the two regional catalogues. Neighbours can represent different centuries, alternative routes or separate armies.

Use `--compare-source` with the original controls in `9b7c7fe` or the 40-model version in `0de137b`. The audit checks earlier alignments, dates and readings. The one wording correction records Julian's bridge of boats in Ammianus 23.2.7. It also rejects repeated edges, inherited dates and floating ends.

### Gaps within a study

An isolated-stroke count will miss a break in the middle when both outer ends join roads elsewhere. The [Palmyra comparison](eastern-mesopotamia.md#the-palmyra-gaps) illustrates this at 34.116° N, 40.461° E. On the natural map enable the road overlay, Eastern roads and cross-period reference. Toggle Modelled roads. Two gaps are visible east and southeast of the oasis even though each approach has a neighbour. Adding the four studies to `a5bee37` reduces the component count by two. That step left 38 isolated strokes in `0de137b`.

Run `python tools/audit_eastern_routes.py --inner-gaps` to review consecutive source strokes with disjoint controls and facing inner ends closer than or equal to the other endpoint pairs. The output identifies any separate line with exactly those endpoints. The screen is directional and does not infer historical connectivity. Separate banks, different variants and plans of neighbouring streets also occur in the list. The Palmyra regression checks require both inner ends to match. A bypass or a route to the same city cannot satisfy that check.

### Interior review

Run `python tools/audit_eastern_routes.py --review-gaps` with and without `--source earlier.inc` from `0de137b`. The source pool contains 185 studies in the two regional catalogues and nine adjacent ones from the Caucasus, Caspian and Levant sections. Across their 300 strokes the review compares all 178 same-study pairs, including non-consecutive pieces. Of these, 79 adjacent pairs have no common control and 49 other disjoint pairs need context. Use the nearest of the four end combinations in either direction. Reversed or repeated endpoints count once.

| Screen | Before | With this review |
| --- | ---: | ---: |
| Distinct disjoint adjacent end pairs | 77 | 77 |
| Exact spans present in the full collection | 23 | 55 |
| End pairs without that span | 54 | 22 |
| Strokes with no neighbour anywhere in the eastern collection | 38 | 35 |

The 22 pairs include eight in the five competing Arbela reconstructions, one in the impounded valley above Hit, two between Kalhu gates, one across Tell Afar, three on the Merkes plans, one between alternative Kor approaches, five between separate Gorgan and Gangush traces and one between the Aq Chay branches. Connecting all pairs would merge incompatible readings or imply streets through unexamined blocks. The additional across-study screen flags disjoint strokes with tips 0.5–65 km apart and both headings within 30° of the gap. It can return rival solutions and distant streets. A match alone never creates a route. The six cross-study models also consider interior controls, surveyed traces and direction of travel.

The 38 additions comprise 21 blue and 17 pink links. [Mesopotamia](eastern-mesopotamia.md#inner-ends-and-valley-approaches) and the [Iranian plateau](eastern-iran.md#interior-and-fringe) each gain 19. Contacts at the ends of a pink line establish neither a ford nor an ancient river course. The Gangush rim uses a published plan. The other 37 are reproducible with `python tools/check_eastern_models.py --skadi HGT_DIR --water JRC_DIR`. This optional tool uses Python 3.10+, NumPy, SciPy and Rasterio. It reads uncompressed [Mapzen Skadi](https://registry.opendata.aws/terrain-tiles/) height tiles such as `N36E041.hgt` and [EC JRC Global Surface Water v1.4](https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater) occurrence tiles such as `occurrence_40E_40Nv1_4_2021.tif`.

Aggregate one-arcsecond relief in blocks of 1, 2, 4, 8 or 16 cells as endpoint distance exceeds 4, 9, 28 or 80 km. Smooth at 0.8 cells. For each of sixteen directions multiply horizontal length by `1 + w × grade² + 18 × wetness`. Wetness uses the maximum modern occurrence in a cell, scaled from 4–100% into 0–1, with half the weight on mid-step samples. A missing observation cannot establish dry land. The model favours short paths and gentler grades, and penalizes long stretches on water while allowing crossings. Try weights 96, 192 and 384. Use 192 except for the shorter Yaneh Sar and Khorheh variants (96) and the gentler Sinjar, upper Karun and eastern Qotur alternatives (384). Simplify the grid path, clip small loops and remove a control that crosses back over the road at Tell Abrat. These choices test modern terrain sensitivity. They cannot recover ancient travel times, seasonal water supplies, gates or passable slopes.

### Four-region review

The comparison against `c94652c` covers 168 original studies in the eastern series and five split approaches in the Hellenistic series. All 638 earlier eastern strokes keep their coordinates and dates. The 62 new comparisons include 45 blue and 17 pink lines. They are optional and undated. A comparison can join two arms of one study or test the space between two studies. Two alternative paths around a lagoon are two models of one gap.

| Area of the approaches | Within a study | Between studies | Total |
| --- | ---: | ---: | ---: |
| Asia Minor | 20 | 1 | 21 |
| Caucasus and adjacent highlands | 7 | 3 | 10 |
| Egypt, Sinai and approaches to the Arabah | 4 | 14 | 18 |
| Arabian routes | 8 | 5 | 13 |

**Where the source matters.** [Arrian 1.24–26](https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70) distinguishes the mountain party near Phaselis from travel on the beach. Only the inland alternative is tested. The Pinara branch stays separate from the Xanthus valley connection. The long curve through Milyas tests terrain and does not locate winter camps. The [alluvial history of Miletus](https://www.miletgrabung.uni-hamburg.de/en/milet/milet-landschaft.html) motivates a detour around the eastern and southern sides of modern Lake Bafa. The shorter crossing of the hills to [Didyma](https://doi.org/10.3764/aja.122.1.0101) has its own source and chronology.

**Crossings and shores.** The Nile trials compare the banks near Memphis, Thebes and Syene. [Arrian 3.1](https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_141) describes crossing the river. Neither that passage nor Itiner-e's conjectured Memphis–Babylon segment fixes a landing. Near Hebua compare a southern detour and an alternative near [Tell el-Ghaba](https://pcma.uw.edu.pl/wp-content/uploads/pam/PAM_2010_XXII/PAM_22_Tell_el_Ghaba_Herbich.pdf#page=2). Farther east [Polybius 5.80](https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#80) reports a march past the marshes. Its western approach differs from the comparison for Alexander's march in the opposite direction.

**Passes and caravan tracks.** The mapped [Zekari pass](https://pleiades.stoa.org/places/864480) (David Braund, Pleiades 864480, CC BY 3.0) is an intermediate control. [Lake Van routes](https://dergipark.org.tr/en/download/article-file/1892450#page=5) give a check on the Körzüt approach. Near the other end of the study area, the arms towards Tayma and Dedan compare [oasis itineraries](eastern-arabia.md) from different periods. No water supply, season of travel or caravan station follows from a terrain optimum.

**Searching for breaks.** Inspect all 66 pairs of strokes within the same study among 234 source strokes. Of 49 consecutive pairs with no shared vertex, eight had an exact span between the closest ends before the change and 44 now have one. The Miletus trial uses the other two ends to respect the direction of the approaches. Four pairs remain open under this test. Pinara is a branch, the Aq Chay strokes face different valleys, and modern impoundment complicates the ancient Euphrates crossings at Dascusa and Tomisa. The audit also reports non-consecutive pairs and the nearest ends of different studies at 0.5–65 km facing within 30° at both ends. The latter is a screen for inspection. It does not establish that two lines should meet.

The eastern catalogue alone has 20 isolated strokes. Five of them attach to arms in the separate Hellenistic series (Sipylus, Tabai, Kibyra, Didyma, Pelusium). Counting the ten strokes of those five studies in both graphs gives 43 isolated strokes before and 15 after, 89 components before and 44 after. All 62 additions meet both cited controls. No connection is inferred merely from an intersection on screen.

**Independent archive check.** Use the 14,767 land records of [Itiner-e](road-network-source.md). Include a stroke with any vertex in a window (west, south, east, north), using half-open intervals. The windows are (26,36,40,42), (40,38,50,45), (24,22,35,32) and (35,12,60,32). These samples include fringes of adjacent regions. Among 2,771 strokes there are 1,035 names after case and whitespace normalization. Grouping by name and exact shared endpoints splits 25 names. All 39 pairs of pieces are already linked in the full endpoint graph, potentially via other names or lengthy detours. This check says nothing about simultaneous use.

Of 91 free ends (excluding loops and all contacts with another line's vertices), 377 pairs lie within 120 km on distinct strokes. None have a matching nonempty name. Using the first vertex over 3 km inwards, or the opposite tip of a shorter stroke, four pairs face each other within 35° at both ends. Straight spans between archive records 3212/5424, 5213/5241 and 6762/6767 would cross sea. The remaining pair 6696/6725 lies 18 km apart in the Messogis uplands. A direct crossing is unverified. No extra archive edge was drawn.

**Reproduce the review.** Run the following from the repository root. The archive option uses Shapely. For the terrain rerun, use the same rasters as for the interior review. The 62 new trials use weight 192 except for the shorter alternatives near the Cayster, Milyas, Phaselis, Sagalassus and the Cilician Gates (96). The explicit controls in `CONTROLS` select particular sides of basins, pass approaches and two lagoon alternatives. A bend used to constrain the calculation carries no claim of a stop. The test checks every stored vertex against the resulting path.

```sh
previous=$(mktemp)
git show c94652c:src/eastern_routes.inc > "$previous"
python tools/audit_eastern_routes.py --four-regions --source "$previous"
python tools/audit_eastern_routes.py --four-regions --compare-source "$previous" --archive road-network.tsv
python tools/check_eastern_models.py --skadi HGT_DIR --water JRC_DIR
```

## Reading the route evidence

Open **Eastern roads** in the directory. Select **Parthian Stations** to examine a [single text from west to east](eastern-iran.md#reading-a-single-document-across-regions). Its 23 sections reuse the same 29 strokes indexed by region. The common period of 1–14 CE is a proposed date of composition. The earlier estimate is explained on the source page.

For **331 BCE**, open the [Arbela comparison](eastern-mesopotamia.md#comparing-the-crossings-of-the-greater-zab). Ten strokes represent the two banks of five alternatives to a single journey. A selected route receives more contrast. Dashes still denote inferred geometry. A modern river guide can be hidden with the ordinary river control. The date of the guide stays separate from the date of the text.

## How to test continuity

On an Eastern route page, **Routes sharing a mapped point** jumps to the nearby studies that share at least one original control point. The displayed count follows the selected alternative. At Nineveh, try both gate positions. A northward shift removes the link to Tell Billa. Following a title opens the adjoining article without retiming or moving the map.

* **Shared evidence period** gives the intersection of the dates on the two pages. At a date within the intersection, the years are highlighted. The dates can refer to a document or a proposed historical context.
* **Different evidence periods** shows the other study's dates. The approach from Pasargadae and the later reconstruction towards Izadkhast use the same modern reference near Abadeh, centuries apart.
* **Dating incomplete** gives the other study's dates when known. Both the transverse lane and main street in Fort 4 lack independent dates.

Of 907 pairs, 343 have overlapping windows, 229 have separate windows and 335 have incomplete dating. A link can describe competing interpretations of one corridor. The graph includes neither points added for smooth rendering nor guesses based on endpoint distance.

### Branch routes and street plans

The following is the comparison from `31b380f` to `9b7c7fe`, before the model layer. The 32 additional studies contribute 59 strokes, 23 with a stored point on an older line. The nine road studies cover lanes in [Babylon](eastern-mesopotamia.md#merkes-lanes) and hollow ways near [Gangush](eastern-iran.md#gangush). The remaining studies comprise one proposed itinerary and 22 reconstructed corridors. Twenty of the 32 studies have no date.

* Three formerly isolated strokes gain neighbours. The southern approach to Qom meets the branches towards Kashan and Khorheh. The older Bampur and lower Halil sketches each meet an undated alternative around the north side of Jaz Murian. **All three changes require cross-period reference.** The salt flat north of Qom and the choice of route around Jaz Murian in 325 BCE remain unresolved.
* Eight newly recorded traces have no matching vertex. Two are near Tell Afar and six near Gangush. The all-period isolated count therefore rises from 47 to 52. The 331 BCE subset has 6 such strokes out of 38.
* For a dated comparison, select Babylon in 600 BCE, then open the upper temple street. Its inset includes the transverse lanes. For an undated comparison, open Gangush with cross-period reference enabled. Follow the short tracks to the ditch and compare the breaks with the independent Fort 4 plan.

### Hatra and Iranian branches

From `71f1792` to `31b380f`, 15 studies added 25 strokes. Six touched older geometry directly. One previously isolated street gained a surveyed crossing inside [Fort 4](eastern-iran.md#gorgan-and-central-iran). The southern approach to Qom was isolated at that stage, leaving 47 isolated strokes. The later comparison above supersedes that result. The second [Hatra interpretation](eastern-mesopotamia.md#hatra-the-steppe-and-the-southern-sinjar-approaches) is counted as a study of a possible alignment. It cannot establish a second through road. Use the auditor at `31b380f` with the `71f1792` source to reproduce that comparison.

### Earlier branch survey

The earlier branch survey from `21e49aa` to `71f1792` added 30 studies and 36 strokes, including short urban streets and long, conjectural approaches. Of these strokes, 28 touch a previous stroke directly. Eight have a neighbouring new stroke only. Six older strokes gain a neighbour.

| Earlier geometry | Evidence windows | How to check |
| --- | --- | --- |
| Northern part of the Processional Way at Babylon | The bridge inscription falls within the period of the street plan. | [Compare the separate gap with the surviving streets](eastern-mesopotamia.md#babylon). |
| Nineveh to Tell Billa | The two records use the expanded capital as context. | Switch the Halahhi Gate hypothesis. Only the southern option shares the origin. |
| Two pieces of the upper Neka route | Both touch a proposed line for 330 BCE. | [Compare Sari and Gorgan](eastern-iran.md#approaches-to-the-alborz). The Tagae episode in 209 BCE is independent. |
| East of Kalhu | The continuation lacks a date. | The extension starts at the last point of the old trace. The river crossing stays open. |
| Arjan basin | The tablet dates and the other journey fall in different periods. | Enable cross-period reference to compare the two. |

To reproduce the earlier comparison at `71f1792`, save the preceding version of `src/eastern_routes.inc` from commit `21e49aa` and pass its path to `python tools/audit_eastern_routes.py --compare-source earlier.inc`. This compares the stored vertices on each stroke. It also checks that earlier controls remain in sequence. Sharing a vertex or even a date window cannot establish an ancient intersection.

* At **331 BCE**, compare the approach to Arbela, the march to Babylon and the route to Susa. At **330 BCE**, compare the approaches to the Persian Gates and the alternatives towards Khorasan. At **326 BCE**, examine the Indus approaches. Crossing gaps are intentional where the text gives no certain line. At **450 CE**, compare the western Caspian lowland and Kura approaches.
* Two coastal strokes recur in reverse between the 332 BCE southward journey towards Gaza and the 331 BCE return towards Tyre. There are 700 stroke records and 698 distinct whole shapes if direction is ignored. Partial overlaps elsewhere also remain possible.
* A separate inventory of coordinate matches at five decimal places gives 907 unordered pairs of related route pages. A shared vertex can be a reused point within a corridor. It does not certify a junction or contemporary use. For an independent geometric check, treat each uninterrupted stroke as a node and join nodes that share a stored vertex rounded to five decimal places. Never join separate strokes just because they belong to the same article. A visual crossing or near miss without a shared control is excluded. The optional river models join only at stored coordinates.
* Pooling all periods, this rule gives 45 components among 700 strokes including models. The largest contains 563 strokes and 20 stand alone in this catalogue. The counts are conditional on this matching rule. Isolated strokes flag possible gaps for further investigation. In particular, gaps near the Oxus, the Indus, Gedrosia, the western Arabian interior and the Caspian uplands should remain open pending independent evidence.
* The Egyptian archive reductions and the first 16 Arabian studies adapt [Itiner-e, de Soto et al.](https://doi.org/10.5281/zenodo.17122148) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). See the regional notes for section order and modifications. Source geometries and derived sketches can coincide. Use the independent source switches to compare them. The other notes attribute texts, archaeological sites, place records and the editorial placement of controls.

| Year | Studies in window | Strokes in window |
| --- | ---: | ---: |
| 500 BCE | 24 | 32 |
| 334 BCE | 22 | 35 |
| 333 BCE | 26 | 43 |
| 332 BCE | 17 | 23 |
| 331 BCE | 23 | 38 |
| 330 BCE | 38 | 47 |
| 329 BCE | 18 | 21 |
| 328 BCE | 6 | 7 |
| 327 BCE | 10 | 14 |
| 326 BCE | 8 | 9 |
| 325 BCE | 13 | 15 |
| 324 BCE | 9 | 10 |
| 300 BCE | 11 | 13 |
| 25 BCE | 36 | 48 |
| 1 CE | 80 | 105 |
| 150 CE | 60 | 80 |
| 200 CE | 74 | 95 |
| 224 CE | 94 | 119 |
| 450 CE | 57 | 68 |

## Interpreting regional density

The Eastern columns include the optional models. With them disabled, Upper Mesopotamia has 106 strokes, Middle Mesopotamia 39, Western Iran 43 and the plateau around Isfahan 28. Each sample clips strokes to an approximate 250 km radius around the centre listed below using a local equirectangular projection. A stroke intersecting a sample counts once even if the portion inside it is short. Samples can overlap. The count of articles treats a multi-part approach or competing interpretations of the same account on one page as a single study. The last two columns restrict the comparison to evidence windows including 331 BCE. The [Itiner-e dataset paper](https://doi.org/10.1038/s41597-025-06140-z) describes the regional limits of the source.

| Sample | Centre (E, N) | Itiner-e | Of these, undated | Eastern strokes | Articles | Strokes, 331 BCE | Articles, 331 BCE |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Central Anatolia | 33°, 39° | 418 | 415 | 12 | 8 | 0 | 0 |
| Upper Mesopotamia | 41.5°, 36° | 8 | 8 | 133 | 89 | 14 | 4 |
| Middle Mesopotamia | 44.5°, 33° | 0 | 0 | 47 | 35 | 4 | 2 |
| Western Iran | 48.5°, 34° | 0 | 0 | 49 | 45 | 8 | 7 |
| Plateau around Isfahan | 52°, 33° | 0 | 0 | 36 | 30 | 0 | 0 |

A large number of short archive sections can make the Anatolian background look denser. Neither a pale reference stroke nor a shared vertex proves movement in the current year. Keep the camera fixed, turn off Itiner-e, then compare the eastern layer with and without cross-period references.

## Water checks

Two checks use different water definitions. Their counts include repeated points at adjoining sections.

* The unfiltered 14,400 by 7,200 atlas mask has 290,836 sample positions. The marine class covers 314 positions and inland water 887. These represent 16 studies.
* In the desktop replay each straight interval is sampled at a spacing of at most about 200 m. The camera and year are those of the article's first evidence year or 331 BCE for undated studies. Out of 302,456 positions there are 156 marine and 60 lake hits in 9 studies. A reservoir removed by the globe filter may appear on a satellite comparison. Local shore corrections can add overlaps the base mask missed.

| Test | Studies | Where to look |
| --- | ---: | --- |
| Both | 5 | Aila to the Feiran oasis, Feiran to Clysma by the Gulf of Suez, Paraetonium to the escarpment at Sollum, The gulf road from Mallus to Myriandrus, Perge to the coast at Side |
| Source grid alone | 11 | The river approach from Samosata to Melitene, Samosata to Melitene by the Taurus approaches, Across the Euphrates east of Melitene, Heliopolis through the Wadi Tumilat corridor, From the first cataract towards Talmis, Alexandria to Paraetonium, West bank south of Talmis, Sillyon, Aspendus and the return to Perge, Tarsus via Magarsus to Mallus, Marathus by way of Byblus and Sidon to Tyre, Hit to Seleucia by the Royal Canal |
| Rendered surface alone | 4 | From the Darband corridor towards Barmak, The night expedition to Myndus, From Arbela south to Babylon, Opis via Sippar to Babylon |

Open the detail view in the article for a modern comparison at Habbaniyah, the approach to Babylon, Parishan, Hazar, Marmara or Burdur. The inset bins the mean frequency of modern water observations per display cell into zero, above zero to below 25%, 25 to below 50%, 50 to below 75%, and 75% or more. The study line is drawn separately in geographic coordinates. A modern overlap is a prompt to check an interpretation. The measurement cannot establish an ancient shore or the length of an ancient crossing.

## Waterworks

[Waterworks at 17 sites](waterwork-sites.md) and [24 eastern works](eastern-hydraulics.md) document the engineering markers. Three further locators reuse the existing Portus and Ostia canal articles, bringing the total to 44 sites. Each has a source period, a representative point, and a reading with its own citations. The marker is independent of the dated events attached to a river, lake or sea. A blue symbol marks a source window. An open grey symbol preserves a location after or between attested phases. Nothing appears before the first window. The global count beside the switch excludes those earlier views. The catalogue still permits locating a site and jumping to the appropriate phase. The 44 sites have 52 labelled evidence periods. Huatta, Ayn Manawir, Wadi Tumilat, the Petra dams and the Sudarshana embankment each have two windows. At the Aqua Claudia the two repairs, construction and later masonry supply four. Opening a dated phase changes the year intentionally. Multiple dated accounts at the same landmark cannot establish that the water followed an identical channel between them.

For the [Lingqu Canal](https://whc.unesco.org/en/tentativelists/5814/), the completion record of 214 BCE remains intact. The [ICID description](https://icid-ciid.org/award/his_details/101) and historical use justify retaining this site through the end of the atlas. The point gives no reconstruction of lock geometry in a particular year. [Tayma and Jericho](oasis-settlements.md) carry separate discussions of housing, supply and chronology. The research questions remain open where the evidence cannot determine the spatial extent of occupation.

## Regression checks

The transport replay opens every regional and route page in both languages and tests each individual stroke against its intended pick target. It also exercises migration of saved source choices, preservation of the selected year for cross-period view, and the undated example. The overlay group replay checks the Lingqu completion threshold, its point in 150 CE, independent label visibility, explicit source periods, interphase gaps and group hiding. These tests verify display and navigation. Historical coverage remains selective, especially outside the areas of existing road survey.

## Tests of the spatial extent

For an order-of-magnitude comparison, sample each segment at no more than 1/64 of a degree, including its two endpoints. Count distinct 0.25-degree squares touched across all dates. The baseline pools the 14,767 land records of the installed Itiner-e file and the 58 previous Hellenistic strokes. These boxes have no political meaning. They test geographical reach, independent of the number of dates, titles or bends.

| Test area | Longitude E | Latitude N | Previous squares | Newly reached | Combined |
| --- | ---: | ---: | ---: | ---: | ---: |
| Mesopotamia | 39–48 | 30–37 | 26 | 227 | 253 |
| Iranian plateau | 48–61 | 27–37 | 29 | 299 | 328 |
| Caucasus and adjacent highlands | 39–50 | 37–44 | 29 | 215 | 244 |
| Arabian interior and coasts | 39–56 | 13–30 | 0 | 154 | 154 |
| Egypt and Sinai | 25–35 | 22–32 | 545 | 3 | 548 |
| Afghanistan to Indus | 61–74 | 28–38 | 51 | 132 | 183 |
| Central Italy comparison | 11–14 | 41–44 | 97 | 0 | 97 |

Egypt already has extensive reference coverage in Itiner-e. Editorial additions there include evidence periods for tracks that were already shown in pale lines. Short new tracks may remain inside a previously occupied square. A square touched only by an inferred branch does not acquire the certainty of a surveyed road. The results cannot certify that eastern and Roman survey coverage are comparable. See also the [Sinai notes](eastern-sinai.md) and [western desert notes](eastern-westdesert.md).

### Reproduce the route checks

Run `python tools/audit_eastern_routes.py` with Python 3.10 or later. This reads the same data as the desktop executable. It checks dates, coordinates, references to the chapters of *Parthian Stations* and the separation of the two approaches at each proposed crossing of the Greater Zab. A date pair of zeroes means that the line has no secure date.

To check the new branches, save the data from `9b7c7fe` outside the working tree and run the comparison from the repository root.

```sh
previous=$(mktemp)
git show 9b7c7fe:src/eastern_routes.inc > "$previous"
python tools/audit_eastern_routes.py --compare-source "$previous"
```

The optional tests use local rasters and require NumPy and Rasterio. The relief test also requires SciPy and Shapely. Supply the 15 arc-second surface tile of [ETOPO 2022](https://doi.org/10.25921/fd45-gt74), the atlas mask, [JRC surface water occurrence 1.4](https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater) and [ESA WorldCover 2021 v200](https://esa-worldcover.org/en/release-worldcover-map-2021).

```sh
python tools/audit_eastern_routes.py --terrain ETOPO_2022_v1_15s_N45E045_surface.tif
python tools/audit_eastern_routes.py --water earth.u8 occurrence_40E_40Nv1_4_2021.tif ESA_WorldCover_10m_2021_v200_N33E042_Map.tif
```

The first command re-creates the two [Upper Media and Caspian Gates comparisons](eastern-iran.md#two-inferred-passages). The second compares the overlap near [Lake Habbaniyah](eastern-mesopotamia.md#the-north-inlet-of-lake-habbaniyah) against two modern observations. No output is written to the atlas.

## Verifying the local comparisons

These optional checks reproduce the inset bins, route controls and section matches against the supplied archive. The four [JRC occurrence inputs](https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater) must be the original 1.4 geographic rasters, ordered by northwest corner. Use `--lake-insets` instead of `--check-insets` only to rebuild the derived display file. The surface log is the output of the desktop transport replay.

```sh
python tools/audit_eastern_routes.py --archive road-network.tsv --surface-log checks.txt
python tools/audit_eastern_routes.py --terrain ETOPO_2022_v1_15s_N45E045_surface.tif --southern-tile ETOPO_2022_v1_15s_N30E045_surface.tif --anatolia ETOPO_2022_v1_15s_N45E030_surface.tif ETOPO_2022_v1_15s_N45E015_surface.tif --check-insets occurrence_40E_40Nv1_4_2021.tif occurrence_50E_30Nv1_4_2021.tif occurrence_30E_40Nv1_4_2021.tif occurrence_20E_40Nv1_4_2021.tif
```

The 1984–2021 comparisons credit the EC Joint Research Centre and Google. See [Pekel et al., Nature 540, 418–422](https://doi.org/10.1038/nature20584). Where specified, the model excludes ETOPO cells whose highest modern occurrence reaches 5 percent. At Lake Hazar it restricts that test to the connected lake. It leaves modern impoundments outside the barrier. It minimises horizontal travel distance weighted by 1 + 48 times squared slope on the smoothed 15 arc-second surface. Eight neighbours are available. The coordinates recorded in the regional articles are control assumptions. No traveller is claimed to have followed a calculated optimum.
