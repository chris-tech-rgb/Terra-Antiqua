# Lower Nile floodplain colour

The natural-colour view uses an olive to dark green tint for low ground that could support seasonal vegetation through river flooding. This is a regional visual estimate. It leaves elevation, shoreline, open water and mapped channel geometry unchanged.

## Evidence

Stanley and Warne relate accumulation of fine alluvium to overbank deposition and changing distributaries in their [delta sediment study](https://doi.org/10.1038/363435a0). Their [dated-core synthesis](https://doi.org/10.1126/science.260.5108.628) describes changes in sediment supply, subsidence and the effects of modern flow regulation. The catalogue also links [Stanley and Warne (2007), figures 2.9B and 2.10C](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Egypt-Libya/NileDelta/NileDelta-Stanley2007.pdf#page=11). Those northern delta and Canopic reconstructions represent different periods. They support a broad distributary plain but cannot supply an annual vegetation map for the whole valley.

## How the colour is estimated

The shader compares terrain to a broad downstream elevation trend. A check of the [ETOPO 2022](https://doi.org/10.25921/fd45-gt74) reference grid used here places river-adjacent cells near 85 m at 25 degrees north, 40 m at 28 degrees and 20 m near 30 degrees. These samples guide a gradual lowland filter. The slope input is rise over run.

In the confined valley, the tint fades on steeper sides and with increasing distance from the [generalised river axis](waterways.md). The proximity input falls from one at the axis to zero four grid cells away. Near the delta apex the weighting shifts towards flat, low terrain across a widening area, since older branches could supply water far from surviving channels. Broad geographic fades prevent unrelated lowlands around Suez from receiving the valley treatment. Small variations in colour suggest mixed alluvial surfaces.

The numerical thresholds and colours are display choices. They do not estimate flood frequency, depth, crop cover, salinity or historical limits of cultivation. The tint has no annual date. A modern DEM can include altered channels, embankments and settlement surfaces. The local dated studies retain their own limits and evidence.
