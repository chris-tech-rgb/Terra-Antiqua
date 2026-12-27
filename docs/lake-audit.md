# Inland shore regression audit

The former terrain shader could ease high inland terrain toward relative sea level at the edge of a lake. The problem is visible in the equations whenever an inland shoreline has a small signed distance but the nearest water class does not select an inland datum. [lake_audit.py](../tools/lake_audit.py) measures this risk across the global input grid. It also builds an independent reference for the marine influence field.

## Running the audit

Use 64-bit Python 3.11 or later. Allow several GB of RAM. The script reads files locally, applies sparse replacements in memory, and writes only `lake-audit.md` and `lake-probes.csv` to the selected directory. Subsequent runs replace those two reports. Use a separate report directory for each version you want to keep.

```powershell
python -m pip install numpy scipy
python -B tools/lake_audit.py --data "../Terra Antiqua Desktop/Data" --report "../Terra Workspace/Engineering/Lake review"
```

By default the script uses `Data/engineering`. Select another matching overlay with `--engineering PATH`. The Markdown report counts the replacements actually loaded. Without an overlay, the audit describes the underlying release. Keep the base data and overlay together when comparing results. Run [terrain_audit.py](terrain-audit.md) separately to check inventory, source consistency and an existing zoom capture set.

To compare a renderer export, pass `--weight FILE`. Use the original unfiltered marine bytes before GPU sampling, one unsigned byte per cell, 14,400 columns and 7,200 rows in north-to-south, west-to-east order. The script requires an exact match on all 103,680,000 entries. A malformed input, failed control or mismatched export stops the run with a nonzero exit code. Without an export the after-check is a prediction of the rule alone. The report includes the reference SHA-256 digest.

## Measurement

1. Load global heights, [water classes and signed shore distance](waterways.md), relative sea levels and packed shelf transitions. The 0.025-degree global grids share cell centres. Read matching little-endian `.edit` index and value pairs before computing either rule. Index order, bounds, value ranges and global shore signs are checked.
2. Recreate the old class-6 extension. Class 2 and its eight adjacent **class-0** neighbours used the inland datum. Adjacent river and excluded-water classes remained unprotected. The extension stopped at the longitude seam. The measured shore distance can also reflect a small body of water that the coarser class grid missed.
3. Select old unprotected dry centres whose unsaturated shore distance is below four grid cells and where no mapped ocean occurs within five grid cells. Separate locations within two chessboard steps of a class-2 centre from the remaining inland candidates. The latter can include small lakes, mask gaps and narrow marine inlets. A flag does not establish a water body's identity.
4. Evaluate the global shelf gate at 3000, 2500, 2000 and 1500 BP. As in the legacy shader, interpolate relative sea level and decoded shelf signs bilinearly. Compute the 1.5-cell terrain adjustment with the old smoothstep interval from -0.06 to 1.5. Negative adjusted shore distance selects the marine level. Signed lowering is original height minus this result. Positive values indicate downward displacement. Counts greater than 10 or 100 m are diagnostic thresholds. They describe grid centres, not measured cliffs or separate lakes.
5. At 2000 BP, also examine horizontal and vertical shared edges between unprotected dry centres and dry centres protected by the old extension. Both have to be isolated from the sea. At each midpoint hold the continuous ground, shore, sea-level and shelf inputs fixed. Evaluate the two limiting outputs of the old nearest-class branch. Their absolute difference isolates the discontinuity introduced by that branch. Edge and centre counts have different denominators and cannot be added.

## Regression controls

The reference uses independent chessboard distance transforms for classes 1 and 2, with longitude wrap and no wrap over the poles. Distances of six cells or more are equivalent. Direct 11 by 11 neighbourhood searches check a fixed set of 8,376 positions including the antimeridian and pole rows.

For a nearer ocean, the marine weight byte is 255 at distances zero through three, 170 at four, 85 at five and zero beyond. A closer lake sets it to zero. Ties halve the byte, with half units rounded up. Inland exclusion applies to all dry classes. Both endpoints of each isolated boundary must have zero weight, so linear interpolation also gives zero there. The report checks open sea, inland lakes, the coastal transition and ties separately. The flagged dry centres with zero weight receive no marine easing under this rule.

## Interpreting the probes

The CSV selects the largest absolute predicted difference within each listed search window at 2000 BP. The coordinates are cell centres. The windows provide repeatable examples across regions and never affect the rule. An optional 30 arc-second ETOPO value comes from the aligned middle posting after applying its tile edits. The two ETOPO resolutions share source material, so this comparison supplies context only.

These estimates use the global calculation with no paged high-resolution relief, polar refinement, regional mask, dated basin, local ice correction or history layer. They do not describe a measured water surface or a screenshot. Mesh sampling, camera distance, texture precision and regional branches affect what appears on screen. After a renderer change, revisit the probe coordinates and mixed lake-ocean areas with cross-sections and native zoom captures. Inspect the ocean-facing side as well as the inland side. Passing these checks cannot establish that every inland shoreline is correct.
