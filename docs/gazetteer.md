# Offline physical-feature lookup

[The gazetteer builder](../tools/gazetteer.py) indexes reference geography. Its identifiers are independent of label order, names are modern unless a separate attestation says otherwise, and a click does not establish an ancient boundary. No settlement, administrative-area or political map layer is used.

## Rebuild

Use Python 3.11 or newer and the [waterways environment](waterways.md). The water and [physical label](place-names.md) caches hold pinned original archives. The staging folder must already contain `names.tsv`, `river-axes.tsv`, `channel-form.tsv` and `river-network.tsv`. The first channel block of the network must preserve the pre-fit inventory order. No network access is required.

```powershell
python -B tools/gazetteer.py --pack ../Stage --names ../TerraCache/names --water ../TerraCache/waterways
python -B tools/gazetteer.py --pack ../Stage --check
```

## Identity and matching

- `objects.tsv` is UTF-8 with columns `id category lon lat en zh region aliases source` separated by tabs. Coordinates are WGS84 representative points. Category numbers follow [the ten label groups](place-names.md). Aliases are separated by vertical bars. The optional region field carries a broad continental descriptor. Missing translations fall back to the source name. Where the source supplies no name, keep the distinct identifier with a generic display label.
- Marine, physical-region, geographic-point and lake keys start with `marine-`, `region-`, `point-` and `lake-` followed by a zero-based source feature number. River keys use `river-` and the Natural Earth river number. Number 303 is reused for unrelated features, so those keys carry a feature-number suffix. Shared external identifiers alone are insufficient. For cross-record consolidation, require a compatible category, matching folded names and close geometry. The two Pacific and two Atlantic parts use their common ocean identities. Do not join by translated names alone. Source metadata can itself contain mistakes.
- The first network block is matched using the two original end coordinates, source rank and label. Extra [inland links](inland-links.md) and mouth links inherit their parent identity at shared endpoints. The index uses the actual final network coordinates. Source river objects without a display path receive a point only.
- `hydro-` keys use the HydroLAKES ID. The same screening used to draw the [water layer](waterways.md) retains 30,974 basins. Small lakes outside that selection are not inventoried exhaustively. Matching a labelled lake requires agreement of interior positions and at least 56% mutual area overlap. A one-to-one match preserves the existing label key and uses the retained water polygon. Other Natural Earth outlines remain generalized reference extents. The source codes are NE-M (marine), NE-G (land region), NE-P (point), NE-L (lake), NE-R (river), HL (retained lake), NE-L+HL (matched) and GAUGE (observation point).
- `objects-labels.tsv` and `river-ids.tsv` each have one `id` column in the order of the input labels and final network rows. Read these before any display sorting. `object-links.tsv` lists `from relation to` triples. A `junction` means a shared mapped vertex with at least one terminal. A `lake-contact` means a terminal at a lake outline within 0.00004 degrees. Both are undirected observations. Neither establishes historical flow direction or proves a tributary relationship.

## Binary geometry

`objects.bin` uses little-endian fields without padding. All references are zero-based. A signed coordinate is in millionths of a degree.

| Section | Layout |
| --- | --- |
| Header | Four ASCII bytes `TAO1`, then four unsigned 32-bit counts for objects, parts, vertex slots and references |
| Cell offsets | 64,801 unsigned 32-bit offsets into the reference array |
| References | One unsigned 32-bit part index per reference |
| Part records | Four unsigned 32-bit fields for object row, kind, first vertex and count, then four signed 32-bit bounds west, south, east and north |
| Vertices | Pairs of signed 32-bit longitude and latitude values |

Use row `clamp(floor(90-lat),0,179)` and column `floor(lon+180) mod 360`. A cell spans offsets at `360*row+column` and the following index, with the upper offset excluded. Check neighbouring cells for a nonzero pick radius. Each posting is a bounding-box candidate. Check actual point proximity (kind 0), segment distance (1) or polygon containment (2). A pair of INT32_MIN values separates polygon rings. Apply the even-odd rule within each part. Treat separate parts as a union. Region polygons describe label footprints and may include water or overlap other landforms. Use the visible material to distinguish seas, land regions and lakes. Lake pick geometry uses a simplification tolerance of 0.00145 degrees. It cannot resolve small islands and inlets consistently with the rendered surface.

The reference run produced 33,733 objects and 54,183 parts in 31,430,724 bytes. It associated 3,121 label rows and 16,355 network rows, with 346 junctions and 175 lake contacts. The largest one-degree cell lists 193 candidates. The check verifies record sizes, bounds, identifier coverage and references.

## Attribution

Retain the [Natural Earth credits](place-names.md), [HydroLAKES and dam screening credits](waterways.md#public-sources-and-transformations), [river and scale credits](water-surfaces.md) and credits for the installed inlet and outlet linework. The offline layers adapt the source names and spatial data. The [USGS Cortaro reach](https://pubs.usgs.gov/pp/1584/report.pdf#page=70), [Zhuangtou station in table 1](https://stxb.ijournals.cn/stxb/article/html/stxb201710121828) and [Mopanshan monitoring section in row 28](https://sthjt.gxzf.gov.cn/zfxxgk/zfxxgkgl/fdzdgknr/ghjg/hbgh/P020250120565430347340.pdf#page=18) are reference points only. `gauge-sources.tsv` links their identifiers to source descriptions and URLs. No additional river courses are inferred from them.
