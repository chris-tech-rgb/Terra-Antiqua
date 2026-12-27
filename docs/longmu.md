# Longmu Co lake-level scenarios

Longmu Co lies in the northwestern Tibetan Plateau, near 80.46° E, 34.61° N. Shoreline carbonate deposits near the west bank preserve evidence of past lake levels. [Lin et al. (2024), Table 1 and Figure 4](https://doi.org/10.1177/09596836241254474) report uranium–thorium ages and elevations. A possible fall of 13 m separates the LMC8 and LMC2 levels, with the LMC4 and LMC5 markers a few metres higher than LMC2. **The age ranges overlap.** The records support contrasting water-level scenarios. They cannot date a continuous rise or fall between two selected calendar years.

## Reference levels

The paper places the modern lake at 5004 m above sea level. The modern [Copernicus GLO-30](https://doi.org/10.5270/ESA-c5d3d65) digital surface model has an extensive level patch at 5010.0 m in the EGM2008 height reference. Its largest connected patch at this value has 135,011 native postings around Longmu Co. The plateau at nearby Sumxi Co to the west is separate, near 5056 m. A lower basin south of the crop is also separate. The two neighbouring water bodies must not be classified by a common height threshold.

The conversion preserves the measured differences relative to the study's modern reference. For an indicator at height `h`, its scenario level is `5010 + (h − 5004)` metres in the terrain grid. This registration adds 6 m to the **water levels only**. The offset may combine survey reference differences, acquisition dates and model error. It is a local alignment assumption, with no independent vertical datum transformation implied.

| Indicator | Published age in years BP | Elevation in study, m | Above study reference, m | Scenario level, m | Connected cells |
| --- | ---: | ---: | ---: | ---: | ---: |
| Modern reference | — | 5004 | 0 | 5010 | 133,492 |
| LMC2 | 2091 ± 347 | 5024 | 20 | 5030 | 172,670 |
| LMC4 | 1834 ± 241 | 5027 | 23 | 5033 | 178,465 |
| LMC5 | 1660 ± 517 | 5028 | 24 | 5034 | 180,209 |
| LMC6 | 2199 ± 413 | 5031 | 27 | 5037 | 185,226 |
| LMC7 | 2546 ± 1070 | 5033 | 29 | 5039 | 188,949 |
| LMC8 | 2216 ± 1059 | 5037 | 33 | 5043 | 195,675 |

The table orders the scenarios by height. In particular LMC7 and LMC8 have broad age uncertainties. LMC1 and LMC9 have central ages outside the atlas period. The maximum here is specific to the selected levels. Earlier Holocene deposits record higher water.

## Grids and sampling

Both files are 1080 columns by 576 rows at one arcsecond. Their outer bounds are 80.30–80.60° E and 34.54–34.70° N, WGS 84. The northwest pixel comes first and columns run east. Each pixel centre has longitude `80.30 + (column + 0.5)/3600` and latitude `34.70 − (row + 0.5)/3600`.

- `height.i16` contains little-endian signed 16-bit integers. Add 5000 to one tenth of the stored value to obtain metres. The builder averages the four corner postings of each cell and rounds the offset to decimetres. The storage step does not give measurement accuracy. The modern lake surface hides its bed.
- `water.u8` contains 1 where grid cells at or below 5043 m connect to the lake interior at 80.46° E, 34.61° N through shared edges. It contains 0 everywhere else. This high-level envelope reaches none of the four grid edges.

The additional `surround.i16` provides a 3,600 by 3,600 surface over the enclosing degree with the same height encoding. This prevents the sides of a small study window from appearing as cliffs. Outside the changing basin the adjacent 5,056 and 5,024.5 m flats provide separate approximate water references across the display period. Their own ancient levels are unresolved.

At a lower level, intersect the envelope with cells at or below the selected level. The renderer repeats the four-neighbour connectivity test on that intersection for the selected scenario. Using only a threshold inside the maximum envelope would include a few isolated hollows, for example 34 extra cells at 5030 m. The builder reports both counts. No ocean-level adjustment applies. The model holds the modern surface fixed and cannot account for thousands of years of erosion, sedimentation or deformation. No depth below the modern lake surface is recovered.

## Reproduction

```sh
python -m pip install numpy scipy rasterio requests
python tools/longmu.py --cache ../TerraCache/longmu --output ../screened/longmu
python tools/longmu.py --check --output ../screened/longmu
```

The script verifies the [original elevation tile](https://copernicus-dem-30m.s3.amazonaws.com/Copernicus_DSM_COG_10_N34_00_E080_00_DEM/Copernicus_DSM_COG_10_N34_00_E080_00_DEM.tif) by size and SHA-256, checks the two lake levels and confirms the extent of the selected basin. The study supplies the height comparisons only. No paper figures or terrain derived from its illustrations are included.

[Copernicus DEM terms and required attribution](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM) apply to the elevation and water products.

produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.

The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.
