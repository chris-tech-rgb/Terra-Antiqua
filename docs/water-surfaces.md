# Inland shores, channels and junctions

The same globe, shore sign, terrain and camera feed all maps. The [dated research edition](water-history.md) supersedes the background network for selected regions and times. A local dated inundation model takes precedence. Press **R** to toggle the estimated channels. Direct evidence suppresses them. These are illustrative surfaces draped over the relief. They do not cut an invented bed or provide water depth, navigation or flow direction. The Evidence material uses a broken accent. The reference geometry is shared across the time window unless a local model overrides it.

## Datum and shore geometry

The global distance field combines coasts and lakes. Previously a one-cell extension of the lake class decided where the sea-level correction applied. It missed rivers and some dry cells on the landward side. A dry cell just outside that extension could be displaced by hundreds of metres.

The renderer now derives a continuous marine influence field. For each 1/40-degree cell, find the Chebyshev distance to explicitly marine and inland water centres through five cells, wrapping longitude. The marine term is full at distances 0 through 3, falls to two thirds and one third at 4 and 5 and is zero beyond. A closer lake cancels it. Equal distances halve it. The shader samples the resulting byte values bilinearly. This is a numerical blending rule. Away from the sea, both banks and water retain the local vertical reference. Inland water colour no longer changes at an arbitrary elevation threshold. Mixed coasts, lagoons and isolated channels still need independent evidence. See the [audit](lake-audit.md).

The optional close-range margin file uses the [screened lake and dam inventory](waterways.md). Natural basins are generalised, rasterised at 240 samples per degree, and converted to rounded signed distances. Each degree tile contains up to 100 non-default blocks. The file stores no imagery. Six times the linear sampling of the global field improves rendering only. At the equator the interval is about 460 m. The field refines a band near an already estimated inland shoreline and fades to the global grid between 110 and 245 km of camera distance. Without a dated level and a bed survey, water follows local relief. The underlying lake extent, dating and modern engineering exclusions may be wrong.

## Width and form

The [valley pass](valley-axes.md) moves eligible reference paths toward the floor of a continuous valley. It retains original terminals and junctions in the output. See [lake outlets](river-axes.md) and [estuary contacts](estuary-contacts.md) for separate short display connections.

The scale file uses Allen and Pavelsky (2018), [Global extent of rivers and streams](https://doi.org/10.1126/science.aat0636), [GRWL deposit](https://zenodo.org/records/18624542), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). This processing adapts modern measurements as broad constraints on an environmental interpretation.

- Use only river-class reaches with ordinary flags, at least ten measured pixels and a median width from 30 to below 3,500 m. Exclude tidal reaches, canals, lakes, reservoirs and ambiguous flags. Match by spherical proximity and direction. Discard isolated hits. A nearby parallel arm can still be confused with the intended channel.
- The optional 30 m raster check uses the projection recorded by each tile. For reaches with median widths of 90 to 2,500 m, test a perpendicular cross section at the matched GRWL centre. Require contiguous river pixels crossing the centre and bounded by two edges. Reject implausible departures from the reach median. Blend the local proxy with that median and smooth along the path. The source describes the mask as an intermediate product without independent validation.
- Short unmatched intervals taper toward three schematic sizes (115, 63 and 34 m by map priority). These are graphical choices. Positive and negative scale values in the fourth TSV field distinguish matched vertices from transitions or fallbacks. The first three fields follow the original axis file.
- The renderer combines tapered cross sections before drawing margins. At close range, overlapping branches contribute to a rounded union. The small edge variations, bank tint and dark channel centre are visual estimates. A visibility floor exaggerates narrow rivers at distance. Local slope alone can no longer hide indicative channels.
- The local run matched parts of 4,967 of 9,237 paths. It screened 83,351 local transects before rejecting isolated matches. These are input counts. Suspected ridge crossings remain. Gaps around reservoirs, shifting deltas or incomplete source coverage do not imply underground flow.

## Reproduce locally

Start with the [engineering tools](engineering.md), including the water cache, original grids, screened axes and delta mask. Use Python 3.11 or later with the dependencies in [waterways](waterways.md) and [valley checks](valley-axes.md). Download the two named zip files from the linked GRWL deposit. The scale generator checks their byte digests.

~~~powershell
python -B tools/lake_margins.py ../TerraCache/waterways ../Stage/lake-margins.bin
python -B tools/valley_axes.py --data ../TerraDesktop/Data --water ../TerraCache/waterways --output ../Candidates/Valleys/river-axes.tsv
python -B tools/channel_scales.py ../Candidates/Valleys/river-axes.tsv ../TerraCache/GRWL_summaryStats_V01.02.zip ../Stage/channel-form.tsv --mask ../TerraCache/GRWL_mask_V01.01.zip
~~~

Generate the independent [estuary contacts](estuary-contacts.md) from the original screened axes. Install the three outputs in the existing local Data/engineering directory with their attribution records. Leave river-axes.tsv unmodified as a fallback. When present, channel-form.tsv replaces it for rendering. Derived data and local translations are not distributed here.

Run the executable with **--verify-lakes** in a separate test folder. It writes oblique views, a table of camera positions, depth agreement checks and the actual 103,680,000-byte marine texture to Lakes. Run the [global audit](lake-audit.md) with **--weight** pointing to that file. Repeat the ordinary desktop and zoom tests. Inspect junctions and opposite banks at close range under tilt. These tests cannot establish the historical position of every river or shore.
