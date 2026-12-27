# Elevations along a chosen transect

[The section sampler](../src/section_sample.h) returns metres at geographic positions. Its inputs are the installed atlas grids, chosen year, interpretation and river settings. Camera position, display exaggeration, terrain lighting and the seasonal appearance of snow do not set heights. Distances between plotted samples depend on the selected arc. A short sampling interval cannot add detail to a coarse grid. A long interval can miss narrow channels and ridges entirely.

## How to read a station

- `z` is the working terrain elevation on land or the selected water level over water. `known` means the atlas supplies a numerical ordinate. It can be a scenario. Missing elevations use NaN. A water footprint can be known while its level remains unknown.
- `ref` is the native reference height before [sparse terrain corrections](engineering.md), or the matched control where one exists. A surface model can record trees, buildings, ice or a modern lake surface. It cannot establish a buried floor. The displayed terrain uses applicable corrections.
- `bed` is a separate floor elevation in the local vertical reference, available only under supported water. It is never a positive-down depth. `bedInferred` flags a scenario floor or an interpolated gap. A blank bed carries no depth estimate. Survey, terrain and model datums can differ between studies.
- For water, `inferred` highlights an additional assumption such as a tentative footprint, an extrapolated value or a schematic water plane. Other water levels can also be models. No line style expresses a numerical probability.
- `detail` gives approximate grid spacing in metres, usually north to south. Zero means that a meaningful terrain spacing is unavailable. East–west spacing decreases toward the poles. For a basin derived from coarser data, source spacing takes precedence over the finer display raster.

| `src` | Meaning |
| ---: | --- |
| 0 | No usable value |
| 1 | Terrain reference, with applicable engineering adjustments |
| 2 | Relative sea-level model |
| 3 | Dated lake or harbour scenario |
| 4 | Regional survey, water mask, landform or historical surface |
| 5 | Ice-surface change |
| 6 | Inland water without a supported level |
| 7 | Unresolved basin or survey gap. A false water flag here does not establish dry ground. |
| 8 | Dated indicative channel without a measured water level |

## Selection and support

At each station the reader uses the finest available [ETOPO grid](relief.md) at 15, 30 or 90 arcseconds. It uses the installed 3 arcsecond land surveys and finer local study cells where applicable. A bounded set of read-only file mappings accesses grids outside the camera window. Positive and negative file lookups persist while cached. Use this sampler on the foreground thread with a fixed data installation. Missing optional terrain falls back to the next supported scale. The renderer blends edges and adjusts detail with zoom, so a numerical section can differ from a visible coastline.

The [signed water reference](waterways.md) wraps in longitude. Only marine support or an explicit coastal interpretation permits an ocean datum. The relative sea model uses the same 500-year frame and spatial interpolation as the globe. A submerged, unmodified marine ETOPO cell can supply a modern floor reference. Newly interpreted water, modern fill and land-only surveys cannot supply ancient depths. Unmodelled inland lakes retain an unknown water level.

The `site` number identifies the regional interpretation.

| Site | Source and limit |
| --- | --- |
| 0 | General terrain or marine model |
| 1–10 | Etna, Aegean, Tyre, Pharos, Pearl, Mobile, Canopic, lower Nile, Olympus and Santorini in patch order. Use the selected date and Tyre interpretation. Zone symbols in the Nile delta do not establish new river beds. |
| 11–12 | [Mobile Bay and Ravenna](terrain-history.md). Mobile uses the model control and a display water plane at zero relative to NAVD88. Ravenna compares two buried surfaces against filtered ground. Negative elevations alone cannot establish flooding there. |
| 13 | [Lago Menor](titicaca.md). Filtered bathymetry is aligned approximately to 3,810 m. The nearest 50- or 100-year mean selects the water surface. Ties favour the older bin. Small filled holes are marked. An unsurveyed wet cell in the suppression collar remains unresolved. |
| 14 | [SGU shoreline](baltic.md). The sea uses local display zero, without a second sea correction. The lake masks provide neither heights nor beds. |
| 15 | [Nubian Nile](nubia.md). The corrected pre-dam survey gives approximate banks and water levels. No channel bottom is inferred. |
| 16 | [Longmu Co](longmu.md). Use the selected applicable marker, or the nearest central age. Add 6 m to the study level to align with the 5,010 m grid. Require four-neighbour connectivity. The modern lake hides the bottom. |
| 17–20 | [Lop Nur, Bodélé and Caspian](reading-the-water.md), then [Fucino](dated-lakes.md). Dated grids retain valid neighbours only. An explicitly exposed phase shows terrain. An unknown phase leaves a gap. Connected fills use interpreted floors. The Caspian comparison level is a sensitivity test independent of the ocean. |
| 21–23 | [Portus](portus-basin.md) supplies a water plane only. [Kameni](kameni.md) has no ancient depth model. [Greenland](greenland.md) adds a shoreline-tapered surface change at the nearest 50-year model endpoint relative to 2000 CE. |
| 24–26 | [Rhine–Meuse](rhine-channels.md), [Yellow River](yellow-channels.md) and other dated routes. The sampler tests the indicative half-width without enlarging it for the screen. These crossings have unknown water levels and beds. Background river strokes supply no section heights. |

## Reproduction checks

With the optional grids installed, the filtered southern Titicaca cell at 69.00875° W, 16.50042° S is about 3,800.59 m. It is exposed at the 800 BCE mean and submerged at 3,805.22 m in 500 CE. The Longmu seed at 80.46° E, 34.61° N has a 5,010 m reference and no bed. At 50.2° E, 41.15° N the Caspian stage changes from −27.5 m at 300 BCE to −22.5 m at 1 CE. At 90.55° E, 40.25° N the Lop Nur scenario floor is about 786 m, but the 471–500 CE phase has no resolved surface. These checks exercise grid registration and time selection. They are not measurements of ancient water levels.
