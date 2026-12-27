# Screening modern mining land use

The output is a list of candidate areas for a separate, local terrain test. Each row identifies a tract of mapped mining land. Only a measured elevation anomaly relative to suitable surrounding ground can justify testing a terrain change there. The list supplies no elevation, excavation date or ancient contour.

## Reproduce

Use Python 3.11 or newer and the environment in [Waterways](waterways.md). Keep the six original water archives in the cache from that build. The script checks their byte counts and SHA-256 values and downloads only the 24,657,920-byte [mining GeoPackage](https://download.pangaea.de/dataset/942325/files/global_mining_polygons_v2.gpkg) into memory. Supply `--source path/to/global_mining_polygons_v2.gpkg` instead for an offline run. The same SHA-256 check applies to both routes.

```powershell
python -B tools/mining.py --water ../TerraCache/waterways --output ../Engineering/mines.tsv
```

The headerless UTF-8 file uses LF line endings. Three tab-separated fields hold a label such as `Mining footprint USA 16146`, the source DOI URL and a space-separated list of `longitude,latitude` pairs. Each row preserves the source ISO3 code, feature ID and exterior vertices in WGS84 degrees. Coordinates round to seven decimal places and repeat the first vertex to close the ring. This precision is for interchange. It conveys no positional accuracy. No features are merged, clipped or filled.

## Selection

1. Reject invalid polygons and any polygon with interior rings. A single exterior could otherwise enclose deliberately omitted land.
2. Keep source areas from 1 to 250 square kilometres. Require both dimensions of the bounding box to be between 0.9 and 30 km, approximated with 111.2 km per degree and a cosine correction at the middle latitude.
3. Require the polygon to occupy at least 55% of its convex hull and 25% of its bounding box in coordinate space. These engineering cutoffs reduce thin corridors and sprawling sites that could mix different landscapes. They give no assurance about the activity within a surviving site.
4. Require containment within a single Natural Earth land part. Reject a whole site within 0.001 degrees of a coast, mapped river or lake centre line, lake or reservoir, including any intersection. Use the complete Natural Earth river and lake files, all 1,427,688 HydroLAKES envelopes with exact candidate polygon tests, Global Dam Watch reservoir outlines and reprojected GeoDAR reservoir outlines. This angular margin is about 111 m north to south and narrower east to west at higher latitudes. Smaller streams, ponds, wetlands and unmapped shorelines can escape this test.
5. Recheck validity and closure after rounding. Sort by the original feature ID.

## Reference run

The source has 44,929 polygons in 145 area codes. The checks exclude 43 for ring geometry, 34,051 for size, 1,346 for compactness and 1,532 for land or water conflicts, in that order. The resulting 7,953 distinct features in 124 area codes cover a summed source area of 42,024.30 square kilometres. Only a separate terrain test can determine how much of this candidate land warrants correction. Examples include the Bingham Canyon area (USA 16146), Mir (RUS 19090) and Fushun (CHN 18115). The checked export has 6,015,720 bytes and SHA-256 `9783222ca580f5ea0bd7d744083579a3e7f1e37e78e093db48c529e0369ab988`.

## Evidence and reuse

Maus, Victor, da Silva, Dieison M, Gutschlhofer, Jakob, da Rosa, Robson, Giljum, Stefan, Gass, Sidnei L B, Luckeneder, Sebastian, Lieber, Mirko and McCallum, Ian (2022). [Global-scale mining polygons (Version 2)](https://doi.org/10.1594/PANGAEA.942325). PANGAEA. See also [An update on global mining land use](https://doi.org/10.1038/s41597-022-01547-4).

The researchers interpreted a 2019 satellite mosaic around 34,820 known mining locations within a 10 km search radius. A mapped tract can include open cuts, spoil, processing facilities, ponds and ordinary relief. Neither the source nor this screening distinguishes those components. The inventory misses operations outside its search area, and an older elevation survey can predate the mapped disturbance. Preserve natural ridges, valleys and water surfaces where the evidence is ambiguous.

The filtered and reformatted mining table is an adaptation under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Retain attribution, this description of the changes and the license when sharing it. The [water input credits and links](waterways.md#public-sources-and-transformations) cover Natural Earth (public domain), HydroLAKES by Messager et al., GeoDAR by Wang et al. and Global Dam Watch by Lehner et al. (the latter three under CC BY 4.0). The water layers serve only as exclusion tests.
