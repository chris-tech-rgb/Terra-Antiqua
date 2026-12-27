# Waterways and shore distances

The three rasters describe a **reservoir-screened reference** for the global terrain. A separate dated local study or a sea-level model may supersede that reference. The input vectors record modern geography at different dates. Removing a known impoundment does not locate the original channel, recover the valley floor or establish that the land was dry in antiquity.

## Build and check

Use 64-bit Python 3.11 or newer with NumPy, SciPy, Rasterio, Shapely 2 or newer, Pyogrio and Requests. Run these commands in the checkout root. Keep downloads and generated grids outside the checkout.

```powershell
python -m pip install numpy scipy rasterio "shapely>=2" pyogrio requests
python tools/waterways.py --cache ../TerraCache/waterways --output ../Data/waterways
python tools/waterways.py --check --output ../Data/waterways
```

The first build downloads about 960 MB and writes 311 MB. Allow several GB of free RAM for the fine grid and vector conversion. Use `--workers 1` to reduce concurrent distance calculations. The script checks byte counts and SHA-256 before using each source. It reuses identical Natural Earth archives in the parent cache and can resume partial transfers when the server supports byte ranges. The check command needs no network. It tests grid lengths, categories, signs, river distances and sample locations on land, in the ocean, in natural lakes and at excluded impoundments.

## Raster contract

All three files are headerless 14,400 by 7,200 byte grids. Each occupies 103,680,000 bytes. Rows run north to south and columns run west to east. The cell centre at column `i`, row `j` is at longitude `-180 + (i + 0.5)/40` and latitude `90 - (j + 0.5)/40` in WGS84 degrees. Use longitude wrap and latitude clamp.

| File | GPU representation | Interpretation |
| --- | --- | --- |
| `waterways.u8` | R8_UINT, nearest | 0 land, 1 ocean, 2 inland lake, 3 excluded impoundment or modern water feature, 4 river axis on land, 5 river axis over an excluded footprint |
| `distance.i8` | R8_SNORM, linear | Multiply by 4 for signed distance in grid cells. Negative values indicate sea or lake, positive values indicate the other classes. The zero crossing locates the interpolated shore. |
| `rivers.u8` | R8_UNORM, linear | Multiply by 4 for unsigned distance in grid cells to the nearest selected river axis. Four means at least four cells away. |

Use the signed field for shore coverage and the class grid for interpretation. A grid cell spans 90 arc seconds. Its width in metres decreases with latitude. The distance fields are in texture coordinates. They cannot measure a geographical buffer or river width. Use a screen-space transition at the signed zero crossing and a separate stroke for rivers. When applying local masks, check that finer reference imagery does not reintroduce an excluded structure. At fractional positions a river centre can lie between neighbouring distance samples. A strict zero test will lose the river.

The build burns polygons directly into a 72,000 by 36,000 array, five samples per axis for each output cell. It takes the central class, finds the midpoints of wet-to-dry transitions on the fine sample lattice and queries the nearest transition in two dimensions. Overlapping tile margins include transitions across the antimeridian. The result preserves subpixel shore offsets near the boundary. Narrow channels, small islands and lakes can still disappear between output samples. Interpolation does not improve the survey accuracy.

## Public sources and transformations

- [Natural Earth land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/), [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/) and [rivers with lake centre lines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) at 1:10 million, [public domain](https://www.naturalearthdata.com/about/terms-of-use/). Land exteriors define ocean coverage. The script omits the artificial Null Island feature and fills the Caspian hole before applying the inland lake layer.
- Messager et al. (2016), [HydroLAKES v1](https://www.hydrosheds.org/products/hydrolakes), [paper](https://doi.org/10.1038/ncomms13603), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The script selects ordinary lakes of at least 5 square kilometres and all records explicitly marked as reservoirs or lakes with control structures. The area cutoff limits unresolved small features at this display scale. In the [technical notes, Table 2](https://data.hydrosheds.org/file/technical-documentation/HydroLAKES_TechDoc_v10.pdf#page=12), type 1 is a default category and includes unrecognised impoundments.
- Wang et al. (2022), [GeoDAR v1.1](https://doi.org/10.5281/zenodo.6163413), [paper](https://doi.org/10.5194/essd-14-1869-2022), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The 21,515 reservoir polygons are transformed from World Cylindrical Equal Area to WGS84. GeoDAR draws on HydroLAKES for some outlines. A match between the two can reflect shared source material.
- Lehner et al. (2024), [Global Dam Watch v1.0](https://doi.org/10.6084/m9.figshare.25988293.v1), [technical documentation](https://ndownloader.figshare.com/files/47913739), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) under section 4.1. The GDW archive adds 69,745,749 bytes. The build joins 35,295 reservoir polygons to 41,145 barriers by the unique GDW_ID. A point without a polygon supplies no flooded area.

GDW contributes 15,032 polygons with a matching dam, a reported or estimated YEAR_DAM from 1800 through 2024, a recognised YEAR_SRC and no PRE_YEAR. These dates can include refurbishment. PRE_YEAR alone supplies an upper bound. The sentinel -99 contributes no date. An empty LAKE_CTRL flag alone cannot establish an artificial origin. The 208 linked lake controls marked Yes, Enlarged or Maybe, or typed as a lake control dam, protect corresponding HydroLAKES bodies. Three documented exceptions suppress the extensive new impoundments at Manicouagan, Tharthar and Notigi. Their pre-impoundment shorelines remain unresolved.

The script generally suppresses HydroLAKES type 2 and screens for additional impoundments with Natural Earth reservoir polygons, GeoDAR and the screened GDW subset. An interior point associates a HydroLAKES polygon with each overlapping inventory. For regulated natural lakes, type 3 or a type 1 lake also classified as a lake by Natural Earth generally retains its HydroLAKES shape. This protects lakes such as Victoria and Baikal. Their historical extent can differ. Marginal mismatches, small dams, infilled coves, seasonal salt pans and engineered shorelines may remain. This is a cartographic screening rule, with regional exceptions below.

The river layer uses Natural Earth river lines. It omits features marked as canals or intermittent channels. A lake connector is included only when its line intersects an excluded footprint on the grid. Such links show drainage continuity across an impoundment. They cannot recover the original channel path. Line segments are sampled at intervals of at most a tenth of a grid cell before measuring distances to the sample points.

### Canal and reclamation checks

Some Natural Earth line records carry the class River or Lake Centerline even when their names identify constructed waterways. The script filters the Suez, Ismailiya, Panama, Caledonian, Volga-Don, White Sea and Moscow canals by exact source name across both classes. The [Casiquiare](https://www.usgs.gov/publications/fish-assemblages-casiquiare-river-a-corridor-and-zoogeographical-filter-dispersal) remains a natural river connection despite the word canal in its English alias. The Gharraf also remains a reference axis. [Pournelle, Fig. 17A](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/TigrisEuphrates-Pournelle2003.pdf#page=124) identifies an older Tigris branch here, although modern works regulate it. This does not date its current alignment or establish continuous flow throughout the simulation.

The [Suez Canal Authority](https://www.suezcanal.gov.eg/English/About/SuezCanal/Pages/CanalHistory.aspx) describes the modern filling and opening. Removing its through-route leaves the separate lake depressions as undated reference features. The [Bitter Lakes](https://www.napoleon.org/wp-content/themes/napoleon/annexes/hors-serie/suez/en/html-content/inauguration/ceremonie/ceremonie7.html) were refilled in the nineteenth century. Earlier local inundation and [possible ancient routes](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Egypt-Libya/NileDelta/WadiTumilat-Cooper2009.pdf#page=6) require separate evidence. The [Panama Canal Authority](https://pancanal.com/wp-content/uploads/pandata/2018/cuencahidrografica/informesedimentossuspendidosperiodo19982007.pdf#page=10) dates the creation of Gatun Reservoir to the dam project. Screening the present canal leaves the former Chagres course unresolved. A control dam or coastal embankment by itself does not define the former coastline. The IJsselmeer retains its reference lake body. No inundation of reclaimed polders is inferred.

| Check | Longitude, latitude | Expected result |
| --- | --- | --- |
| Suez and Ismailiya | 32.30, 30.96 and 31.90, 30.56 | No river stroke |
| Panama | -79.81, 9.17 and -79.64, 9.05 | No canal stroke, Gatun footprint excluded |
| Volga-Don | 44.10, 48.61 | No canal stroke, impoundment excluded |
| Nile at Nasser | 32.75, 23.10 | Excluded water, Nile connection retained |
| Yangtze at Three Gorges | 108.085, 30.353 | Excluded water with river axis |
| Red Lake and Utah Lake | -95.088, 48.04 and -111.81, 40.187 | Inland lake retained |

### Natural basins with outlet dams

HydroLAKES may label an entire natural lake as a reservoir. The following exceptions retain lake bodies even where GDW lacks a lake control flag. A dam can alter the shoreline, so their displayed margins remain undated approximations.

| HydroLAKES ID | Evidence of an earlier lake |
| --- | --- |
| 61 | [Minnesota wetlands inventory, glacial Red Lakes](https://www.lrl.mn.gov/docs/pre2003/other/970342.pdf#page=42) |
| 730 | [USGS, Flathead Lake](https://pubs.usgs.gov/circ/1461/cir1461.pdf#page=44) |
| 735, 738 | [Historic American Engineering Record, Mississippi headwater lakes](https://tile.loc.gov/storage-services/master/pnp/habshaer/mn/mn0300/mn0388/data/mn0388data.pdf#page=3) |
| 765 | [National Park Service, Jackson Lake](https://www.nps.gov/grte/learn/nature/lakes.htm) |
| 772, 9096, 9106 | [New York DEC, Cayuga, Owasco and Keuka](https://extapps.dec.ny.gov/docs/fish_marine_pdf/gsfishing7.pdf#page=2) |
| 777 | [USGS, Upper Klamath Lake](https://pubs.usgs.gov/of/2010/1073/of20101073.pdf#page=13) |
| 788 | [Utah Department of Environmental Quality, Utah Lake](https://deq.utah.gov/dwq/utah-lake-study) |
| 13078 | [Scottish Canals, Loch Lochy and Gairlochy locks](https://www.scottishcanals.co.uk/about-us/maintaining-and-developing-the-canals/our-projects/gairlochy-lock-gate-replacement) |

## Regional exclusions

The following HydroLAKES identifiers suppress modern water shapes where the default lake classification or a control structure would otherwise be misleading. The cited evidence identifies the affected features. The code uses the original polygon outlines. A suppressed footprint can contain an older lake or periodically flooded ground.

| HydroLAKES ID | Reason and evidence |
| --- | --- |
| 55 | [NASA, Manicouagan](https://science.nasa.gov/earth/earth-observatory/a-modern-lake-in-an-ancient-crater-149414/). Flooding linked the crater's former lakes into the present ring. |
| 137 | [Sarykamysh, water issues report hosted by UNESCO](https://whc.unesco.org/document/200252#page=15). Irrigation drainage refilled the depression. Earlier natural inflows varied. |
| 138, 14481, 14485, 172553 | [Ramsar, Aydar Arnasay system](https://rsis.ramsar.org/RISapp/files/RISrep/UZ1841RIS.pdf#page=6). Reservoir releases created the extensive modern water system. |
| 144 | [UN flood-control report](https://www.un.org/en/development/desa/policy/wess/wess_archive/searchable_archive/1955_WESS_MiddleEast.pdf#page=138). Tigris floodwater was diverted into the Tharthar depression. |
| 462 | [Manitoba diversion report](https://www.gov.mb.ca/sd/pubs/water/licensing/summary_report.pdf#page=40). Notigi flooding joined existing waters and submerged a much larger area of land. |
| 743 | [US Bureau of Reclamation, Canyon Ferry](https://www.usbr.gov/newsroom/news-release/4326?field_story=1&field_story_archive=Montana&state=Montana). The reservoir first filled in 1955. |
| 13922, 13929 | [Volga-Don reservoir sequence](https://mnr.gov.ru/upload/iblock/ea4/GUR%208k74w.pdf#page=12). GDW 7549 and 7550 correspond to impoundments on this canal. Both lack construction years in GDW. |
| 829 | [USGS, Salton Sea](https://www.usgs.gov/centers/california-water-science-center/science/water-availability-salton-sea-watershed). A canal failure initiated the modern flooding in 1905. |
| 1356 | [UN ESCWA, Euphrates dams](https://digitallibrary.un.org/record/248178/files/E_ESCWA_ENR_1997_7-EN.pdf#page=37). The Tishrin impoundment lies upstream of Lake Assad. |
| 1492, 1494, 1495 | [NASA, Toshka](https://science.nasa.gov/earth/earth-observatory/toshka-lakes-southern-egypt-78531/). Water diverted from Lake Nasser flooded desert depressions. |
| 15213, 15221, 15226, 15235, 15237, 175580 | [NASA, Dead Sea](https://science.nasa.gov/earth/earth-observatory/dead-sea-7115/). Remove evaporation ponds and the isolated southern segment labelled Jordan that links the pans to the northern lake. |

## Terrain and dated evidence

The tool leaves elevation data untouched. Modern water surfaces can flatten a DEM, and a height recorded on a reservoir says little about the sediment or rock beneath it. Classes 3 and 5 identify cells where modern heights can be especially misleading. A renderer can suppress modern open-water imagery and avoid reporting an ancient height there. Inventing a trench, dam-free slope or water depth would add unsupported geometry.

- [Bookman et al. (2004)](https://doi.org/10.1130/B25286.1) and the [Dead Sea observation archive](https://doi.org/10.1594/PANGAEA.964546) constrain individual dated lake levels. The southern basin could fill above the sill. Modern evaporation ponds obscure the former bed, so a highstand needs independent historical topography before mapping its full extent.
- [Guédron et al. (2023)](https://doi.org/10.1073/pnas.2215882120) reconstruct lower levels at Lake Titicaca. A modern DEM of the water surface lacks the shallow bathymetry needed to expose the correct islands and margins.
- [Manville et al. (2007)](https://doi.org/10.1080/00288300709509826) describe elevated shorelines after blockage of the Lake Taupo outlet. A separate highstand scenario would require outlet geometry and a checked vertical reference. The [eruption chronology](https://doi.org/10.1038/s41598-023-42602-3) cannot date the highstand or its duration.

These examples motivate local studies. None is applied as a global height correction or an annual shoreline.
