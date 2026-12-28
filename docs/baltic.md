# Stockholm and Lake Mälaren water masks

The Geological Survey of Sweden (SGU) [shoreline displacement model](https://www.sgu.se/produkter-och-tjanster/kartor/kartvisaren/jordkartvisare/strandforskjutningsmodell/) reconstructs regional water distribution from shoreline displacement curves and a terrain model. Dating the isolation of former marine basins helps constrain the curves. SGU interpolates their parameters and estimates small lakes by filling depressions in the resulting surfaces. The [product specification](https://resource.sgu.se/dokument/produkter/strandforskjutningsmodell-beskrivning.pdf) describes the 2015 model, its [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) terms, its limits on pages 4–5 and its field codes on pages 11–12.

The 50 m elevation input applies to Swedish land. Other regions use coarser elevation data. Dating uncertainty, lake outlet elevations and flat topography can all affect the result. The 100-year output interval does not give century-level dating accuracy for individual shorelines. The lake estimates are especially approximate. No palaeobathymetry or ground height is supplied here. **Do not apply another relative sea-level correction to these masks.**

## Water view

The colour scale and the shoreline have separate inputs. Water uses the global relative sea-level field for the warm or cool tint over the whole view, including the Swedish coast. The SGU mask determines local water coverage, with its own display zero. Its coverage edge gradually replaces the global shore and fades the global crossing highlight at the same rate. A 2600 BP mask and the 2500 BP colour scale can both apply to 648 BCE because the two sources have different time steps.

At overview scale, a display pixel can cover dozens of SGU cells. The renderer averages the water fraction over the pixel footprint to limit aliasing from small lakes. The close view, historical classification, point queries and height model use the original grids. No coverage is extrapolated beyond the study.

Run `--verify-baltic` with the optional pack to capture the 648 BCE overview, compare the tint with the global field at inland and offshore locations, and check the bay at 2500 and 2400 BP. The comparison excludes the inlets where the local shoreline legitimately differs from the coarse model.

## Rebuild

Run the following commands in the repository root. The output directory contains the source classes for a later rendering step.

```sh
python -m pip install numpy rasterio requests
python tools/baltic.py --cache ../TerraCache/baltic --output ../screened/baltic
python tools/baltic.py --check --output ../screened/baltic
```

The first run fetched about 168 MB of GeoJSON. Subsequent runs can reuse the complete responses. The [SGU API](https://api.sgu.se/oppnadata/strandforskjutningsmodell/ogc/features/v1/collections) exposes collections `bp1000-1900` and `bp2000-2900`. The script requests one age per query using a CQL2 text filter on the string field `bp`. It checks the age and year of every feature, rejects duplicate identifiers and rejects incomplete responses. If an upstream release changes a mask, compare the result to the original before updating the expected digest.

Each `{age}.u8` file contains 3600 × 3600 unsigned bytes, north to south and west to east, without a header. The outer edges are 14.5–19.5° E and 58–60.5° N in CRS84. A cell centre has longitude `14.5 + (column + 0.5)/720` and latitude `60.5 − (row + 0.5)/1440`. The sampling distance is roughly 80 m near Stockholm. One file occupies 12,960,000 bytes.

| Byte | Meaning |
| ---: | --- |
| 0 | Inside the model crop, outside mapped water. Treated as land. |
| 1 | Sea, SGU code 1 |
| 2 | Modelled inland lake, SGU code 4 |
| 255 | Reserved for unknown coverage. No such cells occur inside this crop. |

The script rasterises sea and lake polygons separately at pixel centres, retaining polygon holes. Both classes sometimes cover the same cell. Marine classification takes priority in these cells because SGU describes the depression-fill estimates as particularly approximate. This is an atlas convention. The overlap column counts the affected cells before priority assignment. None shifts between wet and dry as a result of the choice.

## Reproduction checks

BP uses 1950 as the reference. The signed year column reproduces the source field. These counts describe raster samples and cannot be treated as areas.

| BP | Source year | Land | Sea | Lake | Overlap |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1500 | 450 | 7,292,431 | 4,417,951 | 1,249,618 | 43,730 |
| 1600 | 350 | 7,264,885 | 4,452,166 | 1,242,949 | 45,218 |
| 1700 | 250 | 7,245,688 | 4,475,476 | 1,238,836 | 46,082 |
| 1800 | 150 | 7,221,746 | 4,503,917 | 1,234,337 | 47,033 |
| 1900 | 50 | 7,186,805 | 4,545,894 | 1,227,301 | 48,667 |
| 2000 | -50 | 7,150,019 | 4,590,319 | 1,219,662 | 47,974 |
| 2100 | -150 | 7,122,136 | 4,625,174 | 1,212,690 | 52,527 |
| 2200 | -250 | 7,105,815 | 4,646,075 | 1,208,110 | 56,023 |
| 2300 | -350 | 7,088,504 | 4,668,640 | 1,202,856 | 59,326 |
| 2400 | -450 | 7,055,690 | 4,712,102 | 1,192,208 | 67,152 |
| 2500 | -550 | 7,002,667 | 4,782,300 | 1,175,033 | 70,254 |
| 2600 | -650 | 6,954,183 | 4,843,523 | 1,162,294 | 69,684 |
| 2700 | -750 | 6,926,889 | 4,877,097 | 1,156,014 | 67,098 |
| 2800 | -850 | 6,911,587 | 4,896,074 | 1,152,339 | 69,093 |
| 2900 | -950 | 6,886,182 | 4,928,572 | 1,145,246 | 71,968 |

Between 2900 and 1500 BP the model changes 408,769 cells from sea to land and 102,198 from sea to lake. Around 18.78° E, 59.78° N, the local grid cell changes from marine at 2500 BP to land at 2400 BP. These two snapshots bracket a model classification change, without establishing a date for emergence.

For an independent check, 500 cell centres at each of 2900, 2500, 2400 and 1500 BP were compared to direct point-in-polygon results. All 2000 classifications agreed. A geometry audit found six self-intersecting source features across the fifteen dates. Repairing them for comparison changed no sampled cells, so the builder retains the published coordinates.
