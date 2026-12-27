# Inland river junctions and interrupted reaches

A line ending near another line is only a candidate. Headwaters, lake edges and tidal reaches often have legitimate open ends. This offline check targets the reference river network. A modern confluence cannot identify its location in antiquity. The additions carry no new bank, depth, discharge, date or flow direction.

## Inputs and staging

Use Python 3.11 or newer with NumPy, SciPy, Shapely 2.1 or newer, Rasterio and Pyogrio. Install the inputs in a local working area.

- Start with an edition containing headerless `river-network.tsv` and a row-aligned `river-ids.tsv` with one header line. Its first reaches must match the screened [reference axes](river-axes.md) in the data directory. The tool reads the installed water mask, `engineering/lake-margins.bin` and `engineering/floodplains.u8`.
- Use the original [waterways archives](waterways.md), including [Natural Earth 1:10m](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/), HydroLAKES, GeoDAR and Global Dam Watch. Supply the [canal inventory](canal-inventory.md) separately. No network access is needed during processing.
- Put `GRWL_summaryStats_V01.02.zip` and `GRWL_mask_V01.01.zip` side by side. The [GRWL distribution](https://zenodo.org/records/18624542) provides the archives under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Credit Allen and Pavelsky (2018), [Global Extent of Rivers and Streams](https://doi.org/10.1126/science.aat0636). The program uses reach directions, cluster matches and connected river pixels to select repairs. GRWL masks are intermediate Landsat products. The mask and the summary reach layer are related evidence.
- Choose a new output directory outside both data and edition directories. The second pass reads the first pass in that directory. The script never updates the edition manifest.

```powershell
$paths = @(
  '--data', 'D:\Example\Data',
  '--edition', 'D:\Example\Data\editions\HydroAtlas1',
  '--water', 'D:\Example\Water',
  '--canals', 'D:\Example\Screening\canals.tsv',
  '--grwl', 'D:\Example\GRWL',
  '--out', 'D:\Example\Junction review'
)
python -B tools/junction_repairs.py @paths
python -B tools/junction_repairs.py @paths --mid-reaches
```

## Junction check

1. Index all edition vertices and segments. A primary reach end qualifies for inspection if no other record shares that vertex. Closed source rings are omitted. Search for another reach within 2 km, using local metric projections. Remote ends remain in the audit. Antimeridian-spanning searches are not attempted.
2. Require an original Natural Earth river terminal of the same name at the candidate. Check the source and edition distances agree within 70 m or 45% of the gap, whichever is greater. Reject cuts, incompatible receiving reaches, nearby canals, mapped lakes and impoundments, wet margins, flagged deltas, backtracking ends, ambiguous hosts, crossing arms and loops.
3. For three-arm matches, cluster ordinary GRWL river terminals within 85 m and require three usable arms. Compare bearings along the first 2.4 km of each arm. Require one match within 1.8 km with consistent cyclic order, minimum separation 26 degrees, mean bearing error at most 21 degrees and maximum error at most 36 degrees. Reject competing votes. Cap the gap at 1.25 km. These tests concern the topology of a regional confluence. They cannot establish the path of a tributary within the junction.
4. A second test samples a candidate every 20 m or closer and probes up to 900 m along each arm. One eight-connected component of GRWL river pixels (255) must come within 55 m of at least 95% of the gap samples and within 125 m of at least 67% of each arm. A narrower exception applies to contacts already inside the two drawing half-widths, with at least 94% gap support, 67% receiving-arm support, 32% approaching-arm support and a maximum 380 m gap. Explicit mask conflicts with other water classes veto a link. Short uncut source seams below 12 m can qualify on aligned geometry alone. End-to-end links also require matching feature identities and compatible headings.
5. Keep existing rows in order. Insert the receiving vertex where needed so that the renderer can lock a shared point during smoothing. Append a schematic connector to that point. Its negative width values distinguish render scales from observations. Reopen both files and verify the actual shared vertices. A union of records sharing vertices measures connectivity separately from screen width.

## Mid-reach pass

For both unshared ends on the same source feature, repeat the original upstream screening in `inland_links.py`. Preserve exclusions for mapped natural water, retained or controlled lakes, canals and undated reservoir centerlines. Reject shifted ends, mismatched IDs or names, branch ambiguity, crossings and unresolved source assignments.

- Restore short arcs traced along a single continuous Natural Earth `River` feature where clipping left gaps up to 70 m. In a partly clipped arc below 800 m, require a screened modern dam as well.
- Larger impoundments may have different recorded outlines in two inventories. A `Lake Centerline` can serve as an optional continuity proxy only inside a screened removal, between two parts of one river feature with the same ID. The earlier test must have passed its water, age and removal filters but failed the single-dam coverage check. Require at least 95% of the path inside one Natural Earth reservoir, with at least 2% of the path inside that same reservoir and a qualifying dated GDW impoundment simultaneously. All intersected regular dam footprints must have eligible dates. Keep the rendered path clear of retained lake margins. The width scale interpolates between adjacent ends. A reservoir axis can differ appreciably from the inundated valley. This pass cannot recover its original course.

## Files

- `river-network.tsv` and `river-ids.tsv` in the output root are the complete first pass. `junction-links.tsv` and `junction-ids.tsv` contain only appended rows. Use `host-vertices.tsv` as well when merging additions separately. Host row numbers start at one and segment indices at zero.
- `junction-register.tsv` identifies the child and receiving rows, coordinates, registration method and mask support. GRWL feature indices are zero-based in the checked summary archive. The dry gap is clearance after subtracting the two nominal half-widths. Rasterisation and zoom can change apparent gaps.
- `ends.tsv` enumerates unshared primary ends before repair, their disposition and a reason for each open case. Side 0 is the first vertex and side 1 the last. Missing raw-host measurements use -1. An unresolved end does not by itself demonstrate a defect.
- The second pass writes `mid-links.tsv`, `mid-ids.tsv`, `mid-register.tsv`, `mid-review.tsv` and `mid-unresolved.tsv`. The review covers source proposals with both ends still open. For ambiguous original assignments the unresolved table lists both coordinates. The `Complete` subdirectory contains the combined pair of network files. JSON summaries describe the reference edition before other optional layers or dated exclusions.

## HydroAtlas1 reference run

The input network SHA-256 was `d1522e42301f69c8ee5701b14d623cee14c84492ab54e73d51ac5be15b97c1fa`. These figures describe the offline geometry before separate lake and sea outlet passes.

| Check | Original | Junction pass | Combined |
|---|---:|---:|---:|
| Network rows | 16,355 | 16,401 | 16,450 |
| Components sharing vertices | 1,659 | 1,613 | 1,564 |
| Unshared ends among 9,237 primary records | 3,424 | 3,377 | 3,279 |

The first pass added 45 end-to-interior links and one end-to-end seam. Of these, 31 had a three-arm directional match, 12 had continuous mask support, one had bank contact with mask support and two were short source seams. Fourteen had positive nominal clearance between the drawing half-widths. All 46 additions had exact common vertices after reloading.

The second pass checked 532 open same-feature proposals. It restored 12 short original arcs, two partly clipped original arcs and 35 screened impoundment axes. Those 35 axes cover about 2,590 km and are the most interpretive additions. The remaining 483 proposals included 471 lake or protected-water conflicts, seven centerlines without matching modern dates, three disagreements on reservoir coverage, one partly dry arc and one canal conflict. In addition, 76 original rows could not be assigned to a unique source part. Neither open ends nor excluded proposals give a count of all real-world gaps.

| Visual check | Longitude | Latitude | Interpretation |
|---|---:|---:|---|
| Marne and Seine | 2.40918 | 48.81611 | Three-arm match |
| Bhima and Krishna | 77.28467 | 16.41530 | Three-arm match |
| Sangha and Congo | 16.84863 | -1.25130 | Connected river pixels |
| Jinsha | 103.55568 | 27.98786 | Original arc, approximately 398 m |
| Columbia | -118.24568 | 51.24980 | Original arc, approximately 458 m |
| Colorado | -114.12065 | 36.05521 | Impoundment axis, GDW 153 |
| Blue Nile | 34.52481 | 11.51371 | Impoundment axis, GDW 368 |

## Rechecking the unresolved approaches

A separate visual scan found a persistent space at the Green and Colorado confluence in the first pass. The [National Park Service](https://www.nps.gov/cany/planyourvisit/rivers.htm) confirms that the two rivers meet. The generalised river map places the tip over a kilometre from the GRWL junction. Searching for water only at that tip misses all three arms. Extending a straight line over the short remaining map gap would keep the wrong location.

Use the first pass's ends table, the [assembled network](assembly.md), and both GRWL archives listed above. Supply a new review directory for the output.

```powershell
python tools/align_approaches.py ../Stage ../Review/Initial/ends.tsv ../GRWL ../Review/Approaches
```

The check takes the 161 insufficient-evidence flags and restricts them to isolated, original ends near the interior of another line, within 500 m. It requires at least 6 km of usable map reach on all arms. A reference node can sit within 2.25 km. Three GRWL reaches must have a common cluster within 85 m. Where one longer reference reach is flagged as including a lake, the local mask is decisive. Compare directions 5.5 km along all three arms in the same cyclic order. Reject paths with weak displacement or separation below 31 degrees. Require one assignment with maximum angular difference of 34 degrees and mean difference of at most 20 degrees.

Along each GRWL approach, samples from 80 m to 1.5 km from the junction must all lie within 2.5 mask pixels of a single connected ordinary-river component. Reject crops containing other water types. Retain GRWL curvature around the shared vertex and gradually blend back into the original generalised axes between 1.55 and 5.45 km. Protect existing shared vertices and reject self-intersections, conflicts with other reaches or a second crossing. All nine accepted nodes share a coordinate in the edited data. The widths remain illustrative. The adapted alignment is a modern geographic analogue with no independent dating. Its location and bank shapes are unresolved in antiquity.

Of the 161 cases, 98 were outside this pass, 48 lacked a unique acceptable match and six failed the water check. Nine were retained, including the Arctic Red, Green, Huan, Kaskaskia, Myittha, Nam Ou, Parbati, Seym and an unnamed tributary of the Lom. The generator keeps all row positions. Copy only the reviewed river-network.tsv to a fresh stage, retain the ID table, update the source note and run edition validation. The output alignments.tsv contains three test axes per accepted record, in decisions.tsv order. Run the [render protocol](screen-coverage.md) for each. All 27 arms reached their junction in the vertical reference views. Inspect the transitional bends and the surrounding relief separately.
