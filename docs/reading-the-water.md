# Reading the water

Open **Directory** or press **Ctrl+F**. Choose **Geographic changes** for comparisons or **Ancient harbours** for port records. Navigation keeps the map, year and playback unchanged. **Locate** moves the camera. A dated button explicitly selects both a viewpoint and a year. Index names are orientation aids. The catalogue and readings remain fixed during playback.

Open **Aa → Labels** for natural names. **L** hides or restores this selection. Use **Maps → Evidence** for the sites and their names. Both follow the active date and direct-evidence filters. Harbour symbols and waterworks have independent switches in **Map overlays → Human geography**. The default globe is unmarked. **R** toggles indicative rivers. The direct-evidence filter also suppresses indicative reaches. Read the nearby legend before interpreting a missing line. **M** opens the searchable map selector. Some fine labels require zooming in.

## Caspian shelf

Compare **300 BCE** and **1 CE** near 48.85 E, 45.838 N. A higher inland lake intercepts several mouths farther upstream, independent of the ocean model. [Leroy et al. (2022), section 3.1.1](https://www.research.ed.ac.uk/files/259501918/LeroyEtalG2022CaspianSeaLevels.pdf#page=33) describe flooding at roughly 50 BCE to 50 CE, with west-shore evidence near −22.5 m and Bagho evidence as high as −22.06 m. They also discuss possible levels around −32 m and a substantial evidence gap from approximately 180 to 450 CE.

The higher reconstruction uses an ETOPO connected fill at −22.5 m. The surrounding dates use a **terrain sensitivity contour** at −27.5 m. This is a comparison datum chosen for the model, not an observed level assigned to either millennium. It can overstate the extent of the lake during low stands. The reference margin grades into grey-green. There is no annual water-level interpolation. Both fills use a contemporary relief skeleton, without a reconstruction of the sediment removed or deposited since antiquity. A connected wet cell is insufficient to establish a particular thalweg, depth or date of flow.

Read [Caspian inflow corridors](caspian.md) before tracing a river at either date. The Volga corridor uses an adapted GRWL centreline. Navigation cuts and an identified fish canal are excluded. On the reference contour the Ural, Terek and Sulak lack a secure course across a remaining plain or barrier. Other Volga tips are unresolved too. Their position during a higher lake stage does not validate a dry-stage extension. The outer Kura lobe postdates this atlas.

## Inferred water and exposure

The **grey-green** surface is an estimate of where water could have occupied connected low terrain. A darker body can also be a model. Consult the legend, evidence and time ranges. The shade carries no probability. Sediment, a shoreline indicator and a water-level observation have different meanings.

- **Lop Nur**, 90.55 E, 40.25 N. [Liu et al. (2016)](https://doi.org/10.1016/j.quascirev.2016.07.016) document wetter conditions around 2.4–1.8 ka. [Mischke et al. (2017)](https://www.nature.com/articles/srep43102) infer reduced inflow beginning around 2.3 ka and possible near-desiccation around 1.8 ka. The early salt-rich environment does not imply an entirely dry basin. At 1000–451 BCE and 450–203 BCE two illustrative lower connected contours (787.5 and 789.5 m in the working grid) explore narrower and wider footprints. Neither level is measured for these dates. The change in displayed extent is not a dated transgression. The assumed footprint may be wrong even where the presence of some water is plausible.
- The [Shao et al. (2022)](https://doi.org/10.1016/j.ejrh.2022.101002) upper shoreline interpretation is the high stage from 202 BCE through 149 CE. The grid level of 790.5 m is an area calibration. See [Water history](water-history.md). The same extent appears as a disputed envelope from 150 to 359 CE. Sand at individual locations does not prove basin-wide drying. A possible exposed bed appears from 360 to 470 CE. A muted floor from 471 to 500 CE indicates unresolved conditions. The model cannot trace a continuous channel from the Konqi to a unique historical inlet.
- **Bodélé**, 17.95 E, 17 N. A muted basin precedes the CH62 inflow experiment at 550–350 BCE. [Armitage et al. (2015), p. 5](https://pure.royalholloway.ac.uk/ws/portalfiles/portal/25168072/Armitage_etal_PNAS_Manuscript.pdf#page=5) also report a much later in-situ freshwater shell. The lower connected floor is shaded as possible water from 349 BCE through 500 CE. A lower quartile elevation of the high-stage footprint is used only for sensitivity. The shell establishes neither the later shoreline nor continuous inundation.
- The absence of a gridded estimate elsewhere does not show a dry basin. Many lakes have only a reference footprint, an observation, or no palaeogeographic control.

Run `python tools/water_envelopes.py ../Data ../Stage` after building `lop.i16` and `bodele.i16` with the [water history recipe](water-history.md). The script regenerates the associated basin rows and surface notes. Use a staging copy. Source an indexed `basin-bodele` object and link each family to a change article. The [edition rules](editions.md) apply.

## Harbours

The local catalogue includes a fitted basin at [Portus](portus-basin.md). Compare 1 and 200 CE at 12.262623 E, 41.779965 N. Its 112 CE display boundary approximates a proposed opening window. 500 CE is the atlas cutoff. No earlier terrain, outer basin, Tiber canal course or navigable depth was generated from this shape.

Other entries are points only. A square marks a documented structure, a filled dot a site and a ring an approximate area. Marker radius has no geographic meaning. For instance, [Ostia PO-2](https://doi.org/10.1371/journal.pone.0162587) dates harbour deposits, and [Berenike](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/RedSea-Kotarba2019.pdf#page=23) has a proposed sheltered area. A display interval is a reading aid based on the cited record. It cannot date continuous access or determine use in an adjacent period. Zoom or open the alphabetical list to separate nearby sites.

Port tables use a UTF-8 tab-separated header in this order.

```text
id lon lat start end en zh region aliases precision period period_zh text text_zh targets source url
```

Use tab separators in actual files. Use `port-` IDs, inclusive signed dates, plain text and vertical bars between aliases or related IDs. Supported precision keys are `basin`, `structure`, `site` and `area`. For `basin`, include a matched `harbour-stages.tsv` row with the same years and its `change-` record. Build and validate a new edition before installation. The local multilingual catalogue, original maps, raw archives and derived grids are not redistributed.

## Inspection

Run the [inventory](coverage-inventory.md), [waterway assembly](assembly.md) and [screen coverage](screen-coverage.md) procedures for each revision. The source index and acceptance images answer different questions. Reserve terms such as surveyed shoreline and measured channel for material that actually supports those claims.
