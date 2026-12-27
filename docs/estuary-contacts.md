# Marine contacts for reference rivers

[The generator](../tools/estuary_contacts.py) writes optional short continuations of [dry river axes](river-axes.md) where the Natural Earth coast and the interpolated global shoreline disagree. The segments are cartographic adjustments. They supply no dated channel location, estuarine bathymetry, width or discharge. They leave the dry TSV, topography and water masks untouched.

## Generate

Use Python 3.11 or later with the [waterways](waterways.md) dependencies. Prepare the global data, the engineering pack containing `river-axes.tsv`, `floodplains.u8` and any matching water edits, and the [canal inventory](canal-inventory.md). Pass the unmodified global rasters under `--data`. The tool applies any matching pack water edits in a private memory map.

```powershell
python tools/estuary_contacts.py --cache ../TerraCache/waterways --data ../Data --pack ../Engineering --canals ../Engineering/canals.tsv --output ../Engineering/estuary-contacts.tsv
```

Each headerless ASCII row contains four tab-separated decimal numbers in WGS84 degrees. Fields one and two are the exact dry terminal longitude and latitude at five decimals. Fields three and four give the adjusted longitude and latitude at six decimals. Extra digits facilitate matching and repeatable raster checks. The actual source scale is 1:10 million. A consumer should discard a record if its original terminal no longer exists or the relevant water masks have changed.

## Selection

1. Match both the terminal and its adjacent vertex to an original Natural Earth `River` end, retaining the exclusions in [river axes](river-axes.md). Require unique source and TSV endpoints. Cuts at reservoirs and artificial channels cannot independently qualify.
2. Require a dry interpolated shoreline value above zero and at most 16 signed distance byte units in class 4 (river) or 1 (sea). Exclude polar, antimeridian and regional coastal overrides. Reject a cell if any of the four modeled shelf-change periods flags the surrounding 5 by 5 shelf cells. Exclude mapped deltas within the 3 by 3 water neighborhood and lakes or reservoir classes within the 7 by 7 neighborhood.
3. Extend the final source segment along its existing heading only. Require Natural Earth land 0.0002 degree upstream and open water 0.0002 degree downstream. Beyond this tolerance, reject a ray touching any mapped land. Test at 0.0005 degree intervals for at most 0.024 degree, under one cell. The interpolated shore distance must decrease at every probe. Stop at the first class 1 sample below −5 byte units, allowing a small overlap with the water. Require a four-neighbor sea path to a Pacific seed at 150° W, 0°.
4. Check each crossed cell, including corner crossings. Only class 4 followed by class 1, or class 1 throughout, can pass. Reject approaches within 0.02 degree of Natural Earth inland water, Global Dam Watch reservoirs and barriers, or screened canal lines. Angular distances are computational cutoffs in the longitude and latitude plane.

The reference run matched 2,591 unique original terminals. Of 380 candidates in the dry coastal band, 95 passed the neighborhood tests, 37 straddled the source shoreline, and **19** passed all tests. Accepted segment lengths were approximately 0.005 to 0.0155 degree. A separate check sampled each segment at 401 positions and confirmed decreasing shoreline distance. No segment intersected a GeoDAR v1.1 reservoir in its native World Cylindrical Equal Area projection.

The two Natural Earth layers share generalization and may agree on a misplaced coast. The delta and engineering screens are incomplete. Tidal bars, intermittent closures, unmapped works and ancient shoreline changes remain unresolved. Leave any other gaps unconnected.

## Attribution

Made with Natural Earth [land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/), [rivers](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) and [lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/), [public domain](https://www.naturalearthdata.com/about/terms-of-use/). The tool uses these sources to select terminal positions and derive short straight continuations. See [waterways](waterways.md) for the underlying water-grid data and credits.

Screening uses Lehner et al. (2024), [Global Dam Watch v1.0](https://doi.org/10.6084/m9.figshare.25988293.v1), and hulls derived from Edmonds et al. (2020), [delta locations](https://doi.org/10.1038/s41467-020-18531-4). The separate reservoir check used Wang et al. (2022), [GeoDAR v1.1](https://doi.org/10.5281/zenodo.6163413). All three are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Retain the credits and source-specific terms in [canal inventory](canal-inventory.md) and [river axes](river-axes.md) when redistributing.
