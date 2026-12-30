# Terra Antiqua

Use the [regional research checklist](docs/regional-research.md) to plan physical studies independently of bug reports. Each question has a stable identifier. The [longer-term plan](docs/direction.md) is separate from current capabilities.

With the optional research edition, open **Aa / Map labels**, expand **Seafloor relief** under **Natural names**, then choose a family. **Ocean depth** shades the seafloor under the same sea surface. Search the **Directory**, choose **Locate**, then draw a **Section** to sample bed elevations. **Plate boundaries** has its own switch. Showing all names leaves this structural model off unless selected. Named areas have no perimeter overlay. Mainland reading entries have no map marker.

See [undersea data](docs/undersea.md), [plates](docs/plates.md), [marine ice support](docs/sea-ice.md), [lower Yellow River outlets](docs/yellow-mouths.md) and [edition extensions](docs/editions.md).

Terra Antiqua is a native 64-bit Windows globe for exploring physical geography from **1000 BCE through 500 CE**. It opens at **300 BCE**, facing the eastern Mediterranean. Zoom from the globe to a coastal plain, hold Ctrl and click a point for a terrain profile, then press **C** to compare two ancient dates from the same camera.

Natural view uses modelled vegetation, pollen-based forest estimates, terrain, waterways and optional palaeoclimate to suggest how the landscape may have looked. The renderer generates colour and lighting from these fields. Modern elevation and bathymetry remain the physical reference where no dated surface is available. The evidence catalog links individual places to their sources.

## Follow water and inspect relief

**Water flow** (F) opens a left panel. Choose a river or lake on the globe, open a directory entry and choose **Water connections**, or try an example and press **Locate**. Light blue marks contributing reaches, gold the selection and orange the receiving system. A contact row takes you to its coordinates. Lower entries switch to the connected feature. Violet traces a period system with lighter possible routes. These are [directed reach connections](docs/drainage-links.md). Their footprint is not a watershed. Unlinked rivers, uncertain old outlets and potential divides remain open questions.

**Terrain section** (T) lets you click A and B on the globe. Drag to pan between clicks. Scrub the plot or use its minus and plus buttons to move the gold marker. Lock the height range around one station for the same 50 m scale across dates. Higher and lower elevations then fall outside the plot. A new section clears this lock. Close with Escape and reopen with T to resume. **Start again** clears both points. The automatic profile at a single site remains available. The [sampling notes](docs/section-data.md) explain water levels, missing depths and reference grids.

Try western Lake Geneva at 6.1333° E, 46.2046° N. Compare the lower Yellow River around 116.08° E, 36.5° N at 50 BCE, 50 CE and 120 CE. At Lake Fucino, draw across the depression from 13.424° E to 13.676° E at 42.005° N and compare 100 BCE with 300 CE. These examples require matching optional research tables. The reader can remain open while the tools update.

## Seasonal views and map images

With the [seasonal pack](docs/sea-ice.md) installed, choose **March** or **September** beside the year. Natural opens in September. **Aa → Map overlays → Sea ice cover** controls marine ice shading. The setting defaults to on and is saved separately from language. Land snow, glaciers and ice shelves remain visible when it is off. It shows opposite seasonal conditions in the northern and southern high latitudes. A different month does not change the river network, lake level, year or open reference article. See [ice evidence](docs/land-ice.md) for point evidence and [climate grid coverage](docs/climate.md) for field limits.

Under **Aa / Map labels / Map overlays**, toggle **Land snow cover** and **Vegetation tint** on the natural globe. Add **Land contours**, **Depth contours** or **Highlight inferred extents** to any map. Click **Line interval** to switch between automatic and fixed spacing in metres. See [display controls and limitations](docs/display-layers.md) and the [global inventory](docs/global-status.md).

Use **PNG** on the right or **Ctrl+E** to save the current map. Choose a new file name. The export adds the current key and short credits outside the viewport. The visible map may contain a model year or interval different from the calendar date in the header. Read the local sources before citing a shoreline. No search text, book pages or desktop content are captured. Playback resumes after the dialog. The image is a perspective view and carries no georeferencing. Check source terms before redistributing a view.

The [interaction checks](docs/interaction.md), [external comparison](docs/source-comparison.md) and [project direction](docs/direction.md) separate operational tests, historical comparisons and future work.

## Water, names and the offline directory

Select an underlined caption or colour on the [map key](docs/legend-links.md) to read its meaning in the right panel. Open **Directory** to browse Physical geography, Regional geography, Human geography, Evidence & sources, Geographic changes or Map key guide. Press **Ctrl+F** for a global search from any category. See [Directory navigation and editorial checks](docs/catalogue-navigation.md). Linked records stay in the right-hand panel during playback. Use a record's dated view to move to a study explicitly. **Aa** controls place names and dated harbour markers. **M** opens the map list. See [Reading the water](docs/reading-the-water.md) for inferred lake extents, the Caspian shelf and ancient harbour locations.

The [edition guide](docs/editions.md) covers local validation, preview, installation and reversal. [Network assembly](docs/assembly.md), [catalogue inventory](docs/coverage-inventory.md) and [render checks](docs/screen-coverage.md) describe repeatable checks and open gaps. The private multilingual edition and third-party inputs are separate from this English source release.

## Build and run on Windows

Install Visual Studio 2022 with Desktop development with C++, an x64 MSVC toolset and a Windows 10 or 11 SDK including `fxc.exe`. The SDK resource compiler embeds the [application icon](docs/emblem.md) in the executable. The build discovers Visual Studio through `vswhere`. Use Windows 10 or 11 with Direct3D feature level 11.0. A supported GPU is recommended. The application can fall back to WARP software rendering. It uses Direct3D 11, Direct2D, DirectWrite and Windows Imaging Component. No browser, web server or separate game engine is required.

The source tree contains code and documentation. **Build the data once** before starting the executable. The commands below use PowerShell, 64-bit Python 3.11 or newer and Node.js 20 or newer. Node is only needed for the public site catalog. Use a new output directory for each installation. Do not run the public catalog export over an extended local catalog.

```powershell
git clone https://github.com/chris-tech-rgb/Terra-Antiqua.git
Set-Location Terra-Antiqua
.\build.cmd "..\TerraDesktop"
python -m venv ..\TerraEnv
..\TerraEnv\Scripts\python.exe -m pip install numpy scipy rasterio pyshp requests netCDF4 pyogrio "shapely>=2"
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --cache ..\TerraCache --output ..\TerraDesktop\Data
node tools\catalog.cjs --public ..\TerraDesktop\Data
Copy-Item -LiteralPath docs\sources.tsv,docs\field.tsv -Destination ..\TerraDesktop\Data
& "..\TerraDesktop\Terra Antiqua.exe"
```

The default bootstrap downloads about 2.00 GB and writes about 811 MB. Allow several GB of working memory and extra disk space for the cache. The [build guide](docs/bootstrap.md) explains the smaller `--base-only` build, optional mountain grids, network requirements and offline checks. After preparation the executable reads its sibling `Data` directory offline. Source links open in your browser. Startup errors are written to `error.log` beside the executable.

### Optional regional reconstructions

Install any of the following after the global build. The first command supplies fine surrounding relief for the lake, bay and river. Run it alongside the regional studies for best results.

```powershell
..\TerraEnv\Scripts\python.exe tools\basin.py --regional-only --cache ..\TerraCache\basin --output ..\TerraDesktop\Data\basin
..\TerraEnv\Scripts\python.exe tools\titicaca.py --cache ..\TerraCache\titicaca --output ..\TerraDesktop\Data\titicaca
..\TerraEnv\Scripts\python.exe tools\baltic.py --cache ..\TerraCache\baltic --output ..\TerraDesktop\Data\baltic
..\TerraEnv\Scripts\python.exe tools\longmu.py --cache ..\TerraCache\longmu --output ..\TerraDesktop\Data\longmu
..\TerraEnv\Scripts\python.exe tools\nubia.py --cache ..\TerraCache\nubia --output ..\TerraDesktop\Data\nubia
```

Open **Explore → Landscapes**. Study views are listed only when their data are installed.

| Place | What to compare |
| --- | --- |
| [Lago Menor](docs/titicaca.md) | Compare 800 BCE with 500 CE. The same shelf first lies above the simulated water and then below it. The 30 mean levels use one bed and an approximate height alignment. |
| [Norrtalje Bay](docs/baltic.md) | Move between 950 BCE and 500 CE. The Swedish model shows changing coastal connections across 15 stages. |
| [Longmu Co](docs/longmu.md) | Compare shore markers whose age ranges cover the same date. Each of six possible lake levels is tested for connection to the basin. Automatic selection follows the nearest central age. |
| [Second Cataract](docs/nubia.md) | Inspect the channel profile and the relief beneath the reservoir. A pre-dam survey guides the valley shape across all dates. |
| [Santorini](docs/kameni.md) | Compare the open caldera at 300 BCE with the schematic remnant at 500 CE. A reported early islet remains unlocated. |

### Add detail

The following commands are optional. They add the three [climate fields](docs/climate.md), [global and regional relief](docs/relief.md) and finer eastern Mediterranean surface heights. Each command can run separately after the base build. Restart the viewer after changing files.

```powershell
..\TerraEnv\Scripts\python.exe tools\climate.py --cache ..\TerraCache\climate --output ..\TerraDesktop\Data\climate
..\TerraEnv\Scripts\python.exe tools\relief.py --cache ..\TerraCache\relief --output ..\TerraDesktop\Data\relief
..\TerraEnv\Scripts\python.exe tools\basin.py --cache ..\TerraCache\basin --output ..\TerraDesktop\Data\basin
```

| Available layers | Preparation |
| --- | --- |
| Global relief, shelf changes, relative sea level, [vegetation](docs/vegetation.md) and [waterways](docs/waterways.md) | Both bootstrap configurations. The default also includes [Etna heights and a water mask](docs/imagery.md). |
| Evidence and research library | The public catalog command writes 79 English records. Copy the two tables shown above for source and field notes. The [bibliography](docs/evidence.tsv) also covers studies outside the public catalog. |
| Greenland ice, buried ground near Ravenna and Mobile Bay experiments | Build separately from the archives in [Greenland](docs/greenland.md) and [local historical surfaces](docs/terrain-history.md). |
| Interpreted regional coasts, including two readings of Tyre | The [converter](docs/geometry.md#regional-inputs-for-the-extended-installation) needs separately obtained digitisations. The public build works without the earlier web edition. |
| Languages | The public interface opens in English. An optional matching translation pack enables a language switch in Settings. |

## Directory and water history

**Directory** opens the right-hand catalogue. Select **Geographic changes** to compare published stages, or press **Ctrl+F** to find features, aliases or recorded historical forms. The [water history guide](docs/water-history.md) describes the comparisons and the supporting data. See [offline editions](docs/editions.md) for preparation, validation, preview, installation and rollback. The feature index, research editions and multilingual files are optional local data.

Reading or following an internal link keeps the camera, time and playback. Use **Locate** to move explicitly. Selecting a comparison date in an article pauses playback and shows the study area. The catalogue and text remain static as the map changes. The left profile supplies live measurements. Feature names and approximate reference extents do not establish their ancient use or shape.

## Using the globe

- With the [optional physical geography pack](docs/engineering.md), open **Aa / Map labels** on the right. **Show all labels** includes the ten surface categories and the installed seafloor classes. **L** hides and restores natural names. Choose **Evidence** in Maps to see evidence sites and their names together. The **Map overlays** tab groups physical layers separately from dated human features, including harbours and waterworks. Pause either group or all overlays without losing individual choices. See [key cues and map labels](docs/controls.md). Names are off at launch. They are contemporary orientation aids.
- **R** toggles [estimated channels and banks](docs/water-surfaces.md). Matched river segments use broad width references. Unmatched ones use schematic sizes. Green shading indicates possible riparian moisture. Evidence uses broken strokes and the sample-only setting hides the inferred axes. Open [river and lake evidence](docs/hydro-notes.md) for the distinction between a dated location and an estimated regional change.
- The optional engineering pass screens selected cuts, raised fill, altered water bodies and mining anomalies globally. It applies sparse edits to the same source samples used for terrain, shore distances and profiles. The [rebuild guide](docs/engineering.md) describes selection effects, licences and gaps.

Each launch fills the monitor under the pointer, including the taskbar area. **F11** or the upper-right full-screen button switches to a resizable window and back. To move to another display, switch to a window, move it and press F11. The rightmost full-screen button closes the application. Windowed mode keeps the native minimize control. **Alt+F4** closes the window. **Esc** retains its in-app actions.

- **Drag** to turn the globe. Use the wheel or **+ / −** to zoom. Camera distance runs from **8.5 to 22,000 km** in every view and location. **Right-drag** or **Shift-drag** to orbit and tilt. The up and down arrows adjust tilt. The **N** button restores an overhead, north-up view. **Home** restores the opening camera and true vertical scale while keeping the date.
- **Explore** opens guided landscapes and searchable records. **Sources** opens the research register. The question mark opens the map key. Scroll within a panel to read more.
- **Click a mapped feature or label** to read it in the directory. Overlapping results list the candidates. **Ctrl+click terrain** to draw an A–B profile across the selected location. The gold trace shows the reference surface. Nearby records are ranked by distance to their study coordinates. A nearby study may cover only part of the area.
- From **Pompeii**, open **Sarno plain · buried soils**. [Compare five buried ground surfaces](docs/sarno.md) by local depth or by elevation today, then select a row to inspect the evidence. The date marks burial in 79 CE.
- Search for **Tiber mouth and harbour basins** in the research edition. [Compare four cores](docs/tiber-harbours.md) on the Evidence map. Select a chart row to inspect calibrated sample ages and elevations. A gap means the selected core has no sample dated to that interval.
- Search the directory for **Hellenistic routes** to [compare 36 route groups](docs/hellenistic-roads.md). In Map labels, the Hellenistic and Itiner-e road collections have independent switches. Violet dashes show a possible corridor in the period of the evidence. Open the entry to check what the dates mean.
- In the research edition, open **Map labels → Map overlays → Road comparisons → Browse by region** to explore [532 eastern route studies](docs/eastern-roads.md). In **Roads → All evidence**, enable **Modelled roads** for [140 undated comparisons](docs/eastern-roads.md#four-region-review). Blue dots suggest links over land. Pink dots compare approaches near uncertain crossings or former shores. Compare the [desert approaches east of Palmyra](docs/eastern-mesopotamia.md#the-palmyra-gaps) with the layer off and on. **Browse models → With approaches** includes the surrounding reference lines. Turquoise dashes indicate possible routes within the selected source period. Use **Cross-period reference** to include undated studies and other periods. Choose **Routes sharing a mapped point** on a study page to compare evidence periods. Switching a proposed gate or crossing also filters this list.
- Open **Human geography → Waterworks** to locate [44 sites](docs/eastern-roads.md#waterworks). For the Lingqu Canal, compare 215 BCE, 214 BCE and 150 CE. The completion event has a date of its own. A blue marker denotes a source period, while an open grey marker preserves the location between or after documented phases. The [oasis readings](docs/oasis-settlements.md) relate habitation to water supplies at Tayma and Jericho.
- In the research edition, open **Directory → Human geography → People** to [explore twenty-one travellers](docs/people.md). Select a journey or **Lifetime footprints**. Hover over a stop for the activity and source. Click to compare separate visits to the same place. Arrows show direction on optional dashed reconstructions. [Five more readings](docs/five-travellers.md) follow the eastern tour of Germanicus, Agrippina’s return to Rome, Ovid’s exile, Pliny the Younger’s travels and Seneca’s time in Campania. [Arrian, Paula, Augustine and Monica](docs/eastern-journeys.md) show how to compare visits, offshore landmarks and journeys known only from a text. [Rutilius on the Italian coast](docs/rutilius-voyage.md) distinguishes sights from the boat, moorings and excursions on land. [Cicero’s letters](docs/cicero-letters.md) distinguish arrival dates from writing dates. [Strabo’s reports](docs/nile-journeys.md) have a Nile valley guide. See the [route register](docs/journey-guides.md) for the evidence and gaps in all twenty-one accounts. The [Greek journeys](docs/greek-journeys.md) include the appeal to Sparta, the Black Sea return and the roads described by Pausanias. The separate **Coptos to Berenike** road article compares the dates of adjoining segments and links to ten water stations and forts.
- Open **Maps** or press **M** for the [19-map picker](docs/map-themes.md). It groups physical views, water, terrain, climate, vegetation and human geography. Open [Roads](docs/roads-and-voyages.md) for [17 comparisons and a searchable regional road index](docs/road-index.md) with separate time filters. [Settlement sites](docs/settlement-index.md) and [illustrative sea voyages](docs/sea-records.md) have independent switches under Map overlays. Choose **Add to comparison** in a voyage article to compare journeys at the current view. Choose a voyage name in the lower-left list to open the article and frame the journey at the current date. Use **×** to remove one journey or clear the selection with **Clear trips**. Use **Map settings** to adjust the active theme. Click the search field to filter by a map name in English or the active language. Enter opens the first result. Escape dismisses the menu. The map key gives units, periods and limitations.
- **1–3** select Natural, Relief and Water on the globe. To open Evidence, press **M** and choose **Evidence**. All 19 views share terrain, date, camera, selection and playback. Evidence distinguishes sample sites from wider study areas and hatches interpreted features. **Sample sites only** filters study markers and suppresses local coastline interpretations. Other environmental models remain active.
- **Space** plays or pauses. Cycle the speed control through 1, 10, 50, 100 and 250 years per second. Playback stops at 500 CE. Starting again returns to 1000 BCE. Drag the slider or step with **Left / Right**. The calendar has 1,500 positions and skips year zero.
- **Select the year** to type a positive number. Choose BCE or CE using the era button or **B / C** while editing. Press **Enter** to apply.
- **C** outside text entry pauses playback and swaps the current date with the date shown at the right end of the timeline. The initial comparison year is 1000 BCE. To compare any pair, select the first date, press **C**, select the second date and press **C** again. Subsequent presses alternate between the pair.
- **H** hides the controls except for a compact reminder of the active keys. **Esc** restores hidden controls, cancels an edit or closes a panel. Settings adjusts vertical exaggeration. Numeric heights and profile values stay in unexaggerated metres.

## Reading the reconstruction

The year controls which data the viewer samples. Each source has its own timescale. Shelf and relative sea-level models use the nearest of four 500-year steps. The viewer blends vegetation colours, European forest cover and optional climate fields between their respective time slices. Greenland uses the nearest 50-year model output. Some interpreted coastlines appear at a single labelled date, which fast playback can skip. Use a record's date control to inspect such a case.

Fine surface texture, snow and riverbank shading are visual estimates. Potential vegetation cannot locate ancient fields, and removing modern reservoirs cannot recover a lost river course. Modern terrain can include recent lava, vegetation and buildings. Where evidence is sparse, ancient local conditions remain unknown. The viewer covers physical geography only.

See the [geometry and timing notes](docs/geometry.md), [research register](docs/research-register.md) and [catalog methods](docs/catalog.md) for interpretation, attribution and data rights. Each source retains its own terms.

## Verification

Use **--verify-maps** to exercise the map picker, bilingual legends, search, all material depth buffers and time-varying land and climate fields. **--verify-lakes** includes close and distant views of the northern Dead Sea. Keep each run with its input pack in a separate working directory. The [lake contact review](docs/river-axes.md) distinguishes demonstrated source connections from remaining gaps.

A separate **--verify-zoom** run captures attention points and a sequence of camera distances under a Zoom subdirectory beside the test executable. Use a different output folder per round. See the [offline terrain audit](docs/terrain-audit.md) for checks on imagery, elevation edits and linked evidence. Numerical checks supplement visual inspection. A successful scan cannot establish historical accuracy.

Run from PowerShell after preparing data.

```powershell
$check = Start-Process -FilePath "..\TerraDesktop\Terra Antiqua.exe" -ArgumentList "--verify" -WindowStyle Hidden -Wait -PassThru
$check.ExitCode
Get-Content ..\TerraDesktop\verification.txt
```

The harness builds a real desktop swap chain, sends input to the window, renders through the same shader pipeline and captures PNGs next to the executable. It checks full-screen transitions, uniform zoom bounds, calendar boundaries, playback, picking, alignment and installed regional datasets. It compares full-resolution depth buffers bit for bit after each material change. Additional checks run when optional terrain, records and translations are installed. Exit code zero indicates all applicable checks passed. The checks validate implementation behaviour and do not certify the science of a model.
