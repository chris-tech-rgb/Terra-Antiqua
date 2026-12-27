# Inspecting river, lake and label coverage

A valid database key cannot establish that two water surfaces meet on screen. Use three separate checks for every local data edition. Keep each output directory distinct. Do not put the private edition, identifiers from local research or screenshots in the repository.

## 1. Inventory and chronology

Run the [directory inventory](coverage-inventory.md) and [source assembly checks](assembly.md) on the same release inputs. Then run the stage audit. The latter produces one row for every selectable year, including the transition from 1 BCE to 1 CE, and checks each supplied model window. Inspect the review file even when the process succeeds. A known port date, for example, does not describe the surrounding terrain before excavation.

```powershell
python tools/phase_audit.py ../Stage ../Review/Phases
```

Keep unknown, possible, modelled, exposure and reference states distinct. Missing input must never be read as a dated observation of dry land. Inspect both sides of stage boundaries, especially where an inland surface meets an analogue river line.

## 2. Render the candidate paths

Use the repair tables from the [junction](junction-repairs.md), [coastal](outlet-repairs.md) and [lake](lake-outlet-repairs.md) procedures. Preserve their file names. Test both editions with the same diagnostic-capable build and camera files, or instrument an older renderer with the same separate diagnostic pass. Use the initial displayed colours as controls for instrumentation.

```powershell
$env:TERRA_TEST_OUTPUT = (Join-Path (Get-Location) "../Review/First")
$axes = @("../Analysis/junction-links.tsv", "../Analysis/outlet-repairs.tsv", "../Analysis/mid-links.tsv", "../Analysis/lake-outlet-repairs.tsv")
python tools/footprint_checks.py "$env:TERRA_TEST_OUTPUT/Coverage/views.tsv" @axes --year -300
$env:TERRA_TEST_RESEARCH = (Resolve-Path ../Stage).Path
Start-Process -FilePath "../Build/Terra Antiqua.exe" -ArgumentList "--verify-coverage" -Wait -WindowStyle Hidden
```

The build must have the required Data folder or a matching **TERRA_TEST_DATA** path. Repeat with another output folder and another stage. For the installed edition, clear both data overrides and **TERRA_TEST_EDITS**. Compare the screen masks with the same axis tables.

```powershell
python tools/footprint_checks.py ../Review/contacts.tsv @axes --year -300 --check ../Review/First/Coverage ../Review/Second/Coverage
```

The plain text input has one whitespace-separated row per view, without a header. Fields are a unique lowercase ASCII key using letters, digits, hyphens or underscores, longitude, latitude, camera distance in metres, tilt, heading, signed year, material index 0 through 17 and flags. Use zero tilt and heading for the path test. For visual checks the flags are additive. Use 1 for Chinese, 2 for all names, 4 for lake names only and 8 to skip the diagnostic render.

```text
lop-earlier 90.55 40.25 250000 0 0 -203 0 2
lop-later 90.55 40.25 250000 0 0 -202 0 2
```

Each view saves a regular screenshot, the list of eligible and drawn IDs, a probe record and normally a second render before the user interface. Red measures the channel contribution, green the receiving surface and blue the water union. A strict pass requires connected water pixels inside a width-dependent corridor. The path uses eight neighbours at a blue threshold of 100 on an 8-bit channel. An upstream sample requires red of at least 70. The receiver requires green of at least 100 for outlets and blue of at least 100 otherwise. These are image tests. They cannot date a river or prove its direction.

- **outside-tube** means a connection elsewhere in the frame could be a bend or another channel. Review it manually.
- **upstream-unresolved** or **receiver-unresolved** means the required sample is missing. A lake or sea can cover the tip of a visible channel. Use `tools/upstream_views.py` with the original network, audit directory, output table and affected case IDs to retest a longer reach. Retain the first result.
- **gap** is a failure to find a continuous component. Check source topology, the actual receiving body, the current stage and masking before changing the network. Preserve natural breaks and unsupported courses.
- **not-tested** means an image is missing. Never count it as a pass.

## 3. Read the actual pictures

Review registered views in both natural and water styles, including an oblique view, a pan across a data boundary and the two sides of each relevant date change. Inspect the outer banks at confluences and the approach to the receiving basin. Check a crowded frame with names enabled, a single category and all names off. Confirm that a label opens the intended entry without changing the year. The native checks `--verify-harbours`, `--verify-history`, `--verify-rivers` and `--verify-directory` complement these controlled views.

### Local comparison of HydroAtlas1 and HarbourAtlas1

| Selected contacts at 300 BCE | Tested | Strict path before | Strict path after |
| --- | ---: | ---: | ---: |
| Tributary junctions | 46 | 34 | 46 |
| Intermediate reaches | 49 | 13 | 47 |
| Marine outlets | 85 | 1 | 74 |
| Inland lake outlets and inlets | 37 | 1 | 35 |
| Total | 217 | 49 | 202 |

These were targeted additions, not a survey of every visible course in every year. Of the remaining 15 cases, the San Juan, San Joaquin and one Bell test had a connection outside the corridor. Twelve lacked an upstream sample. All twelve showed a path in the wider follow-up, compared with eleven previously. Keep the fifteen original exceptions open. For the separate unresolved Caspian courses, see [the regional review](caspian.md). Read the [water guide](reading-the-water.md) before using any interval as historical evidence.

## Independent checks for missed connections

Run the endpoint scanner on the headerless network and ID tables, before and after any revision. It compares every endpoint with the interiors and endpoints of other reaches and records unmatched ends by stable ID. The raster scanner checks every available diagnostic frame separately. Its default radius of eight pixels collects nearby disconnected component pairs where at least one edge has a channel contribution. The output includes the number of river pixels on each side and exact screen coordinates. Retain the small islands and marginal pixels for inspection. A repeated pair may be the same site seen at another scale. The tool cannot detect a break if a different route connects both sides elsewhere in the image.

```powershell
python tools/network_continuity.py --before ../First --after ../Second --output ../Review/Ends
python tools/screen_fragments.py ../Review/Second/Coverage ../Review/Second/fragments.tsv
```

An unmatched tip may be a headwater, distributary, terminal lake, intermittent channel or an unmodelled reach. Do not join unmatched tips automatically. On the final local HarbourAtlas2 run, 29,738 of 33,152 reference ends touch another reach exactly. Of the remaining 3,414, 864 have a neighbour within a kilometre without an apparent width overlap. The original HydroAtlas1 figures were 29,149 of 32,710, with 3,561 unmatched and 884 such neighbours. Eighteen non-simple polylines occur in both editions. These figures exclude dynamic shoreline and period-specific replacements. See [the extended confluence audit](junction-repairs.md#rechecking-the-unresolved-approaches).
