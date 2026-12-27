# Modern RGB imagery

The desktop globe uses a contemporary visual reference. A modern lava field, farm, road, port, or water body remains contemporary even when viewed alongside an earlier reconstruction. The photographs and composites do not establish ancient ground heights, vegetation, or shorelines.

## Texture coordinates

All JPEGs are north-up, equirectangular RGB images in the WGS 84 geographic coordinate system. They use an embedded sRGB profile, 8 bits per channel and 4:4:4 JPEG sampling. Coordinates below specify the outer pixel edges in degrees. No labels, grids, borders, bathymetric colours, or terrain illumination are baked into the textures.

| File | Width × height | West | South | East | North | Reference |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `natural.jpg` | 16384 × 8192 | −180 | −90 | 180 | 90 | NASA, August 2004 |
| `mediterranean.jpg` | 8160 × 6720 | 10 | 20 | 44 | 48 | NASA, August 2004 |
| `etna2.jpg` | 7200 × 7200 | 14.25 | 37.2 | 15.45 | 38.4 | ESA, 2021 annual median, extended scene |
| `etna.jpg` | 6000 × 6000 | 14.8 | 37.5 | 15.3 | 38 | ESA, 2021 annual median |
| `miletus.jpg` | 7200 × 6300 | 26.7 | 37.2 | 27.9 | 38.25 | ESA, 2021 annual median, small NASA fallback |

For a point inside the footprint, texture coordinates measured from the northwest are `u = (longitude − west) / (east − west)` and `v = (north − latitude) / (north − south)`. Wrap longitudes only on the global texture.

## Global and regional sources

Imagery by **NASA Earth Observatory**, Reto Stöckli, NASA Goddard Space Flight Center.

The [Blue Marble Next Generation base map](https://science.nasa.gov/earth/earth-observatory/blue-marble-next-generation/base-map/) combines imagery from the Terra MODIS instrument. The build reads the [global August GeoTIFF](https://assets.science.nasa.gov/content/dam/science/esd/eo/images/bmng/bmng-base/august/world.200408.3x21600x10800_geo.tif) and reduces it from 21600 × 10800 pixels using Lanczos resampling. The regional layer is a native window from [August tile C1](https://assets.science.nasa.gov/content/dam/science/esd/eo/images/bmng/bmng-base/august/world.200408.3x21600x21600.C1_geo.tif) at 240 samples per degree, nominally 500 m. Both retain the source RGB rendering.

NASA's [method and limitations](https://science.nasa.gov/earth/earth-observatory/blue-marble-next-generation/) describe cloud screening, snow ambiguity, and the use of a flat blue colour in deep water. Some transitions into coastal water remain visible. This is a seasonal composite and can contain residual cloud or snow artefacts.

## Local sources

© ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA WorldCover consortium.

[ESA WorldCover annual composites and usage terms](https://esa-worldcover.org/en/data-access) and the related [WorldCover 10 m 2021 v200 land classification](https://doi.org/10.5281/zenodo.7254221) are provided under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The changes for this application are described below.

- The [annual tile index](https://esa-worldcover.s3.eu-central-1.amazonaws.com/esa_worldcover_grid_composites.fgb) identifies the 2021 Sentinel-2 L2A median composites. The original Etna scene uses N37E014 and N37E015. The extended scene also uses N38E014 and N38E015. The Aegean scene uses N37E026, N37E027, N38E026 and N38E027.
- Each 1° tile contains 12,000 samples per degree. The renderer selects red, green and blue reflectance from B04, B03 and B02 respectively. The fourth band helps detect missing data. All colour channels share the same display curve, `round(255 × min(DN / 3400, 1)^0.69)`, where the source stores reflectance multiplied by 10,000. The smaller Etna scene retains the native grid. The extended Etna scene and the Miletus and Ephesus scene average each 2 × 2 block before conversion.
- The source composite has missing data over open water. Class 80 in the 2021 land classification identifies water cells. Where the RGB composite has no valid sample in these cells, the map uses the median measured colour of that scene's water. A colour taper within mapped water softens transitions across gaps and dark blue offshore tile seams. It uses no depths or inferred seabed relief. The annual composite can still show differences in illumination, clouds and tile edges.
- The missing source cells in both Etna scenes are all mapped water, 2,576,886 in the smaller scene and 51,970,688 in the extended one. In the larger Aegean scene, 23,576,553 missing cells are water. A further 1,868 non-water cells in the Aegean source lack measurements. Their output pixels use the geographically corresponding NASA C1 colour at coarser resolution. This is a display fallback only.

## Extended Etna terrain

The `etna2` target in [natural.py](../tools/natural.py) also generates two 4320 × 4320 raw grids. Both have the exact outer bounds of `etna2.jpg`. The first row is at the north and the first column is at the west.

- `etna2.i16` stores modern surface height in fifths of a metre as signed little-endian 16-bit integers. The builder joins four [Copernicus GLO-30](https://doi.org/10.5270/ESA-c5d3d65) tiles on their original grid postings before averaging each group of four adjacent corners to the 1 arc-second cell centre. This keeps the grid continuous across tile boundaries. Buildings and vegetation can affect surface height. The storage increment does not express measurement accuracy.
- `etna2.rgba` stores four bytes per cell. The first byte is 1 when permanent water covers at least half of the cell according to ESA WorldCover 2021 class 80, and 0 elsewhere. The remaining bytes are zero. The source classification covers the full area. Shorelines can be affected by classification errors, resolution and the timing of water observations.

The original `etna` and regional `miletus` texture targets remain available separately. The [standalone bootstrap](bootstrap.md) uses the extended Etna scene by default.

### Copernicus notices

[Copernicus DEM data and citation](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM) and [GLO-30 licence](https://documentation.dataspace.copernicus.eu/APIs/SentinelHub/Data/DEM/resources/license/License-COPDEM-30.pdf).

produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.

The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.

## Rebuilding the files

From the repository root, choose separate local output and cache folders. The example uses directories outside the source tree. Python 3.11 or newer with NumPy, rasterio, Pillow, requests and SciPy is sufficient.

```sh
python -m pip install numpy rasterio Pillow requests scipy
python tools/natural.py --cache ../imagery-cache --output ../Data
```

Append one or more names, such as `etna miletus`, to limit the build. The script checks geographic bounds and channel metadata, then decodes the resulting JPEG and verifies its dimensions and colour profile. The TIFF files prefixed with a scene name in the download cache contain just the source blocks used by that scene. Use a new cache if the geographic bounds change. No imagery downloads are needed at runtime.
