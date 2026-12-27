# Lower Yellow River outlets and possible former coastal water

## Desktop preparation

After generating the routes as described below, replace both eastern tables in a candidate edition. Keep the associated mask. Use Python with NumPy, SciPy, rasterio and Shapely for the tidal grid.

    python tools/estuary_surface.py ../YellowReview/yellow-coast.tsv ../Review

The estuaries.tsv fields are id, from, to, w, s, e, n, cols, rows and file. Group overlapping rings in one scene. The signed little-endian 16-bit grid stores drawing distances at 240 samples per degree, negative inside, with magnitudes capped at 32767 at 12 km. This display scale does not measure shoreline error. Both possible tidal reaches persist across the timeline. The river switches phases independently. The added water uses the offshore relative sea surface without inferring the bed.

Follow the river with **F**. Compare 603 and 602 BCE, 133 and 132 BCE, 110 and 109 BCE, 10 and 11 CE, 69 and 70 CE, and the last year. The generalized controls cannot place individual historical bends.

This optional scenario extends the [earlier river reconstruction](yellow-channels.md). It follows the regional direction of changing drainage over the North China Plain. Route widths, individual bends, and the short overlaps inside the possible coastal water are drawing conventions. No terrain height, depth, bank, annual flow, or salinity is inferred.

## Interpretation by interval

| Display interval | Interpretation and limits |
| --- | --- |
| 1000 to 603 BCE | One possible northern route through the Hebei plain towards Tianjin. The course and timing before 602 BCE are especially disputed. |
| 602 to 133 BCE and 109 BCE to 10 CE | Through the Gaotang and Dezhou reaches into the Huanghua lobe. One possible northern outlet is drawn within a fan of mapped relict courses. |
| 132 to 110 BCE | The Huzi breach allowed water to reach Juye and the Si and Huai drainage. The southeastern line represents a possible flood transfer. The evidence cannot establish continuous flow along a single new main channel. |
| 11 to 69 CE | Possible change to the eastern course. The later reconstruction is used as a corridor during an unresolved transition. |
| 70 to 500 CE | The existing interpretation of the main river through the Puyang reach continues toward Binzhou and the southern Bohai coast. The last reach is inferred. |

The 602 BCE and 11 CE transitions follow the broad stages in [Yu et al. (2023), figure 1](https://doi.org/10.1126/sciadv.adf8576). That figure starts at 602 BCE and cannot establish the earlier route. The [Gaotang county gazetteer](https://shandong-chorography.org/database/cf8/section/1/article/25/) supplies the local interruption and return in 109 BCE. Display intervals are inclusive. There is no year zero.

### Northern and western approaches

The early line takes the broad northern bend in [Cangzi and Walker (1989), figure 13](https://journals.flvc.org/jcr/article/download/78141/75564/#page=12). [He et al. (2019), section 5.1.3 and figure 7](https://doi.org/10.11821/dlxb201901011) infer a Tianjin sector outlet before a shift towards Qikou around 700 BCE. The regional sediment chronology differs from the historical stage dates. [An archaeological reassessment](https://www.cssn.cn/dkzgxp/zgxp_zgshkx/2021nd2q/202208/t20220822_5479763.shtml) questions the conventional early course and argues for earlier flow through the eastern branch. The illustration selects one family of interpretations and leaves parallel distributaries unresolved.

[Hasegawa, figure 21](https://toyo-bunko.repo.nii.ac.jp/record/3105/files/Memoirs75_02_Hasegawa.pdf#page=33) constrains the lower course downstream of Dezhou. [Li (1994), figure 1](https://www.geog.com.cn/CN/article/downloadArticleFile.do?attachType=PDF&id=21746#page=4) shows several old channel ridges around Mengcun and Huanghua. The example takes a branch through the northern part of the fan. [Li's interpretation of the trunk](https://doi.org/10.11821/xb199406008) runs east of Yangerzhuang and refers to a later onset around the 340s BCE. Neither the precise branch nor a stable outlet for the entire interval is established.

### Eastern and southeastern approaches

The eastern extension uses turns in the interpreted main channel of [Hasegawa, figure 12](https://toyo-bunko.repo.nii.ac.jp/record/3105/files/Memoirs75_02_Hasegawa.pdf#page=19). The relative positions of Binzhou, Lijin, Dongying, Huimin and Guangrao supply approximate map controls. The printed reconstruction concerns the *Shuijing zhu* period near the end of the display interval. Using the corridor for earlier centuries is an inference. Hasegawa discusses an outlet parallel to neighbouring streams. [Wang et al. (2022), figures 1 and 4](https://doi.org/10.3389/fmars.2022.1073961) instead infer an ancient delta developing from about 40 BCE to 893 CE. Their coastal chronology does not uniquely date the main-river diversion.

For the breach, [Sima Qian, *Shiji* 29](https://www.ziyexing.com/files-5/shiji/shiji_29.htm) describes transfer toward Juye and the Huai and Si drainage. [The Huai'an historical discussion](https://zx.huaian.gov.cn/col/14069_277241/art/17144928/1715585945572s7BVWitE.html) places the old Si via Xuzhou and Suqian to the Huai near Qingkou. [The lower Huai discussion](https://zx.huaian.gov.cn/col/14069_277241/art/17460288/1747638105695YJKV3v6n.html) describes the approach through Lianshui towards Yuntiguan. Localities are regional constraints. A later engineered channel cannot locate this flood.

## What the two rings mean

Both water additions are static context throughout the example. The western Bohai outline generalizes the [Tianjin shell ridge belts](https://www.swdzgcdz.com/cn/article/doi/10.16030/j.cnki.issn.1000-3665.202011007), Li's delta envelope and the inferred 40 BCE shore near core ZKH in Wang et al. The edge of a lobe need not coincide with the water edge. A single early shore proxy cannot resolve later progradation. The northern Jiangsu addition uses the old Huai outlet region and the direction of the [northern Jiangsu shell ridges](https://journals.flvc.org/jcr/article/download/78141/75564/#page=3). Much of the projecting abandoned delta formed [after the medieval river capture](https://www.geog.com.cn/EN/abstract/article/0375-5444/20438). The western edge of this second ring is particularly schematic. It cannot resolve barrier islands, tidal flats or lagoon boundaries. Water should be read as a possible estuarine or shallow marine zone. The offshore closures sit in existing marine water. Neither ring should be treated as a sea-level measurement or used to lower the reference DEM.

## Reproduction

Use Python 3.10 or later with NumPy, SciPy, Rasterio and Shapely. Supply the original 12-row pack produced by [yellow_channels.py](../tools/yellow_channels.py), with its matching network, IDs and exclusion mask. The data directory supplies the reference terrain and screened waterways. Write to a fresh staging directory.

```powershell
python -B tools/yellow_mouths.py --pack ../OriginalPack --data ../Data --out ../YellowReview
```

The generator samples smooth cubic curves between sparse regional controls in an approximate local metric. There are no random meanders or automatic links to nearby modern water. The control arrays and figure registration scales appear in the [script](../tools/yellow_mouths.py). Display coordinates retain six decimal places to preserve shared vertices. Read them at regional scale. The tool writes 14 rows in `channels-east.tsv`, two rows in `exclusion-east.tsv` and the original `yellow-cut.u8`. The optional `yellow-coast.tsv` uses three tab-separated fields `from`, `to` and `path`. Each path is a closed WGS84 ring of space-separated longitude,latitude pairs. Union both active rings with existing marine water.

Checks cover each interval endpoint, exact upstream and internal joins, simple routes, a single terminal intersection with the intended coastal ring, and the original downstream exclusion. In the reference build all 272 downstream vertices of river-66 fall within the mask. The two rings overlap both marine reference grids at 2,703 and 1,458 cells respectively at 90 arcseconds. The highest intersected reference land sample is 9 m. Modern sediment, embankments and settlement affect this relief. These checks establish drawing continuity and broad lowland placement only.
