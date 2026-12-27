# Desktop interaction and evidence checks

## Flow and section checks

With the matching network, seasonal support and local records installed, run the hidden executable with --verify-flow and a fresh TERRA_TEST_OUTPUT folder. Review the Flow directory. The replay selects a lake, a western contact and an Ohio confluence, checks a dated Caspian connection and changes the lower Yellow River period. It compares A and B on both sides of an era and checks for missing depths, earlier exposure, fixed scale, localization, camera movement and static reading state. It also exports the map with contact highlights or section endpoints. Continue to run the map, directory, motion and export replays. Updated inputs can change the expected contacts. Check their provenance before changing an assertion.

## Compare two builds

Keep the same hardware, power settings, display dimensions, DPI and input data. Run sequentially. Use a separate new output folder for each run. Build both executables with the [same replay harness](../src/motion_test.h). For the initial comparison, the control was commit `961f58a` with the motion harness, timing hooks and dispatch entry added. It retained the previous production terrain shaders. The new build also displays seasonal ice by default where available. Seasonal colouring has no effect on the geometry.

```powershell
$env:TERRA_TEST_DATA = (Resolve-Path '../TerraDesktop/Data').Path
$env:TERRA_TEST_OUTPUT = Join-Path (Get-Location) 'Results/Current'
$run = Start-Process -FilePath '../TerraDesktop/Terra Antiqua.exe' -ArgumentList '--verify-motion' -WindowStyle Hidden -Wait -PassThru
if ($run.ExitCode) { throw 'Motion replay failed' }
python tools/motion_report.py Results/Previous/Motion Results/Current/Motion
```

The replay warms each pose for five frames before timing individual pointer or wheel actions. Input handling, region paging, river work, submission, overlay and `Present(1,0)` are timed separately. Hardware timestamps measure the 3D pass, excluding the overlay. They overlap CPU work. A disjoint GPU counter is marked unavailable. The window is hidden. These durations do not measure the physical monitor, operating system input queue or pointer-to-photon latency. Test a visible session separately, particularly on battery power and high refresh displays.

The ten paths contain 624 samples. They exercise a tilted Caspian distributary with names off and on, the water theme, the globe, two whole zoom trips, a high-resolution survey boundary, a relief tile boundary, a dated delta and the dateline. At each stop two full depth buffers must agree, camera coordinates and distance must stay fixed and a centre pick must hit. The report checks corresponding poses, counts label changes and prints median, P95, maximum and the count over 50 ms. Preserve every long frame and its component timings. Never infer faster map motion from a lower label count.

## What changed

- The shared mesh reuses adjacent vertices in eight-by-eight blocks with the original diagonal and winding. Grid sizes, camera limits and full resolution are unchanged.
- Nearby surveys reuse the overlap and a displaced strip. A halo accounts for shoreline and coverage filters. Medium relief pages use a bounded spare and speculative loading on the thread-safe device. A mismatched request cannot become the displayed page. Both texture and CPU picking data change together. Cold crossings can still wait for storage or computation.
- River reaches are spatially indexed. Wide pages accumulate maximum coverage over the same tapered cross sections on the GPU. Local replacement, dated bed levels, close confluence fairing and a CPU fallback stay available. Fixed point and GPU rounding can produce small subpixel coverage differences. The broadest return page also matches the current set of dated phases.
- The directory caches static membership and geometric blocks. The projection of independent river samples can run in parallel. Their display order, collision decisions and hit targets stay on the UI thread. No projected anchor survives a change of view.
- PNG export is demand-driven and runs outside ordinary frame timing. It renders the map and selected overlays without interface panels or desktop capture. A separate Direct2D key and source column is appended. The modal save interval is excluded from playback. A new file is required even after the dialog returns.

## Acceptance beyond speed

Use `--verify`, `--verify-directory`, `--verify-maps`, `--verify-settings`, `--verify-export`, `--verify-rivers`, `--verify-lakes`, `--verify-harbours`, `--verify-history` and `--verify-zoom` with the complete local edition. The directory, export and regional checks require optional evidence packs. For every research update:

1. Recheck the volume and phase of channels against source-supported windows. Keep the [Dutch two-date comparison](source-comparison.md) and [Caspian limits](caspian.md) visible. A contact count alone cannot establish that an old river followed that route.
2. Compare the [actual water field](screen-coverage.md) at matched coordinates, angles and years. Recheck close junctions visually. Check inferred-water colour and identify which source underlies it. In the coverage probe, add flag 16 for March or 32 for the open map key. Combine flags by addition.
3. Inspect the [climate footprints](climate.md) and [seasonal inputs](sea-ice.md). Check Chukchi views on either side of 180°, Antarctic temperatures versus rain, both hemispheres in both months and inland water under ice colours. Reader history and map selection must survive a month switch during playback.
4. Inspect all 18 open keys and ordinary, adjusted and translated exports. Check the title, active units and ranges, visible samples, missing data, model dates, active name layers and sources. Test ordinary save, cancel and an existing name. The automated export harness exercises encoding, decoding and error handling without interacting with an operating system dialog.
5. Log missing evidence, visual defects and performance spikes separately. A matched research source is not a measurement of another application's speed.

## Initial installation comparison

This is one matched run on a GeForce RTX 5050 Laptop GPU with hardware Direct3D 11, 1920 × 1080 and 96 DPI. Each side used the same paths, terminal poses and ground surveys. The older build used HarbourAtlas2. The installed candidate used SeasonalAtlas1. All 624 pairs had equal label counts. The number of frames longer than 50 ms fell from 34 to 4. The median stayed close to the presentation interval. These results measure a reduction in stalls, without predicting performance on other hardware.

All times are milliseconds. The columns after the long-frame count give component means, with GPU work overlapping CPU submission and presentation.

path | run | p50 | p95 | max | over 50 | input | paging | rivers | UI | present | GPU
--- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | ---
shelf | before | 16.7 | 16.7 | 39.7 | 0 | 0.00 | 0.01 | 0.95 | 1.81 | 13.87 | 15.47
shelf | after | 16.7 | 16.8 | 20.1 | 0 | 0.00 | 0.01 | 0.45 | 1.81 | 14.36 | 15.87
shelf-names | before | 16.6 | 16.8 | 42.3 | 0 | 0.00 | 0.01 | 0.79 | 12.83 | 2.61 | 15.23
shelf-names | after | 16.7 | 16.7 | 21.1 | 0 | 0.00 | 0.01 | 0.44 | 3.12 | 13.06 | 15.72
water | before | 16.6 | 16.8 | 49.4 | 0 | 0.00 | 0.01 | 0.85 | 14.14 | 1.42 | 14.63
water | after | 16.7 | 16.8 | 27.5 | 0 | 0.00 | 0.01 | 0.54 | 3.23 | 12.84 | 15.68
globe | before | 16.7 | 16.7 | 16.8 | 0 | 0.00 | 0.01 | 0.00 | 3.90 | 12.72 | 14.10
globe | after | 16.7 | 16.8 | 16.9 | 0 | 0.00 | 0.01 | 0.00 | 3.23 | 13.39 | 15.36
wheel | before | 16.7 | 500.3 | 1986.9 | 10 | 0.00 | 5.49 | 88.49 | 1.47 | 6.60 | 13.75
wheel | after | 16.7 | 16.8 | 81.5 | 1 | 0.00 | 0.02 | 2.56 | 1.59 | 12.92 | 15.72
wheel-names | before | 16.6 | 387.5 | 2000.3 | 13 | 0.00 | 5.42 | 61.90 | 22.04 | 1.58 | 24.27
wheel-names | after | 16.7 | 19.9 | 26.0 | 0 | 0.00 | 0.02 | 1.23 | 5.02 | 10.37 | 14.78
survey | before | 16.7 | 16.8 | 586.5 | 2 | 0.00 | 18.86 | 0.40 | 1.63 | 13.56 | 15.20
survey | after | 16.7 | 16.8 | 102.2 | 1 | 0.00 | 2.14 | 0.02 | 1.67 | 13.83 | 15.66
terrain | before | 16.7 | 90.6 | 158.4 | 5 | 0.00 | 4.46 | 4.60 | 8.72 | 5.80 | 14.68
terrain | after | 16.7 | 16.9 | 90.0 | 1 | 0.00 | 2.14 | 0.05 | 3.32 | 12.32 | 15.25
delta | before | 16.7 | 16.8 | 75.8 | 2 | 0.00 | 0.01 | 2.15 | 1.81 | 12.94 | 14.90
delta | after | 16.7 | 16.9 | 64.8 | 1 | 0.00 | 0.01 | 1.65 | 1.93 | 13.31 | 15.60
dateline | before | 16.7 | 16.7 | 82.3 | 2 | 0.00 | 0.85 | 1.41 | 6.33 | 9.41 | 14.57
dateline | after | 16.7 | 16.7 | 16.8 | 0 | 0.00 | 0.05 | 0.02 | 2.61 | 13.95 | 15.74

The remaining long frames occurred once each during the zoom cycle, a survey crossing, a relief crossing and a dated delta pan. Cold loads still warrant separate traces. The repeat depth and pick checks test stability once motion stops. They do not prove the accuracy of the underlying river position.
