# Keyboard cues and map labels

Keyboard cues appear beside their controls or along the lower edge. The lower strip changes with focus. A key printed next to a tool opens or closes that tool. The map export omits control hints.

## Reading the globe

| Keys | Action |
| --- | --- |
| T | Start or resume a terrain section. Click A, pan if needed, then click B to finish. Use **Start again** to replace it. |
| F | Inspect water connections. A traceable article can provide the starting object. |
| Ctrl+F | Search all directory entries, including from a filtered list. |
| M | Open the maps menu. Press M again outside its search box, or Esc, to close. |
| 1, 2, 3 | Natural, Relief and Water. Choose Evidence from Maps. |
| L | Hide or restore the current selection of natural names. |
| R | Toggle river lines. Gold indicates active channels at the current viewing scale. |
| Ctrl+E | Save a map PNG with its active key and sources. |
| H | Switch between normal controls and the compact key strip. |
| + or =, numeric keypad + | Zoom in. |
| − or numeric keypad − | Zoom out. |
| Up, Down | Tilt. |
| Home | Return to the whole globe. |
| Shift + drag | Orbit and tilt. Right or middle mouse drag also works. |
| Ctrl + click on ground | Inspect a grid cell outside point picking or flow tracing. |
| Space, Left, Right, C | Play or pause, step back or forward a year, or swap dates. |
| F11, Alt+F4 | Toggle full screen or close the application. |

Esc first leaves an active map menu or editor, or restores hidden controls. A tracing or section panel takes precedence over the directory. Otherwise the directory closes before the left panel. The badge indicates the next action.

In full screen the two controls at the top right switch to a window and close the app. The normal Windows title bar in windowed mode includes minimize. The lower command row shows the three direct map shortcuts. Open **Maps** with **M** to choose from all 19 maps. Selecting **Evidence** automatically shows eligible sites and names. Changing maps removes them.

## When a field has focus

* **Year** accepts digits, B for BCE or C for CE. Enter applies the value, Esc cancels and Backspace erases a digit. There is no year zero.
* **Map values** use Enter to apply, Esc to cancel and Backspace to erase. In the Explore search, Enter or Esc leaves the search field.
* **Maps** uses Enter for the first visible result. Backspace edits the filter. Page Up and Page Down appear only when another page is available.
* **Directory** supports Ctrl+A, Ctrl+V, Backspace and Delete in the query field. Enter opens the first match. Esc leaves text input. Outside text input Backspace moves back in reading history. Page Up and Page Down scroll the list or article, Ctrl+Home and Ctrl+End go to the top and bottom.
* Printable keys go to the active field. During Windows IME composition the input method handles editing keys.

## Aa / Map labels

Choose **Labels** or **Map overlays**. The tabs and selection controls stay in view as you scroll. Under **Labels**, open a heading to see its members. The adjacent group switch acts without expanding the list. Combine individual classes across groups. Scroll the panel for additional rows.

| Group | Members |
| --- | --- |
| Landforms | Mountain ranges, plateaus, plains and hills, valleys and basins, deserts, deltas and wetlands |
| Rivers and lakes | Natural lakes, rivers and falls |
| Seas and coasts | Oceans, seas, bays, straits, fjords, islands, archipelagos, peninsulas, coasts and capes |
| Seafloor relief | Eleven marine families, including a separate switch for trenches, with the marine data pack |

**Show all labels** selects all four groups of natural names. To isolate a class, choose **Hide all labels**, expand the relevant group and select the class. Names still follow the available data, date, visible geometry, zoom and label spacing. Continents and continental landmasses remain unlabelled.

Natural names start off. **L** restores the last nonempty selection in this session. **Evidence** owns its markers and site names. Both respect the same date and direct-evidence filters. Label spacing may limit the names visible at a given zoom. Harbour symbols, waterworks and tectonic labels remain independent.

## Map overlays

Choose **Hide all overlays** to compare the globe with optional layers removed. **Restore previous selection** brings back just the groups that were visible. **Pause group** and **Restore group** apply to one group at a time. Hiding preserves spacing, filters and individual choices.

* **Physical geography** includes indicative rivers, land snow, sea ice, vegetation tint, plate boundaries and names, land and depth contours, and emphasis on inferred extents. **R** from a paused group restores that group and turns rivers on. Zoom in to see local lines. The direct-evidence filter still applies.
* **Human geography** includes ancient ports, waterworks, settlements and block plans, roads, sea voyages and [personal footprints](people.md). Use **Choose a person** to open the directory. With no selections, **Enable group** turns on the available feature families. Block plans and road comparison filters keep their independent settings. Clearing the last settlement type pauses settlements. Resume with the previous type or use **Show all settlement types**.
* In **Footprints**, select a journey in the article or use **Lifetime footprints** to combine the recorded journeys. Hover for an activity, then click a place to compare visits. **Fit journeys** frames the visible selection. **Inferred routes** controls the dashes separately from roads. Remove a person with **×**.
* **Roads** retains its own network. The optional road switch controls other maps. **Contours** keeps its own land interval. A reconstructed harbour basin remains part of the terrain even when its symbol is hidden.

Dated article actions such as **Show plan** can restore the necessary group. Locating a settlement keeps the date and switch settings. A locator can identify the reference position without suggesting occupation. The display preferences in `overlay-groups.txt` complement the independent layer files in the same per-user folder. Without a group file, individual saved settings still apply.

## Sea ice cover

With seasonal data, **Sea ice cover** starts on. It applies to the Natural map only and remembers a deliberate choice across launches. It controls modelled pack ice, supplemental estimates and unresolved marine shading together. Switching it off retains ice shelves, land ice, snow, water geometry and original point values. Hidden shading says nothing about whether the water was ice-free. Inland freezing is unresolved. A reported sea ice concentration is the modelled areal fraction of ice within marine water. It gives neither thickness nor the certainty of the reconstruction. See [seasonal data](sea-ice.md).

The independent per-user setting is stored in the TerraAntiqua application data folder as `sea-ice.txt`. A missing or unrecognised value defaults to on. A local language pack can supply extra UI translations as two tab-separated columns in `Data/interface-language.tsv` with a header. Public source builds work in English without it.

## Verification

Use a hidden test instance with a writable `TERRA_TEST_OUTPUT` folder. Each command runs separately. Full checks require the relevant optional data and language pack.

* `--verify-chrome` exercises visible controls, the two window styles, five viewport and scale combinations in both interface languages, menu rows, timeline, edge hits and focus.
* `--verify-catalogue` checks [directory navigation, bilingual article composition and internal links](catalogue-navigation.md) with the complete local edition.
* `--verify-hints` checks editing, cue visibility, map selection, playback, navigation, directory history, tracing and A–B sampling.
* `--verify-label-menu` uses actual hit regions and a resized hidden viewport in both languages. It checks group membership, scrolling, combined selections, overlay isolation and keyboard restoration.
* `--verify-groups` covers both group gates, R, L, filters, old and current settings, conditional hits, dated actions, theme exceptions and clean PNGs.
* `--verify-article-layout` checks visible text, article introductions, coordinate rows and linked regions in both languages at two sizes.
* `--verify-sea-visibility` checks the seasonal display toggle, independent data and settings, the active key and PNG exports. Compare same-view on, off and restored captures.
* `--verify-ocean`, `--verify-flow`, `--verify-maps`, `--verify-export` and `--verify-motion` cover the corresponding regression paths.
