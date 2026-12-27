# Rebuild the desktop data

Start at the root of a fresh source checkout. The bootstrap script downloads public inputs and builds the map without a web application, credentials or a separate project. Keep the raw cache and generated files outside the checkout. Place the application executable next to its `Data` directory.

## Quick start on Windows

Use 64-bit Python 3.11 or newer. The examples use PowerShell and put the virtual environment, cache and output next to the checkout. Adjust the output path to match the executable's location.

```powershell
python -m venv ..\TerraEnv
..\TerraEnv\Scripts\python.exe -m pip install numpy scipy rasterio pyshp Pillow requests
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --cache ..\TerraCache --output ..\Data
```

The build verifies the results. To check an existing installation without network access or rebuilding, run the following command.

```powershell
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --check --output ..\Data
```

Use the same selection flags when verifying a smaller or larger installation.

| Selection | Download on the first build | Generated data | Coverage |
| --- | ---: | ---: | --- |
| `--base-only` | 1.72 GB | 421 MB | World elevation and water, four sea-level model slices, global texture and eastern Mediterranean detail |
| Default | 2.32 GB | 553 MB | Base set plus an extended Etna surface, mask and RGB image |
| `--mountains` | Additional Copernicus tiles | About 58 MB extra | Also builds Olympus and Santorini elevation grids and the original smaller Etna grid |

The estimates use decimal units, excluding Python packages. The cached partial GeoTIFFs can occupy more disk space than the transferred bytes. Allow several GB of free space. The local Sentinel-2 build uses several GB of RAM. On a smaller computer, start with `--base-only`.

## Downloads and recovery

The seven base inputs are pinned by file size and SHA-256 in [bootstrap.py](../tools/bootstrap.py). The script checks each cached file before reuse. For interrupted base transfers it requests the missing bytes on the next run. The local Sentinel-2 reader uses HTTPS byte ranges for just the source blocks inside the scene. Use a direct connection that permits range requests to the public ESA buckets.

Run the same command again after a transient error. A different checksum may indicate a revised dataset or a damaged cache. Use a fresh cache directory to rule out local damage. If a newly downloaded file still differs, verify the upstream release and dimensions before revising the pinned input. Do not use Python's optimisation flag during the build because the source readers check grid bounds and metadata with assertions.

The verifier checks expected binary lengths and decodes each texture to confirm dimensions, channels, JPEG sampling and the sRGB profile. These are structural checks. They cannot establish the accuracy of a reconstructed shoreline.

## Sources and transformations

- [NOAA NCEI, ETOPO 2022](https://doi.org/10.25921/fd45-gt74), [60 arc-second surface grid](https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/60s/60s_surface_elev_gtif/). The build resamples the modern ice-surface and bathymetric grid to 14,400 × 7,200 cells and rounds heights to metres.
- [Natural Earth land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) and [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), public-domain physical vectors at 1:10 million. These supply the modern land, ocean and lake categories.
- De Groeve et al., Universiteit van Amsterdam, [Shelf sea extent rasters, SLW140 2021](https://doi.org/10.21942/uva.20029220.v1) and [Spatio-Temporal Relative Sea Level Curve](https://doi.org/10.21942/uva.20029991.v2), both [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The script retains four 500-year model slices and compares land and shelf categories to the model's own present-day reference. Cells outside the shelf classification contribute no categorical change. These grids cannot resolve individual years, delta deposition or local channel migration.
- [NASA Earth Observatory Blue Marble](https://science.nasa.gov/earth/earth-observatory/blue-marble-next-generation/base-map/) supplies the global and regional natural-colour imagery. The Etna extension uses ESA WorldCover Sentinel-2 and Copernicus GLO-30. See [imagery and credits](imagery.md) for processing, required notices and coverage limits.

## Expected files

All raw grids are north-up, row-major, with the first cell in the northwest. Signed 16-bit values are little-endian.

| File | Layout | Meaning |
| --- | --- | --- |
| `earth.i16` | 14400 × 7200 | Modern elevation in metres |
| `earth.u8` | 14400 × 7200 | 0 land, 1 ocean, 2 inland water |
| `changes.u8` | 10797 × 5400 | Four two-bit fields, least significant first. 1 indicates water replacing land, 2 indicates land replacing water, 0 records no detected transition |
| `rsl.i16` | 1800 × 901 × 4 | Relative sea level in centimetres, four interleaved values per position |
| `natural.jpg`, `mediterranean.jpg` | 16384 × 8192 and 8160 × 6720 | Modern colour references |
| `etna2.i16`, `etna2.rgba` | 4320 × 4320 | Local modern height in 0.2 m units and a four-channel byte grid with water in the first channel |
| `etna2.jpg` | 7200 × 7200 | Local natural-colour composite |

The packed model order is 3000, 2500, 2000 and 1500 years BP. These are model intervals with a 1950 reference. They do not provide observations at the date selected by the user.

## Other layers

The default commands do not bundle a field-site catalogue, regional studies or custom coastal polygons. The global model and Etna can be built independently. The optional `terrain.py --only local` and catalogue conversion paths use separately prepared research material and are outside this bootstrap. To build the public Ravenna and Mobile Bay historical surfaces separately, see [local historical grids](terrain-history.md). The independent `natural.py miletus` target builds a modern colour texture only.
