# Terra Antiqua

A native 64-bit Windows globe for examining physical geography from **1000 BCE through 500 CE**. The first view faces the eastern Mediterranean. Modern cloud-free imagery supplies colour. The terrain mesh, dated model fields, field records and interpreted coastlines carry different kinds of information.

Drag across a ridge, rotate the view and click the surface. The A–B section samples the underlying grids along a great circle through the selected location. Look at the selected date, the source resolution and the local evidence before interpreting a height. The same camera, triangles, water classification and chronological state drive Natural, Relief, Water and Evidence views.

## Build and run on Windows

Install Visual Studio 2022 with Desktop development with C++, an x64 MSVC toolset and a Windows 10 or 11 SDK including `fxc.exe`. The build discovers Visual Studio through `vswhere`. Use Windows 10 or 11 with Direct3D feature level 11.0. A supported GPU is recommended. The application can fall back to WARP software rendering. It uses Direct3D 11, Direct2D, DirectWrite and Windows Imaging Component. No browser, web server or separate game engine is required.

The source tree contains code and documentation. **Build the data once** before starting the executable. The commands below use PowerShell, 64-bit Python 3.11 or newer and Node.js 20 or newer. Node is only needed for the public site catalog. Use a new output directory for each installation. Do not run the public catalog export over an extended local catalog.

```powershell
git clone https://github.com/chris-tech-rgb/Terra-Antiqua.git
Set-Location Terra-Antiqua
.\build.cmd "..\TerraDesktop"
python -m venv ..\TerraEnv
..\TerraEnv\Scripts\python.exe -m pip install numpy scipy rasterio pyshp Pillow requests netCDF4
..\TerraEnv\Scripts\python.exe tools\bootstrap.py --cache ..\TerraCache --output ..\TerraDesktop\Data
node tools\catalog.cjs --public ..\TerraDesktop\Data
Copy-Item -LiteralPath docs\sources.tsv,docs\field.tsv -Destination ..\TerraDesktop\Data
& "..\TerraDesktop\Terra Antiqua.exe"
```

The default bootstrap downloads about 2.32 GB and writes about 553 MB of terrain and imagery. Reserve several GB of space and RAM. See [data preparation](docs/bootstrap.md) for a smaller configuration, cache verification and optional mountains. Once prepared, the application reads its sibling `Data` directory offline. Opening a publication link uses the default browser. A missing or corrupt required grid generates `error.log` next to the executable.

### What is reproducible from this checkout?

| Component | Availability |
| --- | --- |
| Global 3D relief, modern imagery, four relative sea-level and shelf-change fields, Etna detail | Default bootstrap from public archives |
| Evidence | The public catalog command creates 79 English records. The [bibliographic index](docs/evidence.tsv) lists the full local catalog. Some full series and detailed georeferencing require separately obtained inputs. |
| Research library | Copy [sources.tsv](docs/sources.tsv) and [field.tsv](docs/field.tsv) as above. Entries describe the extended atlas. Check the installed landscapes to see which optional surfaces are available. |
| Greenland ice, Ravenna buried surfaces, Mobile Bay scenarios | Optional, reproducible separately from cited public archives. See [Greenland](docs/greenland.md) and [historical surfaces](docs/terrain-history.md). |
| Interpreted regional coastlines, including two Tyre readings | The renderer and conversion code are included. Digitisations and the older web project are external. Do not assume figure redistribution rights. See [regional inputs](docs/geometry.md). |
| Other languages | English is the initial language. An optional external matching translation pack enables a language switch in Settings. No translated files or user preferences are tracked. |

The viewer discovers optional files at startup. It hides unavailable guided views. Reopen the program after adding a data pack. Keep the executable and its `Data` directory together when moving the application.

## Using the globe

Each launch fills the monitor under the pointer, including the taskbar area. **F11** or the upper-right full-screen button switches to a resizable window and back. To move to another display, switch to a window, move it and press F11. The rightmost full-screen controls also minimize or close the application. **Alt+F4** closes the window. **Esc** retains its in-app actions.

- **Drag** to turn the Earth. Use the wheel to zoom. **Right-drag** or **Shift-drag** to orbit and tilt. The right rail provides globe, eastern Mediterranean, zoom, tilt and north-up controls. **Home** restores the initial view.
- **Explore** opens terrain views and searchable records. The date filter uses individual measurement windows when available. **Sources** opens the research register. The question mark opens the map key. Scroll over a panel to read more.
- **Click terrain** to sample the visible surface. The profile gives the section direction, length and sampled range. It also identifies nearby records covering the chosen date. Distance is to a study anchor and does not establish spatial coverage. A site record can also open its own profile.
- **1–4** change rendering materials. The Evidence view distinguishes a sample from a study-area marker, dims records of other dates and hatches interpreted surfaces. Crowded markers are thinned on screen. The record index retains every entry.
- **Sample sites only** removes modelled geometry and generalised markers across all materials. A located sample can still require interpretation. **M** compares with the reference, including the matched study control where appropriate. The reference sits outside the timeline.
- **Space** plays, pauses or resumes. Select the rate to cycle through 1, 10, 50, 100 or 250 years per second. At 500 CE playback stops. Play again to restart at 1000 BCE. Drag the time slider or use **Left** and **Right** to step. Select the year number, type a positive integer, select BCE or CE and press Enter. B and C also set the era while editing. The 1,500 positions skip year zero.
- **H** hides the controls. **Esc** exits an edit or closes a panel. Settings offers true vertical scale as well as exaggeration. The displayed heights and sections always use unexaggerated metres.

## Scientific scope

One year is the cursor step. The global model has four 500-year snapshots, with 1950 CE as its BP reference. Greenland uses a separate model endpoint at 2000 CE. The time control selects the closest available model step without interpolating between dates. Local interpretive maps and buried ground estimates appear at labelled snapshots. Fast playback can skip a single-year display anchor. Use the guided view or the record's date button for those comparisons.

A modern forest, settlement, volcanic cone, dam or field in the imagery does not establish its existence in antiquity. In regions with no applicable reconstruction, the globe retains modern relief. Digital surface models can include trees and buildings. An absence of dated evidence leaves the ancient surface unknown. A lake reading, marine indicator or sediment core cannot by itself reconstruct a basin. The program does not simulate political or social history.

Consult the [research register](docs/research-register.md), [catalog methods and licensing](docs/catalog.md), [imagery credits](docs/imagery.md) and [geometry notes](docs/geometry.md). Each dataset keeps its own terms. The repository does not grant reuse rights to third-party studies or images.

## Verification

Run from PowerShell after preparing data.

```powershell
$check = Start-Process -FilePath "..\TerraDesktop\Terra Antiqua.exe" -ArgumentList "--verify" -WindowStyle Hidden -Wait -PassThru
$check.ExitCode
Get-Content ..\TerraDesktop\verification.txt
```

The harness builds a real desktop swap chain, sends input to the window, renders through the same shader pipeline and captures PNGs next to the executable. It checks calendar boundaries, entry errors, play and pause, picking, alignment and installed regional datasets. It compares full-resolution depth buffers bit for bit after each material change. Additional checks run when optional terrain, records and translations are installed. Exit code zero indicates all applicable checks passed. The checks validate implementation behaviour and do not certify the science of a model.
