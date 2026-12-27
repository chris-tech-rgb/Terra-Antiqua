# Directory navigation and editorial checks

## Reading and searching

Open **Directory** in the upper toolbar. **All entries** is a shortcut to the entire alphabetized index. It includes records with no named object on the globe. The four subject folders have different purposes.

| Folder | Contents |
| --- | --- |
| Physical geography | Water systems, seas and coasts, landforms, seafloor relief and tectonic setting |
| Human geography | Ancient harbours, waterworks and reservoir sites already represented in the local edition |
| Evidence & sources | Field sites, hydroclimate, lake, ice and sea-level records, and water studies |
| Geographic changes | Changes in rivers, lakes, coasts, ice or volcanic relief, and changes involving works or harbours |

For example, choose **Physical geography → Water systems → Rivers** and search for Yellow River. Typing in a leaf list filters that list. **All** retains the query and removes the filter. **Ctrl+F** opens global search and selects the query for replacement. Use **Back** or **Forward** for reading history. The up arrow opens the parent level. From an article it finds the object's position in its category. Following a link or changing folders does not reposition the globe. Only explicit map commands such as **Locate** or a dated comparison request a different view.

The directory sorts folders and entries using Windows locale collation. Stable identifiers distinguish identical titles. Unnamed records follow named ones. A record has one primary place in the tree. Cross-references allow several ways to reach that same record. A natural bay and a documented harbour facility are separate subjects. An engineered change can link to a natural lake without reclassifying the lake. The hierarchy does not affect map label switches.

## Data rules

- The source category and stable identifier determine the browse facet in `src/catalogue_tree.h`. Keep source categories intact for maps, label filters, geometry, evidence and selection. Use reviewed identifiers to split mixed categories. New site and transition records without a specific mapping remain discoverable under the appropriate research folder. Empty folders are omitted.
- Keep original-language evidence and source titles literal. Bind a body mention with an explicit target or an entry-specific `article-links.tsv` rule. Use `object-links.tsv` for a relationship without a textual mention. Validate the two objects independently. A similar name, shared coordinates or proximity alone cannot establish identity. Prefer the longest curated phrase. Skip a conflicting identification. Resolve each language separately.
- A search form provides access and does not date a name. A source record and a change summary derived from it do not provide independent confirmation. A geometry span does not establish river length or ancient limits. Site coordinates, a lake group and a single mapped basin require different explanations.
- Keep physical landmasses in the reading index. The Eurasian mainland entry points to the [Atlantic and Pacific land margins](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) and distinguishes the continuous landmass from [tectonic plate geometry](https://zenodo.org/records/6586972). The relationship of the Ural River to the Ural Mountains concerns its [headwaters](https://unece.org/DAM/env/epr/epr_studies/kazakhstan%20II.pdf#page=165). None of these references establishes a precise ancient shoreline or route.

## Scope of the physical index

In **Landforms → Mainlands**, the six names follow the [physical mainland convention in this geography text, p. 2](https://www.tup.tsinghua.edu.cn/upload/books/yz/069538-01.pdf#page=2). The set comprises Eurasia, Africa, North America, South America, Australia and Antarctica. A mainland excludes adjacent islands. Two mainlands can meet across an isthmus. These entries have no geometry, map action, label, outline or position on the globe.

In **Seas and coasts → Oceans**, five existing index records follow the [NOAA five-ocean convention](https://oceanservice.noaa.gov/facts/howmanyoceans.html), including the Southern Ocean. Other conventions exist. Search for each of the [five Great Lakes](https://www.ijc.org/sites/default/files/M4.pdf#page=26) under **Water systems**. The lake group, individual lakes, waterways and falls retain separate identities. The two indexed parts of the Vistula Lagoon refer to [one physical lagoon](https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86). The [lower St. Lawrence estuary](https://waves-vagues.dfo-mpo.gc.ca/Library/214822.pdf#page=22) has a marine anchor separate from the upstream river. The [Rio de la Plata](https://science.nasa.gov/earth/earth-observatory/rio-de-la-plata-4028/) is filed with estuaries.

The full local edition adds named marine reference points for the Bering, Hormuz, Dover, Messina, Sunda, Lombok, Kerch, Fram and Luzon passages in its research object table. The source and index names remain in the data edition. These points identify passages without assigning a precise channel, former coastline, historical name or depth. When an object is missing from a smaller edition the reader skips its supplemental note. No synthetic shapes are added.

The full edition used for verification has 40,056 index records across 47 nonempty leaves. Of these, 39,258 belong to physical geography, 23 to human geography, 688 to evidence and sources and 87 to changes. This includes mapped parts, studies and anonymous objects. It is not a count of unique named features. The five ocean names, six mainland names and five Great Lakes are bounded sets under the conventions above. The passages, landforms, lagoons and other open classes are selective. No regional reconstruction or date-dependent hydrology is derived from these general descriptions.

## Reproduction

Build as described in the [README](../README.md). Use a separate test output directory and the matching local data edition. The full directory test assumes both language resources and the named entries used in the checks. The public source distribution excludes the private multilingual tables. No test should write a live preference.

```powershell
$env:TERRA_TEST_OUTPUT = Join-Path $PWD 'review'
foreach ($name in 'world-index', 'catalogue', 'directory', 'names', 'chrome', 'hints', 'export') {
    $p = Start-Process -FilePath '.\Terra Antiqua.exe' -ArgumentList "--verify-$name" -WindowStyle Hidden -Wait -PassThru
    if ($p.ExitCode -ne 0) { throw "Check failed for $name" }
}
```

The world index check verifies bilingual name lookup and physical references, follows the first body link of each mainland and checks that mainland records cannot enter label candidates. It tests the nine passage labels, clicked destinations and marine class at 1000 BCE, 300 BCE, 1 CE and 500 CE. Those samples test placement only.

The catalogue check builds each localized article through its paragraph composer and writes tab-separated per-ID target lists into the Catalogue output directory. It checks folder counts, duplicate membership, missing links to recorded relations, invalid targets, overlap, self-links, unresolved markup and replacement characters. A second pass uses real DirectWrite hit rectangles and client clicks for selected entries, including a wrapped link in the alternate language. The window test captures both panels, menu, navigation, tools and time controls at several client sizes. The hidden test uses explicit UI scaling inputs for the scale sweep and the native window style for the full screen round trip.

Review body relevance separately. A valid ID can still refer to the wrong namesake. A reachable article can contain only catalogue metadata and limitations. Automated checks do not establish the accuracy of each study, prove every mention has been identified, or replace individual editorial review.
