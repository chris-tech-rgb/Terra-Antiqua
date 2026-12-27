# Waterways and shore distances

The three rasters describe a **reservoir-screened reference** for the global terrain. A separate dated local study or a sea-level model may supersede that reference. The input vectors record modern geography at different dates. Removing a known impoundment does not locate the original channel, recover the valley floor or establish that the land was dry in antiquity.

## Build and check

Use 64-bit Python 3.11 or newer with NumPy, SciPy, Rasterio, Shapely 2 or newer, Pyogrio and Requests. Run these commands in the checkout root. Keep downloads and generated grids outside the checkout.

```powershell
python -m pip install numpy scipy rasterio "shapely>=2" pyogrio requests
python tools/waterways.py --cache ../TerraCache/waterways --output ../Data/waterways
python tools/waterways.py --check --output ../Data/waterways
```

The first build downloads about 890 MB and writes 311 MB. Allow several GB of free RAM for the fine grid and vector conversion. Use `--workers 1` to reduce concurrent distance calculations. The script checks byte counts and SHA-256 before using each source. It reuses identical Natural Earth archives in the parent cache and can resume partial transfers when the server supports byte ranges. The check command needs no network. It tests grid lengths, categories, signs, river distances and sample locations on land, in the ocean, in natural lakes and at excluded impoundments.

## Raster contract

All three files are headerless 14,400 by 7,200 byte grids. Each occupies 103,680,000 bytes. Rows run north to south and columns run west to east. The cell centre at column `i`, row `j` is at longitude `-180 + (i + 0.5)/40` and latitude `90 - (j + 0.5)/40` in WGS84 degrees. Use longitude wrap and latitude clamp.

| File | GPU representation | Interpretation |
| --- | --- | --- |
| `waterways.u8` | R8_UINT, nearest | 0 land, 1 ocean, 2 inland lake, 3 excluded impoundment or modern water feature, 4 river axis on land, 5 river axis over an excluded footprint |
| `distance.i8` | R8_SNORM, linear | Multiply by 4 for signed distance in grid cells. Negative values indicate sea or lake, positive values indicate the other classes. The zero crossing locates the interpolated shore. |
| `rivers.u8` | R8_UNORM, linear | Multiply by 4 for unsigned distance in grid cells to the nearest selected river axis. Four means at least four cells away. |

Use the signed field for shore coverage and the class grid for interpretation. A grid cell spans 90 arc seconds. Its width in metres decreases with latitude. The distance fields are in texture coordinates. They cannot measure a geographical buffer or river width. Use a screen-space transition at the signed zero crossing and a separate stroke for rivers. At fractional positions a river centre can lie between neighbouring distance samples. A strict zero test will lose the river.

The build burns polygons directly into a 72,000 by 36,000 array, five samples per axis for each output cell. It takes the central class, finds the midpoints of wet-to-dry transitions on the fine sample lattice and queries the nearest transition in two dimensions. Overlapping tile margins include transitions across the antimeridian. The result preserves subpixel shore offsets near the boundary. Narrow channels, small islands and lakes can still disappear between output samples. Interpolation does not improve the survey accuracy.

## Public sources and transformations

- [Natural Earth land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/), [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/) and [rivers with lake centre lines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) at 1:10 million, [public domain](https://www.naturalearthdata.com/about/terms-of-use/). Land exteriors define ocean coverage. The script omits the artificial Null Island feature and fills the Caspian hole before applying the inland lake layer.
- Messager et al. (2016), [HydroLAKES v1](https://www.hydrosheds.org/products/hydrolakes), [paper](https://doi.org/10.1038/ncomms13603), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The script selects ordinary lakes of at least 5 square kilometres and all records explicitly marked as reservoirs or lakes with control structures. The area cutoff limits unresolved small features at this display scale. In the [technical notes, Table 2](https://data.hydrosheds.org/file/technical-documentation/HydroLAKES_TechDoc_v10.pdf#page=12), type 1 is a default category and includes unrecognised impoundments.
- Wang et al. (2022), [GeoDAR v1.1](https://doi.org/10.5281/zenodo.6163413), [paper](https://doi.org/10.5194/essd-14-1869-2022), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The 21,515 reservoir polygons are transformed from World Cylindrical Equal Area to WGS84. GeoDAR draws on HydroLAKES for some outlines. A match between the two can reflect shared source material.

The script suppresses HydroLAKES type 2 and screens for additional impoundments with Natural Earth reservoir polygons and GeoDAR. An interior point associates a HydroLAKES polygon with each overlapping inventory. For regulated natural lakes, type 3 or a type 1 lake also classified as a lake by Natural Earth generally retains its HydroLAKES shape. This protects lakes such as Victoria and Baikal. Their historical extent can differ. Marginal mismatches, small dams, infilled coves, seasonal salt pans and engineered shorelines may remain. This is a cartographic screening rule, with regional exceptions below.

The river layer uses Natural Earth river lines. It omits features marked as canals or intermittent channels. A lake connector is included only when its line intersects an excluded footprint on the grid. Such links show drainage continuity across an impoundment. They cannot recover the original channel path. Line segments are sampled at intervals of at most a tenth of a grid cell before measuring distances to the sample points.

## Regional exclusions

The following HydroLAKES identifiers suppress modern water shapes where the default lake classification or a control structure would otherwise be misleading. The cited evidence identifies the affected features. The code uses the original polygon outlines. A suppressed footprint can contain an older lake or periodically flooded ground.

| HydroLAKES ID | Reason and evidence |
| --- | --- |
| 55 | [NASA, Manicouagan](https://science.nasa.gov/earth/earth-observatory/a-modern-lake-in-an-ancient-crater-149414/). Flooding linked the crater's former lakes into the present ring. |
| 137 | [Sarykamysh, water issues report hosted by UNESCO](https://whc.unesco.org/document/200252#page=15). Irrigation drainage refilled the depression. Earlier natural inflows varied. |
| 138, 14481, 14485, 172553 | [Ramsar, Aydar Arnasay system](https://rsis.ramsar.org/RISapp/files/RISrep/UZ1841RIS.pdf#page=6). Reservoir releases created the extensive modern water system. |
| 144 | [UN flood-control report](https://www.un.org/en/development/desa/policy/wess/wess_archive/searchable_archive/1955_WESS_MiddleEast.pdf#page=138). Tigris floodwater was diverted into the Tharthar depression. |
| 462 | Notigi Reservoir, named in HydroLAKES and matched to a GeoDAR reservoir. |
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
