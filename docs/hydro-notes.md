# Evidence for regional changes in rivers and lakes

The optional local inventory `hydro-notes.tsv` provides 33 bilingual reading locations. They explain why the present river, coast or lake might differ from its earlier form. These notes do not modify a height, draw a channel or fill a lake. Separate spatial models can be available for some sites.

## Reading the fields

The UTF-8 file has a header and ten tab-separated fields in the following order.

| Field | Meaning |
| --- | --- |
| lon, lat | Longitude and latitude in decimal degrees. A core or sample coordinate is identified below. Other coordinates locate a regional interpretation. |
| radiusKilometers | Reading distance selected for the viewer. It conveys no positional uncertainty, survey coverage, shoreline width or zone of influence. |
| startYear, endYear | Inclusive display window within 1000 BCE to 500 CE. Negative years are BCE, positive years CE. There is no year zero. |
| EnglishName, EnglishNote | English locality and interpretation |
| ChineseName, ChineseNote | Chinese locality and interpretation, local file only |
| sourceURL | Primary publication or original data record |

The time filters include rounded intervals, overlaps with the atlas period, alternatives in the literature and selected snapshots. Equal years mark a single illustrative date. No filter specifies the duration of an avulsion or the exact age of a shore. Calibrated BP uses 1950 as its reference. Elapsed luminescence ages may have another reference. Where the source provides approximate millennial values, calendar windows are similarly approximate.

## Supporting data

- [Ganges borehole locations and luminescence ages](https://pmc-oa-opendata.s3.amazonaws.com/PMC11183210.1/41467_2024_47786_MOESM4_ESM.xlsx) come from the authors' workbook. The last sheet dates the ages relative to 2020. The first sheet locates Magura and Ramdia.
- [Aral, Amu Darya and Syr Darya study](https://www.cawater-info.net/aral/pdf/krivonogov-et-al-en.pdf) includes calibrated river and shore samples in tables 4 and 5. The dates of two elevations at Sarykamysh overlap, leaving the pace of change unresolved.
- [Naivasha depth archive](https://www.ncei.noaa.gov/pub/data/paleo/paleolimnology/eastafrica/naivasha2019salinity.txt) uses CE years. The local water depth field is `lake_level`, with −999 for missing entries.
- [Lake Titicaca workbook](https://doi.org/10.17632/9fkdt5j35v.1) and [basin notes](titicaca.md) distinguish reconstructed water heights from the separate bed grid. [Longmu Co](longmu.md) describes the local reference alignment.
- [Dali ridge ages](https://doi.org/10.1594/PANGAEA.905824) and [ridge elevations](https://doi.org/10.1594/PANGAEA.905823) share sample identifiers. [Taupō eruption chronology](https://doi.org/10.1038/s41598-023-42602-3) constrains the volcanic event independently of the later shoreline.

The catalogue reuses verified local studies from the [evidence register](evidence.tsv) and [source table](sources.tsv). Study-specific rights remain with their respective authors and archives. No publication figures are reproduced.

## Locations and primary sources

| Location and source | Longitude, latitude | Display years | Evidence and limits |
| --- | --- | --- | --- |
| [Yellow River at Bohai Bay](https://doi.org/10.11821/xb199406008) | 117.5, 38.3 | -345 to 11 | Li (1994), section 1. Regional locator near Huanghua. The mid-fourth-century start is approximate. |
| [Northern Yangtze delta](https://doi.org/10.1029/2021EF002461) | 120.8, 32.3 | 20 to 500 | Nian et al. (2022), figure 2, section 3.1 and table S2. Rounded SD core area. |
| [Pearl River at Modaomen](https://doi.org/10.3389/fmars.2022.1031456) | 113.3, 22.3 | -550 to -550 | Lin et al. (2022), figure 7C. Estuary locator at the original project snapshot. |
| [Mekong beach ridges](https://doi.org/10.1038/s41598-020-64630-z) | 106, 9.6 | -850 to 500 | Tamura et al. (2020), figures 1–3. Soc Trang ridge cluster, regional position. |
| [Mekong buried wood](https://doi.org/10.1594/PANGAEA.743529) | 106.3767, 10.3397 | -171 to 20 | Proske et al. (2010), table 2. Core coordinate and radiocarbon interval. |
| [Red River coastal plain](https://doi.org/10.1016/j.sedgeo.2005.12.004) | 106.3, 20.4 | -1000 to -50 | Tanabe et al. (2006). Regional locator on the lower Red River plain. Only the atlas overlap with the 6–2 ka sequence is used. |
| [Chilika barrier lagoon](https://doi.org/10.1007/s00334-007-0127-5) | 85.35, 19.7 | -50 to 500 | Khandelwal et al. (2008), CHI 9. Lagoon centre, not a borehole location. |
| [Aral Sea regression](https://doi.org/10.1016/j.gr.2014.02.004) | 59.5, 45 | -150 to 500 | Krivonogov et al. (2014), figure 16. Aral basin centre. Independent chronologies differ on the end of the regression. |
| [Syr Darya abandoned channels](https://doi.org/10.1016/j.gr.2014.02.004) | 62.6, 45.1 | -750 to -350 | Krivonogov et al. (2014), figure 12 and discussion of Janadarya. Regional locator, indirect dating. |
| [Kuvandarya riverbed](https://doi.org/10.1016/j.gr.2014.02.004) | 62.1718, 45.2783 | 20 to 220 | Krivonogov et al. (2014), table 4, AA-93680. Published channel coordinate. |
| [Amu Darya western outflow](https://doi.org/10.1016/j.gr.2014.02.004) | 57.57339, 42.30148 | 410 to 500 | Krivonogov et al. (2014), table 5, sections 8–9. Upper bar AA-59345 and nearby lower bar AA-59346. Window uses the upper bar's shell age overlap with the atlas. |
| [Southeastern Caspian lagoon](https://doi.org/10.1016/j.geomorph.2022.108136) | 54.1, 37.1 | 348 to 500 | Leroy et al. (2022), figure 2, core V5. Locator near V4 and V5. |
| [Ganges abandoned meander](https://doi.org/10.1038/s41467-024-47786-4) | 89.330933, 23.44477 | -700 to -340 | Chamberlain et al. (2024), figures 1–3 and supplementary data 1–3. Magura borehole 601893.009 anchors the reach. The display window brackets 2.61 ± 0.11 and 2.48 ± 0.14 ka relative to 2020, rounded. |
| [Ganges buried river bar](https://doi.org/10.1038/s41467-024-47786-4) | 89.884603, 23.180806 | -760 to -440 | Chamberlain et al. (2024), figure S3 and sample RD III-1, borehole 601893.029. Sand at 1.05–1.15 m depth. Elapsed age relative to 2020. |
| [Mississippi eastern delta](https://pubs.usgs.gov/of/1998/0036/report.pdf#page=9) | -89.9, 29.9 | -1000 to -50 | USGS Open-File Report 98-036, figures 3–4 and table 2. Regional locator on the western side of Lake Borgne. Alternative local estimates near 3 and 2 ka. The older limit is clipped. |
| [Mississippi at Bayou Lafourche](https://doi.org/10.1126/sciadv.aar4740) | -90.8, 29.8 | 400 to 500 | Chamberlain et al. (2018), figure 1 and results. Regional upper Lafourche locator. Approximate initiation around 1.6 ka, rounded to about 400 CE. Only the early part is included. |
| [Titicaca southern shallows](https://doi.org/10.1073/pnas.2215882120) | -68.9, -16.3 | -1000 to 500 | Guédron et al. (2023), figures 2–4 and Mendeley Data v1. Regional locator. The 30 published bins are described in titicaca.md. |
| [Nile western outlets](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Egypt-Libya/NileDelta/NileDelta-Stanley2007.pdf#page=12) | 30.26, 31.34 | -500 to -500 | Stanley and Warne (2007), figure 2.10C. Regional locator for a western subdelta reconstruction. |
| [Nile delta distributaries](https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Egypt-Libya/NileDelta/NileDelta-Stanley2007.pdf#page=11) | 30.97, 31.2 | -100 to -100 | Stanley and Warne (2007), figure 2.9B. Northern delta locator. Separate from the earlier Canopic snapshot. |
| [Lake Chad beach spit](https://doi.org/10.1073/pnas.1417655112) | 13.64875, 13.000722 | -1000 to -601 | Armitage et al. (2015), supplementary table S1 and page 22. NG29 OSL age 2.8 ± 0.2 ka. Atlas convention uses 2000 as the approximate reference. |
| [Bodélé ancient delta](https://doi.org/10.1073/pnas.1417655112) | 18.02833, 16.68422 | -500 to -300 | Armitage et al. (2015), supplementary table S1 and page 25. CH62 OSL age 2.4 ± 0.1 ka relative to approximately 2000. |
| [Naivasha crater lake](https://doi.org/10.1016/j.quascirev.2019.105906) | 36.41, -0.765 | 355 to 500 | Van der Meeren et al. (2019). Crescent Island Crater core. NOAA series contains 37 valid samples in the displayed interval. No site elevation is added. |
| [Dead Sea southern threshold](https://doi.org/10.1130/B25286.1) | 35.46, 31.15 | -200 to -1 | Bookman et al. (2004), lake-level reconstruction. Southern basin locator combining multiple exposures. |
| [Dead Sea at Zeelim](https://doi.org/10.1594/PANGAEA.964546) | 35.40833, 31.34167 | 215 to 405 | Guillerm et al. (2024), Zeelim 1.640 ka BP, original observations by Bookman et al. (2004). Published coordinate. |
| [Lake Dali beach ridges](https://doi.org/10.1594/PANGAEA.905825) | 116.744, 43.438 | 100 to 500 | Han (2019), paired ages and elevations, R9 and R12. R9 sample coordinate. Timeline uses 2000 as the rounded reference for elapsed ages. |
| [Longmu Co high shores](https://doi.org/10.1177/09596836241254474) | 80.46, 34.61 | -1000 to 500 | Lin et al. (2024), table 1 and figure 4. Lake-centre locator. The combined broad age ranges cover the atlas period, as detailed in longmu.md. |
| [Lake Bafa marine connection](https://dergipark.org.tr/tr/pub/tcd/article/1283443) | 27.522717, 37.49555 | -300 to 80 | Ön (2023) and Akçer-Ön et al. (2020), BAFA09P02 core. |
| [Latmian Gulf](https://webdoc.sub.gwdg.de/ebook/serien/qa/GeoRS/01.pdf#page=92) | 27.322, 37.562 | -300 to -300 | Brückner, Urz and Seeliger (2013), figure 2. Regional Latmian Gulf reconstruction. |
| [Gulf of Ephesus](https://webdoc.sub.gwdg.de/ebook/serien/qa/GeoRS/01.pdf#page=96) | 27.312, 37.965 | -300 to -300 | Brückner, Urz and Seeliger (2013), figures 5 and 7d. Lower valley locator. |
| [Hara Bay coastal lakes](https://doi.org/10.3176/earth.2012.4.09) | 25.689722, 59.549167 | -350 to 150 | Grudzinska et al. (2012), figures 4–5. Lake Lohja core and comparison with Käsmu. |
| [Rottnest coastal lagoons](https://api.research-repository.uwa.edu.au/ws/portalfiles/portal/80538179/THESIS_DOCTOR_OF_PHILOSOPHY_BISCHOFF_Karl_2020.pdf#page=127) | 115.5121, -31.99563 | -550 to -100 | Bischoff (2020), University of Western Australia thesis, chapter 3, site BAG-1. |
| [Taupō outlet blockage](https://doi.org/10.1080/00288300709509826) | 175.917, -38.783 | 222 to 242 | Manville et al. (2007), figure 6. Lake locator. The time filter follows the eruption only, from Piva et al. (2023). |
| [Larsemann Hills basins](https://doi.org/10.1016/j.gloplacha.2015.12.020) | 76.22, -69.39 | -750 to -140 | Hodgson et al. (2016), table 1 and figure 5b. Regional marker between Heart Lake and Pup Lagoon. Window between median isolation ages. |
