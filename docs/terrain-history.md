# Local historical terrain grids

Two independent studies supply historical surface heights. Ravenna has two dated surfaces and a matched modern terrain model. Mobile Bay has a control and three alternatives for the same period. Use these surfaces only where the study grid has a value. Comparing neighbouring dates elsewhere does not generate a historical terrain estimate.

## Binary format

All files are in `Data/history` in the desktop distribution. They contain headerless, little-endian signed 16-bit integers in row-major order, beginning in the northwest. Longitude increases across each row. Latitude decreases down the file. A stored value of `-32768` is missing. For every other value, multiplying by 0.01 gives metres, positive upward. Subtract grids in at least 32-bit arithmetic, after masking missing values in both. **Centimetres are the encoding precision. The studies do not establish centimetre accuracy.**

| Study | Columns × rows | West, south, east, north outer edges | Spacing | First cell centre | Bytes per file |
| --- | ---: | --- | ---: | --- | ---: |
| Mobile Bay | 441 × 251 | −88.2205, 30.1595, −87.7795, 30.4105 | 0.001° | −88.220, 30.410 | 221382 |
| Ravenna | 2000 × 1080 | 11.54, 44.11, 12.54, 44.65 | 0.0005° | 11.54025, 44.64975 | 4320000 |

For zero-based indices `i` east and `j` south, the byte offset is `2 * (j * columns + i)`. Each cell centre is at `west + (i + 0.5) * spacing`, `north - (j + 0.5) * spacing`. These are regular longitude and latitude grids. Their physical east–west spacing varies with latitude.

The renderer checks that the cell containing a sample has values for both surfaces. At a coverage edge, it weights the two heights by the same mask and normalises the interpolation over the valid neighbours. A missing cell keeps the underlying atlas terrain. For example, at 12.313375° E, 44.40975° N, the valid Ravenna samples are +0.85 m (modern) and −10.19 m (Roman). The missing cell just east of this position must contribute no height.

## Checking study boundaries

Run `--verify-edges` to render each installed regional study in every map mode. The check samples four sides per view at up to 250 locations per side. At each location it measures the largest RGB channel change across four pixels and repeats the measurement on parallel transects twelve pixels to either side. The median and 80th percentile in `Edges/edges.tsv` distinguish local contrast from a possible seam. Natural colour, Water, hillshade, slope and aspect images are saved for each study. Other images are saved if the median exceeds the nearby median by more than seven levels or the 80th percentile exceeds its counterpart by more than fourteen. These are review thresholds. True coasts, steep relief, categorical palettes and data limits can also produce strong transitions.

## Ravenna hinterland, Italy

| File | Source surface | Model time |
| --- | --- | --- |
| `ravenna-bronze.i16` | PalaeoDEM+ Bronze | Around 1000 BCE |
| `ravenna-roman.i16` | PalaeoDEM+ Roman | Around 100 CE |
| `ravenna-modern.i16` | LocalDEM+ | Modern filtered ground reference |

Michele Abballe's [PalaeoDEMs of the hinterland of Ravenna](https://doi.org/10.5281/zenodo.14534157) and [LocalDEM+ of the hinterland of Ravenna](https://doi.org/10.5281/zenodo.10497762) are licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). This distribution reprojects, averages and quantises the three grids listed above. The [2025 methods paper](https://doi.org/10.5334/joad.148) documents the reconstruction, particularly Figures 3–5 and the section on constraints.

The older grids model buried ground elevations using the modern study reference. The method combines geoarchaeological evidence with inferred depths at additional points, including reconstructed ridges and wetlands, and interpolates with ordinary kriging. The modern reference uses filtered regional ground points with FABDEM as a secondary variable. It suppresses many roads, embankments and other modern structures.

Read a difference such as `modern − roman` as the modelled vertical separation of the two surfaces at that location. The script preserves either sign. It uses the original elevation models, avoiding the minimum burial thickness imposed in the separate ArchaeoMAP products. Sampling is uneven, absolute chronological controls are limited, and simulated points matter particularly in former wetlands. Local compaction, subsidence and burial can all affect an older surface's present elevation. A negative value alone cannot establish ancient inundation or ancient water depth. The published horizontal CRS does not identify an independent ancient vertical datum. Keep the two age labels approximate and avoid interpolation into annual terrain.

The native rasters have about 10 m spacing in ETRS89 / UTM zone 32N (EPSG:25832). The script checks Zenodo file digests, averages source heights onto a common WGS 84 longitude and latitude grid and rejects cells centred outside the source mask. This gives cells of approximately 40 by 56 m near Ravenna. The output cell size describes the grid, not the spacing of field evidence. Both ancient layers have the same valid footprint. The script restricts the larger modern grid to that same footprint before averaging. All three layers contain 777,847 valid output cells.

At 11.95025° E, 44.39975° N (row 500, column 820) the three packed heights in chronological order are 4.27, 10.53 and 14.55 m. The median modern elevation minus the modelled Bronze Age surface across matching cells is 7.72 m. For the Roman period it is 4.55 m. Heights sometimes occur in reverse age order, including 76,093 cells where the older reconstructed surface is higher than the younger one. These differences alone cannot distinguish erosion from model limitations.

## Mobile Bay entrance, Alabama

| File | USGS archive suffix | Interpretation |
| --- | --- | --- |
| `mobile-rs.i16` | RS | Model control |
| `mobile-mp.i16` | RS_MP | Breach across Morgan Peninsula |
| `mobile-ph.i16` | RS_PH | Land bridge at Pass aux Herons |
| `mobile-mp_ph.i16` | RS_MP_PH | Both features together |

Davina L. Passeri and Christopher G. Smith (2020) published the U.S. Geological Survey [ADCIRC model input and results for Mobile Bay](https://doi.org/10.5066/P9WGJO0S). See the [USGS download page and experiment diagram](https://coastal.er.usgs.gov/data-release/doi-P9WGJO0S/), [USGS metadata](https://cmgds.marine.usgs.gov/catalog/spcmsc/Initial_Elevations_RS_MP_PH_metadata.html) and [Smith et al. (2020)](https://doi.org/10.1016/j.margeo.2020.106218).

These are initial topographic and bathymetric elevations from four hydrodynamic model inputs. The experiments investigate configurations between 3500 and 2300 years before present, approximately 1550–350 BCE using 1950 as the reference year. This overlaps the atlas from 1000 to about 350 BCE. The four alternatives share a study period. RS is a control for measuring scenario changes. Do not substitute it for a direct modern survey or arrange the four alternatives into a time series.

The input variable `z` is measured upward in metres relative to NAVD88. The published metadata report 0.01 m estimated vertical resolution. The study does not give a surveyed ancient water surface at each cell. Negative heights are below the vertical datum. Water depth would require an independent water level on the same datum.

The archive provides an unstructured set of nodes. This conversion retains their NAD83 longitude and latitude values, which are rounded to 0.001° in the files. The archive's reported coordinate precision is much coarser than the horizontal offset between NAD83 and WGS 84 in this area. Each cell with one or more nodes receives their median height. For vacant cells the script takes an inverse-square-distance mean of **original occupied cells** within a radius of 2 grid spacings, expanding to 4 or 8 only if necessary. The weights account for longitude convergence. A ten-cell source halo avoids treating the crop edge as the study boundary. The raster does not preserve the original finite-element connectivity.

| Check | Model control | Breach | Land bridge | Both |
| --- | ---: | ---: | ---: | ---: |
| Distinct source positions in the crop | 58,544 | 58,513 | 58,577 | 58,551 |
| Grid cells differing from control after packing | 0 | 1,452 | 1,104 | 2,290 |
| −87.863°, 30.230° | +2.65 m | −3.00 m | +2.65 m | −3.00 m |
| −88.132°, 30.295° | −2.02 m | −2.02 m | +0.55 m | +0.56 m |

All four rasters contain 110,691 valid cells. Node placement varies with the scenario, so a single cell difference can include changes in interpolation support. Use the combined file for the two-feature case. Adding the two single-feature differences would yield a different grid.

## Rebuilding the data

Use Python 3.11 or later with NumPy, SciPy, netCDF4 and Rasterio. Place the original files in local input directories. The script reads the archives directly, verifies the source TIFF checksums, validates the packed rasters and prints summary statistics. Either input directory can be omitted for a single-study build.

**Ravenna inputs**

- [Ravenna_hinterland_PalaeoDEM+_Bronze.tif](https://zenodo.org/api/records/14534157/files/Ravenna_hinterland_PalaeoDEM+_Bronze.tif/content)
- [Ravenna_hinterland_PalaeoDEM+_Roman.tif](https://zenodo.org/api/records/14534157/files/Ravenna_hinterland_PalaeoDEM+_Roman.tif/content)
- [Ravenna_hinterland_LocalDEM+.tif](https://zenodo.org/api/records/10497762/files/Ravenna_hinterland_LocalDEM+.tif/content)

**Mobile Bay inputs**

- [Initial_Elevations_RS.zip](https://coastal.er.usgs.gov/data-release/doi-P9WGJO0S/data/Initial_Elevations_RS.zip)
- [Initial_Elevations_RS_MP.zip](https://coastal.er.usgs.gov/data-release/doi-P9WGJO0S/data/Initial_Elevations_RS_MP.zip)
- [Initial_Elevations_RS_PH.zip](https://coastal.er.usgs.gov/data-release/doi-P9WGJO0S/data/Initial_Elevations_RS_PH.zip)
- [Initial_Elevations_RS_MP_PH.zip](https://coastal.er.usgs.gov/data-release/doi-P9WGJO0S/data/Initial_Elevations_RS_MP_PH.zip)

```sh
python tools/history.py --mobile /data/usgs --ravenna /data/zenodo --output /app/Data/history
```
