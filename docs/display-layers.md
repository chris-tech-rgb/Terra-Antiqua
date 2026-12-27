# Display layers

Open **Aa → Map labels → Map overlays**. The controls change appearance on the same globe. Label selection, the river switch, plate boundaries, date, month, camera and vertical exaggeration remain independent. The open key and PNG use the active map and settings. Local editions can supply translated control text through the existing interface-language table.

| Control | Initial state | Effect |
| --- | --- | --- |
| Land snow cover | On with the seasonal pack | In Natural, show or suppress the seasonal component of the snow estimate. The summer survival, upland cap, land ice and floating shelf terms remain. A hidden layer cannot establish snow-free ground. |
| Vegetation tint | On | In Natural, blend potential vegetation, available pollen reconstructions and riparian colour. Switching it off retains moisture, rock, material texture, light and relief. The neutral tone conveys no historical absence of plants. Vegetation and forest maps retain their own scales. |
| Land contours | Off | Trace the current metric surface on dry land before vertical exaggeration. It includes model adjustments where available. The dedicated Contours map always uses its own land lines and map settings. |
| Depth contours | Off | Trace positive depth below the reference sea level on supported marine terrain. The bathymetry map uses the same reference heights. Do not interpret these as water depth in the selected year. Inland lakes, unresolved beds, local replacements and mixed shoreline samples are excluded. |
| Highlight inferred extents | Off | Add warm diagonal strokes to marked water scenarios, interpreted wet areas, potential tidal reaches and active tentative channels. A tentative channel needs visible channel coverage. Turning it off retains the underlying inference colours. There is no added line around an entity. |

**Sea ice cover** retains its own preference. See [ice and snow](sea-ice.md) for the scope of a model month. Point inspection still reports the underlying values with the display disabled.

## Reading lines and inferred water

**Line interval** cycles through Auto, 5, 10, 20, 25, 50, 100, 200, 250, 500, 1000, 2000 and 5000 metres. Auto follows the [Contours map](map-themes.md) distance rule. Each fifth line is stronger. Minor lines fade when too close together. At large pixel footprints the shader averages neighbouring relief samples to limit speckle. At finer scales it uses the local field. The zero level is suppressed at shores. The geophysical reference, survey resolution and local reconstruction limit useful detail even when the selected interval is small. See [relief](relief.md) and [vertical references](section-data.md).

The gold strokes use the active spatial data and period. They mark positive interpretation masks, including the uncertain margins of some lake scenarios. An unresolved stage is excluded. Water where the original sources provide no separate uncertainty mask may still be uncertain. A gap in hatching alone establishes neither land nor open water. The channels reuse the supported reach mask and the same tapered coverage as the globe. The display adds no inferred connection or measured boundary. A compact mask is allocated only when the setting is enabled and tentative channels occur on the active page.

## Persistence and checks

Five independent flags and line spacing are saved as a versioned record in the settings directory using atomic replacement. Older installations without it use the defaults. A malformed record falls back to the defaults. It does not change the language or sea-ice settings. The test commands run in an independent hidden window with isolated preferences and output under the path set by `TERRA_TEST_OUTPUT`. Use a fresh output directory for each run.

- `--verify-overlays` requires the matching full edition. It clicks the menu and checks persistence, corrupt input, both interface languages, era and month changes, shared geometry and point values. It compares the colour buffer on restoration and the shader water mask before and after each combination. Inspect the saved keys and PNGs as well as the log.
- Use `--verify-motion` and `--verify-motion-layers` on the same machine with separate output folders. The second run adds both line layers and inferred emphasis. Check [the timing protocol](interaction.md) before comparing waits, overlay layout and page changes. Compare map pixels at rest and the picked positions independently.
- Repeat the label menu, keyboard, sea visibility, section, search, map, settings and export checks on the same data. A matching picture verifies consistency at that view only.
