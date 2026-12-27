# Reference river axes

This file supplies linework for reading the landscape at close range. The linework is a generalized modern reference. A visible bend cannot establish the ancient channel, the perennial status of the stream in a particular century, or a physical river width. The [optional valley and width model](water-surfaces.md) builds a separate channel-form file. Its scale field supplies no direct evidence of historical width.

## Rebuild

Use Python 3.11 or later and the same environment and cache as [waterways](waterways.md). The river lines require three source archives, about 74 MB in total. Their SHA-256 hashes and download locations are shared with [waterways.py](../tools/waterways.py).

```powershell
python -m pip install numpy scipy rasterio "shapely>=2.1" pyogrio requests
python tools/river_axes.py --cache ../TerraCache/waterways --output ../Engineering/river-axes.tsv
```

The headerless ASCII TSV has one polyline per row. Its three fields are an English label, an integer priority and space-separated WGS84 `longitude,latitude` vertices in degrees. Source names lose diacritics for ASCII export. Blank names use `Unnamed river`. Names can repeat and do not identify connectivity. Follow the listed vertices only. A source loop can repeat its first vertex. Do not join rows across gaps. Five decimals limit serialization error. Natural Earth's 1:10 million cartographic generalization sets the actual level of detail.

| Priority | Natural Earth scale rank | Intended use |
| --- | --- | --- |
| 0 | 1-3 | Major river systems |
| 1 | 4-6 | Other large rivers |
| 2 | 7 and above | Remaining mapped reaches |

Priorities describe the source map's relative emphasis. No discharge, navigable depth, channel width or flow direction is encoded. The same river can have different ranks along its length.

## Screening rules

1. Use Natural Earth v5.0.0 records classified as `River`. Exclude all lake centerlines, explicitly intermittent rivers and canals. This is a source-class filter. Unmarked seasonal reaches and altered courses can remain.
2. Several constructed waterways carry the ordinary river class. Exclude Suez, Ismailiya, Panama, Caledonian, Volga-Don, White Sea and Moscow canal IDs. Drop the detached Jordan line south of 31.4 N that connects evaporation pans. Also leave out the [regulated Sio outlet](https://www.ovf.hu/kozep-dunantuli/vizgazdalkodas-vizszolgaltatas/vizrendezesi-feladatok) and the [late Hindiyah branch](https://repository.qu.edu.iq/wp-content/uploads/sites/31/2017/12/Holocene-Avulsions-of-the-Euphrates-River-in-the-Najaf-Area-of-Western-Mesopotamia.pdf#page=1). Keep the [natural Casiquiare connection](https://pubs.usgs.gov/publication/70000186) and the Shatt al-Hayy reference course discussed in [waterways](waterways.md#canal-and-reclamation-checks).
3. Merge only touching, unbranched parts in a single feature. Clip the resulting lines against 1,355 Natural Earth water features and all 35,295 Global Dam Watch reservoir polygons. A reservoir mask also removes any overlapping natural channel. This intentionally leaves gaps wherever the former course would require an independent reconstruction. The close-range axes never use lake connectors to span a removed impoundment.
4. Check intersections after decimal rounding. At a rounding overlap, recut locally with a 0.00002 degree numerical guard. Reject output if any positive-length intersection remains. Additional checks cover all three priorities, valid geometry, forbidden canal names and sample locations in the Suez, Ismailiya, Panama, Volga-Don and Dead Sea areas.

The reference run produced 9,237 parts with 255,055 vertices in a 4.86 MB file. The longest row has 1,160 vertices. A site may have several short rows along an irregular reservoir margin.

## River mouths at retained lakes

The dry TSV stops at vector shorelines. The renderer uses a separate 40-cell-per-degree water grid. Even when the two sources describe the same lake, a river can end on the dry side of the interpolated shoreline. At 56 terminals on 46 lakes, [the renderer](../src/drainage.h) can follow a short piece of the original Natural Earth lake centerline to reach that shoreline. These 109 additional line segments affect the reference strokes only. The TSV, lake mask, water levels and terrain remain unchanged.

The `lakeContact` table is a frozen selection for the sources listed here. Its keys and paths use integer longitude and latitude in units of 0.00001 degree. Comments list the zero-based record numbers in the Natural Earth rivers and lakes archives respectively. The rebuild command above regenerates the dry lines. If replacing either source, review the table separately using these checks.

1. Merge touching unbranched parts within each Natural Earth `Lake Centerline` record. Check both ends. Require a screened `River` end with the same `rivernum` within 0.001 degree and a single dry TSV terminal in that radius. Verify that the first two river vertices from that terminal follow the matching source river within 0.00002 degree. A shared name or a nearby water pixel alone cannot establish a connection.
2. Follow the original turns toward the lake. Round to five decimals and subdivide edges at intervals of at most 0.0005 degree. Stop at the first nearest-class 2 sample where the bilinear signed shoreline byte falls below −5. This small overlap avoids exposing a seam at zero distance. Omit terminals already below −5. Cap the path length at 0.05 degree, measured in the longitude and latitude plane. These tolerances control display at the grid scale and carry no physical width or accuracy estimate.
3. Require an unbroken intersection with exactly one Natural Earth `Lake` polygon, an endpoint inside it and at most 0.004 degree of the path outside it. Reject exits back onto land, overlaps with Global Dam Watch or GeoDAR reservoir polygons, and contact with mapped barriers or [screened canals](canal-inventory.md). The GeoDAR reservoir check uses World Cylindrical Equal Area (ESRI:54034). See [waterways](waterways.md) for the GeoDAR, HydroLAKES and Global Dam Watch credits and limitations.
4. At load time require an exact dry terminal key and a delta grid. Split every short segment at the water grid boundaries. Check the boundaries and each intervening cell. Allow only class 4 river cells followed by class 2 retained lake cells, or a path wholly within class 2. Reject any return to class 4, flagged delta, missing lake contact or endpoint that fails the signed distance test. A failed check drops the entire addition.

For example, the western Lake Geneva outlet follows Natural Earth record 932 from 6.13330 E, 46.20461 N toward 6.15917 E, 46.22933 N. The eastern river already reaches the interpolated lake. At the Sea of Galilee, record 533 supplies separate short contacts for the northern and southern Jordan. No line spans either lake. Unsupported gaps remain where the source lacks a matching centerline or a screen fails. These generalized contacts cannot locate an ancient bank or establish the age of an outlet.

## Sources and credit

- Made with Natural Earth. [Rivers and lake centerlines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) and [lakes and reservoirs](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), 1:10 million, version 5.0.0. [Public domain](https://www.naturalearthdata.com/about/terms-of-use/). The publisher describes smoothing and alignment with relief. Modern straightening, diversions, omissions and generalized deltas can persist.
- Lehner et al. (2024), [Global Dam Watch v1.0](https://doi.org/10.6084/m9.figshare.25988293.v1), [database](https://www.globaldamwatch.org/database), [technical documentation, section 4.1](https://ndownloader.figshare.com/files/47913739), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Modified use as an exclusion mask for the exported lines. Retain attribution when redistributing the result.

## Candidate delta cells

Use the independent `--floodplains` output to flag low-confidence positions for modern river strokes. Both outputs can be generated in one command, or either flag can be used alone.

```powershell
python tools/river_axes.py --cache ../TerraCache/waterways --output ../Engineering/river-axes.tsv --floodplains ../Engineering/floodplains.u8
```

The grid is derived from D. A. Edmonds, R. L. Caldwell, E. S. Brondizio and S. M. O. Siani (2020), [Coastal flooding will disproportionately impact people on river deltas](https://doi.org/10.1038/s41467-020-18531-4), Nature Communications 11, 4741, [supplementary workbook](https://static-content.springer.com/esm/art%3A10.1038%2Fs41467-020-18531-4/MediaObjects/41467_2020_18531_MOESM3_ESM.xlsx), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Retain this citation and indicate the transformations below. The workbook adds 652,104 bytes to the cache.

The authors identified five points per coastal delta from imagery available at the time of their study. The imagery dates vary. This build reads only the ID and five coordinate pairs from the first sheet. For each of the 2,174 records, the builder constructs the convex hull of the river mouth, delta node, two lateral shoreline points and outer basin point. Edges are straight in longitude and latitude. It checks unique identifiers, finite coordinates, longitude spans and nonzero polygon areas. The hulls are broad envelopes of possible deltaic activity. They can include open sea, uplands and abandoned ground. They omit many inland floodplains and do not describe a particular date or probability of avulsion.

`floodplains.u8` is a headerless 14,400 by 7,200 byte grid, 103,680,000 bytes, north to south and west to east. Cell centres are at `-180 + (column + 0.5) / 40` and `90 - (row + 0.5) / 40` degrees. Use nearest sampling. A value of **1** means a cell touches a mapped delta envelope. Even a small delta can flag a full cell. A value of **0** means the inventory missed that cell. It says nothing about channel stability. The reference build flags 164,317 cells and verifies the Nile, Ganges and Mississippi deltas plus two open-ocean controls. The grid is independent of the line file. It supplies no height correction, lake area, flood extent or replacement channel.

## Dated observations and remaining gaps

These examples explain the limits of the reference axes. They do not add channel coordinates to the TSV. Ages retain the studies' conventions. A ka is a thousand years. Cal BP counts calibrated years before 1950. Radiocarbon ages require calibration before comparison with calendar years.

| Study area | Direct evidence | Limit for a map of 1000 BCE to 500 CE |
| --- | --- | --- |
| Bengal, South Asia | [Sediment sections and dating](https://doi.org/10.1038/s41467-024-47786-4) show abandonment along an approximately 85 km Ganges channel belt around 2.5 ka. The authors associate the change with an earthquake. | One dated abandonment cannot locate all distributaries either side of the event. |
| Nile, North Africa | [Cores and age-depth data from Abu Qir Bay](https://doi.org/10.1016/j.margeo.2016.11.010) indicate a phase of erosion and sediment reworking at the Canopic mouth after roughly 500 BCE. | Compaction, subsidence and sediment redistribution prevent a simple back-projection of the modern coastline. |
| Rhine-Meuse, Europe | The [Rhine delta reconstruction, section 6.1.1](https://research-portal.uu.nl/files/37668272/late.pdf#page=31) places Waal and Nederrijn branching changes around 3,000 and 2,500 radiocarbon years BP. Older channels remained open through part of the subsequent transition. | A binary change of the main axis would erase overlapping channel activity. |
| Lower Mississippi, North America | [Lafourche sediment chronology](https://pmc.ncbi.nlm.nih.gov/articles/PMC5895445/) indicates subdelta growth from about 1.6 to 0.6 ka ago, followed during that interval by a period of shared discharge with the modern lobe. | Only the beginning overlaps the end of the simulation. Today's outlet cannot identify earlier distributaries. |
| Lake Titicaca, South America | [Sediment cores and shoreline indicators](https://doi.org/10.1073/pnas.2215882120) suggest fluctuations around 3,798 m in 1300-700 BCE and 3,801 m in 700 BCE-500 CE. | These are phase averages. The separate [Lago Menor scenario](titicaca.md) uses dated bins with a model error envelope and modern bathymetry. |
| Jack Smith Lake, Australia | [Estuarine sediments and barrier reconstruction](https://doi.org/10.1002/esp.70288) place closure of the ocean entrance at roughly 2,500-2,000 cal BP. | The interval spans centuries. A precise date, channel width or lake edge is unresolved. |
