# Rhine and Meuse delta channel belts

[The regional generator](../tools/rhine_channels.py) draws schematic axes through **mapped active channel belts**. These are areas occupied over time by a migrating channel. Their full width would greatly overstate the simultaneous area of open water. The exported 100 m stroke is illustrative throughout. Neither exact banks, discharge, bed elevation nor uninterrupted flow within an individual year can be inferred.

## Data and dates

Adapted from K. M. Cohen, E. Stouthamer, H. J. Pierik and A. H. Geurts (2012), [Digitaal Basisbestand Paleogeografie van de Rijn-Maas Delta](https://doi.org/10.17026/dans-x7g-sjtw), Utrecht University, DANS, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The processing selects dates and classes, projects and rasterises polygons, extracts and simplifies axes and derives a display mask. Retain these credits and the notices for [the modern channel references](water-surfaces.md).

The [report, pp. 23 and 27](https://archaeology.datastations.nl/api/access/datafile/3041750#page=23) explains that field suffixes are uncalibrated radiocarbon ages. The [archived time-series layer](https://archaeology.datastations.nl/api/access/datafile/3041962) supplies the authors' own calendar equivalents. The builder checks those labels. A display year selects the nearest source snapshot. Boundaries halfway between snapshots are display choices, never measured dates of avulsion.

| Inclusive display years | Approximate source date | Field |
| --- | --- | --- |
| 1000 to 775 BCE | 900 BCE | T2750 |
| 774 to 475 BCE | 650 BCE | T2500 |
| 474 to 175 BCE | 300 BCE | T2250 |
| 174 BCE to 25 CE | 50 BCE | T2050 |
| 26 to 200 CE | 100 CE | T1900 |
| 201 to 425 CE | 300 CE | T1750 |
| 426 to 500 CE | Earlier network checked against 550 CE | T1750 with T1500 |

The calendar has no year zero. For 426 to 500 CE the tool retains the 300 CE network. Segments that still lie in mapped active belts in the later snapshot remain active. Others are marked possible. A first appearance in the 550 CE layer never introduces a new branch. This also avoids showing the fully connected Gelderse IJssel too early. [The first-millennium synthesis, section 3.2 and figures 4 and 5](https://www.cambridge.org/core/journals/netherlands-journal-of-geosciences/article/landscape-changes-and-humanlandscape-interaction-during-the-first-millennium-ad-in-the-netherlands/3664067EC3153C9C9B99EBB4871CB770) discusses the opening of the Lek and Hollandse IJssel, the gradual shift away from the Old Rhine and the later northern connection.

## Reproduce

Use Python 3.11 or newer with NumPy, SciPy, Rasterio, Shapely 2, Pyogrio, Requests and scikit-image. The reference run used scikit-image 0.26.0. The staging folder must contain the modern `river-network.tsv` and matching [`river-ids.tsv`](gazetteer.md). The cache needs about 66 MB for five pinned public files. After download the tool verifies SHA-256 and can run offline.

```powershell
python -m pip install scikit-image==0.26.0
python -B tools/rhine_channels.py --cache ../TerraCache/rhine --pack ../Stage
```

1. Use the 6,607 delta polygons in the release version of TYDSERIE, projected in RD New (EPSG:28992). Codes 2 and 7 mean active, including ground subsequently eroded. Exclude abandoned belts (1 and 6) and crevasse or infill areas (3, 4, 8 and 9). A former course may still retain water or sediment even when it is no longer a major through-channel.
2. Burn intersected 50 m cells, close tiny enclosed holes under 18 cells, thin by skeletonisation, prune short terminal spurs and simplify the resulting graph. Retain shared endpoints. This creates representative routes. Adjacent belts may merge and short arms can disappear. The western ends are limited by mapped support. The method does not extend them through an unobserved estuary.
3. Match eastern approaches for the Rhine and Meuse only, with a maximum transverse reach of 1 km. Where the reference crosses a modern split before reaching the earliest mapped approach, retain the approach as an explicit transition and suppress the modern branch. The measured lateral joins range from about 11 to 888 m. The short transitions follow the reference into the mapped network and carry the status `possible`.
4. The mask starts with the full study footprint, including ground with no active arm at a particular date. Suppress the six listed modern identities through this domain, with narrow guards over boundary notches. Leave the upstream approaches visible up to the joins. This prevents modern channels from reappearing at the site of a former branch. The mask provides no water classification and must never cut terrain or erase unrelated tributaries.

## File contract and checks

`channels-dated.tsv` gives system, inclusive signed first and last years, status, graphical width in metres and a space-separated list of WGS84 longitude,latitude pairs. Draw rows of the selected window only. The 1,553 rows include 1,429 active and 124 possible segments. `exclusion-dutch.tsv` lists the associated masks and the exact reference identifiers to suppress. Each mask is an unsigned byte grid of 3,000 by 1,400 cells, west to east and north to south, with geographic outer edges given in the index. The byte 255 suppresses the listed modern proxies and 0 retains them. Use short steps through the mask along long modern segments. The last two windows share a mask.

The reference readback found valid, simple paths and one mask transition at each upstream approach in every window. Compare **300 BCE against 300 CE** near 4.92 E, 52.01 N. The Lek path at 4.936094 E, 51.959491 N appears in the later view. The Linschoten path near 4.900124 E, 52.057354 N drops from the active network. An Old Rhine path at 4.716846 E, 52.106447 N remains in both. These are reproducible screen checks within the model and carry no survey accuracy.
