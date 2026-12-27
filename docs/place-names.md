# Natural feature labels

[place_names.py](../tools/place_names.py) generates modern geographic names for orientation on the terrain. A name identifies a natural feature. Its presence cannot date the feature, establish an ancient name or determine its extent in a selected year. The labels contain no political boundaries, settlements, rulers or dates. The builder uses no political map layers.

## Reproduction

Use Python 3.11 or newer and local copies of the Natural Earth 1:10 million archives. Put the five label and water archives in one folder. The land archive can be shared with [the waterways build](waterways.md). If it is in the same folder, omit `--land`. No network access is needed by the builder.

```sh
python -m pip install numpy pyogrio "shapely>=2"
python tools/place_names.py --source ../TerraCache/names --land ../TerraCache/waterways --output ../Engineering/names.tsv
python tools/place_names.py --check --output ../Engineering/names.tsv
```

Natural Earth publishes the [physical label regions](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-physical-labels/), [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), [rivers](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) and [land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) as [public domain](https://www.naturalearthdata.com/about/terms-of-use/). The script checks the original archives by SHA-256. Its record selections use zero-based feature numbers from these specific files.

| Source archive | Role |
| --- | --- |
| [ne_10m_geography_marine_polys.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_geography_marine_polys.zip) | Ocean, sea, bay, strait, lagoon and reef labels |
| [ne_10m_geography_regions_points.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_geography_regions_points.zip) | Islands, capes and waterfalls |
| [ne_10m_geography_regions_polys.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_geography_regions_polys.zip) | Landforms, archipelagos and selected natural regions |
| [ne_10m_lakes.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_lakes.zip) | Lake labels and exclusion of lake interiors from river labels |
| [ne_10m_rivers_lake_centerlines.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_rivers_lake_centerlines.zip) | Named rivers only, omitting lake connectors and artificial waterways |
| [ne_10m_land.zip](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_land.zip) | Secondary check for polygon labels against the reference coastline |

## File layout

`names.tsv` is UTF-8 without a byte order mark, with a header and seven tab-separated fields in order.

| Field | Meaning |
| --- | --- |
| category | Integer family shown below |
| lon, lat | Separate WGS 84 longitude and latitude fields in decimal degrees |
| rank | 0 global, 1 continental, 2 country-scale, 3 regional, 4 local |
| english | Display name based on the source English or primary name |
| chinese | Supplied Chinese text or the same English display name if absent or mismatched |
| kind | Short English feature type |

| Category | Physical family | Anchors |
| ---: | --- | ---: |
| 0 | Oceans and seas | 77 |
| 1 | Bays, gulfs, straits, fjords, channels and lagoons | 212 |
| 2 | Lakes, including the Caspian Sea | 473 |
| 3 | Rivers and waterfalls | 1,160 |
| 4 | Islands and island groups | 547 |
| 5 | Peninsulas, capes, coasts and isthmuses | 220 |
| 6 | Mountains and ranges | 223 |
| 7 | Plateaus, plains, hills and shields | 104 |
| 8 | Valleys, basins, gorges and depressions | 23 |
| 9 | Deserts, tundra, deltas, wetlands, reefs and other natural regions | 82 |

The reference build has 3,121 anchors and 2,966 distinct English labels. Seven records use the same name in both languages. Counts at ranks 0 to 4 are 16, 84, 647, 1,052 and 1,322. SHA-256 of the reference TSV is `97880a95ce528b92934d7a78e748aa2d3bbbea8cabcbf5c5cb35eb07efdbe830`. Versions of the geometry libraries may affect point placement.

## Selection and interpretation

- The builder selects named physical categories. It omits general administrative and cultural regions, unlabelled shapes, the artificial Null Island point and ambiguous name matches. Island names can also be names of modern jurisdictions. Only the source's physical geometry is used.
- Names come from `name_en`, `name_zh` and the primary `name`. Some English fields shorten names or point to an unrelated entity. For example, the original Niger Delta record supplies the physical name in its primary field. Lake Victoria retains the full primary name. The Aral Sea uses the common name after removing the modern south qualifier from both source fields. The anchor sits in the surviving southern remnant. The northern remnant receives no separate historical label. Chinese scripts follow the source and can mix simplified and traditional characters. No machine translations are supplied.
- All reservoir-class shapes, recorded dam or construction dates and explicit reservoir or canal names are excluded. The hand-reviewed omissions include additional misclassified reservoir polygons, recently engineered basins, the southern Dead Sea evaporation works and unresolved cases. The separate [GDW and GeoDAR inventories](waterways.md) helped identify cases for review. No geometry from those products enters this label file. A dam at an outlet can regulate a pre-existing lake, so some natural lake names remain. The available layers cannot identify every impoundment, small diversion or former shore.
- Casiquiare uses the primary name for the [natural river connection](https://www.usgs.gov/publications/fish-assemblages-casiquiare-river-a-corridor-and-zoogeographical-filter-dispersal). Mixed or ambiguous engineered alignments can be omitted from labels without changing drainage. The Mediterranean Peloponnese is classified as a peninsula. The erroneous Luzon Strait label polygon is omitted because the supplied patch falls on land.
- Polygon anchors lie in the largest component of the supplied label shape. The search considers its centroid, an interior point and a grid of interior alternatives. It prefers the appropriate side of the coast for land and marine features. Archipelagos, reefs, lagoons, tiny islands and coastal labels may span land and water. Source points keep their original locations. Natural Earth label shapes are generalized areas for text placement and may be broader than the actual feature.
- River labels use vertices on merged source reaches, outside reference lake polygons. Long rivers can receive multiple anchors about 850 km apart along their course. A second distance screen suppresses the same river label within about 520 km and other duplicate names within about 230 km. Distant features can share a name. Closely spaced separate features with identical names can lose a label.
- Display rank combines Natural Earth scale, approximate reach length or lake size, and explicit cartographic priorities. Long rivers have at most one continental-rank label per English name. More detailed views may show additional reaches. Repeated ocean names follow separate ocean polygons. Rank conveys display priority only. Printed coordinate precision preserves source geometry and does not establish positional accuracy.
