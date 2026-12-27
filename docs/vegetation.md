# Vegetation evidence

The atlas combines modelled potential vegetation with pollen-based estimates of forest cover in Europe. The two products answer different questions. BIOME4 estimates the vegetation supported by a reconstructed climate. The pollen study infers how much land was forested, including the effects of earlier land use. Neither dataset supplies the positions of individual trees or fields.

## Build and verify

Run these commands from the repository root. The [bootstrap](bootstrap.md) also runs this builder automatically in both configurations.

```sh
python -m pip install numpy requests netCDF4
python tools/vegetation.py --cache ../TerraCache/vegetation --output ../Data/vegetation
```

The two downloads total about 55.7 MB. The ten files together occupy 5,423,760 bytes. Each is a headerless raster, starting in the northwest and proceeding eastward, one row at a time. Coordinates in the table below are outer pixel edges in degrees.

| Files | Width × height | West, south, east, north | Dates |
| --- | ---: | --- | --- |
| `biome-{age}.rgba` | 720 × 360 | −180, −90, 180, 90 | 3000, 2000 and 1000 BP |
| `forest-{age}.u8` | 648 × 510 | −11, 29, 43, 71.5 | 3000 to 1500 cal BP in 250-year steps |

The source estimates have much coarser time resolution than the date control. In particular the 1000 BP layer lies after 500 CE. It provides a younger neighbour for the end of the time range. Temporal blending of adjacent fields, where used, is a display calculation. A blend does not date a transition.

## Global potential vegetation

Robert M. Beyer, Mario Krapp and Andrea Manica (2020), [Late Quaternary climate, bioclimate and vegetation, v3](https://doi.org/10.6084/m9.figshare.12293345.v3), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The [methods paper](https://doi.org/10.1038/s41597-020-0552-1) describes climate model downscaling, bias correction and the BIOME4 vegetation model. The original authors used ICE-6G to account for ice sheets. Local cultivation and clearance are outside the model. Climate and vegetation may differ substantially within one 0.5° cell, particularly in mountains and narrow coastal belts.

The archive has 72 time steps. Indices 68, 69 and 70 have coordinate values −3000, −2000 and −1000, labelled years since present. The study describes the modern reference as pre-industrial. The atlas uses nominal BP ages for comparison. Do not derive exact calendar years from these labels.

The source comprises 720 longitudes from −179.75° to 179.75° and 300 latitudes from −59.75° to 89.75°. The variable names, axis ranges and dimensions identify the axes. The original metadata swap their unit strings. The builder reverses latitude into north-up order and leaves the 60 rows south of 60° S empty. No Antarctic vegetation is inferred from that gap.

### Channels

The four unsigned bytes at each cell encode data. Read class and validity with nearest sampling. Decode a normalised channel by multiplying it by 255 to recover its byte value.

| Byte | Field | Encoding |
| --- | --- | --- |
| R | Original BIOME4 class | Integer 1–28 where supplied. Zero means no colour support. |
| G | Relative leaf area | Round the archived `lai` value times 255/600. The selected raw values range from 0 to 567. |
| B | Annual net primary production | Round `npp` in grams of carbon per square metre per year times 255/2500. Selected maximum 2380. |
| A | Source support | 255 inside a modelled land or ice cell. Zero outside, including colour padding. |

The source file lists leaf area in square metres per square metre without a scale attribute. The [BIOME4 implementation maintained by co-author Mario Krapp](https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L785) writes leaf area times 100 as an integer. Interpreting the stored values as hundredths is therefore an inference from the model code. For display, the normalised G component times six approximates the leaf area index. The builder retains a fixed linear scaling across all dates.

The source includes both missing values and class zero for water bodies. The vegetation layer leaves water classification to the water grids. To limit edge artefacts, the builder copies R, G and B from the nearest original valid cell into empty cells up to two grid spacings away. It uses Euclidean distance on the angular grid, wraps longitude, and resolves ties towards the north then the west. Original valid cells never change. Padding cannot spread from an already padded cell. **Use A to test geographical support.** A zero-alpha cell with nonzero R may contribute to colour smoothing only. Continuous channels can be filtered. A class number must be looked up before blending colours.

| Code | Vegetation or surface | Code | Vegetation or surface |
| ---: | --- | ---: | --- |
| 1 | Tropical evergreen forest | 15 | Temperate sclerophyll woodland |
| 2 | Tropical semi-deciduous forest | 16 | Temperate broadleaved savanna |
| 3 | Tropical deciduous forest or woodland | 17 | Open conifer woodland |
| 4 | Temperate deciduous forest | 18 | Boreal parkland |
| 5 | Temperate conifer forest | 19 | Tropical grassland |
| 6 | Warm mixed forest | 20 | Temperate grassland |
| 7 | Cool mixed forest | 21 | Desert |
| 8 | Cool conifer forest | 22 | Steppe tundra |
| 9 | Cold mixed forest | 23 | Shrub tundra |
| 10 | Evergreen taiga or montane forest | 24 | Dwarf shrub tundra |
| 11 | Deciduous taiga or montane forest | 25 | Prostrate shrub tundra |
| 12 | Tropical savanna | 26 | Cushion forb, lichen and moss tundra |
| 13 | Tropical xerophytic shrubland | 27 | Barren |
| 14 | Temperate xerophytic shrubland | 28 | Land ice |

Class 18 is part of the source legend but absent in the three selected grids. Among cells valid in both maps, 7303 change class between 3000 and 2000 BP, and 9586 between 2000 and 1000 BP. These counts are checks on the conversion. They do not measure the area of historical land clearance.

### Reproduction from the archive

The default path reads bytes 1,010,718,423 through 1,020,543,773 inclusive of [Figshare file 22659026](https://ndownloader.figshare.com/files/22659026). This verified range contains the final time chunks of all three fields. The input uses HDF5 byte shuffling and DEFLATE with 24 × 100 × 240 chunks. The script reverses these filters and checks the SHA-256 of each decoded three-slice array against an independent HDF5 read. The hashes protect against applying these offsets to a different archive layout.

If a network cannot serve ranges, download the complete `LateQuaternary_Environment.nc` from the cited Figshare release and add `--beyer ../LateQuaternary_Environment.nc` to the build command. This path reads coordinates and all three variables through the NetCDF library and applies the same decoded-array checks.

## European forest cover

Marco Zanon and co-authors (2018), [Interpolated European forest cover with standard error estimates and interpolated arboreal pollen](https://doi.org/10.1594/PANGAEA.886656), PANGAEA, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). The [study](https://doi.org/10.3389/fpls.2018.00253) uses fossil pollen with modern analogues. Modern pollen and remotely measured forest cover form a calibration set. The authors interpolate the historical estimates across time and space and correct for bias in dense forest. Sparse sites and fossil assemblages without close analogues constrain interpretation.

Each of these seven maps represents a 250-year window centred on a calibrated age before 1950 CE. The [published archive](https://store.pangaea.de/Publications/Zanon-etal_2018/Forest-cover-pollen_maps.zip) contains separate forest, pollen and error grids. The builder takes only `forest_cover/forest_cover_{age}.grd`. Its `z` values are estimated forest percentages. The five-arcminute spacing describes the interpolation grid. A coloured pixel does not imply a pollen site in that cell. For local uncertainty consult the separate error maps in the archive.

The builder flips latitude and stores `round(percent × 254 / 100)` as one unsigned byte. Zero is a valid estimate of no forest. **255 is missing**. Decode a valid byte as `value / 254` for a fraction. Do not interpolate missing bytes as forest. No padding is applied to this product.

## Ice and atmospheric perspective

The land-ice class in the half-degree biome files describes very broad support. The raw class remains available to the point reader. The shader does not paint those cells as individual snowfields. It estimates the underlying colour from decoded neighbours. Visible snow depends on warm-quarter temperature and the elevation difference between local terrain and the mean positive relief of the corresponding five-arcminute climate cell. The display uses a 5.5 K/km lapse assumption limited to 12 K either way. Slope and small-scale texture modulate that signal. The lapse rate, exposure and saturation thresholds are illustrative. They cannot locate an ancient glacier terminus. The independent Greenland geometry is unaffected.

Unsupported climate samples fall back to a latitude and elevation estimate. Atmospheric scattering is strongest near the horizon. A long line of sight above the atmosphere does not automatically imply thick haze.

## Conversion checks

| Age BP | Global valid cells | Global colour padding | European valid cells |
| ---: | ---: | ---: | ---: |
| 3000 | 63,637 | 12,657 | 167,236 |
| 2750 | — | — | 167,283 |
| 2500 | — | — | 167,392 |
| 2250 | — | — | 167,439 |
| 2000 | 63,378 | 12,721 | 167,513 |
| 1750 | — | — | 167,579 |
| 1500 | — | — | 167,632 |
| 1000 | 63,145 | 12,768 | — |

At 65° W, 5° S the global grid reports tropical evergreen forest in all three periods. At 25° E, 23° N it reports desert, and at 44.5° W, 72° N it reports land ice. These checks help detect transposed axes and reversed latitude.
