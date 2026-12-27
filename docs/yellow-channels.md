# Lower Yellow River stages

This page describes the earlier limited reach. The [coastal extension](yellow-mouths.md) replaces both eastern tables and adds a separate tidal scene.

The optional pack shows a change of the main route near Puyang. Use a regional view centered on 115.3 E, 35.95 N. Compare 10 CE and 70 CE. A northern course passes near 115.114 E, 36.125 N in the first view. The later course bends east toward Yanggu, near 115.758 E, 35.968 N. These are display checkpoints, not surveyed sites.

## Chronology

| Inclusive years | Interpretation |
|---|---|
| 602 to 133 BCE | The northern route is the main mapped course. |
| 132 to 110 BCE | The Huzi breach interrupted flow through Gaotang. The approach remains visible. There is no mapped diversion through the Si and Huai. |
| 109 BCE to 10 CE | The northern course resumes after closure of the breach. |
| 11 to 69 CE | The eastern course is a possible route during the transition after the breach in Wei Commandery. |
| 70 to 500 CE | The eastern route is the interpreted trunk after the works of 69–70 CE. The application ends this example in 500 CE. |

[Yu et al. (2023), figure 1](https://doi.org/10.1126/sciadv.adf8576) supplies the broad intervals separated by the changes of 602 BCE and 11 CE. The [Gaotang County Gazetteer, Rivers, former channels](https://shandong-chorography.org/database/cf8/section/1/article/25/) records the interruption, return of flow, and named localities along each course. The dates indicate whole-year changes for display. Individual flood paths, parallel channels, the persistence of old channels as small streams and the distribution of flow within each year remain unresolved.

## Spatial evidence

[Junji Hasegawa (2015), Jinbun 14, pp. 7–31, figure 9](https://glim-re.repo.nii.ac.jp/record/3380/files/jinbun_14_7_31.pdf#page=19) compares the earlier course with a reconstruction of the Northern Wei river between Puyang and Gaotang. The study combines historical geography, including the *Shui jing zhu*, with remote sensing. The later reconstruction stands in for the broad post-avulsion corridor. Its use in the first centuries CE is an inference. [Figure 1](https://glim-re.repo.nii.ac.jp/record/3380/files/jinbun_14_7_31.pdf#page=4) compares several lower-course interpretations. The possible eastern continuation uses the broad direction of Tan Qixiang's reconstruction and stops inland. Neither route has a measured ancient shoreline endpoint.

The script gives sparse observations in page coordinates measured from the upper left. The page reference sizes are 1302 by 1840 for figure 9 and 1005 by 1420 for figure 1. It independently fits longitude and latitude by least squares to settlement locations on each page and samples the reconstructed axes at changes of direction. A shared point near 114.933 E, 35.682 N keeps both interpretations connected to the approach. The six local control residuals are about 0.6–1.9 km and the ten wider-area residuals are about 1.1–6.2 km. They measure the fit to the town symbols only. River positions can be much more uncertain. No published figure is distributed with the pack.

* `active` marks the main Puyang reach of the selected interpretation. It does not establish annual discharge or the position of either bank.
* `possible` includes the 11–69 CE transition, intervals where the reconstruction is obscured, and regional links through named localities. Straight links use town locations as coarse proxies. A mapped line through a town does not imply that an ancient river crossed its present center.
* For the common approach, see the [Wuzhi and Xinxiang regional discussion](https://www.progressingeography.com/EN/abstract/article/1007-6301/39113), the [Wuzhi to Hua field survey](https://www-cc.gakushuin.ac.jp/~asia-off/katsudou/ssm.html) and [Hasegawa (2014), Hua to Puyang](https://doi.org/10.15017/1498409). The join near Wuzhi follows a vertex of the supplied reference network. Guantao bridges a gap in the earlier route. The far northern continuation uses the gazetteer's Dezhou, Dongguang, Cangzhou and Huanghua sequence.
* The width field of 300 m is a uniform rendering parameter. There is no reconstructed depth, discharge, bank geometry or alteration of the elevation model.

Settlement controls and geographic proxies are adapted from [GeoNames](https://www.geonames.org/about.html) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The identifiers are Puyang 9181182, Yanggu 1787601, Shen 1795579, Liaocheng 1803834, Jinan 1805753, Tai'an 1793724, Dezhou 1812955, Hengshui 1808392, Zibo 1785286, Dongying 1812101, Xinxiang 1788572, Yanjin 1787165, Daokou 1813775, Guantao 1800047, Dongguang 1812536, Cangzhou 1816080 and Huanghua 12361372. The settlement license does not apply to the cited articles or their illustrations.

## Rebuild and checks

Use Python 3.10 or newer with the aligned reference network and identifiers already present in a local pack folder.

```powershell
python -m pip install numpy shapely rasterio
python tools/yellow_channels.py --pack "D:\Example\Pack"
```

The tool reads headerless `river-network.tsv` and the single-column `river-ids.tsv` with its header. It writes `channels-east.tsv`, `exclusion-east.tsv` and `yellow-cut.u8`. Longitudes precede latitudes in decimal degrees. Years before the common era are negative. The renderer combines every matching interval for system `yellow`.

The 1200 by 760 byte mask starts at the northwest and covers 113.54570–119.5 E, 34.5–38.3 N. Only reference segments with ID `river-66` are eligible. Values of 255 suppress the modern line within a 0.035 degree drawing margin. Zero leaves the reference unchanged. This margin has no historical meaning. Regenerate the mask if the reference network changes. The script checks the upstream junction, continuity, self-intersections, phase boundaries and coverage of downstream modern vertices. Before 602 BCE this supplement supplies neither a replacement nor an exclusion.
