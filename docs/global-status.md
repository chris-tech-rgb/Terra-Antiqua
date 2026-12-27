# Global scope and checks

This inventory describes the full **NamesAtlas1** installation reviewed at `c92c9e1`. A source checkout or a smaller offline pack can have fewer layers. The globe spans 1000 BCE through 500 CE. A year selects the available evidence at that time. It does not promise an observation for that year. Treat a missing layer, an explicit dry surface and an estimated water extent as separate cases.

## What works worldwide

| Capability | Coverage in the reviewed installation | Where interpretation stops |
| --- | --- | --- |
| [Globe](geometry.md) and [18 maps](map-themes.md) | Same camera, time controls and terrain, with 8.5 to 22,000 km camera distance. Search, labels, point inspection, A–B sections and PNG export share the globe. | Coverage varies by layer. A map can have no usable value at a particular location. |
| [Relief and seafloor](relief.md) | A 90 arcsecond base and all 288 expected 30 arcsecond ETOPO surface tiles. Twelve additional 15 arcsecond tiles and finer land surveys have regional scope. | Modern reference elevations underlie interpreted surfaces. A flat water surface gives no buried lake floor. A smaller contour interval adds no measurements. |
| [Relative sea level and shelf](bootstrap.md) | Four model slices at 500-year steps. Shelf changes compare with the same model at 0 BP. | Reference terrain and sea level alone cannot recover a delta's sediment history, abandoned channel or harbour entrance. |
| [Climate](climate.md) and [vegetation](vegetation.md) | Four modelled century means on a 5 arcminute display grid. Global potential vegetation uses 0.5 degree cells at nominal 3000, 2000 and 1000 BP. | Polar climate gaps and marine masks matter. The youngest vegetation slice is outside the slider and helps bracket later dates. Seven pollen-based forest windows cover Europe and its vicinity. Global potential vegetation cannot supply forest observations elsewhere. |
| [Seasonal ice and snow](sea-ice.md) | March and September means at four nominal ages. The 1 degree display grid resamples model fields with 96 longitudes and 48 Gaussian latitudes. | Of 43,322 reviewed marine centres, 762 depended entirely on the second model. A further 121 had neighbour support only and 10 remained unresolved. These are samples, not areas. [Ice shelves](snow-support.md) are separate. Inland freezing is unresolved. |
| [Undersea features](undersea.md) and [tectonics](plates.md) | 5,358 approved catalogue IDs, including all 39 records classified as trenches in the source query. The structural model has 70 plates and 73 diffuse zones. | Ten of those trenches have only a locator. A name does not locate the deepest point. Structural context has no annual drift. |

## Where water history remains limited

The [reference network](assembly.md) counts polylines. [Water flow](drainage-links.md) follows directed spans between vertex indices on those lines. Splitting a line at a junction can produce several spans without adding another river. For example, zero-based row 1162 has two spans, from vertex 0 to 411 and from 411 to 499.

| Direction coverage | Reference lines | Directed spans |
| --- | ---: | ---: |
| No published direction, including deliberate exclusions | 4,826 | 0 |
| One directed span | 11,613 | 11,613 |
| Multiple directed spans | 137 | 331 |
| **Total** | **16,576** | **11,944** |

So 11,750 lines have some direction coverage. Splits account for the additional 194 spans. Eight of the 11,750 lines still have uncovered portions. The 16,576 lines reference 1,139 distinct object IDs. Of these, 946 have at least one directed span and 193 have none. A trace shows mapped reaches and does not delineate a catchment.

The **505 contact records** describe relationships between features. Of these, 277 reach marine water, 135 join rivers, 56 enter lakes and 37 leave lakes. Of the marine contacts, 164 have no unique named receiver. There are 485 undated contacts and 20 stage-specific records for ten Caspian terminals. The [separate phased channels](water-history.md) supply 1,553 Rhine rows in `channels-dated.tsv` and 14 Yellow River rows in `channels-east.tsv`. Neither contacts nor phased geometry contribute to the directed span count. A blank trace cannot establish that a reach was dry.

Of 87 geographic change entries, 17 have paired views, nine have one view and 61 are records without dated map views. The [reading guide](reading-the-water.md) explains how to distinguish an explicit comparison from a location or a written observation.

## Global priorities before regional research

The following checks use existing project board task IDs. They describe recurring work. A passed replay does not close the related research question.

1. **Water continuity** (`atlas-flow`, `river-water`, `old-rivers`, `old-lakes`). Compare trace topology with actual water pixels, including zoom and pan across tile edges. Recheck period boundaries and alternate outlets. Classify unexplained gaps separately from source limits. Do not join channels by proximity.
2. **Surface integrity** (`audit`, `waterworks`, `dams`, `mines`, `fill`, `atlas-sections`). Recheck [engineering edits](engineering.md) and [section datums](section-data.md) against unchanged reference samples. Inspect both sides of water margins and leave unsupported beds blank.
3. **Coverage and attribution** (`plants`, `atlas-ice`, `atlas-changes`, `atlas-names`). Test valid zero, missing, neighbour-supported and inferred cells separately. Compare both months across hemispheres and the date line. Verify layer visibility against point values, legend and exported key. Repeat the [directory inventory](coverage-inventory.md) after data updates.
4. **Interaction** (`atlas-motion`). Repeat the [fixed camera paths](interaction.md) with labels on and off. The largest delays remain at first loads or page crossings. Instrument file access, mask generation and uploads separately when diagnosing individual stalls.

## Display-layer replay

The [five display controls](display-layers.md) were tested with the same offline edition. The table gives the median of three per-run statistics for the control and the new build. The last row is one additional stress replay with both contour layers and inference emphasis active. Each run used 684 frames across 11 paths on a hidden 1920 by 1080 Direct3D window on an RTX 5050 Laptop GPU at 96 DPI. Camera positions, label counts and settled picks matched frame or path records. Timings in milliseconds include presentation waits. They do not measure input-to-display latency. File-system caches and scheduling affect long frames.

| Run | Median | P95 | Maximum | Frames over 50 ms | Labelled zoom P95 | Labelled zoom max | UI during labelled zoom P95 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| c92c9e1 | 16.67 | 16.76 | 135.17 | 4 | 19.49 | 24.96 | 16.01 |
| Display controls, defaults | 16.66 | 16.74 | 70.2 | 2 | 16.75 | 21.44 | 12.76 |
| Three added overlays | 16.66 | 16.74 | 70.08 | 3 | 16.76 | 22.58 | 13.22 |

The control maxima ranged from 101.13 to 281.94 ms, the new default maxima from 67.55 to 71.30 ms. A cached text layout avoids shaping each label for each halo stroke. Terrain preparation keeps nearby reserve pages longer and splits large independent mask strips among up to four workers. Tapered channel rasterization rejects pixels outside a conservative envelope before applying the same distance test. The median of the largest regional preparation cost on the survey path changed from 99.09 to 58.72 ms. The median maximum drainage cost on unlabelled zoom changed from 74.23 to 44.72 ms. Long frames remain.

The two-language, 18-map default captures and eleven settled motion captures matched the control on this machine. The overlay replay separately checks the depth and water masks exactly, with a one-step tolerance on 8-bit colour channels after restoring the display. These checks do not certify historical accuracy or all camera poses.

### Rechecking the inventory

Use the edition named in `Data/editions/current.txt`. Count data rows after the header in `seabed.tsv`, `plates.tsv`, `changes.tsv`, `drainage-lines.tsv` and `drainage-links.tsv`. Group changes by populated `first` and `second` fields and contacts by `kind` and `basis`. Count distinct zero-based `row` values in the directed lines and resolve them through the data rows of `river-ids.tsv`. The companion `river-network.tsv` has no header. For world relief, check the expected northwest corners at 15 degree steps and 6,480,000 bytes per 30 arcsecond tile. These counts verify inventory, not geographic accuracy.
