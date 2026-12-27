# Repeatable terrain audit

[terrain_audit.py](../tools/terrain_audit.py) reads the installed grids, the matching engineering overlays and existing output from `--verify-zoom`. It runs offline without launching the application. It writes Markdown to standard output or creates one new report with exclusive file access. Input files remain unchanged.

## Run

Use 64-bit Python 3.11 or later. Keep the input directories stable during the scan and wait for the capture run to finish. The current executable writes zoom captures to a separate **Zoom** directory. Earlier builds could overwrite images with the same name during a normal verification run. Keep each round in its own folder. From the source checkout, inspect a staging directory with these commands.

```powershell
python -m pip install "numpy>=1.24" "pillow>=10"
python -B tools/terrain_audit.py --data "../TerraDesktop/Data" --engineering "../TerraCache/Stage" --screens "../TerraDesktop/Zoom" --report "../terrain-audit-01.md"
```

For a complete installation, the default correction path is `Data/engineering`. The following example compares the installed inputs with the previous staging report. Use a new filename each time.

```powershell
python -B tools/terrain_audit.py --data "../TerraDesktop/Data" --screens "../TerraDesktop/Zoom" --baseline "../terrain-audit-01.md" --report "../terrain-audit-02.md"
```

The exit code is 0 when there are no detected errors, including runs with review warnings. Audit errors return 1. Invalid command arguments return 2. Omitting `--screens` runs the data checks and records a warning. This profile targets the full desktop distribution. Smaller builds may legitimately lack optional tiles and catalogs. The report lists up to 20 findings per category and counts any additional findings.

## Reading the report

- **Source grids.** Check byte counts, data types, numeric limits, biome codes, coverage bits and reference water bytes. The known survey and lake-bed sentinels have separate rules. Each 15 or 30 arc-second relief tile is compared with the global grid at 3,600 regularly spaced locations. A median absolute difference above 150 m prompts review for bad units or alignment. Missing optional areas and a basin inventory below the reference count of 227 produce warnings. Genuine ocean-only tiles can be absent.
- **Patches.** Scan the active root and its `basin`, `relief` and `waterways` directories. Sibling studies, caches and backup trees are ignored. Each eight-byte pair contains a little-endian unsigned cell index and a 32-bit replacement word. Signed targets require sign extension. Check strict index order, spatial bounds, source length, legal replacement range and meaningful changes. Scope codes 1 through 4 denote fill, cut, mine and dam. An RGBA correction may change the binary low water byte and the high wetland-intensity byte. Both middle interpretation bytes must match the source. Compare full shoreline signs and water classes before and after overlays in memory. A corrected zero distance warrants review.
- **Geographic references.** Validate coordinates, type and rank ranges, line structure, note dates and source URL fields. Check all ten name groups and all three river priorities. Optional study inputs are checked when present. The candidate delta screen has seven geographic controls and a reference count of 164,317 flagged cells. This check cannot establish channel positions in antiquity or verify the contents of external links.
- **Fingerprints.** Separate SHA-256 digests cover the audited source inventory and the active correction inventory. Each combines relative filenames with the digest of the corresponding bytes in scan order. Paths to the installation can change. Missing files, optional study manifests or updated data can change a digest. Compare reports produced with the same script version and inventory profile. A mismatch is a warning until investigated. A matching digest only identifies the same local inputs. Original per-cell values and build identities are absent from the sparse patch format, so the checks cannot prove parentage. Retain a trusted report alongside each reviewed release.

## Image checks

The camera list matches [verifyZoom](../src/verify.h). When adding a new pose, update `VIEWS` and `RANGES` together. The audit maps each row by longitude, latitude, distance and tilt. It recomputes weighted luma, population standard deviation and near-white counts on the middle 60 percent of each dimension. Every colour channel must exceed 223 for a pixel to count as white. Missing images, mismatched counts, a luma discrepancy above 0.002, standard deviation below 0.2 or at least 90 percent near-white coverage trigger errors. A deviation below 2, over 5 percent white overall or a 24 by 24 pixel block at least 95 percent white prompts review. Snowfields can legitimately trip the brightness rule.

For neighbouring nadir frames within a distance ratio of 1.15, the audit crops both to an approximately common field of view using the distance ratio. It resamples to 384 by 216 pixels and measures absolute RGB differences averaged over channels. Review thresholds on the 0-255 scale are a mean over 10, a 95th percentile over 35 or a maximum 24-pixel block mean over 60. The tests are heuristics. Perspective, relief and label changes can shift pixels even during a continuous transition. Inspect flagged pairs at native resolution and check the centre and screen margins manually.

This audit samples a fixed camera path. It cannot rule out artifacts at untested positions, dates, tilts or zoom levels. The TSV contains neither a capture timestamp nor an input digest. Keep each capture set with its matching data report to avoid comparing unrelated builds.
