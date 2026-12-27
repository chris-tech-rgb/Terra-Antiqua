# Etna surface height and water mask

The default [data build](bootstrap.md) includes a modern surface and a permanent-water mask around Mount Etna. The terrain renderer obtains the historical landscape colours from environmental data. This extension supplies only heights and numerical water flags. It cannot reconstruct the shapes of ancient lava flows or date the coastline.

## Layout

Both files cover 14.25–15.45° E and 37.2–38.4° N. These are the outer edges in WGS 84. The rasters have 4320 columns and 4320 rows, with one arcsecond per pixel. Files start in the northwest and proceed east through each row. Cell centres have longitude `14.25 + (column + 0.5) / 3600` and latitude `38.4 − (row + 0.5) / 3600`.

- `etna2.i16` contains signed little-endian 16-bit heights in fifths of a metre. The builder joins four [Copernicus GLO-30](https://doi.org/10.5270/ESA-c5d3d65) elevation tiles at their original postings and averages the four corners of each output cell. Buildings and vegetation can raise the reported surface. The 0.2 m encoding increment describes storage precision only.
- `etna2.rgba` uses four unsigned bytes per cell. The first is 1 where permanent water covers at least half a cell and 0 otherwise. The other three bytes are reserved and zero. The builder reads class 80 from the [ESA WorldCover 2021 v200 classification](https://doi.org/10.5281/zenodo.7254221), converts it to a binary mask, and resamples it with area averaging. Narrow channels and temporary water can be missed.

## Reproduce the local grids

```sh
python -m pip install numpy rasterio requests
python tools/natural.py --cache ../TerraCache --output ../Data
```

This standalone command checks the sizes and SHA-256 digests of six inputs. It verifies map bounds and checks water samples on both coasts and a land sample on Etna. The selected source release produces 6,869,868 water cells and a maximum packed height of 3321.8 m. These are build checks. They do not establish the summit height in antiquity.

## Attribution

© ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA WorldCover consortium.

WorldCover is distributed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The mask conversion and resampling are described above.

[Copernicus DEM data and citation](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM) and [GLO-30 licence](https://documentation.dataspace.copernicus.eu/APIs/SentinelHub/Data/DEM/resources/license/License-COPDEM-30.pdf).

produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.

The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.
