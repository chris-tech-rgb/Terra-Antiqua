# Read the map key

Click an underlined term, its swatch or a colour ramp. The geographic library opens on the right. **Key ›** expands the compact card on the left. The toolbar map-key button also opens the complete, scrollable legend. If both panels are open, the map remains available between them.

**Directory → Map key guide** collects the same entries. Use **Ctrl+F** for a global search. **Back** and **Forward** follow reading history. Opening an explanation leaves the camera, active map, year, month, playback and layer settings alone. The key follows the active map. The article stays on the subject you opened, even when its symbol disappears. PNG exports retain the printed map key without link styling or library controls.

## What each target means

Each of the 18 modes has its own mapping to subjects. The full local edition includes 87 searchable reference articles in seven groups. These have no map anchor or feature outline. Some local reconstruction captions also lead directly to existing change records.

| Subject | Articles | Examples |
| --- | ---: | --- |
| Terrain and depth | 13 | Reference elevation, hillshade, aspect, land contours, depth contours |
| Water and shores | 26 | Marine depth, relative sea level, study channels, exposed beds, unknown extents, water tracing |
| Snow and ice | 7 | Sea ice, possible shelves, land ice, seasonal snow, secondary support, zero and missing values |
| Climate measures | 4 | Annual mean, warmest quarter, their difference and annual precipitation |
| Land cover and biomes | 18 | Natural surface tint, modelled vegetation types, forest cover |
| Plate boundary types | 9 | Boundary types, transform senses, diffuse zones and seafloor names |
| Evidence and symbols | 10 | Sample sites, study areas, dating, harbour sites and structures |

Continuous colour ranges share a target across their ticks. The current limits, units, line spacing and filter settings remain on the map. Each discrete biome and water class has its own target. The same colour can have different meanings on different maps.

- Compare depth below the sea surface with relative sea level at a coast. See [NOAA global relief](https://www.ncei.noaa.gov/products/etopo-global-relief-model) and the [relative sea-level dataset](https://dare.uva.nl/id/76840ec8-6091-4393-a3a9-87f2db7448b2).
- A marine model cell with zero sea ice differs from a location outside the supported field. Shelves have a different origin from [sea ice](https://nsidc.org/learn/parts-cryosphere/sea-ice). Display switches change visibility only.
- Compare annual and warmest-quarter means with the derived difference. The legend and articles distinguish absolute temperature from the interval between two means. See [CHELSA-TraCE21k](https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim).
- At Lop Nur, inspect 359, 360 and 471 CE without moving the globe. The local scenarios distinguish a possible extent, an exposed bed and an unresolved extent. Their display cutoffs are not measured dates for a lake-wide event.

## Maintenance and tests

Use stable keys in `src/key_readings.h` and `src/key_links.h`. Link the mark and text together where they refer to one subject. Give adjacent symbols separate targets when they have different meanings. No target is inferred from colour, position or translated text. The live renderer constructs hit rectangles from the same layout as the captions. Printing bypasses link creation. Add the optional local translation and alias rows outside the public source tree.

Run `--verify-key-links` against the full bilingual desktop edition with the matching offline data. Use the [catalogue test setup](catalogue-navigation.md) to direct the output to a separate directory. Inspect `KeyLinks/checks.txt`, `KeyLinks/targets.tsv` and the screenshots. The table includes repeated activations of the same subject under different settings. It records the view, map, year, destination and hit rectangle. The test exercises the actual mouse handlers in a hidden application window. It checks both languages, compact and scrolled keys, alternate layers, clipped targets, simultaneous contour types, transform senses, era playback, history and printed output. A missing temperature input is simulated for one coverage check.

Pair this with `--verify-maps`, `--verify-overlays`, `--verify-catalogue` and export checks. Verify all new topics have an entry and an opening path. This is a UI and data-integrity check. It does not establish an exact ancient shoreline, prove a historical model or guarantee that external web pages remain online.
