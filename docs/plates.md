# Tectonic plates and deformation zones

This optional layer gives the present-day model as geological context across the entire time slider. It has no dated changes, velocities or hazard predictions. A deformation zone is a mapped region of distributed strain. Its outline need not follow a single fault.

## Attribution

D. Hasterok, J. Halpin, A. Collins, M. Hand, C. Kreemer, M. Gard and S. Glorie (2022), [global tectonics data and QGIS project, version 1](https://doi.org/10.5281/zenodo.6586972), Zenodo, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). This adaptation groups polygon parts, normalizes geometry, selects label points, resolves duplicate linework and converts two layers to TSV. Retain this credit, the source link, the license and a description of changes when sharing derived data. The archive readme requests credit for original sources where possible and provides no warranty. See [New maps of global geological provinces and tectonic plates](https://doi.org/10.1016/j.earscirev.2022.104069) for the model and supporting literature.

## Rebuild

Use Python 3.11 or later with requests, NumPy, SciPy, pyogrio and Shapely 2.1 or later. The reference run used Shapely 2.2.0 with GEOS 3.14.1.

```sh
python -B tools/plates.py --cache ../TerraCache/Plates --output ../Review
```

The tool reads only the `plates` and `boundaries` shapefiles and their sidecars under `plates&provinces/` in the [archived ZIP](https://zenodo.org/records/6586972/files/global_tectonics.zip?download=1). Two HTTP byte ranges total 2,559,581 bytes. It checks the response ranges, archive length, both block SHA-256 hashes and the ZIP member checksums. The cache supports offline reruns. A server that ignores ranges or a changed archive stops the import.

## Tables and interpretation

Both tables are UTF-8, tab-delimited with a header. WGS84 longitudes precede latitudes in degrees. Eight decimals preserve detail through conversion. They do not measure survey precision.

* `plates.tsv` has `id class lon lat name aliases source url`. The 280 polygon records group by source type and whitespace-normalized subplate name. The 16 rigid plates and 54 microplates use class `Plate`. The 73 deformation zones use `Diffuse zone`. Class-specific keys distinguish e.g. the Mariana Microplate and Mariana Deformation Zone. Names use the source spelling with the type appended. Pipe-delimited aliases include the source code and short name. Codes and numeric IDs can recur. The original `plate_id` values are in the attribution field.
* `plate-shapes.tsv` has `id kind path`. A path is a space-separated sequence of `lon,lat` pairs. For a plate or zone key, combine all `area` rings by even-odd parity within that key, including the four interior rings. Use only rows keyed `boundary` for tectonic margin strokes. Chart cuts and the edges of diffuse regions are not diagnostic of a physical boundary.

The importer repairs invalid geometry, keeps polygonal parts, dissolves intraplate seams and rounds on a 0.00000001 degree grid. It cuts very wide polygons at 60°W and 60°E so polar closures cannot shortcut across the map. The source has narrow gaps, including at the date line, and a few overlaps. They remain unassigned or overlapping. No interpolation extends a specific plate into an unmapped area.

Each label starts from interior candidates across all parts, including a one-degree grid. Candidates use nearest sampled edge distances on a unit sphere with longitude wrapping and three local refinements. Chart edges near the poles and antimeridian are omitted from distance scoring. Anchors are kept within 85° of the equator for readability and checked inside the source unit and the decoded rings. They are cartographic points.

## Margin inventory

The 571 source features expand into 575 line parts. Four exact duplicates merge after normalizing vertex order. Reading direction does not encode polarity. The published type supplies the sense of motion where specified.

| Kind | Paths |
| --- | ---: |
| dextral transform | 131 |
| sinistral transform | 64 |
| collision zone | 115 |
| subduction zone | 101 |
| extension zone | 81 |
| spreading center | 59 |
| inferred | 17 |
| conflicting | 3 |

The local tag `conflicting` preserves an unresolved difference between source types on identical geometry. Source feature IDs 348 and 350 in New Guinea disagree between extension and collision. In Alaska, 356 and 430, and 357 and 431, disagree between inferred and collision. IDs 349 and 463 agree on dextral transform. Repeated numeric identifiers alone never merge paths.

## Verification

The reference rebuild returned 143 unique anchors, 158 closed rings with 22,678 points and 571 margin paths with 11,647 points. A second independent download reproduced both TSV files byte for byte. Every ring decoded as a valid polygon. Six probes at 179.95°E and 179.95°W returned the Pacific Plate at the equator, North American Plate at 89.95°N and Antarctic Plate at 89.95°S. The maximum adjacent longitude difference was 120°. The summed symmetric difference against the dissolved source was about 0.0000123 square degrees, a coordinate-space conversion check with no physical area interpretation.
