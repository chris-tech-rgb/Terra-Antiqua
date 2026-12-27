# Valley checks for schematic river axes

[The river exporter](../tools/river_axes.py) produces indicative river lines from [Natural Earth at 1:10 million](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/). At close range a straight segment can cross a mountain spur several kilometres from the valley. [The valley tool](../tools/valley_axes.py) tests alternative paths through the installed [NOAA ETOPO 2022 surface](https://doi.org/10.25921/fd45-gt74). It moves only existing lines. It never modifies elevations, cuts a channel, creates a tributary or joins separate records.

A result means the path fits this modern surface under the tests below. Ancient migration of the channel, the location of either bank, discharge and local flow direction remain undetermined. A modern dam, ice, a narrow gorge or a displaced starting point can make even a plausible route misleading.

## Offline run

Use Python 3.11 or newer with NumPy, SciPy, Pyogrio and Shapely 2 with GEOS 3.10 or newer. Start from the repository root. The example expects the installed desktop data directory, the original water vector cache and a separate output directory.

```powershell
python -B tools/valley_axes.py --data ../TerraDesktop/Data --water ../TerraCache/waterways --output ../Candidates/Valleys/river-axes.tsv
```

- `Data/engineering/river-axes.tsv` is the input. Each headerless row has a name, a priority and space-separated longitude,latitude pairs, separated into three fields with tabs. The row number identifies a particular part even when a name repeats. The output keeps the original order, name, priority, end coordinates and five-decimal convention. Its sibling `river-axes.stats.json` includes the changed one-based row numbers.
- [Relief tiles](relief.md) supply all 288 global 30 arcsecond files and, when installed, the finer 15 arcsecond files. The reference build includes 12 fine tiles covering 0 to 60 degrees east and 15 to 60 degrees north. Heights are bilinear samples of half-metre integers on cell-centred grids. The global sampler wraps longitude. A path crossing the date line in a single unsplit segment is retained as supplied to avoid a spurious world-spanning line. The tested file contains no such segment.
- The [water cache](waterways.md#public-sources-and-transformations) supplies `ne_10m_lakes.zip` and `GDW_v1_0_shp.zip`. These are the same lake and reservoir exclusions used in the original export. Credit Natural Earth (public domain) and Lehner et al. (2024), [Global Dam Watch v1.0](https://doi.org/10.6084/m9.figshare.25988293.v1) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Reservoir polygons serve only to reject overlapping proposals. No network access or terrain build is needed when these inputs exist.

## How a path qualifies

The distance and elevation cutoffs below are engineering choices for this grid spacing. They do not express statistical confidence.

1. Lock both endpoints and the vertices bounding any segment that touches or comes within 0.000025 degrees of another record. Leave self-intersecting input lines alone. Inspect the original line at intervals up to 550 m. At each station sample eight directions at both 1 and 2 km. A sample above 110 m and over 90 m higher than the lowest neighbour flags a possible excursion onto a slope. Group nearby flags, seek valley-floor anchors on either side, and fit only windows 4 to 175 km long. Keep the original limits at locked contacts.
2. Build a connected eight-neighbour graph on positive DEM samples near the original line. Limit the search to a 5 km corridor with a 100 m margin. Longitude distances use the cosine of the window's mean latitude. Reject edges jumping 3.25 km or more in station order and diagonal moves across two high or blocked corners. The path cost penalises length, elevation changes, height above the surrounding low ground and horizontal displacement.
3. Solve twice with different displacement penalties. Abandon the change if either path fails or if the two solutions diverge by more than 1.55 km. Smooth short bends only where this raises the sampled surface by at most 28 m. Keep the original endpoints, then retest the coordinates at the exported precision.
4. Check profiles at intervals up to 220 m. Require a reduction of at least 24 m in mean sampled height, no new peak above the old maximum plus 4 m and a length between 76% and 134% of the original. Reject reverse rises above a limit of 82 to 145 m based on the original profile, or over 25 m worse than before. This is a test for large intervening divides. It cannot guarantee downhill flow at every cell. Test the 5 km bound in both directions.
5. Discard individual windows overlapping the lake or reservoir polygons. Recheck the assembled lines for water conflicts and self-intersection. Roll back affected records until the full set of pairwise intersection geometries equals the original set. Disconnected lines and unsupported reaches retain their original geometry.

## Reference results

The global pass retained 2,211 of 4,041 tested windows, affecting 832 of 9,237 rows. The largest measured displacement was 4.756 km. The number of vertices rose from 255,055 to 297,631. A separate readback confirmed identical endpoint text and priority on every row, all 666 intersecting row pairs with identical intersections, and no lost locked vertices. The changes include reaches in the Americas, Africa, Europe, Asia and Oceania.

The comparison samples each row 200 m from its start and then every 400 m. A local excess measures the height above the minimum of the centre and the sixteen nearby samples. A possible ridge is a station more than 100 m higher than **both** points 2 km along the same line in either direction. Stations too close to a row end cannot meet this latter test. Several consecutive stations can describe a single terrain problem. Longer fitted lines have slightly more stations.

| All rows | Original | Candidate |
| --- | ---: | ---: |
| Sample stations | 1,458,981 | 1,463,207 |
| Local excess above 100 m | 115,699 | 83,547 |
| Local excess above 250 m | 34,541 | 28,915 |
| Possible ridge stations | 14,252 | 10,952 |

At longitude 7.217 degrees east in the Alps, the Dora Baltea line (row 5,474) originally crossed at 45.730654 degrees north. The candidate crosses at 45.702103 degrees north. The same 15 arcsecond terrain at the two crossings reads about 1,485 m and 649 m respectively. Local excess falls from roughly 717 m to 7 m. The coordinates identify a reproducible transect. The approximately 3.2 km southward shift illustrates map generalisation at this site.

Many flagged stations remain, particularly where the fixed endpoints or the bounded search prevent a continuous lower route. A steep natural descent can also yield a high local excess. Use the candidate as cartographic guidance and evaluate other dated river or lake evidence separately.
