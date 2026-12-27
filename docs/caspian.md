# Caspian inflow corridors

The six water-facing ends of the starting network represent five river systems. The regional pass adds one outlet alternative on the Volga and three missing river corridors, and shortens one Kura line. The geometry is a spatial proxy. It cannot establish which thread carried water in a particular year. Keep the uncertainty note with the data.

## Inputs and repeatability

Build the [screened network](water-history.md), [margin data](river-axes.md) and [both ETOPO grids](relief.md). Supply the original network and its corresponding ID table **before** applying these changes. The optional surface check reads the two scenario grids from [water_envelopes.py](../tools/water_envelopes.py). Use Python 3.11 or later with NumPy, SciPy, Shapely 2, Pyogrio and Rasterio.

```sh
python tools/caspian.py --data ../Data --pack ../Stage --network ../Before --grwl ../TerraCache --europe ../TerraCache/ne_10m_rivers_europe.zip --output ../Review/Caspian --surfaces ../Stage
```

The pack provides the margin atlas, floodplain mask and sparse corrections. The network defaults to that folder. Omit `--surfaces` before building the surface grids. The generator writes separate candidates and audits. It never edits an input network.

* [Natural Earth rivers, European supplement](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) at 1:10 million, [direct archive](https://naturalearth.s3.amazonaws.com/10m_physical/ne_10m_rivers_europe.zip), public domain. Feature IDs below are zero-based in the checked archive. This cartographic source smooths and generalizes the original lines.
* Allen and Pavelsky (2018), [Global extent of rivers and streams](https://doi.org/10.1126/science.aat0636), [GRWL archive](https://zenodo.org/records/18624542), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Put `GRWL_summaryStats_V01.02.zip` and `GRWL_mask_V01.01.zip` together in the GRWL directory. This adaptation extracts a centreline from a classified Landsat water mask, an intermediate product with limited validation. It contains no imagery. All three archive hashes are checked.
* NOAA NCEI (2022), [ETOPO 2022](https://doi.org/10.25921/fd45-gt74), 15 and 30 arcseconds. Coastal cells can mix vegetation, water and land, and delta elevations include subsequent sedimentation and engineering. The surface comparison uses the scenarios motivated by [Leroy et al. (2022)](https://doi.org/10.1016/j.geomorph.2022.108136). Neither static level gives an annual history.

## Geometry and exclusions

The Volga branch is an alternative passage in the eastern delta. The regional history of [inherited upper-delta channels](https://www.rgo.ru/sites/default/files/ges1-10.pdf#page=13) supports the broad corridor. [Richards et al. (2014), especially figure 2](https://doi.org/10.1177/0959683614540961) document extensive change in the delta. Do not attribute all lower branches to antiquity.

The path uses the first vertex of GRWL reach 16510 and the fourth vertex from the downstream end of 16497 as gates. The latter stops at a bend before the straight distal run in a [fish-channel district](https://vestnik.astu.org/ru/storage/download/56760#page=3). Within NL39, in UTM zone 39N, only 30 m class 126 delta water may carry the path. Cells outside a rectangle padded by 56 pixels are excluded. Dijkstra edge costs use step length times the sum of endpoint costs, each 0.15 plus 0.9 divided by pixel distance from dry ground. Both orthogonal neighbours must be wet for a diagonal step. The result favours wider continuous channels. It does not model flow or rule out past dredging.

The reference run crossed row 909 once. Clip upstream of that intersection at 48.532258 E, 46.200950 N, retaining the route to 48.877018 E, 46.023998 N. The untrimmed route used 1,518 cells. After removing collinear centres, reprojection and six-decimal serialization, all 8,750 verification samples remained on class 126. Widths use negative display defaults. No ancient widths were measured.

* Western GRWL 16402 follows the [Bakhtemir navigation works](https://www.rgo.ru/sites/default/files/maket-70-82-99.pdf#page=2). The eastern reach 16495 resembles a natural branch in the GRWL vector classification, but its tail matches the [surveyed Staro-Igolkinsky fish passage](https://kaspfilrybvod.ru/wp-content/uploads/24_2022_%D0%98%D0%94-%D0%9E%D0%A3.pdf#page=9). Both were excluded.
* The lower [Ural](https://science.nasa.gov/earth/earth-observatory/ural-river-delta-kazakhstan-5551/) reaches 16483 and 16455 cross class 86 canal pixels. No direct line is added to bridge the gap.
* The regional Terek (202) and lower Sulak (603) lead towards the Agrakhan area. Omit the modern passage through the peninsula, the separate upstream Sulak segment ending at a reservoir and any artificial bridge between the two reaches. See [Terek reorganization](https://www.persee.fr/doc/canan_0755-9232_1997_num_47_1_1722) and [changes at the Terek and Sulak mouths](https://www.isprs.org/proceedings/2005/ISRSE/html/papers/265.pdf). The Samur (331) uses the complete regional axis. Each new line is screened against reservoir and former impoundment classes.
* The [Kura delta chronology, p. 500](https://istina.msu.ru/media/publications/article/51e/c70/9634080/Kura_Delta.pdf#page=6) places the modern lobe after 1793. Remove six seaward vertices and their widths through the point immediately before 49.081150 E, 39.444530 N in stored order. That surviving vertex is a display cutoff inside model water. Separate ancient Kura and Araxes mouths remain unresolved. The unnamed Araxes-side line 621 is excluded.

## Output and audit

Append `caspian.tsv` in network format and only the four data rows of `caspian-ids.tsv` in matching order. The three new object records are in `caspian-objects.tsv`. Replace one-based network row 6352 with the single line in `kura-replacement.tsv` while retaining its ID. Applying corrections twice is unsupported.

The screen checks both ends of every input row against the main Caspian component in 45–57° E, 36–49° N. The approximate 40 km screen uses 111 and 82 km per degree of latitude and longitude. In the 16,355-row reference network it selected six of 32,710 endpoints. The same scan retained 56 regional endpoints for review, including unnamed, intermittent and possible tributary ends. The 71 rows in `audit.tsv` include these samples plus the alternative branch, Kura cutoff and seven rejected comparison reaches.

The far and near columns report bilinear samples of the original signed shore bytes. Negative values indicate local water. The corresponding component flags check cell membership with four-neighbour connectivity from 51° E, 42° N. Other columns test unsmoothed 15″ terrain at −28 m and 30″ terrain at −27.5 m with coarse water retained, then −22.5 m with reference water retained. These independent diagnostics differ from the packaged grids. For instance, the new Volga terminus has a positive coarse reference byte and a negative fine byte.

The optional `surface-audit.tsv` tests actual scenario grids with missing-value-aware bilinear interpolation and a connected-cell check. In the reference run, the lower scenario reached three of the six original ends and five of ten after changes, representing five of eight river systems. The higher scenario reached all ten. Remaining lower-scenario distances to water are approximate and do not prescribe extension lengths.

| Current endpoint | Interpolated reference bed (m) | Approximate gap at −27.5 m (km) |
| --- | ---: | ---: |
| Volga alternative | −28.46 | 0 |
| Original western and eastern Volga | outside valid rim | 15.70 and 20.51 |
| Ural | −26.34 | 6.75 |
| Atrek | −29.00 | 0 |
| Kura cutoff | −29.25 | 0 |
| Sefid Rud | −27.81 | 0 |
| Terek | −26.11 | 6.90 |
| Samur | −27.96 | 0 |
| Sulak | outside valid rim | 9.07 |

The geometry tests water contact only. Lower delta deposition, channel mobility, blockage and seasonal losses all limit interpretation. Missing passages remain unresolved.
