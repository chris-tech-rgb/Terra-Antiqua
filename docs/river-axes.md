# Reference river axes

This file supplies linework for reading the landscape at close range. The linework is a generalized modern reference. A visible bend cannot establish the ancient channel, the perennial status of the stream in a particular century, or a physical river width. Keep the stroke separate from dated evidence and elevation data.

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
