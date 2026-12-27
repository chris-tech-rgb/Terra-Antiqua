# Terrain and observation geometry

## Renderer

The window uses one perspective camera and one view-dependent surface. A regular index buffer supplies 576 × 576 quads, two triangles per quad. A stereographic mapping around the current focus concentrates vertices in the foreground and extends outer rows past the visible horizon. The vertex shader samples relief, the active scenario and the visible water surface. The spherical display radius is 6,371 km. The model is a globe for exploration, with no surveying or navigation accuracy implied.

The vertex stage and reversed-depth test are shared across the four views. The material selects pixel colours. Evidence symbols are projected into the same camera. The view removes far-hemisphere markers and thins crowded symbols. A screen-space symbol may overlap a local ridge. Picking reconstructs a world location from the actual terrain depth buffer. The Near and Far field of view cannot represent the full native resolution simultaneously. The local grids are loaded when the camera target enters their footprint at close range.

A selected point generates an A–B great-circle section perpendicular to the camera heading. The section samples 81 positions across 0.38 times the camera distance, bounded to 300 m through 260 km. Labels give initial bearing and distance. A segment joins neighbouring samples for display. Samples use nearest height cells while the rendered surface also has spatial filtering, edge blending and finite triangle size. A transposed waterline or sharp ridge can differ from a cell readout. Heights in profiles display unexaggerated metres. The reference is shown in gold when the active surface differs.

Nearby studies are sorted by distance to their coordinates and limited to the four closest matches. Search radius is 0.23 times the camera distance, bounded to 5–80 km and printed on screen. This is a search setting with no implication of evidence extent or positional precision. The place-linked descriptions in [field.tsv](field.tsv) refer to the corresponding IDs in [evidence.tsv](evidence.tsv), the sampled Copernicus grids, or the named terrain experiment. A time outside the source window is indicated separately.

## Model selection

The ETOPO 2022 surface is sampled from 60 arcseconds to 90 arcseconds. Natural Earth supplies a contemporary land and inland-water mask. The shelf model uses only differences between each ancient grid and the same product at 0 BP. The global mask ends at 179.9° E. The final 0.1° of longitude has no shelf difference. The relative sea-level field has its first node at 180° W and 90° N, with 0.2° spacing.

The SLW source description contains inconsistent class labels. Validation of `SLW000.tif` gives 0 on land at 20° E, 22° N, 1 in the North Sea at 3° E, 54° N and NoData over the deep Pacific at 140° W, 1° N. The loader checks these classes and both product bounds. For the four dates, the following counts are **input-grid changes** before more detailed masks. They are not land areas or counts of observed shoreline sites.

| Years BP | Land to shelf water | Shelf water to land |
| ---: | ---: | ---: |
| 3000 | 82,833 | 10,774 |
| 2500 | 67,325 | 8,608 |
| 2000 | 53,722 | 6,623 |
| 1500 | 40,869 | 4,808 |

The relative sea field is sampled spatially at the nearest time slice. Over marine cells the surface can move in height. The viewer never floods the whole DEM by a constant offset. Ocean-class transitions retain the coarse footprint of the source. Modern inland water stays on its reference surface. Fine masks supersede the global class changes inside their coverages. Gridded case studies take priority where valid. Displaying a water surface obscures the bed. No unknown ancient bathymetry is filled in.

Water mode tints the regional relative sea-level field, including over land, to show the model's spatial coverage. Where available the colour represents a nonzero local surface difference instead. Bright amber or cyan signals a land or water transition in the global shelf mask. A colour on land does not mean the site was flooded. See [model citations](research-register.md).

## Regional inputs for the extended installation

The optional `tools/terrain.py --only local` reader accepts a separately prepared first-edition research directory. The original map digitisations and detailed masks are outside the release. A new checkout can run the globe and prepare independently published quantitative terrain models without those files. Respect the licensing of underlying sources before sharing any derived cartography.

```powershell
python tools/terrain.py --only local --atlas ../WebEdition --source ../TerraCache --cache ../TerraCache --output ../TerraDesktop/Data
python tools/natural.py --cache ../TerraCache --output ../TerraDesktop/Data miletus
```

The reader expects `research/modern/<name>.geojson` water features with a WGS 84 bounding box. The Mobile file is `mobile_water.geojson`. The Gulf and Pearl interpretations come from a trusted `research/aegean/gulfs.js` GeoJSON assignment. The other historical sketches are in `research/levant/<name>.geojson`. See the [register](research-register.md) for the individual maps and figure references. These authored interpretations generalise published evidence. They are unsuitable for measuring exact distances, channel widths or water depths.

| File stem | Dimensions | Approximate display anchor | Subject |
| --- | ---: | --- | --- |
| aegean | 4320 × 3780 | 300 BCE | Latmian Gulf and Ephesus |
| tyre | 1440 × 1440 | 332 BCE | Brocard and Marriner variants |
| pharos | 1320 × 1080 | 331 BCE | Island chain and shallows |
| pearl | 3060 × 2700 | 550 BCE | Modaomen estuary |
| nile | 3800 × 1950 | 100 BCE | Channels, lagoons and wetlands |
| canopic | 1950 × 1770 | 500 BCE | Canopic mouth |
| mobile | 2800 × 1740 | Contemporary classification | Local water reference around the USGS grid |

Red holds the reference water mask. Green holds one study interpretation and blue the second Tyre interpretation. Historical codes are 1 water, 2 land, 3 lagoon, 4 wetland and 5 channel trace. A channel trace has no inferred depth. The masks are displayed only at the corresponding atlas anchor, without assigning an event to that year. Historical land can retain modern heights and imagery. Hatching in Evidence mode identifies interpreted areas. No interpolation is made between separate Nile studies.
