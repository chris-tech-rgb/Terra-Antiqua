# Thematic maps

The additional materials in [themes.hlsl](../src/themes.hlsl) use the same geographic position, reconstructed surface and shore coverage as the main view. Switching materials leaves the mesh in place. A river stroke or label drawn later can change the visible colour. See [reference river axes](river-axes.md) for the limitations of channel positions.

Gray `717A80` denotes unavailable or inapplicable values. Ocean-only themes carry softly shaded gray land for orientation. Land themes retain subdued water. A gray area cannot establish that the mapped quantity was zero. All numeric gradients interpolate piecewise between the following display colours, clamping at the endpoints. Colour values are hexadecimal RGB before contour strokes and local shading.

## Map settings

Open **Map settings** below the legend or use **Map key** in the toolbar. The contour and vegetation panels start expanded. Click a number, type a whole value, then press Enter or choose **Apply**. Escape discards the draft. The minus and plus buttons step through values. For a category, use the arrows or click the name to cycle through the options. **Reset** restores this map's defaults without moving the camera or changing the date. Display choices survive map switches for this session.

A range keeps the original colour scale. Values outside the inclusive limits are dimmed. At the outermost allowed setting a bound reads **No limit**, so extreme values remain visible. Range controls start with both ends open. Class selectors start at **All classes** and dim other groups when a class is selected. These display controls do not resample the terrain. The Evidence filters also affect Records and the visibility of interpreted overlays.

| ID | Map | Controls |
| --- | --- | --- |
| 0 | Natural | Surface texture and water reflection intensity, each 0–200%, default 100% |
| 1 | Relief | Land and depth colour scales, each 10–400%, default 100%. Increasing a scale spreads the same palette over more metres. |
| 2 | Water | Magnitude at full colour, 1–50 m, default 12 m. Local change tint, 0–100%, default 100%. |
| 3 | Evidence | Sample sites only and selected date, both off initially. Sample sites only also suppresses generalised shore diagrams and indicative river strokes. |
| 4 | Contours | Automatic spacing or a fixed interval of 1–5,000 m |
| 5 | Hillshade | Light azimuth 0–359° clockwise from north and altitude 1–90°, initially 315° and 45° |
| 6 | Slope | 0–90° |
| 7 | Aspect | Eight downslope directions |
| 8 | Ocean depth | 0–12,000 m |
| 9 | Land and water | Land, marine or inland surface. Indicative river strokes are a separate overlay. |
| 10 | Relative sea level | −10,000 to 10,000 cm. A 10 cm button step is 0.1 m on the legend. |
| 11, 12 | Annual and warmest-quarter temperatures | −100 to 60 °C for each field independently |
| 13 | Precipitation | 0–30,000 mm/year |
| 14 | Potential vegetation | Nine model groups and a choice between smooth display colours and source cells |
| 15 | Forest cover | 0–100% |
| 16 | Warm-season contrast | 0–100 °C |
| 17 | Local relief | Sampling radius 1–100 km, default 5 km |
| 18 | [Roads](roads-and-voyages.md) | Location grades, date limits and optional cross-period reference lines on relief |

## Terrain and water

| ID | Theme | Legend values | RGB stops |
| --- | --- | --- | --- |
| 4 | Elevation with contours, m | 0, 200, 500, 1500, 3000, 5000 | 497967, 87A96C, C3C778, D8AD69, AF7758, F1E9DA |
| 5 | Hillshade, diffuse brightness | 0, 1 | 223145, F4EDDA |
| 6 | Slope, degrees | 0, 5, 15, 25, 40, 60 | F4EFCE, BDD796, 65AF88, E1B858, D67243, 873844 |
| 7 | Downslope aspect | N, NE, E, SE, S, SW, W, NW | 5178BD, 4AB2BC, 6FC784, CBC765, E29F4C, CC6057, A35A94, 7760AD |
| 8 | Marine reference depth, m | 0, 50, 200, 1000, 3000, 6000 | B4E7DA, 66C7C8, 329BBF, 2463A6, 1B3872, 101D42 |
| 9 | Surface class | Land, marine water, inland water | E5DBBE, 246590, 40BBC1 |
| 10 | Modelled relative sea level, m | -10, -3, -1, 0, 1, 3, 10 | 344991, 4F88BF, 91C9D6, EEEADB, EAC086, DB7956, 953F4D |
| 17 | Local elevation range, m | 0, 100, 300, 750, 1500, 3000 | F4EDC9, BAD08A, 62AB8E, 3D8793, 505F91, 573965 |

**Contours.** The illuminated elevation ramp uses the selected surface height in metres before any visual height exaggeration. **Auto** chooses 50 m below 60 km camera distance, 100 m from 60 km, 250 m from 250 km, 500 m from 1,000 km and 1,000 m from 4,000 km. Entering a number locks the interval across zoom levels. The adjacent buttons use 1, 2, 5, 10, 20, 25, 50, 100, 200, 250, 500, 1,000, 2,000 and 5,000 m presets. Choose **Auto** to resume adaptive spacing.

Every fifth contour receives a stronger stroke. The shader estimates the local elevation gradient in metres per screen pixel and softens each edge across a pixel. Closely packed lines fade, retaining progressively sparser multiples of five as the view widens or slopes steepen. Flat plateaus have no stroke. Zoom in to see more of the selected interval. A 1 m setting can show interpolated levels far below the resolution or vertical accuracy of the [loaded relief](relief.md). It cannot establish the historical position of a bank, path or structure.

**Slope and aspect.** The shader takes centred east-west and north-south height differences one grid sample either side of the location. It accounts for longitude convergence and uses a spherical radius of 6,371 km. It blends [loaded relief](relief.md) gradients at tile margins and uses valid basin or local elevation data when available. These calculations omit visual height exaggeration and special water-level overrides. Coarser grids smooth short slopes, and changing the relief source can change the measured gradient. The outer 0.025 degrees near each pole are excluded. Hillshade starts with a source at 315 degrees azimuth, 45 degrees above the horizon. Light settings affect the rendered illumination independently of date. Aspect sectors extend 22.5 degrees either side of their compass bearing. Slopes below one degree have no displayed aspect.

**Depth and relative sea level.** Both themes require displayed water plus marine influence above one half on both the displayed and underlying grids. The [bathymetry](bootstrap.md#sources-and-interpretation) ramp shows the negative of nonpositive ETOPO reference height, including available relief corrections. Positive terrain beneath an interpreted water mask has no reported depth. There is no inferred lake depth. The [relative sea-level model](https://doi.org/10.21942/uva.20029991.v2) is read directly from the selected 3000, 2500, 2000 or 1500 BP field, independent of any local surface override. These estimates describe spatial variation in the model. They cannot substitute for a dated shoreline survey.

**Elevation range.** Take the maximum minus minimum unexaggerated ETOPO height among the centre and eight geodesic destinations at the selected radius, spaced at 45-degree bearing intervals. The sample circle wraps across the longitude seam. Offshore samples can include seabed relief. The range is a nine-sample statistic. It does not evaluate all points inside a disk or compute a terrain ruggedness index (TRI).

## Climate and vegetation

| ID | Theme | Legend values | RGB stops |
| --- | --- | --- | --- |
| 11, 12 | Annual mean and warmest-quarter mean, degrees Celsius | -30, -10, 0, 10, 20, 30, 40 | 493F89, 4E83BB, 8FCDD1, DDE6B2, F8CC75, E67B4D, A6374C |
| 13 | Annual precipitation, mm | 0, 250, 500, 1000, 2000, 4000 | D2A057, F4D99B, D3E3AE, 6BC1AD, 337DA5, 393A82 |
| 15 | European forest cover, percent | 0, 20, 40, 60, 80, 100 | EDDDA4, D2CF78, 98BB69, 5A9D68, 267B61, 104C49 |
| 16 | Warmest-quarter mean minus annual mean, degrees Celsius | 0, 5, 10, 15, 20, 25 | 294A77, 3D8CAA, 82CBB7, E5D773, E9904D, AD4256 |

The [CHELSA-TraCE21k fields](climate.md) represent modelled century averages at four nominal ages spaced 500 years apart. Linear interpolation between windows supports the date slider. BIO10 describes the warmest consecutive three months at each location, including in the Southern Hemisphere. Material 16 subtracts BIO01 from BIO10. This difference cannot determine the coldest quarter or a daily extreme. Climate support is checked in the nearest five-arcminute cell. The themes use the stored model fields directly, without visual lapse corrections or fallback values.

**Material 14** maps [BIOME4 potential vegetation](vegetation.md#global-potential-vegetation) in broad groups. Vegetation supported by climate may differ from actual land use. The shader selects the nearest available age, using the older field for ties. **Source grid** displays the containing cell. The same cell controls filtering and the point readout. **Smooth colours** blends the palette in a 4 × 4 cubic B-spline footprint, normalising over valid cells and wrapping longitude. Only the nearest four samples determine support for a colour transition. With all groups visible a coarse empty cell can take part in this transition on land where the finer shoreline grid also detects sea in the cell. Five checks across its footprint can miss narrow inlets. A patch with no contributing neighbour stays grey. This visual estimate supplies no class, observation or extra resolution. The red, green and blue bytes of the integer texture in slot 37 encode 3000, 2000 and 1000 BP. A source cell with no support is coded zero regardless of any nearby colour padding.

| Group | BIOME4 IDs | RGB |
| --- | --- | --- |
| Tropical forest or woodland | 1-3 | 176A4B |
| Temperate and mixed forest | 4-8 | 58904E |
| Cold forest and taiga | 9-11 | 326C69 |
| Savanna, open woodland and parkland | 12, 15-18 | 9FB665 |
| Dry shrubland | 13-14 | CB9958 |
| Grassland | 19-20 | D5CE78 |
| Desert or barren terrain | 21, 27 | E8BD84 |
| Tundra | 22-26 | A096B7 |
| Land ice | 28 | E5F6FD |

**Material 15** reads the [Zanon et al. pollen reconstruction](vegetation.md#european-forest-cover). Its seven 250-year windows span 3000 to 1500 cal BP. The nearest grid cell must have support in every contributing time window. Spatial interpolation excludes missing values before linear interpolation through time. The point reader uses the same interpolation. Zero percent is a valid estimate. In the unfiltered view, a partial sampling footprint near coastal waters fades toward grey on the supported side. The blend depends on the distance to an adjoining missing cell, using marine support checked up to two forest cells away on each axis. Valid cell centres retain the original colour. Unknown cells stay grey. This display treatment changes no percentage. A displayed cell represents an interpolated regional estimate and cannot locate an individual pollen core, tree or historical clearing.

## Verification

The native [map settings checks](../src/contour_test.h) exercise all 19 maps through the desktop interface. They compare unlabelled colour buffers and depth for fine contours and vegetation display modes, check invalid and signed input, and capture the compact settings in both languages when translations are available. The report records changed pixels and per-view reset results. A passing check tests the display and controls. It cannot certify historical geography or the accuracy of the underlying grids.


## Coastal and time regression

Run `--verify-map-time` with the full local data in an isolated output directory. It captures the Aegean in every map, compares 1000 BCE, 1 CE and 500 CE, and writes closer views of Crete, Corinth, the coast near Rome and the Venetian lagoon. Counts of exact grey pixels are a diagnostic. Other masks or shading can yield the same colour. Pixel differences include changes in shared water, relief and overlays. Check the source schedule above before attributing a change to the main variable.
