# Global palaeoclimate grids

The terrain renderer can sample four century averages from CHELSA-TraCE21k v1.0. The climate model estimates air temperature and precipitation. A surface colour or vegetation class derived from them is an interpretation. The climate layers alone cannot identify an ancient forest, field, river course or seasonal snow edge.

## Rebuild

Use 64-bit Python 3.11 or later from the repository root. The output path names the climate subdirectory itself. The download helper is shared with [bootstrap.py](../tools/bootstrap.py).

```powershell
python -m pip install numpy rasterio requests
python tools/climate.py --cache ../TerraCache/climate --output ../Data/climate
python tools/climate.py --check --output ../Data/climate
```

The first command installs dependencies. The build downloads twelve public GeoTIFFs (about 2.83 GB), checks their size and SHA-256, validates their georeferencing, date, units and scale, then writes about 233 MB. The cache retains the original 30 arcsecond files. Use `--workers 1` for sequential downloads or rerun after an interruption to resume transfers. A change in an upstream file requires review. The offline check verifies dimensions, coverage, physical ranges, distinct time slices and reference locations.

## Time axis

Table 4 of the [CHELSA-TraCE21k technical specification, version 1.1](https://www.envidat.ch/dataset/c88baa58-dbae-452c-8c2c-343e4c9fb885/resource/613fcb27-3649-4b5f-8880-984403cccd62/download/chelsa-trace21k_technical_documentation.pdf) supplies the mapping below. Negative years follow the publisher's proleptic Gregorian numbering. BP labels are the publisher's rounded century ages.

| Channel | File time ID | ka BP | Years included | Approximate centre |
| --- | --- | ---: | ---: | ---: |
| R | `-010` | 3.0 | −1100 through −1001 | −1050 |
| G | `-005` | 2.5 | −600 through −501 | −550 |
| B | `0000` | 2.0 | −100 through −1 | −50 |
| A | `0005` | 1.5 | 400 through 499 | 450 |

Each value summarizes one century. The samples are separated by 500 years. Interpolating the channels gives a visual transition between model windows. The data cannot reconstruct weather in an individual year or resolve events between those windows. For a continuous display, clamp the ends of the time axis to the available layers.

## Raster layout

All outputs use 4,320 columns and 2,160 rows on a global longitude and latitude grid, west to east and north to south. Outer edges are −180°, 180°, 90° and −90°. Cell centres lie half a cell inside those edges. Each cell spans 5 arcminutes, approximately 9.3 km north to south. There is no header or row padding.

| File | Per-cell format | Units and meaning |
| --- | --- | --- |
| `temperature.i16` | Four interleaved little-endian signed 16-bit integers | BIO01 mean annual near-surface air temperature, tenths of a degree Celsius |
| `precipitation.i16` | Same | BIO12 annual precipitation, millimetres of water equivalent |
| `warmest.i16` | Same | BIO10 mean near-surface temperature of the warmest three-month period, tenths of a degree Celsius |
| `coverage.u8` | One unsigned byte | Bits 0 through 3 indicate direct model coverage of all three variables in R, G, B and A respectively. Values are 15 in the common footprint and 0 outside. |

For a normalized signed 16-bit GPU sample, multiply each channel by 32767. Divide the temperature values by 10 to recover degrees Celsius. Sample the coverage flags with point filtering. The coverage file describes the data footprint only. It does not measure confidence.

## Spatial processing and gaps

The original WGS 84 grids have 43,200 columns and 20,880 rows, covering approximately 84° N through 90° S. GDAL averages source values by pixel overlap on the target grid, accounting for the half-arcsecond displacement of the input grid edges. The current GeoTIFFs store temperature in kelvins with a 0.1 scale and annual precipitation in kilograms per square metre with a scale of 1. The conversion subtracts 273.15 K before rounding to tenths of a degree Celsius. One kilogram of water per square metre equals one millimetre of precipitation.

Source values exist on both sides of most coasts. No modern shoreline mask is imposed on the climate grids. The renderer should use a separate land and water reconstruction. Padding at the following edges prevents linear filtering from mixing valid data with missing or anomalous zero values.

- The northern 72 output rows repeat the first available climate row because the source ends at about 84° N.
- The specification warns about false precipitation zeros at the antimeridian. The first eight and last twelve source columns are affected. One western and two eastern output columns repeat their nearest unaffected precipitation column.
- The precipitation rasters contain continuous zero rows south of about 80° S. For display, the southernmost 120 output rows repeat the last preceding precipitation row. Elsewhere, dry cells retain genuine zero values.

The common coverage mask excludes each of these regions. For this checked data release, the app uses that mask for precipitation only. BIO01 and BIO10 have complete coverage from row 72 through 2159. Use those fields separately, including in Antarctica and at the dateline. The warm-season contrast is BIO10 minus BIO01 in degrees Celsius. BIO10 is the local warmest consecutive three-month mean. Neither latitude nor the March/September display selection chooses a fixed quarter.

The three unsupported precipitation columns are linearly bridged between intact neighbours for natural appearance only. The precipitation theme and point reader continue to exclude those cells and the southern precipitation gap. Cells at or above 84° N have no temperature data either. The input has some sharp one-cell gradients close to the meridian. The temperature themes preserve them for review. Avoid interpreting padded values as observations. Downscaling accounts for local relief and precipitation processes, but the original CCSM3-TraCE21k circulation model is coarser than the distributed grids. Additional texture detail or threshold-based snow and vegetation effects cannot increase the underlying evidential resolution.

## Sources and attribution

- Dirk N. Karger (2025), [CHELSA-TraCE21k-centennial-bioclim and topographic data since the Last Glacial Maximum](https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim). The current product page lists [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/). The script reads BIO01, BIO10 and BIO12 from the [public CHELSA object store](https://envicloud.wsl.ch/#/?bucket=https%3A%2F%2Fzhc-c.s3.cloud.switch.ch%2Fchelsa01%2F&prefix=chelsa_trace21k%2Fglobal%2Fbioclim%2F).
- The GeoTIFF metadata also cites Karger, D. N., Nobis, M. P., Normand, S., Graham, C. H. and Zimmermann, N. E. (2020), [CHELSA-TraCE21k, EnviDat](https://doi.org/10.16904/envidat.211). The [original record description](https://www.envidat.ch/metadata/chelsa_trace) mentions [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/). The structured licence fields for that same record in [EnviDat](https://www.envidat.ch/api/3/action/package_show?id=chelsa_trace) and [DataCite](https://api.datacite.org/dois/10.16904/envidat.211) list [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
- Methods and validation are described by [Karger et al. (2023), Climate of the Past 19, 439–456](https://doi.org/10.5194/cp-19-439-2023).

The three licence statements refer to different catalogue entries or fields. The source checkout contains the build code and links only. Before redistributing data or derivatives, confirm the applicable terms with the publisher, keep attribution and describe the spatial averaging, unit conversion and edge padding.
