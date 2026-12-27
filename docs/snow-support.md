# Optional snow, marine gaps and Antarctic shelf references

[The offline generator](../tools/snow_support.py) builds display aids for the natural view. It preserves the four [seasonal reference fields](sea-ice.md). Snow weights describe how to shade land with recurring snow stores. Nearby ice represents an estimate around a model coverage gap. Shelf support gives the fraction of samples in a modern reference polygon. None of the three measures ice thickness, glacier age or a dated ancient margin.

## Reproduce locally

1. Prepare the complete cache with the [seasonal build](sea-ice.md#rebuild). Keep the original files for comparison.
2. For the optional Antarctic reference, download the **Shapefile (Zipped)** from [SCAR Antarctic Digital Database 7.12, medium-resolution coastline polygons](https://data.bas.ac.uk/items/c9c6d671-ad19-4a78-96b2-7d47e9bac46a/). Retain the archive unchanged as `../TerraCache/add-7.12.zip`. This version is pinned to SHA-256 `b0172d698436f871f49339cea5c7155e3d98648360521cc4bbc44a026c0edc38`.
3. Run in a staging directory outside the application. After dependency installation and cache preparation the generator requires no network connection.

```sh
python -m pip install numpy scipy requests pyshp "shapely>=2.1" rasterio
python -B tools/snow_support.py --cache ../TerraCache/seasonal --output ../SeasonalReview --shelf ../TerraCache/add-7.12.zip
python -B tools/snow_support.py --cache ../TerraCache/seasonal --output ../SeasonalReview --shelf ../TerraCache/add-7.12.zip --verify
```

Omitting `--shelf` skips the shelf file. With the archive, `--terrain PATH` reads `earth.u8` and `earth.i16` in a Data directory for comparison. Adding `--reference PATH` points to an edition directory containing the original `ice-march.rgba`, `ice-september.rgba`, `snow-march.rgba` and `snow-september.rgba`. Their byte-for-byte regeneration checks model order, grid registration and packing. The `--verify` pass compares requested outputs without writing. It prints file hashes and point checks.

## Layout

All products use unsigned bytes, west first from 180° W and north first. Longitude wraps and latitude clamps. The global grids use 1° cells centred at half degrees. RGBA channels hold the centuries centred near 3000, 2500, 2000 and 1500 years BP respectively. Read the fourth byte as an age. Fractions decode by dividing by 255.

| File | Dimensions | Meaning |
| --- | --- | --- |
| `snow-light-march.rgba`, `snow-light-september.rgba` | 360 × 180 × 4 | Land snow display weight |
| `near-ice-march.rgba`, `near-ice-september.rgba` | 360 × 180 × 4 | Original marine concentration with bounded estimates only inside unsupported cells |
| `marine-gap.u8` | 360 × 180 | Literal **1** where both models lack ocean support, **0** where either contributes. Use integer samples or decode 1/255. |
| `shelf-support.u8` | 1440 × 120 | 0.25° coverage south of 60° S. First centre is 179.875° W, 60.125° S. Full support is 255. |

## Repeated snow stores

The original TraCE-21ka monthly atmospheric runs 33 and 34 give `SNOWHLND` as mean snow water equivalent in metres. The script checks the headers, no-leap calendar, units, 48 × 96 axes and all 4,800 monthly dates and ages. Model year indices are 18951–19050, 19451–19550, 19951–20050 and 20451–20550. They correspond to 3050–2951, 2550–2451, 2050–1951 and 1550–1451 BP. Each output month has 100 samples per band.

Let `s` be the original grid-box store and `L` its model land fraction. The first four land fractions in each cached block agree. Following the [original interpretation](sea-ice.md#grids-tests-and-interpretation), treat the block's first land field as fixed. Check that snow vanishes at sea and stays within the model's land-weighted limit. The full monthly land fraction series is outside this cache.

For each March or September, compute `min(s / 0.040, L)` on the native grid. On land this is equivalent to multiplying `min((s / L) / 0.040, 1)` by `L`. Average all 100 values including zeros. Interpolate this numerator and land support separately, divide where support exceeds 0.000001, then round to bytes. A month with a large store can contribute at most one hundredth of full weight per century. The result cannot exceed the fraction of years with a positive store or the response from clipping the century mean. Monthly means still obscure storms and melt cycles.

The 40 mm transition is a display assumption. [Livneh et al. (2010), Table 1](https://doi.org/10.1175/2009JHM1174.1) describe control-model thresholds of 20 mm for nonforest and 40 mm for forest, and test different values. [Another model configuration](https://doi.org/10.1002/2016JD024995) uses 40 and 80 mm. The atlas uses a single capped linear response for legibility. Neither the response nor the thresholds constitute a calibrated ancient fractional snow reconstruction.

The following are **grid samples** for 2000 BP. The generator reports all four age channels. Values apply to broad atmospheric cells and adjacent interpolated areas.

| Sample (longitude, latitude) | March mean SWE (mm) | March weight | September weight |
| --- | ---: | ---: | ---: |
| North Dakota (−100.5, 47.5) | 19.96 | 0.353 | 0 |
| Minnesota (−94.5, 47.5) | 45.77 | 0.667 | 0 |
| Lake Superior margin (−89.5, 46.5) | 46.28 | 0.749 | 0 |
| New York (−75.5, 43.5) | 32.30 | 0.302 | 0 |
| Lower Mississippi (−91.5, 32.5) | 0.06 | 0 | 0 |
| Poland (21.5, 52.5) | 38.02 | 0.639 | 0 |
| Jilin (126.5, 43.5) | 38.27 | 0.663 | 0 |
| Siberia (93.5, 56.5) | 122.59 | 1 | 0.012 |
| Patagonia (−70.5, −49.5) | 0 | 0 | 0.008 |

## Marine support

Compute each run's ice numerator and ocean denominator on the 1° grid. Both denominators are at most 0.000001 in 13,173 cells, mostly over land. The mask is identical in both months and all four centuries. Recheck this invariant before accepting another source. Elsewhere the output retains the original combined concentration to the byte, including simulated open water.

For a gap only, gather supported neighbours in a single pass with periodic longitude. Each neighbour contributes its primary numerator and denominator if available, otherwise the alternate pair. Use weight `max(0, 1 − (dx/3.75)² − (dy/d)²)` for offsets in degrees, where `d` is the smallest native latitude step (about 3.68°). Divide the weighted sum of numerators by the weighted ocean support. This caps the search at one native grid interval in index space. It does not follow shorelines or resolve straits. The estimate never spreads recursively. A remaining zero inside a gap can mean insufficient support. Apply the atlas marine mask independently. Some unsupported texels are wholly on land.

## Antarctic shelf check

Select only the 329 polygons classified as `ice shelf` in SCAR ADD 7.12. Test 10 × 10 regular geographic subcell centres per output cell in Antarctic polar stereographic coordinates (EPSG:3031). Each byte reports the rounded sample fraction. This is a coordinate-grid average, without equal-area correction. Exclude ice tongues, rumples and land. This modern 1993–2026 composite cannot identify an ancient grounding line. Keep the shelf estimate separate from seasonal sea ice. A high reference fraction over a marine cell with positive reference relief and persistent snow can motivate a speculative floating-ice tint. A low fraction cannot establish ancient open water.

In the tested raw global terrain, 961,850 native centres fell in shelf polygons. Of these 944,748 had marine class 1, 930,339 had both marine class and positive height, and none had lake class 2. Elsewhere 48,479 positive marine cells fell outside the shelf polygons. These are cell counts south of 60° S, before local edits. Elevation alone is insufficient to delineate a shelf.

At 2000 BP the 1° samples near western Ronne (68.5° W, 76.5° S) and Ross (178.5° W, 83.5° S) lack marine support in both runs. Nearby estimates give March/September bytes 213/249 and 211/238 respectively. At 73.5° W, 79.5° S neither month has nearby marine support, even though the modern shelf reference is full. This illustrates why the two layers must remain distinct.

## Attribution and limits

Retain [all source credits and redistribution conditions](sea-ice.md), including the University of Wisconsin–Madison [TraCE-21K-II study](https://doi.org/10.1038/s41558-022-01328-2) and Otto-Bliesner and Rosenbloom (2021), [NCAR TraCE-21ka](https://doi.org/10.5065/CXB5-TV56), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). This process clips individual monthly snow stores before averaging, regrids and quantizes fields, and interpolates selected marine gaps. Keep the combined products local unless redistribution terms are confirmed.

Data from the SCAR Antarctic Digital Database, 2026. Gerrish, L., Ireland, L., Fretwell, P., Cooper, P., and Skachkova, A. (2026). [Medium resolution vector polygons of the Antarctic coastline, version 7.12](https://doi.org/10.5285/c9c6d671-ad19-4a78-96b2-7d47e9bac46a). NERC EDS UK Polar Data Centre. © Scientific Committee on Antarctic Research, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Modified here by selecting and aggregating floating shelf polygons. No endorsement is implied.
