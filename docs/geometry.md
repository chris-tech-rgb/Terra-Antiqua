# Terrain and observation geometry

## Renderer

The globe uses a perspective camera and a spherical radius of 6,371 km. It opens overhead at 29.4° E, 35.2° N, facing the eastern Mediterranean from a distance of 15,300 km. The same **8.5–22,000 km** camera-distance limits apply to all places, tours, dates and materials. Tilt ranges from 0° to 80°. Distance is a camera setting. It does not specify ground resolution or elevation above a surveyed point.

The vertex shader maps a regular grid to a stereographic surface around the focus. Nonuniform spacing concentrates vertices near the target and carries the outer rows past the visible horizon. The grid contains 480 × 480 quads at distances of 1,800 km and above, increasing to 896 × 896 closer in. Each quad contributes two triangles. Terrain, water and active study surfaces share the same vertex stage and reversed-depth test in Natural, Relief, Water and Evidence views. Switching materials changes colour and lighting.

The application projects evidence symbols with the terrain camera, rejects far-side markers and thins clusters on screen. A marker can overlap a local ridge. Selecting the terrain reconstructs a location from the rendered depth buffer. The **C** command pauses playback and exchanges the displayed ancient year and the saved comparison year. It keeps the camera fixed. The reference in the profile remains a separate numerical control.

## Profiles and study locations

A selected point generates an A–B great-circle section perpendicular to the camera heading. The section samples 81 positions across 0.38 times the camera distance, bounded to 300 m through 260 km. Labels give initial bearing and distance. A segment joins neighbouring samples for display. Samples use nearest height cells while the rendered surface also has spatial filtering, edge blending and finite triangle size. The profile evaluates discrete coastline tests and raw grid cells. A visible waterline or ridge can therefore differ slightly from the profile. Heights in profiles display unexaggerated metres. The reference is shown in gold when the active surface differs.

Nearby studies are sorted by distance to their coordinates and limited to the four closest matches. Search radius is 0.23 times the camera distance, bounded to 5–80 km and printed on screen. This is a search setting with no implication of evidence extent or positional precision. The place-linked descriptions in [field.tsv](field.tsv) refer to the corresponding IDs in [evidence.tsv](evidence.tsv), the sampled Copernicus grids, or the named terrain experiment. A time outside the source window is indicated separately.

## Terrain, water and time

The [global build](bootstrap.md) resamples the 60 arcsecond ETOPO 2022 surface to 90 arcseconds. The renderer can load [optional relief](relief.md) in a moving window of four 15° tiles inside 3,200 km. A regional 15 arcsecond grid covers 0–60° E and 15–60° N. It takes priority when the camera can centre a full window within that area. The alternative global grid has 30 arcsecond spacing. At less than 280 km over the eastern Mediterranean or the other selected regional windows, a second window can add up to sixteen one-degree Copernicus GLO-90 tiles. Individual local patches can supply finer elevations or water masks. Near tile edges the renderer blends adjacent levels of detail.

The renderer reads the [waterway grids](waterways.md) for lake and ocean classifications, signed shore distance and selected river axes. They combine modern geographic sources and screen known impoundments. A signed-distance crossing rounds pixel corners. [Inland margins](water-surfaces.md) use separate marine support so a nearby lake cannot by itself pull land toward sea level. Proximity to a river influences vegetation shading. It supplies neither a surveyed channel width nor an ancient discharge estimate.

The calendar jumps directly from 1 BCE to 1 CE. For a positive year number `n`, the display uses `1949 + n` BP for BCE and `1950 − n` BP for CE. Relative sea level and shelf changes use the nearest of 3000, 2500, 2000 and 1500 BP. Ties select the older slice. Greenland uses a different reference year.

The shelf model uses only differences between each ancient grid and the same product at 0 BP. The global mask ends at 179.9° E. The final 0.1° of longitude has no shelf difference. The relative sea-level field has its first node at 180° W and 90° N, with 0.2° spacing.

The SLW source description contains inconsistent class labels. Validation of `SLW000.tif` gives 0 on land at 20° E, 22° N, 1 in the North Sea at 3° E, 54° N and NoData over the deep Pacific at 140° W, 1° N. The loader checks these classes and both product bounds. For the four dates, the following counts are **input-grid changes** before more detailed masks. They are not land areas or counts of observed shoreline sites.

| Years BP | Land to shelf water | Shelf water to land |
| ---: | ---: | ---: |
| 3000 | 82,833 | 10,774 |
| 2500 | 67,325 | 8,608 |
| 2000 | 53,722 | 6,623 |
| 1500 | 40,869 | 4,808 |

The shader samples the relative sea-level grid bilinearly. It uses filtered shelf-change values to limit a local terrain-versus-water-height test to a coastal band. Above 59° absolute latitude, finer ETOPO relief can also constrain narrow inlets. The optional GLO-90 layer supplies candidate water edges near existing coasts. Inland lakes use the reference surface. Fine local masks and valid study grids can override the coarser result. Water covers the bed, and the colour of shallow water cannot establish an ancient depth.

Water view colours the relative sea-level field over both water and land. Where available a local elevation difference greater than 0.1 m in magnitude replaces that field for shading. Cyan and amber emphasise opposite directions of shelf change. A tint on land alone does not establish inundation. See the [research register](research-register.md).

## Environmental appearance and study surfaces

- The renderer derives [potential vegetation](vegetation.md) colours from BIOME4 classes, leaf area and productivity at 3000, 2000 and 1000 BP. It converts classes to colours before blending. The youngest field lies beyond the timeline and supplies a neighbouring value for later dates. European pollen estimates influence forest shading at seven 250-year steps from 3000 to 1500 BP.
- The optional [CHELSA-TraCE21k grids](climate.md) add mean annual temperature, annual precipitation and warmest-quarter temperature. The shader blends four century averages at 500-year intervals and clamps beyond their endpoints. Without those grids it uses a latitude and elevation temperature estimate and a fixed precipitation input. Slope, river proximity and generated texture affect rock, vegetation and snow shading. These details are visual approximations. Ocean colour also depends on reference bathymetry, viewing angle and lighting.
- The [Greenland model](greenland.md) adds a spatially filtered anomaly to the surface over land. It selects the nearest available 50-year endpoint relative to 2000 CE.
- [Ravenna and Mobile Bay](terrain-history.md) use local grids when the camera target is inside the study at distances up to 450 km. Ravenna selects the older surface through 451 BCE and the younger one thereafter. Mobile Bay offers three alternatives through 350 BCE and uses the control later. These cutoffs are display rules. They do not date abrupt physical changes.

## Regional inputs for the extended installation

The optional `tools/terrain.py --only local` reader accepts a separately prepared first-edition research directory. The original map digitisations and detailed masks are outside the release. A new checkout can run the globe and prepare independently published quantitative terrain models without those files. Respect the licensing of underlying sources before sharing any derived cartography.

```powershell
..\TerraEnv\Scripts\python.exe tools\terrain.py --only local --atlas ..\WebEdition --source ..\TerraCache --cache ..\TerraCache --output ..\TerraDesktop\Data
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

Red holds the reference water mask. Green holds one study interpretation and blue the second Tyre interpretation. Historical codes are 1 water, 2 land, 3 lagoon, 4 wetland and 5 channel trace. A channel trace has no inferred depth. The masks are displayed only at the corresponding atlas anchor, without assigning an event to that year. Land within an interpretation can retain modern heights. The sample-site filter suppresses the interpreted mask while keeping the other environmental layers. Hatching in Evidence mode identifies interpreted areas. No interpolation is made between separate Nile studies.

See [Santorini](kameni.md) for the exclusion of younger lava inside the caldera and [the lower Nile](nile.md) for floodplain colour.
