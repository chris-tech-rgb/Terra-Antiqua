# Dated lake scenarios for Fucino

Lake Fucino in central Italy is a drained lake basin near 13.57 E, 42.00 N. It remained a lake after substantial drainage works in antiquity. The complete drainage of the nineteenth century lies outside the time slider. The model keeps a connected lake in all four display intervals.

## Evidence and calendar assumptions

[Carlo Giraudi's review of the indicators](https://www.terremarsicane.it/archivio-storico-terre-marsicane/sezionec.terremarsicane.it/storia4/illnu30000a.htm) gives an upper bound below 655 m around 2,800 years ago, an Iron Age bench near Luco, Trasacco and Ruscella at 662 to 664 m, and a separate estimate around 660 m at Roman reclamation. Giraudi warns that tectonic displacement affects apparent elevations. [The accompanying synthesis](https://www.terremarsicane.it/archivio-storico-terre-marsicane/sezionec.terremarsicane.it/storia3/levoluzioneg.htm) places an overall rise from about 2,800 to 2,300 years ago and a fall to about 1,800 years ago. Intermediate fluctuations remain unresolved.

[Leveau (1993), section on the lake after the first drainage works](https://www.persee.fr/doc/ahess_0395-2649_1993_num_48_1_279116?pageId=T1_13), reports estimates by S. d'Amato of about 90 and 60 square kilometres remaining after two stages of engineering. These residual areas are the inputs for the last two scenarios. [Galadini and Galli, trench evidence and Table I](https://www.annalsofgeophysics.eu/index.php/annals/article/download/4025/4090) describe the channels, drainage in the first and second centuries CE, and the eventual return of natural lake conditions around or after the end of the displayed period. [The ICDP workshop review (2024)](https://sd.copernicus.org/articles/33/249/2024/sd-33-249-2024.html) gives about 150 square kilometres before partial drainage. Leveau's two estimates imply about 140 square kilometres before drainage. This provides a scale check on the high scenario.

**The four bins are display conventions.** The 600 BCE dividing line takes the midpoint of two approximate natural markers, treating 2,800 and 2,300 years ago as roughly 850 and 350 BCE for this purpose. The following two breaks use the middle of each century of drainage activity. No source dates a jump in lake level to a bin boundary. Holding each scenario through its whole bin is a way to display sparse constraints. In particular, 655 m is a limiting footprint for an earlier low stand and 663 m is a representative high stand. Either could overstate the actual extent in a particular year.

| Inclusive display interval | Basis | Model height, m | Connected cells | Area, square km | Area at height minus and plus 1 m, square km |
| --- | --- | ---: | ---: | ---: | ---: |
| 1000 to 601 BCE | Upper limit of the low stand | 655 | 140628 | 99.7 | 89.9 to 108.9 |
| 600 BCE to 50 CE | Midpoint of bench elevations | 663 | 202385 | 143.5 | 140.3 to 146.1 |
| 51 to 150 CE | Residual area around 90 square km | 654 | 126855 | 89.9 | 78.6 to 99.7 |
| 151 to 500 CE | Residual area around 60 square km | 651.6 | 83728 | 59.4 | 38.0 to 73.8 |

The last column shows sensitivity to an imposed height change. It carries no statistical meaning. The separate 660 m estimate gives about 133.3 square kilometres on this surface. It may represent a different moment, reference height or interpretation of reclamation. The table follows the published residual areas for the engineered cases, leaving that estimate as an independent comparison. The exact engineering effect and duration remain uncertain.

## Surface and connectivity

The generator checks and joins the 41 N and 42 N tiles at 13 E of [Copernicus GLO-30](https://doi.org/10.5270/ESA-c5d3d65), a modern surface model in EGM2008 heights. Each output cell averages four adjacent postings and rounds to a decimetre. A five by five cell median on the low plain, where both raw and median heights are at most 670 m, reduces narrow drainage cuts and surface spikes. The same scenarios on the unfiltered model produce about 99.5, 143.3, 89.7 and 58.5 square kilometres respectively. This treatment cannot remove all modern roads, buildings or field works. It cannot restore earlier sediment thickness, tectonic movement or the exact basin floor.

The two early levels use the cited apparent elevations directly. The correspondence to the modern vertical reference is approximate. For the last two, the generator searches the monotone area curve in 0.1 m steps and picks the closest area. Cell areas use spherical latitude bands with a mean radius of 6371.0088 km. The inferred levels are specific to this DEM. Decimetres describe the encoding and search interval only.

Only cells connected through a shared edge to the basin interior at 13.57 E, 42.00 N qualify as water. A common working extent includes the connected 665 m envelope and a 32-cell fringe of surrounding terrain. Each grid excludes any disconnected low cells for its own stage. This protects adjacent valleys and small isolated depressions. A file is valid for its stated level only.

### Restricting later drainage features

The modern collector and banks cross the exposed lake floor. In the earlier model the late low stand inherited a straight chain of dry cells west of the Bacinetto and a curved underwater ridge around it. Both appear in the source elevations before median filtering. The [Abruzzo engineering report, pp. 15 to 16](https://www.arapabruzzo.it/wp-content/uploads/2020/01/MP-VIII-19-213-A_Relazione-geologica-ed-indagini.pdf#page=17) identifies the parallel collector channels and the Piccola Cinta around the pumped depression. The [basin authority drainage map](https://www.distrettoappenninomeridionale.it/images/_PROGETTI%20SPECIFICI/AQUA/download/studio/0760ST030101_00.pdf#page=9) shows their layout. [The archaeological and geomorphological review](https://doi.org/10.1007/s42990-022-00078-9) distinguishes Roman engineering from nineteenth-century land reclamation.

The generator traces the modern relief signatures on the verified raster. The collector, inner ring and two short lateral reaches have processing radii of 6, 4 and 3 cells respectively. These allowances include adjacent banks and the footprint of the median filter. They do not estimate channel widths. The union is limited to the connected 655 m basin on the median surface. Inside those 7.244 square km a discrete Laplace interpolation uses unchanged edge elevations and corrects for the east-west cell spacing at 42 N. This fills cuts and reduces raised banks without imposing a slope or a new outlet. Rounding to decimetres changes 8,462 cells covering 6.000 square km. The same surface serves all four stages.

At a fixed level of 651.7 m the procedure changes water classification over 0.318 square km, from a total of 60.612 to 60.882 square km. Repeating the area fit selects 651.6 m instead. The difference in the selected model level does not imply a measured historical change. A local check compares each traced centre cell with a Gaussian mean of the same surface at a scale of ten cells. Median absolute relief falls from 0.45 to 0.04 m on the collector and from 0.43 to 0.07 m on the inner ring. This tests suppression of the modern signatures only. Small isolated surface features remain. The interpolation cannot distinguish ancient cuts reworked by later construction or recover lost natural detail within the strips.

## Format and reproduction

`lakes-dated.tsv` is an ASCII table with columns `id from to level w s e n cols rows filename`, separated by tabs. The object ID is `water-fucino`. Years are inclusive, negative for BCE, with no year zero. The level is in metres. Each file has 1440 columns and 1080 rows of little-endian signed 16-bit absolute elevations in decimetres. For a value `z`, water requires `z != -32768 && z <= round(level * 10)`. Exclude the sentinel before interpolating. Use no ocean correction.

WGS 84 outer edges are 13.35 to 13.75 E and 41.85 to 42.15 N. The first sample is in the northwest. Columns advance east, followed by rows to the south. Cell centres are at `13.35 + (column + 0.5) / 3600` and `42.15 - (row + 0.5) / 3600`.

```sh
python -m pip install numpy scipy rasterio requests
python tools/dated_lakes.py --cache ../TerraCache/Fucino --output ../Pack
python tools/dated_lakes.py --check --output ../Pack
```

Creation verifies the original tiles by length and SHA-256. The offline check verifies the table, nested footprints, connected water, boundary containment and the reference areas. The tool writes its own table, so generate into a staging directory before combining with other lakes.

[Copernicus DEM terms and required attribution](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM) apply.

produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.

The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.
