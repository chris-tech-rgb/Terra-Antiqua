# Build the desktop data

Start in the source checkout. The standalone builder prepares relief, water masks, sea-level changes, vegetation and river distances from public data. These numerical layers provide the inputs for the rendered terrain. Keep the cache and generated files outside the checkout. Place the application executable beside its `Data` directory.

## Quick start on Windows

Use 64-bit Python 3.11 or newer. These PowerShell examples place the virtual environment, cache and output next to the checkout. Adjust the output path to match the executable location.

```powershell
python -m venv ..\TerraEnv
..\TerraEnv\Scripts\python.exe -m pip install numpy scipy rasterio pyshp requests netCDF4 pyogrio "shapely>=2"
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --cache ..\TerraCache --output ..\Data
```

The build checks its output files. To verify an existing installation offline, run the following command with the same selection flags.

```powershell
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --check --output ..\Data
```

| Selection | First download | Generated files | Coverage |
| --- | ---: | ---: | --- |
| `--base-only` | 1.87 GB | 699 MB | Global relief, water and four sea-level slices, three global biome maps, seven European forest maps and three waterway grids |
| Default | 2.00 GB | 811 MB | Base selection plus the extended Etna surface and water mask |
| `--mountains` | Additional Copernicus tiles | 58 MB extra | Also builds elevation patches for Olympus, Santorini and the smaller Etna area |

The estimates use decimal units and exclude Python packages. Allow several GB of disk space for originals, working files and outputs. The waterway build needs several GB of working memory in either configuration. The default builder runs the major conversions sequentially to limit peak memory use.

## Downloads and verification

[bootstrap.py](../tools/bootstrap.py) verifies the size and SHA-256 digest of the original global relief, land, lake and sea-level inputs. The Etna, vegetation and waterway builders verify their additional inputs. The waterway builder can reuse the shared Natural Earth archives in its parent cache. Retain the cache to rebuild offline. Run the same command after an interrupted transfer. The base downloader can resume incomplete files where supported.

The global vegetation reader requests a verified byte range from a large NetCDF file. On networks that cannot serve ranges, obtain the complete published file as explained in [vegetation](vegetation.md) and append `--beyer ../LateQuaternary_Environment.nc` to the build command. This increases the first download by about 1.32 GB.

A checksum failure can indicate a damaged download or a change to the source release. Retry with a separate cache before reviewing the upstream version. Keep Python optimisation disabled during the build so the terrain readers can check bounds and reference samples.

The offline `--check` operation confirms the required names and byte counts for the selected configuration. The individual builders also check source geometry, data ranges and sample locations during generation. Structural checks cannot determine historical accuracy. The [waterway builder](../tools/waterways.py) supports additional offline validation through `--check --output ../Data/waterways`.

## Sources and interpretation

- [NOAA NCEI ETOPO 2022](https://doi.org/10.25921/fd45-gt74) supplies the modern ice surface, land relief and bathymetry. The builder resamples the [60 arcsecond grid](https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/60s/60s_surface_elev_gtif/) to 90 arcseconds and rounds heights to metres.
- [Natural Earth physical vectors](https://github.com/nvkelso/natural-earth-vector/tree/master/10m_physical) are public domain, at a 1:10 million scale. Land and selected lake classes supply the initial mask. The separate [waterways](waterways.md) step integrates HydroLAKES, GeoDAR and Global Dam Watch, screens modern impoundments, and rasterises river and shore distances.
- De Groeve et al., Universiteit van Amsterdam, [SLW140 2021](https://doi.org/10.21942/uva.20029220.v1) and [spatial relative sea level](https://doi.org/10.21942/uva.20029991.v2), both [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Shelf changes compare each selected model slice to the same model at 0 BP. Deep offshore cells lack a shelf classification. These models cannot resolve individual years, sediment accumulation or river migration.
- [Global potential vegetation and European forest estimates](vegetation.md) use BIOME4 output and pollen reconstructions. Their windows and coverage differ. Files are supplied in both builds.
- The default [Etna grids](imagery.md) use Copernicus GLO-30 elevation and the permanent-water class of ESA WorldCover. Their modern reference dates limit the interpretation of volcanic and coastal changes.

## File layout

The raw grids start in the northwest and proceed east across each row. Signed 16-bit values are little-endian. Place the vegetation and waterway files in their named subdirectories.

| File | Layout | Meaning |
| --- | --- | --- |
| `earth.i16` | 14400 × 7200 | Modern elevation in metres |
| `earth.u8` | 14400 × 7200 | Initial mask, 0 land, 1 ocean, 2 inland water |
| `changes.u8` | 10797 × 5400 | Four two-bit fields, earliest first from the low bits. 1 for land becoming water, 2 for water becoming land and 0 for no detected change |
| `rsl.i16` | 1800 × 901 × 4 | Relative sea level in centimetres, four interleaved values per position |
| `vegetation/biome-{age}.rgba` | 720 × 360 × 4 | Biome class, leaf area, net primary production and support mask |
| `vegetation/forest-{age}.u8` | 648 × 510 | European forest fraction in 0–254, with 255 for missing data |
| `waterways/waterways.u8` | 14400 × 7200 | Surface-water and exclusion classes |
| `waterways/distance.i8` | 14400 × 7200 | Signed shore distance |
| `waterways/rivers.u8` | 14400 × 7200 | River distance |
| `etna2.i16`, `etna2.rgba` | 4320 × 4320 each | Optional local elevation in 0.2 m units and four unsigned bytes with water in the first byte |

The sea-level model order is 3000, 2500, 2000 and 1500 years BP. The vegetation files represent other time steps. Check each product's dates before combining layers.

## Other layers

The [global climate grids](climate.md), finer relief, [Greenland ice history](greenland.md), [Ravenna and Mobile Bay surfaces](terrain-history.md), [site catalog](catalog.md) and separately prepared [local coast interpretations](geometry.md) are independent additions. They are outside the default bootstrap. Consult the [research register](research-register.md) to distinguish active products in the fuller desktop edition from possible future extensions.
