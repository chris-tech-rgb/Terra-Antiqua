# External map comparison: the lower Rhine and Meuse

The two reconstructions agree on the broad appearance of a river corridor through peatland towards the southwest. They differ over the Lek. In the **100 CE** view the Terra Antiqua network already runs through the Lek probe below, while the national atlas still maps peatland there. This is a reason to flag the timing of the branch for review. The comparison does not establish when that particular channel first carried water.

## Sources and time alignment

The external maps are the [500 BCE](https://www.atlasleefomgeving.nl/nederland-500-voor-chr) and [100 CE](https://www.atlasleefomgeving.nl/nederland-100-na-chr) entries in Atlas Leefomgeving. They present P. Vos, M. van der Meulen, H. Weerts and J. Bazelmans (2018), *Atlas van Nederland in het Holoceen*. The [Dutch national catalogue record](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/c63138f8-775a-4ca2-907c-31f44bd2abf4/formatters/xml) credits the Rijksdienst voor het Cultureel Erfgoed (RCE), TNO and Deltares, identifies [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) and cautions against reading national cartography as precise local geography.

The local comparison used the installed `HarbourAtlas2` edition. Its `channels-dated.tsv` and `exclusion-dutch.tsv` were byte-identical to the seasonal staging copies at review. Its [regional generator and time table](rhine-channels.md) use [Cohen, Stouthamer, Pierik and Geurts (2012), Utrecht University](https://doi.org/10.17026/dans-x7g-sjtw), CC BY 4.0. These are schematic axes derived from areas occupied by migrating channels. Multiple lines can belong to one branch. The nominal 100 m stroke is a display choice.

| Atlas date | Local display window | Local source slice | Selected line records |
| --- | --- | --- | --- |
| 500 BCE | 774–475 BCE | T2500, approximately **650 BCE** | 258 active, 2 possible |
| 100 CE | 26–200 CE | T1900, approximately **100 CE** | 207 active, 2 possible |

The earlier pair differs by roughly 150 years. The T codes use radiocarbon ages. Calendar equivalents come from the authors' time table. The window boundaries in the application are midpoint choices. The national and regional compilations may draw on overlapping Dutch field evidence. Treat this as a cross-check between portrayals, with no presumption of independent observations.

## What the maps show

Read the complete RCE map groups for [500 BCE][early] and [100 CE][late]. The watercourse line sublayer alone omits broad water polygons. The table combines the national map's local feature responses with the approximate distance to the nearest **active** local axis in the respective view. A feature response can include more than one class close to a boundary. Coordinates identify repeatable probes, with no implication of ancient positional accuracy.

| Probe (longitude E, latitude N) | National map, 500 BCE → 100 CE | Local nearest active axis, earlier → later |
| --- | --- | --- |
| Hollandse IJssel corridor, 4.630, 51.970 | Peat → floodplain class and inland water | About 14 km → within 1 km |
| Same corridor, 4.750, 52.006 | Peat → floodplain class | About 8 km → within 1 km |
| Same corridor, 4.854, 52.018 | Peat → floodplain class and inland water | About 5 km → within 1 km |
| Lek, 4.936094, 51.959491 | Peat → peat | About 9 km → on a drawn axis |
| Old Rhine, 4.716846, 52.106447 | Inland water → floodplain class | On a drawn axis in both views |
| Linschoten, 4.900124, 52.057354 | Floodplain class and a watercourse → floodplain class | On a drawn axis in both views |

The national legend groups salt marshes and river plains in a single class (`kwelder`). A response in this class alone cannot confirm an open channel. The national peat polygon at the Lek probe cannot rule out a narrow stream either. The [first-millennium synthesis, section 3.2](https://www.cambridge.org/core/journals/netherlands-journal-of-geosciences/article/landscape-changes-and-humanlandscape-interaction-during-the-first-millennium-ad-in-the-netherlands/3664067EC3153C9C9B99EBB4871CB770) places the development of the Hollandse IJssel and Lek within the broad interval around 1–300 CE. It supports the regional sequence while leaving room for different 100 CE portrayals. No river course or phase boundary was changed in this comparison.

## Repeat the checks

1. In the edition's channel table select `system=rhine`, `from <= year <= to` and `status=active` for years −500 and 100. Read the longitude, latitude pairs in each row as a polyline. Project both the probes and the lines from WGS 84 to the Dutch national grid (EPSG:28992). Find the minimum point-to-line distance across all selected rows. Distances compare the model with a probe, without estimating bank error or distance to an independently surveyed river.
2. Use the RCE [WMS capabilities][service] with the complete layers `Paleogeografischekaarten_500vc` and `Paleogeografischekaarten_100nc`. Each point check used WMS 1.1.1, EPSG:4326, a box extending 0.05 degrees on each side, a 101 by 101 pixel map and the central pixel (50, 50). Set both layer parameters to the same group, request JSON, buffer 1 pixel and a maximum of two features. Read the landscape legend and check for a separate watercourse response. The [early][lek-before] and [late][lek-after] Lek requests reproduce the discrepancy. Service revisions and query tolerances may affect the result.
3. Compare the direction of change across several probes. A selected line may be a tributary, and a generalized water polygon can shift relative to the regional centreline. These probes cannot supply a success rate for the delta as a whole.

## Further leads and reuse limits

These resources were checked for relevance and terms. No third-party geometry, map images or database records were added.

- [Ancient World Mapping Center geodata](https://github.com/AWMC/geodata) includes coastlines and inland water. Its GeoJSON is offered under ODbL 1.0. Check source credit and any share-alike obligations for derived databases before reuse.
- [Pleiades guidance on uncertainty](https://pleiades.stoa.org/help/uncertainty) distinguishes the identification of a place from the precision of a location. A place representative point cannot establish a quay or river mouth. Check the licence and attribution for each record or release separately from the help page.
- [Digital Atlas of the Roman Empire](https://imperium.ahlfeldt.se/) is a lead for feature identity and geography. Its [usage information](https://imperium.ahlfeldt.se/print.php?doc=info_api) states CC BY-SA 3.0. Preserve attribution and review share-alike requirements and any separate map-provider terms.
- [China Historical GIS](https://chgis.fas.harvard.edu/) can suggest historical toponym matches. [Version 6 terms](https://chgis.fas.harvard.edu/data/chgis/v6/) restrict use to academic research and prohibit commercial use, resale and redistribution. A name or administrative location alone cannot determine a historical drainage route.

[service]: https://services.rce.geovoorziening.nl/paleogeografischekaarten/wms?service=WMS&request=GetCapabilities
[early]: https://services.rce.geovoorziening.nl/paleogeografischekaarten/wms?SERVICE=WMS&VERSION=1.1.1&REQUEST=GetMap&LAYERS=Paleogeografischekaarten_500vc&STYLES=&WIDTH=800&HEIGHT=470&SRS=EPSG%3A4326&BBOX=4.45%2C51.78%2C5.25%2C52.25&FORMAT=image%2Fpng
[late]: https://services.rce.geovoorziening.nl/paleogeografischekaarten/wms?SERVICE=WMS&VERSION=1.1.1&REQUEST=GetMap&LAYERS=Paleogeografischekaarten_100nc&STYLES=&WIDTH=800&HEIGHT=470&SRS=EPSG%3A4326&BBOX=4.45%2C51.78%2C5.25%2C52.25&FORMAT=image%2Fpng
[lek-before]: https://services.rce.geovoorziening.nl/paleogeografischekaarten/wms?service=WMS&version=1.1.1&request=GetFeatureInfo&layers=Paleogeografischekaarten_500vc&query_layers=Paleogeografischekaarten_500vc&styles=&width=101&height=101&x=50&y=50&srs=EPSG%3A4326&bbox=4.886094%2C51.909491%2C4.986094%2C52.009491&format=image%2Fpng&info_format=application%2Fjson&feature_count=2&buffer=1
[lek-after]: https://services.rce.geovoorziening.nl/paleogeografischekaarten/wms?service=WMS&version=1.1.1&request=GetFeatureInfo&layers=Paleogeografischekaarten_100nc&query_layers=Paleogeografischekaarten_100nc&styles=&width=101&height=101&x=50&y=50&srs=EPSG%3A4326&bbox=4.886094%2C51.909491%2C4.986094%2C52.009491&format=image%2Fpng&info_format=application%2Fjson&feature_count=2&buffer=1
