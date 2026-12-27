# Lago Menor, Lake Titicaca

This optional scenario compares reconstructed lake levels with a fixed modern basin surface in the southern part of Lake Titicaca, Bolivia and Peru. It asks how much of the mapped bed would lie below each modelled water level. A changing outline illustrates sensitivity to lake level. It cannot locate the ancient shoreline precisely or recover the historical depth at a particular site.

## Build and verify

Use Python 3.11 or newer from the root of the source checkout. Install the resulting directory as `Data/titicaca` beside the other terrain layers.

```powershell
python -m pip install numpy rasterio requests
python tools/titicaca.py --cache ../TerraCache/titicaca --output ../Data/titicaca
python tools/titicaca.py --check --output ../Data/titicaca
```

The [builder](../tools/titicaca.py) uses the download helper from [bootstrap.py](../tools/bootstrap.py). It checks the byte count and SHA-256 of two public files totalling about 186 kB. The ZIP archive is read directly using GDAL's Arc/Info Binary Grid driver. The spreadsheet reader reads published values without running formulas or requiring Excel. The offline check verifies dimensions, sample values, time bins, uncertainty bounds and two water-level crossings. The independent [regional relief build](relief.md) can add surrounding topography. It supplies no underwater soundings.

## Time series and uncertainty

[Guédron et al. (2023), PNAS 120, e2215882120](https://doi.org/10.1073/pnas.2215882120) reconstructed lake levels using sediment records, an organic-carbon isotope transfer function, modern calibration and shoreline evidence. The study collected 13 sediment cores. The published workbook describes the combined average and error envelope from eight core models.

The build selects 30 rows from the worksheet **Lake Titicaca water level** in Stéphane Guédron (2023), [Data base Lake Titicaca lake level, Mendeley Data version 1](https://doi.org/10.17632/9fkdt5j35v.1), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Changes comprise chronological sorting, subsetting, column reordering and rounding to integer centimetres. Retain attribution and describe these changes with the derived data.

`levels.tsv` has no header. Each line holds four tab-separated integers in this order.

| Column | Source | Meaning |
| --- | --- | --- |
| 1 | A | Signed year label from the workbook |
| 2 | B | Mean modelled lake level, centimetres above sea level |
| 3 | E | Lower modelled level, same units |
| 4 | D | Upper modelled level, same units |

The first label is −1000, followed by −900 through 500 in 50-year steps. The study uses a 100-year average at 1000 BCE and 50-year averages from 900 BCE through this selection's endpoint. The workbook label 0 represents the turn of the era. The viewer's calendar still goes directly from 1 BCE to 1 CE. The viewer selects the nearest published bin with ties going to the older entry. Press **C** outside text entry to alternate between two dates without changing the camera. The sequence cannot date a flood to a particular year.

The builder checks that the lower and upper bounds agree with the cumulative model error in column C before rounding. They represent the authors' error envelope. They carry no assigned probability and omit uncertainties from the independent basin survey, the vertical alignment and changes in bed shape. For a given cell a change of classification across the envelope indicates sensitivity to the modelled lake level.

## Basin grid and height alignment

Bess et al. (2023), [Fish habitats, fish diets, and bathymetry for 18 terminal lakes](https://doi.org/10.5061/dryad.f7m0cfz0x), [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/). The build reads `Titicaca_2020_Bathymetry_Small_Basin.zip` from the [Zenodo archive](https://zenodo.org/records/7730452). Its [readme](https://zenodo.org/records/7730452/files/README.md) credits Sheri Briggs for the raster. The filename's year is an archive label. The collection gives no common survey date or precise vertical tie to the sediment study.

The source is a 588 × 510 raster on a 90 m WGS 84 / UTM zone 19S grid (EPSG:32719), with 134,396 populated cells. It stores relative bed elevations in metres, negative below the water surface. The builder uses bilinear resampling to a north-up longitude and latitude grid. Tiny positive residues below 0.005 m become zero. Missing cells stay outside the scenario.

| Property | `bed.i16` |
| --- | --- |
| Dimensions | 660 columns × 600 rows, 792,000 bytes |
| Outer edges | 69.10° W to 68.55° W, 16.65° S to 16.15° S |
| Grid | WGS 84, 3 arcseconds per axis, northwest first |
| Layout | Signed little-endian 16-bit centimetres relative to the bathymetric zero, row-major, no header |
| Missing value | −32768, excluded before comparison or interpolation |

For zero-based column `i` and row `j`, the centre lies at longitude `−69.1 + (i + 0.5) / 1200` and latitude `−16.15 − (j + 0.5) / 1200`. The reference conversion yields 132,663 cells with bathymetry. The footprint covers only part of the southern basin. Dry land, islands and unsurveyed water can all fall outside it. Use the surrounding reference geography there.

**Vertical alignment is approximate.** Figures 1 and 4 of Guédron et al. use 3,810 m above sea level as the mean modern surface. For this scenario, the independent bathymetry's zero is assigned that elevation. The comparison uses `381000 + bed` in signed 32-bit centimetres, with a cell below water when this sum is less than the selected level. The surrounding Copernicus grid reports about 3,808.5 m at the two test locations. It measures a modern water surface and cannot independently determine the bed elevation or establish a correction to the study datum.

Before display the viewer smooths both the bed observations and the support mask with four separable binomial passes in each direction, then divides the sums by the corresponding weights. Tiny gaps where weighted coverage exceeds 0.70 use adjacent depths and are identified when selected. Missing samples contribute no zero depths. A 36-cell collar suppresses fragments of the displaced global lake polygon south of 16.217° S. These are rendering choices. The raw counts below precede display filtering.

The terrain shader filters relative heights and valid-cell weights together. It applies the basin where the interpolated support exceeds one half and divides out that weight before comparing the resulting bed elevation with the mean lake level. The numerical section samples the corresponding filtered cell. Their visible edges can differ slightly.

The fixed-bed comparison omits compaction, sediment accumulation, erosion, channel connectivity, seasonal change and hydrological routing. Isolated depressions below a threshold might never have filled. The published paper's generalized outlines in figure 4 are independent of this conversion. The centimetre encoding preserves small differences between inputs without implying centimetre accuracy.

## Reference checks

| Model bin | Mean, m | Lower to upper, m | Supported cells below the mean |
| --- | ---: | ---: | ---: |
| 800 BCE | 3,796.74 | 3,795.45–3,798.03 | 28,036 |
| 500 CE | 3,805.22 | 3,803.52–3,806.93 | 73,891 |

At row 420, column 109 (69.00875° W, 16.50042° S) the relative bed value is −942 cm. At row 186, column 327 (68.82708° W, 16.30542° S) it is −885 cm. Both cells lie above the upper modelled level in the earlier bin and below the lower level in the later one under the stated alignment. They are software checks selected from the grid. Neither location identifies a sample site.
