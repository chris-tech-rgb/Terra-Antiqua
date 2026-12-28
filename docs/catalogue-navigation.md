# Directory navigation and editorial checks

## Reading and searching

Open **Directory** in the upper toolbar. **All entries** is a shortcut to the entire alphabetized index. It includes records with no named object on the globe. The six subject folders have different purposes.

| Folder | Contents |
| --- | --- |
| Physical geography | Water systems, seas and coasts, landforms, seafloor relief and tectonic setting |
| Regional geography | World regions, with links to existing landmasses, islands and waters |
| Human geography | Ancient harbours, waterworks and reservoir sites already represented in the local edition |
| Evidence & sources | Field sites, hydroclimate, lake, ice and sea-level records, and water studies |
| Geographic changes | Changes in rivers, lakes, coasts, ice or volcanic relief, and changes involving works or harbours |
| [Map key guide](legend-links.md) | Meanings of symbols, colours, classes, scales, scenarios and data gaps |

For example, choose **Physical geography → Water systems → Rivers** and search for Yellow River. Typing in a leaf list filters that list. **All** retains the query and removes the filter. **Ctrl+F** opens global search and selects the query for replacement. Use **Back** or **Forward** for reading history. The up arrow opens the parent level. From an article it finds the object's position in its category. Following a link or changing folders does not reposition the globe. Only explicit map commands such as **Locate** or a dated comparison request a different view.

The directory sorts folders and entries using Windows locale collation. Stable identifiers distinguish identical titles. Unnamed records follow named ones. A record has one primary place in the tree. Cross-references allow several ways to reach that same record. A natural bay and a documented harbour facility are separate subjects. An engineered change can link to a natural lake without reclassifying the lake. The hierarchy does not affect map label switches.

## Data rules

- The source category and stable identifier determine the browse facet in `src/catalogue_tree.h`. Keep source categories intact for maps, label filters, geometry, evidence and selection. Use reviewed identifiers to split mixed categories. New site and transition records without a specific mapping remain discoverable under the appropriate research folder. Empty folders are omitted.
- Keep original-language evidence and source titles literal. Bind a body mention with an explicit target or an entry-specific `article-links.tsv` rule. Use `object-links.tsv` for a relationship without a textual mention. Validate the two objects independently. A similar name, shared coordinates or proximity alone cannot establish identity. Prefer the longest curated phrase. Skip a conflicting identification. Resolve each language separately.
- A search form provides access and does not date a name. A source record and a change summary derived from it do not provide independent confirmation. A geometry span does not establish river length or ancient limits. Site coordinates, a lake group and a single mapped basin require different explanations.
- Keep physical landmasses in the reading index. The Eurasian mainland entry points to the [Atlantic and Pacific land margins](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) and links to the Ob drainage system and Himalayan foreland. The relationship of the Ural River to the Ural Mountains concerns its [headwaters](https://unece.org/DAM/env/epr/epr_studies/kazakhstan%20II.pdf#page=165). None of these references establishes a precise ancient shoreline or route.

## Scope of the physical index

In **Landforms → Mainlands**, the six names follow the [physical mainland convention in this geography text, p. 2](https://www.tup.tsinghua.edu.cn/upload/books/yz/069538-01.pdf#page=2). The set comprises Eurasia, Africa, North America, South America, Australia and Antarctica. A mainland excludes adjacent islands. Two mainlands can meet across an isthmus. These entries have no geometry, map action, label, outline or position on the globe.

In **Seas and coasts → Oceans**, five existing index records follow the [NOAA five-ocean convention](https://oceanservice.noaa.gov/facts/howmanyoceans.html), including the Southern Ocean. Other conventions exist. Search for each of the [five Great Lakes](https://www.ijc.org/sites/default/files/M4.pdf#page=26) under **Water systems**. The lake group, individual lakes, waterways and falls retain separate identities. The two indexed parts of the Vistula Lagoon refer to [one physical lagoon](https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86). The [lower St. Lawrence estuary](https://waves-vagues.dfo-mpo.gc.ca/Library/214822.pdf#page=22) has a marine anchor separate from the upstream river. The [Rio de la Plata](https://science.nasa.gov/earth/earth-observatory/rio-de-la-plata-4028/) is filed with estuaries.

The full local edition adds named marine reference points for the Bering, Hormuz, Dover, Messina, Sunda, Lombok, Kerch, Fram and Luzon passages in its research object table. The source and index names remain in the data edition. These points identify passages without assigning a precise channel, former coastline, historical name or depth. When an object is missing from a smaller edition the reader skips its supplemental note. No synthetic shapes are added.

The full edition used for verification has 40,150 index records across 56 nonempty leaves. Of these, 39,258 belong to physical geography, 23 to human geography, 688 to evidence and sources, 87 to changes, seven to regional geography and 87 to the map key guide. This includes mapped parts, studies and anonymous objects. It is not a count of unique named features. The five ocean names, six mainland names and five Great Lakes are bounded sets under the conventions above. The passages, landforms, lagoons and other open classes are selective. No regional reconstruction or date-dependent hydrology is derived from these general descriptions.

## Reading order and coverage

The first paragraph identifies the subject and puts it in its physical setting. The six mainland overviews connect relief to drainage, ice flow or the adjoining seas. For example, the [Australian Antarctic Program](https://www.antarctica.gov.au/about-antarctica/geography-and-geology/geology/) describes the role of the Transantarctic Mountains. The [West Siberian Plain](https://science.nasa.gov/earth/earth-observatory/west-siberian-plain-6160/) gives a physical setting for the northward drainage of Eurasia.

**Physical geography → Landforms → Physical regions** brings together the Indian subcontinent, Siberia, Patagonia and the Karoo. Each spans several landforms. Keep the six mainlands in their separate folder. The directory assigns these four regional features by stable ID at load time, including on existing editions. Their map classes remain unchanged.

The Indian subcontinent (region-725) is a physical region of the Eurasian mainland. [Yang et al. (2023), introduction](https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml) discuss regional names, relief and a wider geographical usage including islands. Compare the independently indexed [Indian Plate](https://doi.org/10.5281/zenodo.6586972). The Indian subcontinent has no marker, map label, click target on the globe, profile action or hard perimeter.

**Regional geography → World regions** is a second way to find related features. The seven guides are Africa, Antarctica, Asia, Europe, North America, Oceania and South America. They are searchable, directory-only articles. Asia and Europe both lead to the existing Eurasian mainland. A reader can move from Oceania to the Australian mainland, New Guinea and the Pacific. Examples can overlap. They imply no fixed membership, ancient terminology, polygons or map targets.

Naming conventions vary. [National Geographic on continents and islands](https://education.nationalgeographic.org/resource/Continent/?hl=en_US) names Australia in its continental list. This directory uses the broader [Oceania grouping](https://education.nationalgeographic.org/resource/oceania-physical-geography/) for its regional guide and uses the Australian mainland for the landmass. [Tsinghua University Press, p. 2](https://www.tup.tsinghua.edu.cn/upload/books/yz/069538-01.pdf#page=2) documents the corresponding seven names in the local edition.

The earlier regional revision retained all 40,056 previous IDs with their titles and source classes. The seven world-region records have stable keys beginning with `world-`. The additional editorial pass revises 28 existing introductions selected from a prior short-text review. These cover 14 island or archipelago records, six rivers and eight seas, bays or straits. Sources in `src/regional_guides.h` describe physical setting, including [NOAA on the Sargasso Sea](https://oceanservice.noaa.gov/facts/sargassosea.html), [NASA on the Orinoco bifurcation](https://science.nasa.gov/earth/earth-observatory/when-rivers-take-a-weird-turn-154394/) and [ESA on the Po](https://www.esa.int/media/po-river-dries-up). A present-day observation can help explain landforms but cannot by itself date a former channel or establish an ancient ice margin. Keep the same key when revising a paragraph. Translate its entire link-bearing text locally and check both versions against the same destinations.

The checked local edition contains 276 individually sourced introductions, including 87 map concepts, the six mainlands, the subcontinent, connected landforms, waterways and 20 harbour sites. Shared rules for the rest draw on each record's actual information. The 30,624 standalone HydroLAKES joins include 86 regulated lakes and eight records coded as reservoirs. The 5,501 undersea and structural records use 70 source type labels. A source type can describe a characteristic shape without measuring the individual feature. The counts describe this edition and include neither a completeness claim nor manual verification of every entry.

For a field site the opening identifies the local evidence. For a change it describes the process before showing the dated comparison controls. A harbour has a geographic introduction followed by dated evidence and its original citation. The broad location attached to a work may only locate its river. Keep assessments of former water levels separate from reference measurements. Sparse entries use indexed coordinates, form, span or explicitly recorded connections. A map location cannot document an ancient name, a river's direction or the depth at the bottom of a trench. See the [IHO-IOC B-6 definitions](https://iho.int/uploads/user/pubs/bathy/B-6_e4.2.0_2019-ENG-CHN.pdf) for the modern undersea terminology. Historical testimony and observations remain separate from the geographic introductions.

## Updating a local reading edition

1. Maintain both the authored summary and the translated key for the same stable object ID. Mark a link with two opening brackets, the target ID, a colon, the readable label and two closing brackets. Keep citation URLs attached to that object. Language files and data stay local.
2. Optionally install a UTF-8 tab-separated file named `reading-edits.tsv` alongside `interface-language.tsv`. Its header is `table`, `key`, `field`, `original`, `replacement`. Use a table basename, its first column, a zero-based field number and an exact before/after value. Tab and newline characters are not permitted within a field. The reader accepts only the editorial columns listed in `src/model.h`. Source dates, coordinates, raw observations and attestations stay in their original files. A changed base string causes a stale correction to be skipped. Reconcile it against the current source before deploying. Keep separate copies of the previous package.
3. Use the original [HydroLAKES v1.0 polygons](https://www.hydrosheds.org/products/hydrolakes) archive for the optional lake table. Run `python tools/lake_context.py objects.tsv HydroLAKES_polys_v10_shp.zip reading-lakes.tsv` against the selected edition in staging. The command refuses an existing output. Install the result alongside the language file. The join uses original IDs for standalone HydroLAKES records. The desktop checks the anchor and source. Mixed-source shapes have no one-to-one measurement assigned. The [technical documentation](https://data.hydrosheds.org/file/technical-documentation/HydroLAKES_TechDoc_v10.pdf#page=14) explains area, elevation and regulation classes. These values describe modern reference surfaces. They do not establish a lake's former presence or stage.
4. Run the checks below with a matching local edition. The readings check records the number of applied fields and the number of matched water bodies. Compare both against the staged tables. To roll back, restore the previous executable and matching language file and revert both optional tables. Leave the active research edition and user preferences intact.

## Reproduction

Build as described in the [README](../README.md). Use a separate test output directory and the matching local data edition. The full directory test assumes both language resources and the named entries used in the checks. The public source distribution excludes the private multilingual tables. No test should write a live preference.

```powershell
$env:TERRA_TEST_OUTPUT = Join-Path $PWD 'review'
foreach ($name in 'key-links', 'readings', 'world-index', 'catalogue', 'directory', 'names', 'chrome', 'hints', 'export') {
    $p = Start-Process -FilePath '.\Terra Antiqua.exe' -ArgumentList "--verify-$name" -WindowStyle Hidden -Wait -PassThru
    if ($p.ExitCode -ne 0) { throw "Check failed for $name" }
}
```

The world index check walks the seven guides and the six mainlands, exercises links to physical records, searches both languages and excludes these directory-only entries from label candidates at five scales. The readings check captures regular and narrow views, opens the Indian subcontinent from the regional list, its parent mainland, aliases and related landforms and exercises history during playback. Run `python tools/check_readings.py review/Catalogue` after the catalogue check to compare both exported lists of first paragraphs and target IDs. It writes `opening-review.tsv` with prompts for manual verification. A sparse regional description is just one possible warning. This diagnostic cannot verify the scientific truth, relevance, completeness or fluency of a paragraph.

The world index check verifies bilingual name lookup and physical references, follows the first body link of each mainland and checks that mainland records cannot enter label candidates. It tests the nine passage labels, clicked destinations and marine class at 1000 BCE, 300 BCE, 1 CE and 500 CE. Those samples test placement only.

The catalogue check builds each localized article through its paragraph composer and writes tab-separated per-ID target lists into the Catalogue output directory. It checks folder counts, duplicate membership, missing links to recorded relations, invalid targets, overlap, self-links, unresolved markup and replacement characters. A second pass uses real DirectWrite hit rectangles and client clicks for selected entries, including a wrapped link in the alternate language. The window test captures both panels, menu, navigation, tools and time controls at several client sizes. The hidden test uses explicit UI scaling inputs for the scale sweep and the native window style for the full screen round trip.

Review body relevance separately. A valid ID can still refer to the wrong namesake. A reachable article can contain only catalogue metadata and limitations. Automated checks do not establish the accuracy of each study, prove every mention has been identified, or replace individual editorial review.
