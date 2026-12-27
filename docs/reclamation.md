# Screening marine reclamation

This optional supplement identifies modern engineered land at selected marine sites. It includes artificial islands that existed before Landsat's 1984 baseline. It is a mask for removing the modern structure where it intersects mapped land. It supplies no ancient soundings, construction chronology, historical shorelines, or tidal habitat classifications.

## Rebuild

From the repository root, use Python 3.11 or later.

```powershell
python -m pip install requests numpy scipy rasterio "shapely>=2"
python tools/reclamation.py --cache ../TerraCache/reclamation --output ../Engineering/reclamation.tsv
```

The script downloads seven WGS84 [JRC Global Surface Water](https://global-surface-water.appspot.com/download) transitions tiles from the 1984-2021 release (v1.4, about 111 MB). Byte counts and SHA-256 hashes pin this superseded version. An existing tile must match before use. The headerless ASCII file has three tab-separated fields per line, an English site identifier, a project source URL and space-separated `longitude,latitude` vertices in degrees. Join the last vertex to the first. Multiple simple rings can represent one site. Merge overlapping evidence layers by union before applying the mask.

## Selection

The search windows in [reclamation.py](../tools/reclamation.py) only limit which observations can qualify. Each final edge follows the source grid, 0.00025 degrees per cell, nominally 30 m. Class numbers follow the [v1.4 legend](https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater).

- For recent projects, retain class 3 (lost permanent water) within the reviewed site, subject to a minimum four-connected component size. Size cutoffs separate the observed project from small unrelated fragments and are specific to these tiles. Loss alone cannot identify a human cause.
- For documented older artificial islands only, allow class 0 as well as 3 within the isolated island component. Class 0 alone supplies no evidence of a marine predecessor. The dated project records below supply that evidence. The older-island checks require the reviewed component count and separation from every window edge, except the explicit cut across the Treasure Island causeway.
- Leave seasonal, ephemeral and ambiguous water classes out. Cut polygons at hole edges for the single-ring format. Re-rasterize the pieces and require identical cells and area. The reference run yields 109,904 selected cells in 1,140 rings.

## Project evidence

| Area | Evidence and scope |
| --- | --- |
| Osaka Bay | [Kobe port history](https://www.city.kobe.lg.jp/documents/58618/20250528173030.pdf#page=10) dates the start of Port Island to 1966 and Rokko Island to 1972. Only the two detached bodies use the older-island rule. [Kobe Airport](https://www.city.kobe.lg.jp/documents/45374/2009_gaibukansa.pdf#page=25) and [Kansai Airport](https://www.kansai-airports.co.jp/en/sustainability/environment/seaweed-bed/) use lost permanent water. |
| Tokyo Bay | The [metropolitan government's aerial record](https://www.kankyo.metro.tokyo.lg.jp/resource/landfill/photo/chubou_air/) documents inner and outer Central Breakwater landfill from 1973 and 1977. The two detached bodies use the older-island rule. The [offshore extension at Haneda](https://www.pa.ktr.mlit.go.jp/kyoku/history/pdf/2-5.haneda.pdf#page=3) uses lost permanent water only. The grid cannot distinguish every pier from fill. |
| California | [San Francisco geotechnical report](https://media.api.sf.gov/documents/TI_Sub-Phase_Application_3_Book-Revision_1_-_reduced.pdf#page=123) documents 1930s Treasure Island fill over a natural bay shoal. Stop at 37.8155 N to protect natural Yerba Buena Island. Sand shoal elevation and tidal exposure remain unknown. The [State Lands Commission](https://www.slc.ca.gov/wp-content/uploads/sites/355/2018/10/Offshore-California.pdf#page=8) identifies four artificial THUMS islands off Long Beach. All five use the older-island rule. |
| Dubai | [NASA imagery over time](https://science.nasa.gov/earth/earth-observatory/world-of-change/dubai/) and the [archipelago survey](https://science.nasa.gov/earth/earth-observatory/artificial-archipelagos-dubai-united-arab-emirates-42477/) document Palm Jumeirah, Palm Jebel Ali and The World. Narrow fronds and low sandbanks are only partly resolved. |
| North Sea and Strait of Gibraltar | The respective operators describe reclamation at [Rotterdam Maasvlakte 2](https://www.portofrotterdam.com/sites/default/files/2023-03/widening-the-yangtze-canal.pdf#page=1) and [Tanger Med 2](https://www.tangermed.ma/wp-content/uploads/2023/10/ACTIVITIES-REPORT-2019.pdf#page=37). The mask includes the main detected seaward additions. |
| Botany Bay | [Airservices Australia](https://www.airservicesaustralia.com/wp-content/uploads/2025/02/20200908_Sydney-Control-Tower-HMPAPPs.pdf#page=32) describes Sydney Airport's third runway completed in 1994 on reclaimed bay land. Only the offshore water-loss component qualifies. |

This list is deliberately incomplete. Do not apply the older-island rule to nearby mainland, natural islands, wetlands or mixed reclamation. No algorithm here reconstructs the earlier submarine relief. A shallow-water appearance is a display assumption. Geolocation error, sediment movement, changing tides and the date of the base terrain can leave small artifacts.

## Reuse and attribution

**Source: EC JRC/Google**. Modified Copernicus Global Surface Water v1.4 transitions, European Commission Joint Research Centre. The [data provider](https://global-surface-water.appspot.com/download) permits free use and requires acknowledgment. Keep this credit in published maps and cite the dataset and Jean-Francois Pekel, Andrew Cottam, Noel Gorelick and Alan S. Belward, [High-resolution mapping of global surface water and its long-term changes](https://doi.org/10.1038/nature20584), Nature 540, 418-422 (2016). Project publications provide supporting evidence only. No source figures or photographs are distributed.
