# Directed reference drainage

[The offline builder](../tools/drainage_links.py) identifies flow relationships on a subset of the existing [river network and object IDs](gazetteer.md). It keeps the original geometry, including disconnected pieces. Most directions describe a generalized reference system. Only Caspian terminal contact has a calendar window, taken from a model scenario.

## Rebuild

Use Python 3.11 or later and the [waterways environment](waterways.md). Supply an unpacked edition matching the global data, the original waterways cache and the [name archives](place-names.md). The operation is offline. Write to a separate review folder. Regenerate both tables whenever the network geometry, order, IDs, reference masks or lake stages change.

```sh
python -B tools/drainage_links.py --data ../Data --edition ../Edition --cache ../TerraCache/waterways --names ../TerraCache/names --output ../Graph
```

## Table contract

Both files are UTF-8 TSV with a header and zero-based indices. The river network itself has no header. Index the data rows of its companion `river-ids.tsv` in precisely the same order.

* `drainage-lines.tsv` carries `row start end`. Follow that row's stored vertices from start to end, inclusive, decrementing the index when end is smaller. A row can split at junctions. A missing interval has no usable orientation here.
* `drainage-links.tsv` carries `upstream downstream kind lon lat from to basis up_row up_vertex down_row down_vertex`. Longitude and latitude give the shared reference contact in degrees. The upstream pair identifies a directed reach's last vertex. The downstream pair identifies a directed reach's first vertex. A lake or sea has the pair −1, −1. The literal `ocean` identifies marine drainage without a unique named receiver. Never traverse through that literal.
* `tributary` means one river object joins another at an explicit confluence. Labels can cover multiple channels. This classification gives no ranking by discharge. `inlet` leads into a lake, `outlet` leaves a lake, and `mouth` reaches the marine reference. Treat `marine-19` as the Caspian lake.
* `source` denotes an outlet control at a mapped coast or closed basin. `topology` is a directional inference from connected linework with an outlet or terrain control. Both leave the date fields empty. `dated` gives inclusive signed years without year zero. It indicates contact with a modeled lake surface in that interval. Directional reference lines do not acquire those dates.
* Trace matching directed endpoints, with a visited set. At a lake, use separate inlet and outlet pairs. Do not collapse all rows with the same object ID into one path. Do not infer a connection between nearby ends or draw across a lake interior. A river object can both enter and leave a lake without a cycle in the reach graph.

## Evidence and exclusions

1. Split at exact matches to a network endpoint, including an endpoint explicitly stored on another row's interior. A crossing of two interiors, a name match, a common source number or a short gap cannot by itself connect two reaches. For object-level confluences require at least two distinct incoming river IDs, a single exit and every arm oriented. Omit two-arm changes of name and screened compound channels.
2. A marine terminal must lie in the four-connected class-1 water component containing 150° W on the equator, or match an original Natural Earth River end of the same number within 0.00004° of its land boundary with the connected sea represented in the surrounding 5 × 5 cells. Use a named receiver only when the terminal falls inside exactly one eligible named marine footprint. This is a reference shore test. Sea level, delta changes and local render masks can move the visible edge.
3. A lake contact requires a unique Natural Earth Lake or Alkaline Lake polygon with a retained category-2 ID. Accept containment or the 0.00004° clipping tolerance of the dry axes. A same-number source river terminal can also match a Lake Centerline starting within 0.001° whose first 0.018° intersects the lake along more than 0.0001°. These are cartographic tolerances. No centerline segment enters the output. A centerline can be schematic, and source lake geometry can differ from the rendered shore.
4. Collapse an ordinary lake to a node for direction inference while preserving each distinct shore coordinate. Treat closed-basin contacts as separate terminal controls. The reference run uses the Aral, Balkhash, Chad, Great Salt Lake, Dead Sea and Caspian systems. This does not establish that any outlet was permanently closed throughout antiquity. See [IPCC, Hydrology and Water Resources, p. 205](https://www.ipcc.ch/site/assets/uploads/2018/03/WGII_TAR_full_report.pdf#page=215) and [Groundwater around the World, closed basins](https://hydrology.nl/images/docs/Groundwater_around_world.pdf#page=59).
5. Find bridges by an iterative depth-first traversal. Orient a bridge toward its only outlet-bearing side if the other side has free tips. At a fork with outlets on both sides, accept only a receiving side with no free tips. Skip non-bridges and unresolved forks. This relies on ordinary gravity drainage. Unmapped outlets, engineered diversions, intermittent flow and seasonal reversals can defeat the inference.
6. For isolated trees without an outlet control, require a single lowest river terminal in both 3 × 3 and 5 × 5 cell neighbourhood minima of [90 arcsecond ETOPO](relief.md). The runner-up must be at least 50 m higher and the full spread at least 100 m. Check every tip-to-low-terminal path. Require six vertices, angular length at least 0.25° and 50 samples at 2% intervals along the path. The median of the first ten 3 × 3 minima must exceed that of the last ten by at least 25 m. No adjacent ten-sample bin may rise more than 30 m. These conservative screens are implementation choices. They infer a direction within the observed network and never supply a destination beyond a cut.
7. Withhold reference rows intersecting any indexed [Rhine](rhine-channels.md) or [Yellow River](yellow-channels.md) exclusion mask, sampling at less than half a cell. Their separate dated channels lack the matching reference vertex IDs. Withhold interbasin, reversing, canal and mislabelled lines listed in `SKIP`. The `AMBIGUOUS` and `CONTESTED` lists further suppress object claims in problem areas such as distributary switches, composite labels and reservoir approaches. These screens do not repair the underlying gazetteer.
8. For the [Caspian corridors](caspian.md), test the actual endpoint of each screened river against the relevant connected `basins.tsv` surface. All four bed samples must exist. Bilinearly interpolate decimetres and compare to that stage's level. The reference and highstand dates describe the atlas scenarios. In particular a highstand-only contact is insufficient evidence of a permanent mouth, a particular ancient branch or the precise year of a lake-level change.

## Reference checks

The SeasonalAtlas1 input had 16,576 rows and 16,883 split reaches. The result orients 11,944 reaches on 11,750 rows across 946 river objects. Of 505 contact rows, 277 lead to the sea (164 generic), 135 join rivers, 56 enter lakes and 37 leave lakes. Twenty of the inlet rows represent ten Caspian terminals at different stages. Nineteen river/lake pairs have separate inlet and outlet contacts on the same river ID.

| Example | Contact E, N | Upstream row, vertex | Downstream row, vertex |
| --- | --- | --- | --- |
| Rhône into Lake Geneva | 6.866360, 46.402610 | 3272, 291 | Lake |
| Lake Geneva to Rhône | 6.133300, 46.204610 | Lake | 3271, 0 |
| Sea of Galilee to Jordan | 35.576900, 32.720280 | Lake | 2329, 0 |
| Jordan into Dead Sea | 35.558970, 31.765540 | 2329, 110 | Lake |
| Ohio into Mississippi | −89.123830, 36.979560 | 788, 31 | 685, 161 |
| Po into Adriatic | 12.535321, 44.970281 | 16246, 1 | Sea |

Readback checks validate indices, vertex coincidence, direction, unique atomic line segments, duplicate contacts, modeled dates and absence of directed line cycles. A separate test reversed every input line's vertex order. All 11,955 oriented reaches before publication exclusions retained their geographic directions. Neither test validates an ancient reconstruction. The Blue Nile's lower tip, for example, remains detached from the main Nile in this graph. No miss is evidence for a dry former channel.

## Source credit

Made with [Natural Earth rivers and centerlines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/), [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), [land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/) and [physical geographic areas](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-physical-labels/), 1:10 million, [public domain](https://www.naturalearthdata.com/about/terms-of-use/). Natural Earth provides generalized geometry. The direction inference is specific to this project. Elevations use NOAA NCEI [ETOPO 2022](https://doi.org/10.25921/fd45-gt74). Retain the upstream [network](water-surfaces.md), [inland](inland-links.md), [marine](ocean-links.md), [lake](lake-outlet-repairs.md) and [regional](caspian.md) credits and reuse conditions for any derived tables.
