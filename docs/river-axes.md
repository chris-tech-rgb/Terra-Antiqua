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

The dry TSV stops at vector shorelines. Both the 40-sample-per-degree water grid and the optional 240-sample-per-degree inland margin can place a shoreline on the other side of a river terminal. [The renderer](../src/drainage.h) has 84 short contacts on 66 Natural Earth lake records, comprising 162 segments before corner rounding. They follow the original lake centerline toward the first common water position. They leave the TSV, lake area, terrain and water levels unchanged.

### Rebuild and inspect

Use the [waterways](waterways.md) cache and dependencies with the unmodified water rasters under `--data`. Supply the [canal inventory](canal-inventory.md) and a matching engineering pack containing `river-axes.tsv`, `floodplains.u8`, [lake-margins.bin](../tools/lake_margins.py) and any water edits. The script applies edits to private memory maps. It checks the endpoint inventory in `channel-form.tsv` if present.

```powershell
python tools/lake_contacts.py --cache ../TerraCache/waterways --data ../Data --pack ../Engineering --canals ../Engineering/canals.tsv --output ../LakeAudit --check src/drainage.h
```

[The builder](../tools/lake_contacts.py) writes `contacts.inc` with the initializer rows for `lakeContact`, `contacts.tsv` with both shore measurements, `endpoints.tsv` with one classification per row end, and `summary.txt` with totals. The optional `--check` compares the sorted reconstruction, including all vertices and source record numbers, to the embedded table. It never rewrites the header. Review differences before replacing the initializer rows. Coordinates in the table are integer longitude and latitude in units of 0.00001 degree. Comments identify zero-based river centerline and lake records respectively.

### Selection and checks

1. Consider both ends of each merged, unbranched Natural Earth `Lake Centerline` part. Require a single dry TSV terminal within 0.001 degree and an original eligible `River` end with the same `rivernum` within 0.001 degree of both. Verify that the terminal and adjacent vertex follow that river part within 0.00002 degree. A shared river name or nearby water pixel alone cannot establish connectivity.
2. Exclude class 2 terminals already well inside both water layers (coarse signed byte below −5 and fine byte below −1). Follow the source vertices rounded to five decimals and probe each edge at intervals of at most 0.0005 degree before rounding. Stop at the first class 2 position inside a mapped lake where the bilinear coarse byte is below −2 and the fine byte is below −1. These small overlaps allow the two margins to differ. A coarse-only test can leave a dry gap in the close view. Limit total length to 0.05 degree in the longitude and latitude plane.
3. Require one continuous intersection with exactly one Natural Earth `Lake` or `Alkaline Lake` polygon and at most 0.004 degree outside it. Reject intersections with Global Dam Watch or GeoDAR reservoirs. Keep clear of mapped barriers by 0.001 degree and screened canals by 0.02 degree. The GeoDAR reservoir test uses World Cylindrical Equal Area (ESRI:54034). See [waterways](waterways.md) for HydroLAKES, Global Dam Watch and GeoDAR credits. These angular tolerances are display and exclusion rules. They give no physical channel width or positional accuracy.
4. Split the path at water cell boundaries and check the cuts and intervening cells. Allow class 4 river cells followed by class 2 retained lake cells, or class 2 throughout. Reject dry ground, a return to class 4 after entry, sea, reservoir classes, delta flags or a reversal of the coarse water sign after entry. The renderer rechecks the terminal key, crossed cells, marine support and coarse target before drawing.
5. Independently sample the quantized targets in both distance fields and verify that the full close-view blend is underwater. Both signs remain negative at intermediate blends. Of the 84 targets, 71 also fall within an unsmoothed retained HydroLAKES polygon. The other 13 lie at most 0.00139 degree from one, about a third of a fine cell. Generalization and raster sampling can shift a shoreline within that distance. None of these contacts establishes the ancient location of a bank or the date of an outlet.

### Endpoint audit

The 9,237 polylines have 18,474 ends counted individually, including shared vertices, source splits and cuts around reservoirs. The reference audit checks proximity within 0.05 degree to a Natural Earth lake or alkaline lake (739 ends) and to a retained HydroLAKES polygon before smoothing (1,463 ends). The sets overlap. Of the 1,656 ends near either, the table below gives the first applicable outcome. The other 16,818 lie outside both neighborhoods.

| Outcome within a lake neighborhood | Ends |
| --- | ---: |
| At an impoundment or intersecting a Global Dam Watch reservoir | 942 |
| No matching centerline, nonunique terminal or mismatched source reach | 312 |
| Interrupted water corridor or outside the coarse shoreline band | 207 |
| Verified short contact | 84 |
| Already submerged | 63 |
| Delta or marine exclusion | 35 |
| No common water in range, mismatched lake geometry, artificial or ambiguous lake, or invalid path | 13 |

Many endpoints mark ordinary splits in the source linework. A cut through a modern impoundment does not reveal the old course. Where evidence is insufficient, a gap remains.

The western Lake Geneva outlet follows Natural Earth record 932 from 6.13330 E, 46.20461 N to 6.15688 E, 46.22743 N. The eastern river already reaches the interpolated lake. Record 533 supplies separate Jordan contacts at both ends of the Sea of Galilee and the north end of the Dead Sea. The latter is Natural Earth alkaline lake 1297. Its short path runs from 35.55897 E, 31.76554 N to 35.55369 E, 31.74986 N. It does not extend into the disconnected southern evaporation ponds.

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
