# Portus and the Trajanic inner basin

The layer shows the water footprint inside six quay alignments at Portus, near Rome. Its approximate centroid is 12.26262 E, 41.77997 N. The southwestern entrance is clipped at the line of the quays to limit the display to the basin. This boundary does not represent a wall. The map omits the outer harbour, canals and any conjectural navigable connection.

## What the evidence supports

[Salomon et al. (2023), figure 2](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/ItalyWest/Portus/PortusCanals-Salomon2023.pdf#page=4) show a plan based on the survey published by Keay et al. in 2005. This is the positional evidence. [Figures 5 and 6 of the same study](https://doi.org/10.1007/s12685-023-00324-3) illustrate cores and a schematic interpretation of harbour hydraulics. Neither figure provides a gridded ancient harbour floor.

[Goiran et al. (2010), sections 5.1 and 5.2.3](https://doi.org/10.1016/j.quaint.2009.10.030) place construction around 100 to 112 CE. [Keay and Woytek (2022)](https://doi.org/10.1017/S0068246222000277) suggest that coins dated 112 to 114 CE may commemorate inauguration. The display starts in 112 CE as a convention. Its end in 500 CE is the atlas cutoff. Neither endpoint dates an instantaneous change. Sediment accumulation affected access. The layer makes no claim about continuous navigation, changing drafts or the exact waterline in any year.

Goiran et al. use a Roman sea surface about 0.8 m below the modern reference in their study. Their TR XX core reaches 7.6 m below modern sea level at the entrance. That depth cannot be projected into the basin. The [Ostia archaeological authority's site panel](https://parcoarcheologicostiantica.it/ups/2023/02/22/16-il-porto-esagonale-doc003155.pdf?1677071316000=#page=1) describes a depth of about 4 to 5 m and a basin excavated on land. These observations give neither a spatial bed survey nor an elevation model of the earlier delta. There is no preconstruction terrain override.

## Position and scale checks

The six corner readings use the lower panel on page 4 of the PDF linked above. To locate the readings in the same pixel frame, render the page with Poppler as follows.

```sh
pdftoppm -f 4 -l 4 -singlefile -png -scale-to 4500 -x 285 -y 1980 -W 2340 -H 1710 PortusCanals-Salomon2023.pdf plan
```

The page labels the map UTM 33N. Its oblique border ticks near 1,365,000 and 5,128,000 cannot be UTM coordinates for Portus. Their magnitudes and spacing are consistent with a Web Mercator grid over the projected plan. The script fits separate affine functions for the two printed coordinates using 12 horizontal and 10 vertical tick readings. The conversion from EPSG 3857 is an interpretation of those labels. It uses no present-day lake centre or outline.

Reprojecting the result to UTM 33N gives 32.69 hectares and sides of about 346 to 364 m. The archaeological panel reports approximately 32.25 hectares and 358 m sides. The printed 500 m scale bar spans about 230 pixels, consistent with the registration. These checks support the general size and location. Manual reading of a printed plan cannot resolve individual quay edges or small water-level changes.

## Build and encoding

```sh
python -m pip install numpy scipy shapely rasterio
python tools/portus_basin.py --output ../Portus
```

Use a separate staging directory. The script writes a one-row `basins.tsv`, `portus.i16` and an outline in `portus.geojson`. The basin ID is `portus` and the gazetteer ID is `port-portus`. The raster contains 448 by 448 little-endian signed 16-bit values, north first and west to east within rows. Bounds in the table mark outer edges in WGS 84. The 80,696 valid cells store the representative **water surface** of -8 decimetres, equal to the level field of -0.8 metres. Exterior cells hold -32768. Validity encodes coverage alone. Never subtract these cells from the water level to calculate depth or feed them into a terrain reconstruction. The grid spacing serves rendering only.
