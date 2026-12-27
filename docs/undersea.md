# Undersea names and geometry

**Credit**

IHO-IOC GEBCO Gazetteer of Undersea Feature Names, www.gebco.net

[GEBCO product and conditions](https://www.gebco.net/data-products/undersea-feature-names) · [SCUFN](https://www.gebco.net/about-us/committees-groups/scufn) · [NOAA NCEI Gazetteer](https://www.ngdc.noaa.gov/gazetteer/) · [API documentation](https://www.ngdc.noaa.gov/gazetteer/docs/api/v1) · [Feature service](https://services2.arcgis.com/C8EMgrsFcRFL6LrL/arcgis/rest/services/Undersea_Features/FeatureServer)

This is a modern reference layer. Approval concerns a name. The records supply neither the ancient use of that name nor the date of formation, water depth, activity, or survey precision. The inventory covers all approved entries exposed by the checked service snapshot. Other catalogues may classify or subdivide features differently.

## Build and verify

Use Python 3.10 or later. Keep the raw cache and the two UTF-8 TSVs outside the source tree. Check the linked conditions and retain the credit above when using the product. The source code licence does not grant rights to external data.

```powershell
python -m pip install requests "shapely>=2"
python -B tools/undersea.py --cache ../MarineCache --output ../MarineReview
python -B tools/undersea.py --cache ../MarineCache --output ../MarineReview --verify
```

The first command running the script fetches missing pages over HTTPS. Add `--offline` to rebuild from a complete cache. The read-only `--verify` option reprocesses the cached pages and compares both outputs byte for byte. The service is mutable. With a fresh cache, changed totals, membership or entry content will stop this version. Retain the original pages to reproduce this snapshot. For an update, review the changed records, schema, manual alias decisions and geometry exceptions before updating the checksums and counts.

The script reads 27 pages of up to 200 approved entries ordered by feature ID. It pins the SHA-256 of the full ordered JSON records with sorted keys and compact separators. A second SHA-256 pins the sorted ID, specific name and generic term tuples in the GIS service. The three GIS layers have 2,646 point, 1,136 line and 1,695 polygon records. Some features occur in several layers. The script matches both catalogues by ID, normalized name and original generic term, and takes geometry from the Gazetteer's native WKT. This checks index consistency, without treating the two services as independent surveys.

`cache/audit.json` records the retrieval URLs, page and output hashes, most recent feature edit (14 December 2026 in this snapshot), feature state IDs, raw terms, aliases and provenance, class counts, repeated names and spatial corrections. This edit date describes an individual feature. It is not a release date.

## Index and boundaries

- `seabed.tsv` has fields `id class lon lat name aliases source url`. Keys are `seabed-` plus the stable numeric feature ID. The URL queries that ID directly. The international name keeps the original generic term, including plurals. The class groups plural forms and spelling variants for search. The single unknown term is indexed as Unclassified. The 83 source terms yield 68 classes.
- Dual names, reviewed secondary names in the original comments and explicit references to ACUF forms supply 184 search aliases separated by vertical bars. These have different standing from accepted labels. The rules exclude unreviewed prose, nearby place names, and names marked as incorrect. Homonyms keep their separate IDs. Thirteen groups share a case-insensitive display name.
- `seabed-shapes.tsv` has fields `id kind path`. A path consists of space-separated `longitude,latitude` pairs in WGS84 degrees. Each row stands alone. There are 1,256 lines, 1,720 closed area boundaries and 265 additional single points. Never join distinct rows or infer an outline from point samples.
- A label uses the supplied location when it falls inside a valid source polygon or has no additional geometry. Otherwise it follows the closest source point or segment in a local longitude-latitude plane weighted by cosine of label latitude. The audit preserves the 468 original labels that changed, including small rounding differences. Decimal precision serves reproducibility.
- Longitude wraps to the interval from -180 to 180. Lines crossing the antimeridian stop and resume at paired map edges. No consecutive longitude jump reaches 180 degrees. The output removes adjacent repetitions, a repeated part and two duplicated sections of Lomonosov Ridge after checking that the longer part contains them. It preserves gaps in the source, including the split Kermadec Trench.
- Use area rings as outlines only. The Siberia Abyssal Plain (2854) has an interior ring. Two source boundaries (6726 and 889276) self-intersect. Filling, repairing or joining those rings would introduce unsupported surfaces.

## Coverage checks

All 5,358 returned approved IDs have valid positions. No returned entry was dropped. Of those, 2,550 have an anchor alone. The public approved query says nothing about unpublished or rejected proposals. The Trench class contains 39 entries, with 28 line-based features, one boundary (Fiordland, 889166) and ten point-only features. Examples for inspection include the [Mariana Trench](https://www.ngdc.noaa.gov/gazetteer/api/v1/feature?featureId=1870), [Kermadec Trench](https://www.ngdc.noaa.gov/gazetteer/api/v1/feature?featureId=1567) and [Pliny Trench](https://www.ngdc.noaa.gov/gazetteer/api/v1/feature?featureId=2457). The last has only a locator. A classified trough remains a trough even if another source calls it a trench.
