# Marine terminal overlap and delta courses

[Ocean links](../tools/ocean_links.py) supplies **additional modern reference linework**. Use it with [channel-form.tsv](water-surfaces.md) and [the earlier marine contacts](estuary-contacts.md). It does not replace either file, move their vertices, lower terrain, alter the sea mask, assign an age to a course or establish the shape of an ancient delta. The delta inventory records possible mobility. A reference stroke inside a delta envelope carries that uncertainty.

## Rebuild

Use Python 3.11 or later, the [waterways dependencies and source cache](waterways.md), and the unmodified global data including the [30 and 15 arcsecond relief tiles](relief.md). The engineering pack supplies matching water and relief edits, `river-axes.tsv`, `channel-form.tsv`, `floodplains.u8` and `estuary-contacts.tsv`. Supply the [canal inventory](canal-inventory.md) separately. The two French WFS responses use `--ign` as a cache, defaulting to the output directory. A changed geometry stops the build for review.

```powershell
python -B tools/ocean_links.py --cache ../TerraCache/waterways --data ../Data --pack ../Engineering --canals ../Engineering/canals.tsv --ign ../TerraCache/ign --output ../Stage/ocean-links.tsv
```

The headerless ASCII output has four tab-separated fields. The source name and priority precede a space-separated list of WGS84 longitude,latitude pairs and a space-separated list of negative integer scales. Each magnitude copies the parent terminal's graphical scale in metres. All added vertices are unmeasured. Draw each line from its first coordinate, the exact existing river end, toward open water. The separate `ocean-links.audit.tsv` records one outcome for each source end. Row numbers in both files start at one. The `delta` flag refers to the original terminal only. `far_max` and `close_max` are the maximum signed shoreline values at the new endpoint in the tested views and time slices, in shader units. Negative values indicate water.

## Screening

1. Require a unique terminal of an eligible Natural Earth `River` part, with the same adjacent source vertex as in the dry [river axes](river-axes.md). Confirm that the scaled line retains both endpoints. Reject the previous 19 marine contacts, artificial channel IDs, ambiguous joins and cut ends. Check proximity to edge-connected sea by tracing class 1 from a Pacific seed at 150° W, 0°. A detached lagoon can carry the same class.
2. For a short overlap, the final source direction must cross the Natural Earth shore. Test up to 0.003 degree back along the river and 0.002 degree forward. Continue in the same direction in 0.0005 degree steps up to one 0.025-degree cell. Stop on increasing shore distance, a second crossing or mapped land beyond the initial tolerance. Prefer a coarse signed byte at or below −5. If that overlap cannot be reached, use the first qualifying position at or below −2. Both must meet the same independent sea tests. All angular lengths use the longitude and latitude plane.
3. For the two Rhône branches, use the named IGN geometry described below. The branches enter or approach a lagoon on the coarse map. Simply extending the main river's final bearing would reach an isolated patch of class 1. Keep the Natural Earth end, register it to the first forward vertex on the surveyed route, and follow the downstream reaches. The source line must come within 0.0125 degree and the short registration segment cannot exceed 0.018 degree. Simplify at 0.00012 degree. The Petit Rhône also needs a short offshore overlap using the same directional test as other mouths.
4. Reject non-simple lines, overlap with lake or impoundment cells, and segments within 0.004 degree of Natural Earth inland water, Global Dam Watch reservoirs and barriers, or inventoried canals. Keep the regional coastal overrides out of this pass. Local reconstructions and marine cells suppressed by inland influence require their own checks.
5. Require an ocean-connected terminal with no class 2 cell in its 5 by 5 neighborhood. This guarantees full marine weight at all four bilinear taps. Reproduce the marine branch of [the shader](../src/terrain.hlsl) at each of the four shelf and relative sea-level frames. Check the base relief and the 30 arcsecond relief, plus 15 arcsecond relief near the Mediterranean where applicable. Apply the high-latitude height blend above 59° in relief views. Only accept a worst-case sign below −0.02 in each view. These are endpoint checks. They do not guarantee an uninterrupted visible stroke past every island, lagoon, intervening bend, page seam or camera angle.

## Reference audit

The run produced **135** extra lines including **71** terminals in mapped delta envelopes. There were 133 short coastal overlaps and two named IGN continuations. Among these 135 starts, 86 were on or above the zero contour of the coarse field. The remainder already overlapped that contour to some degree, including the Po and Adige. The additions leave an overlap when the delta reference is visible. A separate check of the serialized lines verified unique source endpoints, full marine influence in the renderer's exported grid, no intersection with GeoDAR reservoir polygons, no crossings with the existing channel lines, and no duplication of the 19 previous estuary contacts.

| Example | Source end (E, N) | Added target (E, N) |
| --- | --- | --- |
| Po | 12.53384, 44.97004 | 12.535321, 44.970281 |
| Adige | 12.32144, 45.16491 | 12.325358, 45.167123 |
| Petit Rhône | 4.39590, 43.46755 | 4.400532, 43.445908 |
| Rhône | 4.69458, 43.57912 | 4.844420, 43.332314 |

All 18,474 source ends were classified. Proximity to the sea does not establish that a part should continue to it. In particular, a tributary can end on another river.

| Outcome | Ends |
| --- | ---: |
| Cut, shared or lacking an exact original end and adjacent vertex | 15,883 |
| Already served by the separate estuary file | 19 |
| No nearby ocean-connected cell | 2,248 |
| Additional line | 135 |
| Already well inside the tested sea | 12 |
| Unverified shoreline crossing or bearing | 88 |
| No jointly wet target within the one-cell limit | 36 |
| Returned toward land, crossed another shore or hit mapped land | 38 |
| Regional override | 15 |

The last four rows leave 177 ends for possible local study. For example, a straight extension on the tested Ganges, Indus and Yangtze reaches fails the one-cell joint water test. Filling those gaps would require better evidence of downstream routing or a local shoreline reconstruction. This audit cannot count all mouths missing from a generalized source.

## Provenance

- Made with Natural Earth [rivers and lake centerlines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/), [land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) and [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), 1:10 million, [public domain](https://www.naturalearthdata.com/about/terms-of-use/). Positions and bearings are generalized.
- IGN, [BD TOPO](https://www.data.gouv.fr/datasets/bd-topo-r), [Open Licence 2.0](https://www.etalab.gouv.fr/licence-ouverte-open-licence/), [Géoplateforme WFS](https://data.geopf.fr/wfs/ows?SERVICE=WFS&REQUEST=GetCapabilities&VERSION=2.0.0), layer `BDTOPO_V3:cours_d_eau`, retrieved 2026-12-27. The Petit Rhône record `COURDEAU0000002000805250` was modified 2025-12-02 and the Rhône record `COURDEAU0000002000804457` on 2026-08-28. The builder extracts, joins, simplifies and rounds their downstream portions. Modern controls and bank engineering can affect these courses.
- Retain the source credits for [screened waterways and reservoirs](waterways.md), [canals](canal-inventory.md), [delta envelopes](river-axes.md#candidate-delta-cells) and [relief](relief.md). In particular, reservoir exclusions use Lehner et al. (2024), [Global Dam Watch v1.0](https://doi.org/10.6084/m9.figshare.25988293.v1). The independent comparison used Wang et al. (2022), [GeoDAR v1.1](https://doi.org/10.5281/zenodo.6163413). Both inventories use [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
