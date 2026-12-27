# Additional river contacts at ordinary lakes

[The generator](../tools/lake_outlet_repairs.py) audits ordinary inland lake contacts in an unextended network edition. It leaves the existing renderer contacts in place and excludes the Caspian, separate local reconstructions, marine corridors, protected deltas and mapped impoundments. This layer gives only a reference for drainage geometry. It cannot establish perennial flow, the direction of an ancient outlet or the lake level in an earlier century.

## Reproduce

Use Python 3.11 or later and the dependencies and archives in [Waterways](waterways.md). Supply a complete atlas data root with its matching engineering overlays and sparse `lake-margins.bin`, the original edition, the [canal screen](canal-inventory.md) and a separate output directory. The existing contact keys are read from [drainage.h](../src/drainage.h). The script uses [the network reader](../tools/river_network.py), [source river parts](../tools/inland_links.py), [lake margin decoder and reservoir checks](../tools/lake_contacts.py), and the metric and regional guards in [the marine audit](outlet-repairs.md).

```sh
python -B tools/lake_outlet_repairs.py --data DATA --edition EDITION --cache WATERWAYS --canals CANALS.tsv --output STAGE
```

The file `lake-outlet-repairs.tsv` contains additional headerless network rows. Pair each row with the corresponding object in `lake-outlet-ids.tsv`, which has an `id` header. The original line order, vertex coordinates and object identifiers remain unchanged. Every added row begins at the exact endpoint of one existing line. Each negative width copies the incoming graphical scale in metres. Add these rows only once, after the base network, with the matching ID rows in the same order.

The file `lake-outlet-audit.tsv` gives one decision for each isolated near-lake endpoint considered. Network row and addition numbers start at one. The Natural Earth river and centreline feature indices start at zero in the pinned archive. The HydroLAKES identifier belongs to the endpoint that passed both grid checks. Empty target fields indicate an unchanged endpoint. Grid values represent signed position relative to the rendered boundary. They are not elevations or depths.

## Evidence and safeguards

1. Set aside shared endpoints, contacts already compiled into the renderer and sites near the coordinate seam. Inspect remaining ends close to the lake class or a natural polygon. Check both the 90 arcsecond field and the 15 arcsecond inland margin. Exclude ends already in water on both.
2. Identify a unique [Natural Earth 1:10m river](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) by original name, rank and position within 0.00004 degree. Infer orientation using the previous network vertex. Follow only the omitted part of that line or a single Lake Centerline with the same river number whose endpoint matches within 0.001 degree. An original river tip can lie just beyond a clipped network tip. The approach to a Lake Centerline is limited to 0.002 degree of source line.
3. Sample along the source geometry every 35 m or less. Stop within 5.2 km. Require the target to lie inside one natural or regulated [HydroLAKES polygon](https://www.hydrosheds.org/products/hydrolakes) of at least 5 square km. The coarse and fine signed values must fall below -1 and -2 respectively. Both components are then wet under any blend. A centreline target must also lie in one natural Natural Earth lake, and the portion outside the lake cannot exceed 0.0025 degree.
4. Stop on substantial shore reversals, marine influence, a forbidden cell or another channel. Screen against the canal inventory, Natural Earth water types, Global Dam Watch reservoirs and barriers, and GeoDAR dams and reservoirs. This deliberately leaves even some regulated natural lake edges unresolved. The script does not route overland to a nearby water pixel. Where the published axis itself is straight, the output retains its alignment. Constructing decorative bends would add unsupported locations.
5. Reopen serialized output and confirm exact starting coordinates, both negative signs, geometry validity and crossing restrictions. Near-only or coarse-only hits are insufficient.

## HydroAtlas1 reference run

Across 32,710 network ends, 28,904 were shared, 84 were covered by existing lake contacts, and 2,230 were away from the search areas. The remaining 1,492 appear in the audit. There were 183 previously wet endpoints, 37 supported additions and 1,272 other unchanged candidates. Many candidates are clipped reaches or headwaters near water, so the unresolved count cannot be treated as a count of broken river mouths.

The additions include 36 Lake Centerline continuations and one clipped River continuation. The 37 links use 157 vertices across 23 river objects and 35 HydroLAKES features. Their combined length is about 107 km. The smallest receiving polygon in the run is an unnamed 7.28 square km lake in the Albany system. Smaller water bodies that are absent from the reference surfaces cannot be restored by this procedure. Independent intersection testing found no crossing of the marine supplements.

| River | Original endpoint (longitude, latitude) | HydroLAKES ID | Target (longitude, latitude) |
|---|---|---:|---|
| Mackenzie | -117.66811, 61.30792 | 3 | -117.620645, 61.290946 |
| Upper Yellow River | 97.76279, 35.08808 | 1377 | 97.745786, 35.078836 |
| Albany | -91.91498, 51.76166 | 94429 | -91.929941, 51.772661 |
| Semliki | 29.59717, -0.13421 | 162 | 29.610596, -0.144867 |