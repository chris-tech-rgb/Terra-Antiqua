# Marine outlet repairs

[The generator](../tools/outlet_repairs.py) bridges a mismatch between a river ending at a vector coastline and an inlet that disappears from the atlas at coarse resolution. These short overlaps represent parts of mapped marine water. They do not locate an ancient distributary, a navigable route or an active river mouth in a particular year. They carry no bed or flow data.

## Inputs and use

Run with Python 3.11 or later and the [waterway dependencies](waterways.md). Supply an unextended edition with matching `river-network.tsv` and `river-ids.tsv`, the global data and its `engineering` directory, the pinned [Natural Earth physical layers](https://www.naturalearthdata.com/downloads/10m-physical-vectors/), the dam inventory used in [waterways](waterways.md) and the [canal screen](canal-inventory.md). Earlier [marine contacts](estuary-contacts.md) and [ocean links](ocean-links.md) remain in place. Use a separate empty staging directory.

```sh
python -B tools/outlet_repairs.py --data DATA --edition EDITION --cache WATERWAYS --canals CANALS.tsv --output STAGE
```

* `outlet-repairs.tsv` contains headerless ASCII rows in the network format. Each line starts exactly at an existing endpoint. The negative width values are schematic metres.
* `outlet-ids.tsv` contains one header line followed by one matching river object ID per row. If appending lines to the network, append the ID rows in the same order, omitting this header. Generate the supplement once on the original edition.
* `outlet-audit.tsv` records the original one-based network row, object, location, delta flag, initial shore byte, base and detail shoreline tests, decision and accepted targets. An empty addition number means there is no proposed line. Each ID can have more than one outlet. The signs measure position relative to the rendering threshold, not metres of water.

## Decision rules

1. Count all terminal coordinates in the supplied network. Set aside repeated endpoints and prior estuary contacts. Screen the remaining locations within four cells of Pacific-connected marine water. Flag candidates if the unshifted coastline or the most landward of four elevation and shelf tests reaches the shore band. This includes borderline overlaps. A candidate alone is not a diagnosed break.
2. Require exactly one matching unmodified Natural Earth river end. Exclude regional reconstruction areas including the Rhine, Yellow River and Nile study domains. A probe back toward the mapped source must be on land. Search within 60 degrees of the terminal bearing for open water up to 3.65 km away. Allow at most 150 m of initial registration between datasets. A direct search stops at any return to mapped land or a substantial reversal of shore progress.
3. For a narrow inlet that bends out of view, search an eight-neighbour local grid with 60 m spacing. Bar diagonal steps through intervening land. The search favours clearance from the banks and forward travel. Reject coastal loops and paths longer than 10 km. This determines only a corridor through the water shown in the reference vectors. The procedure cannot discover a missing branch across land.
4. Both searches derive the final path from the direction of approach and the local gradient of distance from the two banks on a 40 m grid. Relax the path within those banks. Reject a feature that collapses to a single straight segment. Use the incoming width, reducing it where estimated shore clearance is small. A width describes the drawn overlap, with no claim about surveyed river sections.
5. Check the first 150 m against the vector shore at 3 m intervals and test the remaining line against vector land. Reject artificial or inland water, inventoried engineering, other channels and duplicate additions. The endpoint must be on the connected sea with full marine weighting. Require negative shoreline tests at both display scales, including the four sea-level frames and the unshifted reference. Reload and validate the serialized rows.

## Reference audit

The HydroAtlas1 run examined 32,710 ends on 16,355 rows. It set aside 28,904 shared endpoints, 19 earlier contacts, 3,401 inland ends and 172 already wet near-sea ends. Of 214 review candidates, 85 received overlaps for 82 distinct objects. There are 35 delta starts. The full set has 920 vertices and a summed length of about 317 km. The other 129 candidates stay unchanged.

| Decision on unchanged candidates | Count | Meaning |
|---|---:|---|
| no_vector_shore | 49 | No admissible shoreline crossing in the short registration interval |
| unresolved_bend | 36 | No simple, bounded, clear path reaching a stable wet target |
| no_stable_sea | 18 | No qualifying wet grid target in the forward search sector |
| regional | 12 | A local reconstruction or alternate shoreline has priority |
| no_original_terminal | 6 | No single eligible matching source end |
| no_vector_approach | 4 | No connected forward seed in the mapped marine polygon |
| source_not_landward | 2 | Incoming source water cannot be distinguished from a marine crossing |
| not_marine | 1 | Inland or altered water class |
| no_bank_guidance | 1 | Bank geometry cannot constrain a safe curved path |

| River | Original end (longitude, latitude) | Overlap target |
|---|---|---|
| Ganges | 89.35215, 21.97228 | 89.359041, 21.948854 |
| Mississippi | -89.03057, 29.19587 | -89.002762, 29.195321 |
| Irrawaddy | 95.13252, 16.02485 | 95.115678, 15.988158 |
| Yangtze | 119.60635, 32.19689 | 119.658637, 32.212538 |

These are checks of network topology and the sampled water fields. Nearby islands, historical delta migration, renderer filtering and the inexact reference shoreline still limit visual agreement. None of the geometry changes the ocean mask or the original terrain.