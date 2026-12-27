# Recovering inland breaks in schematic rivers

[The original axes](river-axes.md) were split at every Natural Earth lake outline and Global Dam Watch reservoir. This also removed some natural river paths where the display omits a modern reservoir. [The valley fit](valley-axes.md) preserves endpoints. Consequently it cannot fill these breaks, even if the adjacent paths now follow the valley.

[The connector builder](../tools/inland_links.py) produces **additional cartographic linework**. It leaves installed files, terrain heights, water masks and existing endpoints intact. A recovered link suggests continuity of drainage. It does not locate an ancient riverbed, imply an uninterrupted exposed channel or date the inundation. A reservoir may cover earlier lakes as well as river valleys.

## Build and inspect

Use Python 3.11 or newer with the [waterways dependencies](waterways.md), including Shapely 2.1 or newer. The tool reads the six original, checksum-verified archives in the water cache, the [canal screening lines](canal-inventory.md) and three installed files in `Data/engineering`. They are `river-axes.tsv`, [`channel-form.tsv` and `lake-margins.bin`](water-surfaces.md). Run from the checkout root. Supply a separate staging folder outside the installed data.

```powershell
python -B tools/inland_links.py --data ../TerraDesktop/Data --water ../TerraCache/waterways --canals ../Engineering/canals.tsv --output ../Candidates/inland-links.tsv
```

The output is headerless ASCII, using the same four tab-separated fields as the channel file. Each row gives a label, source priority, space-separated longitude,latitude pairs and one signed scale per vertex. Both endpoint positions exactly match existing channel terminals. Scale magnitudes match their terminal neighbours and taper toward the priority default in logarithmic space over 5.5 km where there are intermediate vertices. Every sign is negative, marking the scales as illustrative. Keep the original channel file and draw these links once alongside it.

The adjacent `inland-links.json` contains a SHA-256 of the channel file, exclusion counts and one audit entry per connector in file order. The two `rows` are one-based channel row numbers. The two `terminals` use 0 for the first vertex and 1 for the last. Source feature indices are zero-based in the pinned Natural Earth file. The river number, optional lake centre-line feature, intersected GDW dam identifiers and approximate length in kilometres allow inspection without matching by name.

## Eligibility

First match each **pre-fit** river fragment against a unique Natural Earth River part by label, priority, both endpoint projections and along-line length. Require its endpoints to remain identical in the channel file. The method retains the exclusions in [river_axes.py](../tools/river_axes.py), including known canals, intermittent lines and the disconnected Jordan segment in the southern evaporation ponds.

- **River**. Order fragments on their own source part. Recover the original vertices between adjacent clipped intervals when supported by a mapped reservoir or ordinary GDW dam polygon. A 0.00002 degree buffer used in the source clip can cause a longer apparent gap at a shallow crossing. For uncovered pieces longer than 0.00009 degrees, require a total length up to 0.0015 degrees with samples no more than 0.000035 degrees from the polygon. Some dams have incomplete dates. In this case the explicit source River path supplies the drainage evidence. A blank lake-control field or uncertain dam date cannot establish a pre-dam history.
- **Centre**. Follow a mapped lake centre line only when each end has a unique continuation within 0.0006 degrees on the same numbered river and the flanking river names agree. Include the original clipped river tails. Require at least 91% of the line in excluded impoundments, no uncovered interval longer than 0.012 degrees and at least 65% in one documented modern dam footprint. Use the [GDW year and source screen](waterways.md), which excludes unknown dates and upper-bound-only records. These fractions measure mapped overlap in coordinate space.
- **Junction**. Short seams in one multipart River feature can be closed when two otherwise uncut endpoints are within 0.00018 degrees (at most about 20 m), both headings point into the gap and the continuation turns no more than 60 degrees in map coordinates. Reject third branches and nearby mapped impoundments. Never span an arbitrary gap between rivers with the same name.

Reject overlaps with retained lake polygons, non-reservoir Natural Earth lakes, GDW controlled or ambiguous lake footprints and the rendered inland margin sampled every 0.001 degrees or less. Exclude candidates close to known canals. Reject self-intersection, new mid-channel intersections, overlapping linework and conflicting uses of one terminal. These checks cannot detect every small lake, unmapped diversion or old basin. The generalized geometry can still cross a spur, and the global lake layer omits some small natural waters. The algorithm leaves unsupported breaks unresolved.

## Reference run


The installed input contained 9,237 channel rows. The tool could not assign 76 original fragments uniquely. It evaluated 7,545 proposed links and kept 6,983 across 436 Natural Earth river numbers. Of these, 6,931 recover missing River segments, 33 follow reservoir centre lines and 19 close multipart seams. The seams measure about 4.7 to 16.7 m. The 33 centre lines include much longer approximations, such as the Nile through Lake Nasser and the Volga through several modern reservoirs.

A separate readback verified every endpoint, width magnitude and negative sign. Counting components by **exact endpoint coincidence only** gives 8,878 before and 1,895 after. This is a file continuity diagnostic. It ignores interior confluences, coast contacts and flow paths through lakes. It cannot count drainage basins.

| Channel label | Links added | Endpoint components before and after | Interpretation |
| --- | ---: | --- | --- |
| Rhone | 15 | 18 to 3 | Restores mapped river cuts including Genissiat. Leaves Lake Geneva open and preserves a separate delta branch. |
| Durance | 6 | 7 to 1 | Four clips at Serre-Poncon and two farther downstream. |
| Po | 0 | 1 to 1 | The two original parts already meet at 7.64746 E, 44.83906 N. |
| Adige | 1 | 2 to 1 | Restores drainage across the clipped Reschen footprint. The surviving Haidersee is farther south. |

The Adige example illustrates a limitation. [South Tyrol provincial records](https://news.provinz.bz.it/de/news-archive/304544) identify three lakes before impoundment in 1950. [The regional history](https://www.suedtirol.info/it/it/informazioni/questo-e-l-alto-adige/la-nostra-storia/storia-lago-di-resia) describes how the reservoir joined two of them. The [provincial lake inventory](https://umwelt.provinz.bz.it/de/wasser/suedtiroler-seen/haidersee) identifies a separate natural lake on the Adige. A line across the modern impoundment cannot distinguish the ancient lake reaches from the intervening river. Do not use it to classify land or erase lake water.

## Sources and reuse

- [Natural Earth river and lake centre lines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) and [lake outlines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), 1:10 million, public domain. The added paths are clipped and rejoined interpretations.
- [Water source credits and screening](waterways.md#public-sources-and-transformations) cover Global Dam Watch v1.0 by Lehner et al., GeoDAR v1.1 by Wang et al. and HydroLAKES by Messager et al., each under CC BY 4.0. They bound eligibility and do not supply ancient channels.
- Terminal scales derive in part from the [channel-scale processing](water-surfaces.md#width-and-form) of Allen and Pavelsky (2018), [GRWL](https://zenodo.org/records/18624542), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). All connector scales are transitions. Retain the [canal inventory credits](canal-inventory.md) when reusing its screening data.
