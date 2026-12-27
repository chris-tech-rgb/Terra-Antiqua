# Modern canal inventory

The inventory identifies selected modern excavations across six continents. It provides **screening lines** for a terrain builder. It cannot supply the pre-construction elevation, sediment profile or an ancient stream course. Unselected canals remain unresolved. The inventory dates each project broadly enough to separate modern excavation from the atlas period of 1000 BCE to 500 CE.

## Reproduce

Use 64-bit Python 3.11 or newer. The Natural Earth cache can be shared with [waterways.py](../tools/waterways.py).

```sh
python -m pip install numpy pyogrio requests "shapely>=2"
python tools/canal_inventory.py --cache ../TerraCache/canals --natural-earth ../TerraCache/waterways --output ../Engineering/canals.tsv
python tools/canal_inventory.py --check --output ../Engineering/canals.tsv
```

The build makes four small [Overpass](https://overpass-api.de/) queries for 928 selected way IDs at 2026-10-01 00:00 UTC. It checks versions and coordinates, caches about 2.3 MB and reuses complete responses. An alternate history-aware interpreter can be specified with `--overpass`. Two Natural Earth archives total about 4.4 MB. No account, global OSM extract or raw elevation file is needed. The check is offline.

The ASCII file has no header and one polyline per row. Its tab-separated fields are the English project name, the evidence URL, the influence half-width in metres and space-separated pairs of longitude and latitude separated by a comma in WGS 84. Distinct rows may carry the same project name. Preserve the intervening gaps.

## Selection and limits

1. The script lists explicit way IDs for named works with independent evidence of modern construction. Canal tags or names alone cannot establish chronology. Tagged underground, bridge, covered, disused, proposed, seasonal or off-grade sections are excluded. An untagged structure can escape screening.
2. Selected windows trim mixed routes, lake crossings and ambiguous approaches. The windows are conservative cartographic choices. They do not locate historical shorelines. No excavation is inferred for the Casiquiare, Gharraf, ancient Egyptian eastward routes, Chinese Grand Canal or the eastern Chinese transfer route. Several other waterways such as the Caledonian and White Sea routes use existing lakes and valleys. They are omitted pending separate reach studies.
3. The reference screen protects every Natural Earth lake and reservoir polygon, river, intermittent course and lake connector except explicitly identified modern canal features. Each protected geometry gets a clearance of the project half-width plus 125 m in an approximate local metric system. This additional gap is an implementation choice. The generalized 1:10 million vectors miss small tributaries and can shift crossings. The build checks for residual centre-line intersections. Finer local evidence should take precedence.
4. Only coincident endpoints are joined. Stubs shorter than 350 m or one full influence width are omitted. The six decimal places support positional transfer between programs and imply no survey accuracy.
5. Half-widths set a terrain-processing neighbourhood around a modern cut and adjacent earthworks. Narrow irrigation works generally use 150–185 m. Large navigation works receive more space, including 420 m at Suez and 640 m at Culebra. These values are modelling choices. They describe neither measured spoil extents nor the width or depth of an ancient channel. Avoid overriding natural drainage within a neighbourhood.

The reference result contains 34 project groups and 536 lines with 27,822 vertices, approximately 6,073 km of axes. Parallel cuts count separately. The check validates the selected reaches at Suez, Culebra, Kiel and Corinth and tests gaps at Gatun, the Eider approach, Timsah and the Bitter Lakes. The reference TSV has SHA-256 `47ab2cc06e42caf1cd0612045979a974eefb4aba98a01729f6528f2012e16b24`. Different geometry library versions can affect rounding and line orientation.

## Project evidence

The links below document the project or its engineering history. The axis geometry is independently sourced from OpenStreetMap. A date can describe the larger project rather than individual surviving ways. Several authorities restrict automated access to their publications.

| Selected works | Half-width (m) | Scope |
| --- | ---: | --- |
| [Suez Canal](https://www.suezcanal.gov.eg/English/About/SuezCanal/Pages/CanalHistory.aspx) | 420 | Opened in 1869. Keep land cuts south and north of the Bitter Lakes and around the main depressions. Omit marine approaches and possible lagoon passages. |
| [New Suez Canal](https://www.suezcanal.gov.eg/English/About/SuezCanal/Pages/NewSuezCanal.aspx) | 400 | Parallel cut in the 2014–15 works. Omit extensions into the Great Bitter Lake and Ballah area. |
| [Sheikh Zayed Canal](https://www.mwri.gov.eg/mwri2/?lang=en&page_id=34898) | 165 | Modern South Valley pumping scheme in Egypt. Exclude the lake intake, Toshka spillway and natural depressions. |
| [Panama Canal - Culebra Cut](https://pancanal.com/en/culebra-cut/) | 640 | Continental Divide excavation between Pedro Miguel and Gamboa. Omit Gatun Lake, the Chagres, lock approaches and both ocean entrances. |
| [Corinth Canal](https://corinthcanal.com/wp-content/uploads/2026/04/FINAL_MASTER_%CE%91%CE%95%CE%94%CE%99%CE%9A_ESG-2023_EN-VERSION.pdf#page=7) | 180 | The navigable crossing opened in 1893. Only the interior through-cut is selected. Its footprint cannot resolve earlier unfinished excavations. |
| [Kiel Canal](https://www.kiel-canal.de/history/) | 330 | Opened in 1895. Restrict to western excavations. Protect the older Eider route and the Rendsburg area. |
| [Dortmund-Ems Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 190 | 1892–99 project. Keep the southern canal, clear of the River Ems navigation. |
| [Datteln-Hamm Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 165 | 1908–33 project. Only canal ways, excluding the River Lippe. |
| [Wesel-Datteln Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 190 | 1915–30 project. Omit the Rhine mouth. |
| [Elbe Lateral Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 225 | 1968–76 project. Stop short of the Elbe. |
| [Mittelland Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 210 | Federal transport ministry construction chronology, 1906–42. Exclude tagged bridges and inactive ways. |
| [Main-Danube Canal](https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10) | 245 | 1960–92 project. Central cuts only, away from the lower Altmuehl and the Regnitz approaches. |
| [Volga-Don Canal](https://mintrans.gov.ru/press-center/news/572) | 300 | 1952 opening. Eastern cut only. Avoid the western river and reservoir passages. |
| [Moscow Canal](https://walking.sport.mos.ru/parksevernoetushino/parksevernoetushino_m1_05/) | 260 | 1937 opening. Selected northern cuts away from the southern reservoir chain, major river approaches and central Yakhroma stretch. |
| [Indira Gandhi Canal](https://cwc.gov.in/sites/default/files/rajasthan.pdf#page=5) | 170 | Rajasthan project conceived in 1948. Desert section only. Omit the northern river intake and feeder reaches. |
| [Narmada Canal](https://saiindia.gov.in/webroot/uploads/download_audit_report/2018/Report_No_3_of_2018_-_Public_Sector_Undertakings_Government_of_Gujarat.pdf#page=96) | 185 | Sardar Sarovar irrigation works. Omit the reservoir end. |
| [Kachchh Branch Canal](https://saiindia.gov.in/webroot/uploads/download_audit_report/2018/Report_No_3_of_2018_-_Public_Sector_Undertakings_Government_of_Gujarat.pdf#page=96) | 155 | Sardar Sarovar branch. Exclude ways labelled as under construction. |
| [South-to-North Water Diversion - Middle Route](https://english.www.gov.cn/news/202411/16/content_WS6737e278c6d0868f4e8ed09b.html) | 180 | The first phase began delivery in 2014. Only the main middle-route canal. The eastern route, Grand Canal and Tianjin branch are outside this selection. |
| [Cape Cod Canal](https://www.nae.usace.army.mil/Missions/Recreation/Cape-Cod-Canal/History/) | 340 | Opened in 1914. Interior divide only, avoiding the marine approaches and most of the old tidal channels. |
| [Chesapeake and Delaware Canal](https://www.nap.usace.army.mil/Missions/Civil-Works/Chesapeake-Delaware-Canal/Canal-History/) | 320 | Nineteenth-century crossing. Interior cuts only, excluding the Back Creek and Delaware approaches. |
| [Chicago Sanitary and Ship Canal](https://mwrd.org/sites/default/files/documents/Habitat_Evaluation_Report_FINAL_1-4-10.pdf#page=27) | 220 | Built in 1892–1900. Omit the river junctions at both ends. |
| [Welland Canal](https://greatlakes-seaway.com/wp-content/uploads/2019/10/welland-2.pdf#page=8) | 250 | Twentieth-century ship canal. Exclude the Welland River crossing and lake entrances. |
| [Erie Canal - Western Section](https://www.canals.ny.gov/News/2018/Canal-Directors-Approve-Upgrades-to-East-Guard-Lock-in-Rochester) | 165 | Western artificial reach west of Rochester. Omit canalised rivers and separate historical alignments. |
| [Central Arizona Project Canal](https://www.cap-az.com/about/faq/) | 150 | Twentieth-century water transfer to central and southern Arizona. Only mapped open cuts. |
| [All-American Canal](https://www.usbr.gov/lc/yuma/environmental_docs/Coachella/coachella-chap1.pdf#page=6) | 185 | Twentieth-century Imperial system. Avoid the shared Colorado intake. |
| [Coachella Canal](https://www.usbr.gov/lc/yuma/environmental_docs/Coachella/coachella-chap1.pdf#page=6) | 150 | Twentieth-century branch of the All-American Canal. |
| [Delta-Mendota Canal](https://www.usbr.gov/mp/nepa/includes/documentShow.php?Doc_ID=15361#page=3) | 155 | 1951 canal on the west side of the San Joaquin Valley. |
| [Friant-Kern Canal](https://www.usbr.gov/mp/sccao/fkc-fr.html) | 165 | Central Valley Project canal. Omit pipes, intermittent sections and tunnels. |
| [California Aqueduct](https://water.ca.gov/-/media/DWR-Website/Web-Pages/Programs/Engineering-And-Construction/Files/Subsidence/CASP_2023_HCC_Report_Final.pdf#page=46) | 185 | California State Water Project. Include selected open east and west branch cuts. |
| [Sao Francisco Transfer - North Axis](https://www.gov.br/cgu/pt-br/assuntos/noticias/2009/arquivos/noticia10209.pdf#page=2) | 160 | Federal water transfer project documented in 2009. Named canal sections only, excluding active construction. |
| [Sao Francisco Transfer - East Axis](https://www.gov.br/cgu/pt-br/assuntos/noticias/2009/arquivos/noticia10209.pdf#page=2) | 160 | Federal water transfer project documented in 2009. Omit transfer tunnels and receiving rivers. |
| [Sertao Canal](https://segov.al.gov.br/canal-do-sertao) | 150 | Alagoas state irrigation and water supply project. |
| [Mulwala Canal](https://www.murrayirrigation.com.au/maintaining-the-system-that-drought-proofs-our-region) | 150 | Construction began in 1935. Omit the Yarrawonga intake and the Edward River end. |
| [Coleambally Main Canal](https://assets.pc.gov.au/inquiries/completed/water-study/submissions/sub003/sub003.pdf#page=4) | 150 | Irrigation scheme begun in the late 1950s. Omit the Murrumbidgee intake. |

## Credits and reuse

Axis geometry © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). The separately generated `canals.tsv` is a derivative database available under the [Open Database Licence 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Retain attribution and the licence with shared copies. When publicly using this derivative, make the corresponding database or qualifying reconstruction materials available under the applicable terms. The project references identify independent contextual evidence. No publication maps or report images are reproduced.

The [Natural Earth lakes](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-lakes/) and [river and lake centre lines](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-rivers-lake-centerlines/) are [public domain](https://www.naturalearthdata.com/about/terms-of-use/).
