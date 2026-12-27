# March and September cryosphere references

The four local files describe century-scale model climatologies. TraCE-21K-II supplies the primary marine field. The original TraCE-21ka simulation supplies land snow and a marine fallback. Their land masks differ even where their grid coordinates agree. Each simulation contributes its own numerator and supporting surface fraction. Keep the sea and land effects independent of reconstructed coastlines, terrain, river depth and glacier surfaces.

## Rebuild

Use 64-bit Python 3.11 or later, NumPy, SciPy and Requests. Choose an output directory separate from the application for review.

```sh
python -m pip install numpy scipy requests
python tools/sea_ice.py --cache ../TerraCache/seasonal --output ../Seasonal
```

The [generator](../tools/sea_ice.py) uses public HTTPS byte ranges. It caches 354,933,572 bytes of source metadata, coordinates, land fractions and monthly records. Complete century blocks let the reader validate all calendar entries even though only two months are exported. The reader checks HTTP ranges, lengths, SHA-256 digests, coordinate agreement, monthly sequence, model chronology and value limits. Each range is specific to a published NetCDF classic file layout. A changed upstream release requires rechecking its metadata and layout before changing any digest or byte offset. A second run can use just the verified cache.

Each file contains **360 × 180 × 4 unsigned bytes**, 259,200 bytes total, without a header. Texels run west to east and rows north to south. Centres run from 179.5° W to 179.5° E and from 89.5° N to 89.5° S. Use linear RGBA8 UNORM, with periodic longitude and clamped latitude. Alpha stores a fourth time slice. Use all four channels as scalar model values.

| Files | Value after UNORM decoding |
| --- | --- |
| `sea-ice/March.rgba`, `sea-ice/September.rgba` | Fraction of the model marine area under sea ice, 0 to 1 |
| `snow/March.rgba`, `snow/September.rgba` | Land snow water equivalent (SWE), 0 to 1 metre, rounded to about 3.92 mm steps |

| Channel | Nominal age (years BP) | Model years included, older to younger |
| --- | ---: | --- |
| R | 3000 | 3050 through 2951 BP |
| G | 2500 | 2550 through 2451 BP |
| B | 2000 | 2050 through 1951 BP |
| A | 1500 | 1550 through 1451 BP |

Each value averages 100 occurrences of the selected calendar month. The archives use a 365-day calendar. The TraCE-II sequence begins with January at −22 ka. Its records are labelled at the beginning of a model month. The earlier TraCE series uses end-of-month offsets and includes an explicit date field, which the generator checks separately. The year BP convention uses 1950 as reference. Interpolation between nominal ages is a display choice. It cannot reconstruct a particular winter or a sharp change on a named date. March and September refer to the same calendar months everywhere. Seasonal phase reverses across the equator. Neither month necessarily captures the local annual extreme.

## Grids, tests and interpretation

The source atmospheric fields have 96 longitudes at 3.75° spacing and 48 Gaussian latitudes, approximately 87.16° S to 87.16° N. The reader interpolates each numerator and its supporting area separately in longitude and latitude. Longitudes wrap through 360°, and the nearest latitude ring supplies a zonal mean at each pole. Dividing after interpolation avoids treating the opposite surface class as open water or snow-free land. The 1° grid is display sampling only.

* **Sea ice.** Divide mean ICEFRAC by mean (1 − LANDFRAC) where ocean support is positive, allowing for the fallback below. Use only over marine water. Never turn marine ice into dry terrain or apply it to inland lakes. A fraction describes aggregate simulated area, without individual floe positions, ice thickness or evidence of safe travel.
* **Land snow.** SNOWHLND is water equivalent in metres. In these files it is zero at sea, and even saturated mixed cells approach the land fraction times one metre. Estimate land-area SWE by dividing the mean field by the block's land fraction before clipping to the displayed range. The two source blocks each use their own first land field. Each of the 4,800 monthly snow grids is checked against its block's support. This normalization is an interpretation. It cannot recover local snow depth, density, fractional snow cover or a glacier boundary.
* **Support limits.** For either grid, an absent supporting area is encoded as zero. There is no separate validity channel. The source land masks are too coarse to distinguish many islands, inlets or narrow ridges. Avoid inferring a snow-free or ice-free observation from a zero. Over land apply temperature and relief constraints separately. Near 180° and 65° N some land model cells approach one metre SWE even in September. This saturation should never force an opaque year-round white surface.
* **Checks.** In the tested build, the ocean March values at ±179.5°, 66.5° N are 248–249 and September values are 3–4 in byte units. At 179.5° E, 66.5° S, March gives 52–56 and September gives 229–230. These checks exercise cyclic interpolation and hemispheric seasonality independent of the application's marine mask. At 45.5° E, 56.5° N, land SWE gives March 37–39 and September 0.

## Marine gaps and transitions

The TraCE-21K-II land fraction reaches 1 across part of the Barents and Kara seas. For example at 76.07° N, 30° E the primary run has no ocean area, while the original run has no land. A zero in the primary ICEFRAC at such a location offers no evidence of open water. The generator checks each of the 4,800 original ICEFRAC grids against the same run-specific land field used for snow. It takes the monthly mean from exactly the same century as the primary field.

1. Interpolate each simulation's pair of ice fraction and ocean fraction to the display grid. Call the ocean fractions P for the primary and A for the alternate. Treat fractions of at most 0.000001 as absent.
2. Where P is absent and A is present, use the alternate pair. Where A is absent, retain the primary pair. The first condition defines the gap cells.
3. In the overlap, let d be the Euclidean distance to the nearest gap in 1° grid cells, wrapping longitude. Define S(x) as the cubic smoothstep x²(3 − 2x) after clamping x to [0, 1]. The alternate weight is S(1 − d/4) × S(1 − 2P). This leaves every sample with P ≥ 0.5 or d ≥ 4 unchanged. Four grid cells approximate one atmospheric grid interval in angular coordinates.
4. Multiply both primary components by one minus the weight. Multiply both alternate components by the weight times min(1, P/A). This cap keeps large differences in marine support from swamping the outer transition. Sum the paired terms, then divide the combined ice numerator by its ocean denominator and quantize.

The taper is a display convention. Neither simulation settles the true position of an ice edge, and the runs can disagree substantially in September. Gaps left by both simulations still encode zero. The marine renderer must supply its own water mask.

In the checked source release, this procedure adds ocean support to 2,078 grid cells per month and age before applying a coastline. All 276 samples centred inside 26–95° E, 72–76° N gain support. At 35.5° E, 74.5° N, March gives [253, 253, 253, 253] and September [208, 220, 217, 213] in age order. The snow grids remain byte-identical to the prior single-source land output. [Seasonal checks](../tools/check_seasons.py) verify the regional samples, age order, dateline and opposite seasonal cycles in a staged edition.

## Use in a local edition

Start with a working copy of a compatible full edition outside the live directory. Give the copy a new version. Copy the two files under `sea-ice` to the root of this copy as `ice-march.rgba` and `ice-september.rgba`. Copy the other two as `snow-march.rgba` and `snow-september.rgba`. The four grids are optional as a set. A partial set fails validation. Preserve the other files and add the new credits to the edition sources.

An optional local record has category 16 in the research object table. The tab-separated columns are id, category, lon, lat, en, zh, region, aliases and source URL. Provide exactly one row per such ID in ice-notes.tsv, with the header id, en, zh separated by tabs. The notes contain the regional interpretation and limits in each local language. These entries do not set ice geometry. Keep translations and any restricted data local.

Run tools/check_seasons.py with --climate pointing to the installed climate directory and --pack pointing to the copy. Follow the normal tools/editions.py create, validate, preview, install and verify steps. When restoring a program that predates category 16, roll the edition back first.

## Optional thin snow and shelf context

The [display support pack](snow-support.md) adds six files as a set alongside the original four. With this pack present, the viewer uses a bounded monthly response in place of the earlier 2 to 65 mm smoothstep for seasonal ground colour. The reported water equivalent still comes from the original mean. The warm-season survival term continues to use the original store.

The optional field estimates concentration in gaps with neighbouring marine support. South of 60 degrees S, broad modern shelf support is combined with a positive surface or a snow store. A pale, less textured tint signals possible floating ice. This static interpretive aid cannot identify the ice front, a polynya or a grounding line in a given year. A [snow petrel deposit study](https://doi.org/10.1017/S0954102026100662) suggests summer foraging close to the eastern Weddell pack edge at approximately 1730 to 1370 cal BP. Only the portion starting around 220 CE and ending at the atlas limit of 500 CE overlaps the selected window. It supplies qualitative context for the open ocean.

## Rendering choices

The natural globe blends the four age channels between neighbouring reference ages and holds the nearest end outside the brackets. Texture breaks up the edge colour at intermediate concentrations. The model supplies no individual floes. Sea ice appears only over marine water poleward of 35 degrees. Neither the sea mask nor the water surface elevation changes with the month.

Persistent snow colour uses local warmest-quarter temperature and relief. The lapse adjustment is 5.5 degrees Celsius per kilometre relative to the climate grid, limited to a 12 degree adjustment in either direction. The snow store can strengthen cold upland caps. Seasonal lowland whitening depends on a cold-season proxy of twice the adjusted annual temperature minus the adjusted warmest-quarter temperature. Its influence rises between 20 and 52 degrees in the colder hemisphere. A wet highland allowance compensates for mountain tops lost in the model grid. The Antarctic interior also has a broad elevation rule south of 68 degrees S above 350 metres. These are visual estimates. They do not measure ice thickness or map individual glaciers. Above the northern temperature grid limit, fallback shading has no local temperature support. See the [dated evidence notes](land-ice.md) and [thermal data limits](climate.md).

## Credit and rights

**Marine input.** Credit the Transient Climate Simulation Lab, University of Wisconsin–Madison, [TraCE-21K-II monthly archive](https://trace-21k.nelson.wisc.edu/portal.html), [ICEFRAC](https://ccrlab21.aos.wisc.edu/~fenghe/pub/TraCE-21K-II.monthly.ICEFRAC.nc) and [LANDFRAC](https://ccrlab21.aos.wisc.edu/~fenghe/pub/TraCE-21K-II.monthly.LANDFRAC.nc). The source metadata requests citation of He, F. and Clark, P. U. (2022), [Freshwater forcing of the Atlantic Meridional Overturning Circulation revisited](https://doi.org/10.1038/s41558-022-01328-2), *Nature Climate Change* 12, 449–454. The inspected portal and NetCDF metadata give no explicit redistribution grant. Keep these inputs and derivatives local unless the provider permits redistribution.

**Land and supplemental marine inputs.** Credit Otto-Bliesner, B. and Rosenbloom, N. (2021), [Simulation of the Transient Climate of the Last 21,000 Years (TraCE-21ka)](https://doi.org/10.5065/CXB5-TV56), NSF National Center for Atmospheric Research. The [GDEX collection](https://gdex.ucar.edu/datasets/d651050/) identifies [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Use the [main atmospheric monthly series](https://gdex.ucar.edu/datasets/d651050/filelist/112/), SNOWHLND, LANDFRAC and ICEFRAC runs 33 and 34. The generator reads bounded ranges of [ICEFRAC run 33](https://tds.gdex.ucar.edu/thredds/fileServer/files/d651050/TraCE/TraCE-Main/atm/proc/tseries/monthly/ICEFRAC/trace.33.03200-02401BP.cam2.h0.ICEFRAC.1880101-1960012.nc) and [ICEFRAC run 34](https://tds.gdex.ucar.edu/thredds/fileServer/files/d651050/TraCE/TraCE-Main/atm/proc/tseries/monthly/ICEFRAC/trace.34.02400-01401BP.cam2.h0.ICEFRAC.1960101-2060012.nc). Retain the credit, link and notice that these fields have been seasonally averaged, surface-normalized, interpolated, clipped and quantized, with marine data combined as described above. The NCAR licence applies to that collection only.

## Distinguishing model support

Build the optional provenance pair beside the existing seasonal grids using the same cached model slices.

    python tools/marine_support.py --cache ../TerraCache/seasonal --edition ../Review --output ../Review

The tool checks the eight baseline and neighbouring fields and the gap map before writing. The 360 by 180 RGBA channels of marine-context.rgba store the secondary contribution after area normalization, neighbour support, unresolved gaps and the model ocean footprint. Each byte of marine-trace.u8 flags positive signals rounded to zero, in slice order for March and then September. This keeps trace amounts distinct from a model mean of zero. Spatial sampling uses the same longitude wrap and latitude taps as rendering. Attenuation near inland water and subdued tints for secondary and nearby estimates affect appearance only. Shade cannot measure local ice concentration. Lake and river ice are outside this model.

Among 43,322 marine centres in the reviewed grid, 42,429 had primary support and 762 depended entirely on the alternate ocean mask. Of 131 centres with neither, 121 were reachable by the existing neighbouring-cell kernel. Ten were unresolved, all in the Ronne sector. Floating shelf support is evaluated separately.

Near 3.5 E, 52.5 N at 2000 BP in March the primary marine footprint is about 0.00021. Its ice numerator is zero. The supplementary ocean footprint is about 0.586 with an ice fraction near 0.47. The taper can give a substantial regional signal without local sea-ice evidence. At 5.5 E, 53.5 N the primary run has no marine support. Supplemental typical March fractions are roughly 0.33, 0.51, 0.54 and 0.36 from oldest to youngest. September is zero or below byte precision. These are outputs from broad climate cells. The tidal connection proposed for the northern Flevo lake around 500 BCE by Vos and Knol (2015) gives no monthly ice observation. Do not interpret an ocean to lake colour change as an ancient ice edge.
