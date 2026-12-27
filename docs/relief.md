# Optional relief and bathymetry

The [base build](bootstrap.md) supplies a global 90 arcsecond surface. Two independent additions provide finer modern relief at closer zoom levels. NOAA ETOPO includes elevations and sea-floor depths. Copernicus GLO-90 adds land-surface detail in the eastern Mediterranean.

## Build and install

Run these PowerShell commands from the repository root with 64-bit Python 3.11 or newer. The examples reuse the virtual environment from the base build. Adjust `..\Data` to the directory beside the executable. Each output path names the subdirectory the application reads.

```powershell
..\TerraEnv\Scripts\python.exe -m pip install numpy rasterio requests
..\TerraEnv\Scripts\python.exe tools\relief.py --cache ..\TerraCache\relief --output ..\Data\relief
..\TerraEnv\Scripts\python.exe tools\basin.py --cache ..\TerraCache\basin --output ..\Data\basin
```

[relief.py](../tools/relief.py) builds both ETOPO layers by default. Append `--world-only` for just the global 30 arcsecond grid or `--region-only` for just the 15 arcsecond grid. Select at most one flag. The two runs can share the same cache and output directories. [basin.py](../tools/basin.py) can run independently of either ETOPO layer. Both scripts use public HTTPS downloads and run checks with Python assertions, so leave Python optimisation disabled. Restart the application after installing the files.

| Layer | Geographic extent | Download | Installed size | Files |
| --- | --- | ---: | ---: | ---: |
| ETOPO 2022, 30 arcseconds | 180° W to 180° E, 90° S to 90° N | 1,586 MB | 1,866 MB | 288 |
| ETOPO 2022, 15 arcseconds | 0° to 60° E, 15° N to 60° N | 376 MB | 311 MB | 12 |
| Copernicus GLO-90, 3 arcseconds | 18° to 38° E, 30° N to 43° N, where tiles exist | 683 MB | 573 MB | 199 |

These are rounded decimal sizes from the reference build. All three layers occupy about 2.75 GB when installed. Allow at least 7 GB for the downloads, retained chunks and outputs together, in addition to the base build. The renderer loads a moving window of tiles as the camera approaches the terrain. Its active window can be smaller than the downloaded extent.

## NOAA ETOPO 2022

The script downloads the [global 30 arcsecond surface GeoTIFF](https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/30s/30s_surface_elev_gtif/ETOPO_2022_v1_30s_N90W180_surface.tif) in 8 MiB byte ranges. It checks each response range and length against a total of 1,585,813,987 bytes and keeps the parts alongside the assembled GeoTIFF. The regional build downloads twelve [15 arcsecond surface GeoTIFFs](https://www.ngdc.noaa.gov/mgg/global/relief/ETOPO2022/data/15s/15s_surface_elev_gtif/) and checks transfer lengths. Rerun the command after an interruption to reuse complete inputs and parts. A server or proxy that ignores range requests prevents the global transfer. In that case, save the complete linked GeoTIFF under its original name in the relief cache.

Each output spans 15° by 15°. The name `Data/relief/{seconds}_{west}_{north}.i16` uses the **northwest** corner in signed whole degrees. For example, `15_15_45.i16` covers 15–30° E and 30–45° N. Negative longitudes lie west of Greenwich. The exporter reads windows on the source grid, checks their resolution, dimensions and height range, then rounds elevations to 0.5 m increments. Multiply stored values by 0.5 to recover metres. The surface product represents the present ice surface where ice is mapped. Underwater values describe modern bathymetry.

Credit NOAA National Centers for Environmental Information (2022), [ETOPO 2022 15 Arc-Second Global Relief Model](https://doi.org/10.25921/fd45-gt74). Include the access date and grid resolution when citing a downloaded subset. The [NOAA product page](https://www.ncei.noaa.gov/products/etopo-global-relief-model) and [MacFerrin et al. (2025)](https://doi.org/10.5194/essd-17-1835-2025) describe the source compilation, validation and reference systems.

## Copernicus DEM GLO-90

The basin builder requests one-degree Cloud Optimized GeoTIFFs from the [public Copernicus DEM archive on AWS](https://registry.opendata.aws/copernicus-dem/). The requested rectangle contains 260 possible cells. In the reference build, 199 source names matched the [GLO-90 tile inventory](https://copernicus-dem-90m.s3.amazonaws.com/tileList.txt). The other 61 cells have no listed file. The [archive documentation](https://copernicus-dem-90m.s3.amazonaws.com/readme.html) explains the omission of ocean tiles. The builder skips HTTP 404 responses and leaves missing cells without an output. Persistent transfer errors also leave a gap and print `Unavailable`. Compare the actual names with the inventory before treating a missing tile as open water.

The name `Data/basin/{west}_{south}.i16` uses the **southwest** corner. For example, `25_36.i16` covers 25–26° E and 36–37° N. The script checks the source bounds and uses bilinear interpolation to place the surface on a uniform 1,200 × 1,200 grid for each degree. It multiplies heights by five, rounds and clips to the range −32,766 through 32,766. Multiply the resulting integers by 0.2 to recover nominal metres. To preserve exact zeros as possible flat water surfaces, any nonzero height that would round to zero receives the value +1. This convention can change the sign of a tiny negative height. Zero alone cannot determine whether a cell was sea, lake or dry land.

The additional `--regional-only` pass writes 28 tiles into the same directory. Four cover the Titicaca area, 18 cover central Sweden and six cover the selected Nile reach. The renderer reads up to sixteen tiles in a moving window. The builder uses posting coordinates and an extra sample from neighbouring tiles along the east and south edges, extending the nearest sample if a neighbour is absent. It accounts for changes in longitude spacing at high latitudes. The output spacing does not improve the source resolution.

GLO-90 is a digital surface model. It may include vegetation, infrastructure and buildings. It supplies no sea-floor depths. Cite [Copernicus DEM](https://doi.org/10.5270/ESA-c5d3d65) and retain the following modified-data notice from the [official licensing and citation guidelines](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM).

> produced using Copernicus WorldDEM-90 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved

## Check a local installation

All files contain one signed little-endian 16-bit value per cell, with no header or row padding. Rows run from north to south and columns from west to east in both naming schemes. Coordinates use WGS 84 longitude and latitude. Heights refer to the EGM2008 geoid.

| File pattern | Columns × rows | Bytes per tile |
| --- | ---: | ---: |
| `Data/relief/30_*.i16` | 1,800 × 1,800 | 6,480,000 |
| `Data/relief/15_*.i16` | 3,600 × 3,600 | 25,920,000 |
| `Data/basin/*.i16` | 1,200 × 1,200 | 2,880,000 |

The following commands group installed tiles by byte length. Run the lines for the selected layers and compare the counts and sizes with the tables above.

```powershell
Get-ChildItem ..\Data\relief\30_*.i16 | Group-Object Length | Select-Object Count, Name
Get-ChildItem ..\Data\relief\15_*.i16 | Group-Object Length | Select-Object Count, Name
Get-ChildItem ..\Data\basin\*.i16 | Group-Object Length | Select-Object Count, Name
```

The optional builders reuse cached inputs without a checksum manifest. To investigate a suspect file, use a fresh cache and output directory for that layer. File sizes establish structural consistency only.

## Historical limits

Both datasets describe modern terrain. Angular spacing determines sampling density, and physical east–west spacing decreases toward the poles. Rounding heights to 0.5 m or 0.2 m does not establish survey accuracy at either scale. These layers cannot by themselves resolve an ancient shoreline, remove recent construction, date a landslide, reconstruct delta sedimentation or reverse volcanic change. The application uses separate dated evidence for historical adjustments. Modern relief remains the reference wherever that evidence is absent.
