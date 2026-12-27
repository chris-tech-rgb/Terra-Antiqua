# Worldwide directory and geometry inventory

Run this against a single complete edition of the local directory, river network and water masks. The command never contacts a data provider or starts the desktop app. Use Python 3.11 or newer with the geospatial packages already used by the waterway tools.

```powershell
python -m pip install numpy scipy "shapely>=2" pyogrio rasterio requests
python -B tools/coverage_inventory.py --data ../Data --pack ../Review/Combined --out ../Review/Inventory
```

Use a separate output directory. For an installed edition, prepare a new local review copy of the underlying engineering data including names, hydro notes, TAL1 margins and waterway edits. Overlay the matching edition tables and TAO1 index on that copy. Point `--pack` at this combined folder. Neither half alone is sufficient. Leave the original installed data untouched. Keep the files unchanged during the scan. A changed input hash, malformed index, inconsistent crosswalk length or duplicate directory ID requires a new run. The tool replaces its own reports in the output directory. Read the results only after a successful exit.

## What is counted

- `features.tsv` has one row per stable directory key, including unnamed records. It reports category, source table, coordinate, spatial part counts, former label count, current and dated channel counts, linked keys, testimony and works, dated surface windows, label candidate path and issue codes. Tables and crosswalks use UTF-8 with a header and tab separators. Lists within cells use vertical bars.
- `labels.tsv` zips the former `names.tsv` rows with `objects-labels.tsv` by position, then checks the resolved category. The directory may contain many more objects. Multiple editorial positions can belong to one key. Priorities from these rows do not establish actual display.
- `channels.tsv` pairs the headerless `river-network.tsv` with `river-ids.tsv`. Row numbers start at one. Each ordered line rounded to microdegrees consumes one matching TAO1 line with the same ID. An edited vertex, inserted point or reversal can cause both `no_exact_pick_line` and `extra_pick_line`. These identify a possible edition mismatch, not proof of a visible gap. A valid current ID can still drive live route placement. A river or fall with `no_routed_axis` may be a point feature or a deliberately excluded course.
- `unresolved-links.tsv` records unknown related keys, source references and dated surface targets. `summary.json` contains input SHA-256 hashes, distinct-object and row-level counts and a named versus unnamed breakdown. `report.md` is a short review summary.
- `lake-anchors.tsv` records two global water tests at each original lake coordinate. `lake-suggestions.tsv` contains optional alternate **label positions only**. No source coordinate, lake geometry or historical interpretation changes.

The inventory follows the load order and key conventions of `src/gazetteer.h`. A blank English name or a title beginning with `Unnamed ` receives the same flag as in the label code. Associations include article links, related features, port and change targets and inline cross-references. The dated channel count uses the sole related river where the change identifies exactly one. Ambiguous phases stay with the change record. Stage entries use `from/to/level` or `from/to/exposed` from the supplied tables. They describe available records across the whole timeline.

## Candidate paths and limits

`candidate_path` records a structural route to a label, subject to runtime checks. Physical points and polygons can provide fixed or viewport candidates. Routed rivers use the active drainage geometry. Lakes require an inland water hit, and dated water features may offer candidates only at particular stages. Evidence, hydraulic works and harbour symbols have separate year or visibility controls. `directory_only` means that this scan found no ordinary standalone label path. Related records may still be accessible through search, links or a dated event.

All `placement` entries are `unknown`. The audit does not project the globe, choose an observation year, page local studies or run the collision solver. Check actual output under the desired camera, layer settings, date, language, interface panels and label priority. Even a wet static point can be filtered or obscured, and a dry anchor can have another usable viewport candidate.

## Inland water probes

The coarse test samples the signed 40 cells per degree global distance field. The marine weight uses the edited ocean and lake classes with wrapped Chebyshev distances as in [the lake audit](lake-audit.md). The near test models the centre of a fully loaded lake-margin page at camera distances up to 110 km. It mixes the 240 cells per degree TAL1 field into the coarse field with the CPU shoreline and marine gates in `src/margins.h`. At 245 km and above the coarse field acts alone. Signed fields are grid encodings, not metres or depths. Negative sign and a marine weight below one half are required for an inland hit.

`both_wet`, `coarse_only`, `near_only` and `neither_wet` refer to those two tests at the recorded anchor. `dated_override` and `unverified_point` separate dated surfaces and records without a valid indexed polygon from the static comparison. Local studies, shore changes, clipping and the active year can override the global result. A failed probe cannot demonstrate that the lake is missing from the simulation or that its ancient position is known.

## Alternative label positions

The five columns are `id`, `lon`, `lat`, `coarse` and `near`. Coordinates are decimal degrees and the final two columns are binary acceptance flags. The search tests a 13 by 13 interior grid over each valid matching polygon, respects holes and keeps the original polygon component where identifiable. It rejects components spanning over 180 degrees, dated overrides, marine points, raw fine samples outside water and marginal near values. If either original probe passed, both new probes must pass. Otherwise a near-only candidate is permitted. The ranking favours support at both resolutions and interior water, with a distance penalty. `suggestion_km` in the anchor table is an approximate local displacement.

This finite search can miss narrow water. It cannot prove hydrological identity in a coarse cell shared by several lakes. Retain a valid original position, verify alternate points against the active surface before drawing, and discard any candidate outside the view or with a conflicting current stage. An absent suggestion is an unresolved placement opportunity. See also [junction repairs](junction-repairs.md) and [waterways](waterways.md).
