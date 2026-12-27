"""Screen documented modern canal cuts for the Terra Antiqua terrain build.

Geometry derived from OpenStreetMap contributors, ODbL 1.0.
See docs/canal-inventory.md for project evidence, attribution and scope.
"""

import argparse
import hashlib
import json
import math
import time
from itertools import pairwise
from pathlib import Path

import numpy as np
import pyogrio
import requests
import shapely

SNAPSHOT = "2026-10-01T00:00:00Z"
OVERPASS = "https://overpass-api.de/api/interpreter"
BASE = "https://naturalearth.s3.amazonaws.com/10m_physical/"
NE_LAKES = "ne_10m_lakes.zip"
NE_RIVERS = "ne_10m_rivers_lake_centerlines.zip"
HASHES = {
    NE_LAKES: "0803a06f9c3cb4671d89b68c48b142aad9366ba40f665245e12a913fbc61722a",
    NE_RIVERS: "ded71b01870855ccfe19b51f2ec14c9bb48fae23c0e9f3c11974d426433b5c38",
}
# These exact river-layer features are themselves artificial routes.
# All other river lines, including the Gharraf and Casiquiare, are protected.
ENGINEERED = {
    "Suez Canal",
    "Ismailiya Canal",
    "Panama Canal",
    "Caledonian Canal",
    "Volga-Don Canal",
    "White Sea Canal",
    "Moscow Canal",
}

# English name, evidence URL, influence half-width in metres, selected
# OSM way IDs and optional windows (west, south, east, north).
# IDs are deliberate selections. Never infer an excavation from a substring.
# fmt: off
PROJECTS = [
    (
        "Suez Canal",
        "https://www.suezcanal.gov.eg/English/About/SuezCanal/Pages/CanalHistory.aspx",
        420,
        [
            5038117, 925360882,
        ],
        [[32.2, 30, 32.62, 30.165], [32.2, 30.46, 32.62, 30.545], [32.2, 30.605, 32.62, 30.688], [32.2, 30.842, 32.62, 31.014]],
    ),
    (
        "New Suez Canal",
        "https://www.suezcanal.gov.eg/English/About/SuezCanal/Pages/NewSuezCanal.aspx",
        400,
        [
            411577627,
        ],
        [[32.31, 30.46, 32.4, 30.69]],
    ),
    (
        "Sheikh Zayed Canal",
        "https://www.mwri.gov.eg/mwri2/?lang=en&page_id=34898",
        165,
        [
            93927222, 93927244, 93929094, 93929106, 172266424, 368496673,
        ],
        [[31, 22.52, 31.79, 23.1]],
    ),
    (
        "Panama Canal - Culebra Cut",
        "https://pancanal.com/en/culebra-cut/",
        640,
        [
            603141917,
        ],
        [[-79.71, 9.024, -79.61, 9.107]],
    ),
    (
        "Corinth Canal",
        "https://corinthcanal.com/wp-content/uploads/2026/04/FINAL_MASTER_%CE%91%CE%95%CE%94%CE%99%CE%9A_ESG-2023_EN-VERSION.pdf#page=7",
        180,
        [
            165079335,
        ],
        [[22.962, 37.91, 23.007, 37.96]],
    ),
    (
        "Kiel Canal",
        "https://www.kiel-canal.de/history/",
        330,
        [
            30417811, 1490472671,
        ],
        [[9.16, 53.88, 9.625, 54.33]],
    ),
    (
        "Dortmund-Ems Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        190,
        [
            4086979, 4086986, 4086987, 4571597, 8134357, 8134358, 12343503,
            27143693, 27313903, 30448082, 31282649, 31282650, 31508241, 31728093,
            31728095, 33854787, 33854788, 33854789, 33854790, 34517473, 46985397,
            46985542, 50406274, 60673219, 234046505, 234046506, 243937872, 279549836,
            288618112, 376213771, 376213772, 376213773, 376213775, 486967311, 486967313,
            684859433, 745134003, 788811669,
        ],
        [[7.2, 51.55, 7.9, 52.23]],
    ),
    (
        "Datteln-Hamm Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        165,
        [
            4087013, 4941865, 166568834, 166568835, 166568837, 843986473, 843986474,
        ],
        [],
    ),
    (
        "Wesel-Datteln Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        190,
        [
            4087056, 4087057, 4087059, 47995979, 47996405, 159522779, 159525089,
            159525293, 160664239, 160665289, 167166916, 167166917, 167166918, 167166919,
            167166921, 167166922, 167166923, 167166924, 167166925, 167166926, 167166928,
            167166929, 167166930, 167166931, 172398307, 788811670, 788811674, 788811675,
            788811676, 788811677, 788811678, 788811679, 788811680, 788811681, 788811682,
        ],
        [[6.64, 51.55, 7.5, 51.8]],
    ),
    (
        "Elbe Lateral Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        225,
        [
            13491232, 13491234, 13899917, 16775626, 16775627, 24358215, 25847581,
            30434310, 30633057, 30764274, 30769965, 30770652, 52566808, 113486172,
            136721819, 136721836, 149481978, 165723191, 165723193, 165723194, 165723195,
            165723198, 169698060, 169698067, 173593776, 185246973, 253010505, 254500615,
            254609650, 264777641, 265160948, 265177826, 265180099, 265792704, 278760411,
        ],
        [[10.4, 52.4, 10.8, 53.35]],
    ),
    (
        "Mittelland Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        210,
        [
            6122888, 6123066, 11127580, 13939178, 18505194, 18506242, 23045785,
            23558019, 23558020, 23865865, 24205659, 24205660, 24648952, 24950037,
            24950057, 24983121, 25945498, 25945500, 26821816, 26915420, 27203258,
            27601210, 27601223, 27601926, 27602052, 27602155, 27602160, 27602164,
            27602165, 27604073, 30378663, 30431777, 31318561, 31324284, 32251190,
            41409039, 41544245, 42403120, 44575527, 44575528, 44671142, 44671143,
            59462406, 123523924, 130916919, 145439467, 166221283, 166221286, 241084836,
            241084837, 241089849, 244017125, 244017126, 283014715, 325855324, 327653263,
            330498382, 563981986, 679143414, 679143415, 679143756, 1462621273, 1462621274,
            1476896523, 1476896524,
        ],
        [],
    ),
    (
        "Main-Danube Canal",
        "https://izw.baw.de/publikationen/pianc/0/aga2011_klingen_navigation_and_waterways_in_germany.pdf#page=10",
        245,
        [
            23315609, 28733597, 29915851, 32301241, 32301246, 35963156, 35963165,
            35963166, 35963168, 35963180, 36005285, 36005288, 100277549, 228495429,
            636895756, 1263338152,
        ],
        [[10.85, 49.075, 11.51, 49.68]],
    ),
    (
        "Volga-Don Canal",
        "https://mintrans.gov.ru/press-center/news/572",
        300,
        [
            171275426, 171275429, 171275437, 295585729, 295585730, 295585731, 295585732,
            295585733, 295585735, 295589664, 295589673, 295589674, 395915347,
        ],
        [[44.411, 48.38, 44.57, 48.495]],
    ),
    (
        "Moscow Canal",
        "https://walking.sport.mos.ru/parksevernoetushino/parksevernoetushino_m1_05/",
        260,
        [
            29569957, 55552249, 117065106, 117065591, 117067782, 117107135,
        ],
        [[37.1, 56.57, 37.46, 56.718], [37.44, 56.115, 37.59, 56.265]],
    ),
    (
        "Indira Gandhi Canal",
        "https://cwc.gov.in/sites/default/files/rajasthan.pdf#page=5",
        170,
        [
            44786197, 44786198, 44786199, 115653822, 132558309, 132558310, 132558311,
            132558312, 132558313, 132558315, 132558316, 132558317, 132569380, 132569381,
            166030382, 179608688, 179608689, 179608691, 179608695, 180797824, 180929822,
            180929830, 180929833, 195610337, 221388574, 675832685, 675832687, 676091281,
            676091282, 676091283, 676091284, 676091289, 676091293, 676091295, 676091297,
            676091298, 676091299, 676091300, 676091301, 676091303, 676091304, 676091305,
            676091306, 676091307, 676091313, 676091314, 676091315, 676091316, 676091317,
            1411911750, 1411911751,
        ],
        [[69.9, 26, 74.74, 29.6]],
    ),
    (
        "Narmada Canal",
        "https://saiindia.gov.in/webroot/uploads/download_audit_report/2018/Report_No_3_of_2018_-_Public_Sector_Undertakings_Government_of_Gujarat.pdf#page=96",
        185,
        [
            116801091, 116801096, 116801098, 116801113, 116801132, 116801144, 116801153,
            116801198, 116801202, 116801217, 116801221, 116801244, 116804130, 116804178,
            152833174, 153243815, 181047396, 185101816, 185101820, 185101821, 196518598,
            197920370, 203594913, 203594915, 203594916, 227699265, 227763194, 227763195,
            227764830, 227780701, 227780702, 227783278, 227790012, 228186087, 228186089,
            228186092, 228228800, 228228804, 228245502, 260814693, 582885984, 1300475189,
        ],
        [[70.99, 21.92, 73.8, 25.2]],
    ),
    (
        "Kachchh Branch Canal",
        "https://saiindia.gov.in/webroot/uploads/download_audit_report/2018/Report_No_3_of_2018_-_Public_Sector_Undertakings_Government_of_Gujarat.pdf#page=96",
        155,
        [
            152915537, 228679294, 228679295, 548168870, 653527309, 731124923, 731124928,
            731124929, 731136650, 731136655, 731136657, 731136665, 731136667, 731136670,
            731136682, 731136691, 731136713, 731136716, 731136717, 731136719, 731136734,
            731144610, 731144617, 731144619, 731144621, 731144625, 731144630, 731144632,
            731144633, 731144634, 731144638, 731144639, 731144640, 731144641, 731144642,
            731144643, 731144644, 731144645, 731144647, 731144649, 731144654, 731144656,
            731144661, 731149424, 731159342, 731159343, 731159353, 731159355, 731159358,
            731159362, 731159377, 731159378, 731177235, 1226241655, 1263447950,
        ],
        [],
    ),
    (
        "South-to-North Water Diversion - Middle Route",
        "https://english.www.gov.cn/news/202411/16/content_WS6737e278c6d0868f4e8ed09b.html",
        180,
        [
            182023961, 211261926, 211261927, 223393107, 239012372, 239012373, 245964036,
            245985007, 246702283, 252799577, 261278462, 264861449, 284993930, 292722354,
            292722383, 292722392, 292722397, 316331054, 316331056, 317368952, 317458160,
            317458161, 317458162, 317458163, 317458164, 317459304, 317459305, 317459306,
            317459308, 317459312, 317460164, 317461155, 317461341, 317462526, 317462528,
            317462593, 317462861, 317462862, 317462864, 317462872, 317462874, 317463591,
            317463592, 317463593, 317463594, 317463961, 317465238, 317465239, 317465240,
            317465241, 317465244, 317465256, 317465257, 317465258, 317465259, 317465260,
            317465261, 317465310, 317466203, 317466207, 317466208, 317522586, 317522589,
            317522590, 429345336, 429345337, 429345342, 429345345, 429345346, 429439639,
            429441855, 429441857, 429477515, 429478960, 430072486, 430072489, 430806683,
            457482663, 457482833, 468477451, 468477452, 468477475, 543960447, 549913300,
            563549863, 563979040, 564414995, 564415000, 566440395, 576435127, 581820935,
            581820936, 582374238, 587308193, 600448892, 618421361, 618421363, 618421365,
            618421367, 619916449, 623236377, 623236380, 638666957, 638666962, 659999594,
            673008335, 673008338, 673008341, 684568543, 696536058, 697708007, 701209617,
            701209623, 701209625, 701209636, 701209637, 703281961, 703281963, 703435410,
            703435412, 703435414, 703435416, 704091255, 705638491, 705638492, 722264486,
            739668270, 739668275, 740451813, 740451816, 740451817, 740451820, 740451823,
            740451828, 740451834, 740451837, 740515850, 740515859, 740515860, 740515862,
            740515868, 740515873, 740515876, 740515888, 740515900, 740515915, 742735341,
            742772366, 742772367, 743199134, 752057545, 752057546, 752057550, 752057551,
            752057555, 817339842, 817339844, 817339845, 817339846, 852203831, 965195779,
            965195780, 965195782, 965195784, 974991702, 1009124771, 1098961411, 1099666632,
            1099666633, 1281134714, 1315434938, 1315649971, 1315649972, 1315649973, 1315649974,
            1315825742, 1315825744, 1315825745, 1315825746, 1316833689, 1316833692, 1316833693,
            1316833694, 1316833695, 1316833698, 1316833699, 1316833700, 1316833701, 1316833703,
            1316833704, 1316833705, 1316833706, 1316833711, 1316833712, 1316833713, 1316833714,
            1334521863, 1420978794, 1488506638,
        ],
        [[111.6, 32.73, 116, 39.52]],
    ),
    (
        "Cape Cod Canal",
        "https://www.nae.usace.army.mil/Missions/Recreation/Cape-Cod-Canal/History/",
        340,
        [
            806170722,
        ],
        [[-70.571, 41.74, -70.536, 41.8]],
    ),
    (
        "Chesapeake and Delaware Canal",
        "https://www.nap.usace.army.mil/Missions/Civil-Works/Chesapeake-Delaware-Canal/Canal-History/",
        320,
        [
            47405631, 636402575,
        ],
        [[-75.79, 39.48, -75.625, 39.59]],
    ),
    (
        "Chicago Sanitary and Ship Canal",
        "https://mwrd.org/sites/default/files/documents/Habitat_Evaluation_Report_FINAL_1-4-10.pdf#page=27",
        220,
        [
            163530912, 679631053, 1503480978,
        ],
        [[-88.025, 41.56, -87.73, 41.85]],
    ),
    (
        "Welland Canal",
        "https://greatlakes-seaway.com/wp-content/uploads/2019/10/welland-2.pdf#page=8",
        250,
        [
            37102172, 37102173, 37102258, 146217331,
        ],
        [[-79.27, 42.92, -79.15, 42.974], [-79.27, 43.04, -79.15, 43.189]],
    ),
    (
        "Erie Canal - Western Section",
        "https://www.canals.ny.gov/News/2018/Canal-Directors-Approve-Upgrades-to-East-Guard-Lock-in-Rochester",
        165,
        [
            23730487, 53192347, 164250640,
        ],
        [[-78.55, 43.1, -77.71, 43.32]],
    ),
    (
        "Central Arizona Project Canal",
        "https://www.cap-az.com/about/faq/",
        150,
        [
            28801444, 28801477, 28801639, 28801671, 28801685, 28801711, 28801896,
            28801934, 28801939, 28806242, 28806256, 28806601, 84073312, 84074424,
            84233750, 84236773, 84240248, 84240259, 84241183, 84241184, 160981248,
            169191088, 579396957, 579396960, 579396961, 762355798, 1097832064, 1097832066,
            1097832068, 1162669930,
        ],
        [],
    ),
    (
        "All-American Canal",
        "https://www.usbr.gov/lc/yuma/environmental_docs/Coachella/coachella-chap1.pdf#page=6",
        185,
        [
            54609061, 82145705, 82145708, 82146487, 90744979, 90745040, 90745047,
            204494820, 320366534, 553148021, 553148022, 1317178336, 1317178337, 1317178338,
            1317178339, 1317178341, 1317178342,
        ],
        [[-115.7, 32.6, -114.6, 32.9]],
    ),
    (
        "Coachella Canal",
        "https://www.usbr.gov/lc/yuma/environmental_docs/Coachella/coachella-chap1.pdf#page=6",
        150,
        [
            47073079, 47073094, 60952346, 60952379, 148610532, 148902538, 149008018,
            149008020, 149008027, 153884027, 153884029, 163835065, 179903147, 179903148,
            179903149, 179903156, 179903161, 179903162, 180638461, 181017538, 181017539,
            181017540, 181017541, 181017550, 181017551, 181017552, 181017553, 185756258,
            187562115, 187592137, 209636938, 209636940, 209636949, 209636956, 209636959,
            230563263, 253982248, 292382468, 450687550, 829052782, 1307780040, 1307780042,
        ],
        [],
    ),
    (
        "Delta-Mendota Canal",
        "https://www.usbr.gov/mp/nepa/includes/documentShow.php?Doc_ID=15361#page=3",
        155,
        [
            24017493, 80698461, 83149045, 83151238, 83159653, 83163994, 759959378,
            930269248, 1047711009, 1334472340,
        ],
        [],
    ),
    (
        "Friant-Kern Canal",
        "https://www.usbr.gov/mp/sccao/fkc-fr.html",
        165,
        [
            73975344, 73996057, 74115699, 74119148, 74119871, 74127309, 75204694,
            75205017, 75215844, 75216712, 75217764, 75219172, 75228184, 75282735,
            76147737, 76150697, 76151217, 76162126, 76163963, 76347702, 76350411,
            76351720, 76359555, 76361532, 76361822, 76365098, 76365225, 76415367,
            76446237, 79488192, 79488679, 79488727, 79490033, 79490138, 79494549,
            79495318, 79495771, 79495925, 79497088, 79497672, 79497773, 79590878,
            79590945, 79591271, 79591404, 79591503, 79592226, 79592241, 79592482,
            79592694, 79592729, 79592852, 79593099, 79593575, 79593586, 79593919,
            79604193, 155512512, 155512530, 155512531, 155512532, 171730320, 171730321,
            499170473, 499175207, 944247109, 944247111, 944261421, 1226257285, 1226257286,
            1255719650,
        ],
        [],
    ),
    (
        "California Aqueduct",
        "https://water.ca.gov/-/media/DWR-Website/Web-Pages/Programs/Engineering-And-Construction/Files/Subsidence/CASP_2023_HCC_Report_Final.pdf#page=46",
        185,
        [
            24016778, 24016941, 28275398, 28275409, 64129952, 64130088, 64130091,
            64130137, 64130139, 73976869, 73985432, 73995027, 74115077, 74120249,
            74123117, 75140794, 75201694, 75204441, 75204972, 75205215, 75205706,
            75206585, 75207253, 75207420, 75207503, 75213593, 75215185, 75218518,
            75218864, 75228997, 75230563, 75230724, 75281993, 75282886, 75283618,
            75284177, 80121839, 80122199, 80128866, 80155129, 80159261, 80163965,
            80169220, 80169882, 80187793, 80192877, 80193176, 80202606, 80206838,
            80212642, 80212672, 80221377, 83149133, 83151048, 83154509, 83155182,
            83155996, 83156370, 83171157, 377069278, 377069279, 377069280, 422118471,
            422128356, 507082518, 508496558, 508498808, 508507009, 508518338, 508518339,
            508518340, 508518341, 508518342, 508518343, 1037230777, 1037230778, 1166056680,
            1166056681,
        ],
        [],
    ),
    (
        "Sao Francisco Transfer - North Axis",
        "https://www.gov.br/cgu/pt-br/assuntos/noticias/2009/arquivos/noticia10209.pdf#page=2",
        160,
        [
            278039900, 278039901, 278039906, 278039907, 278039908, 278039909, 278039911,
            278039912, 278039915, 278039918, 278039921, 278039922, 278039923, 311273565,
            311274699, 311349186, 311350333, 311350335, 518602998, 533171602, 625846866,
            666594774, 666594775, 841971180, 841971199, 842205957, 863347616, 863347695,
            886657822, 1002740003, 1004582340, 1006162706,
        ],
        [],
    ),
    (
        "Sao Francisco Transfer - East Axis",
        "https://www.gov.br/cgu/pt-br/assuntos/noticias/2009/arquivos/noticia10209.pdf#page=2",
        160,
        [
            240957302, 240957303, 240957304, 240957305, 277922088, 277922102, 277922103,
            277922104, 277922105, 277922106, 277922107, 277922108, 277922110, 277922111,
            277922119, 499659118, 533171546, 675775332, 702884305, 778591816, 862846747,
            907903091, 907903111, 949466063, 969603386, 969603390, 969603391, 969603392,
            1066364516, 1317989910, 1317989916, 1317989920,
        ],
        [],
    ),
    (
        "Sertao Canal",
        "https://segov.al.gov.br/canal-do-sertao",
        150,
        [
            297085649, 360575941, 360802379, 360802380, 410684736, 410684743, 410686375,
            722755704, 722755706, 722755711, 722755713, 722755715, 722755716, 722755719,
            722755720, 722755726, 722755727, 722755729, 1461912503, 1461912504,
        ],
        [],
    ),
    (
        "Mulwala Canal",
        "https://www.murrayirrigation.com.au/maintaining-the-system-that-drought-proofs-our-region",
        150,
        [
            173384563, 173389866, 678330575, 678330577, 678330578, 678330579,
        ],
        [[144.71, -35.96, 145.95, -35.4]],
    ),
    (
        "Coleambally Main Canal",
        "https://assets.pc.gov.au/inquiries/completed/water-study/submissions/sub003/sub003.pdf#page=4",
        150,
        [
            199990191, 450051423,
        ],
        [[145.9, -35.1, 146.24, -34.66]],
    ),
]
# fmt: on
WAY_DIGEST = "ec7b3c9791db911eed1ae907fb81bacc691a03d07a432b2797200cca3174d64d"


def digest(blob):
    return hashlib.sha256(blob).hexdigest()


def protected_water(folder):
    """Use Natural Earth to screen crossings, never to infer a date."""
    folder.mkdir(exist_ok=True, parents=True)
    parts = []
    for filename, expected in HASHES.items():
        path = folder / filename
        if not path.is_file():
            response = requests.get(BASE + filename, timeout=90)
            response.raise_for_status()
            if digest(response.content) != expected:
                raise ValueError("Changed Natural Earth source " + filename)
            path.write_bytes(response.content)
        if digest(path.read_bytes()) != expected:
            raise ValueError("Unexpected Natural Earth cache " + str(path))
        info, _, wkb, fields = pyogrio.raw.read(
            str(path), columns=["featurecla", "name"]
        )
        if info["crs"] != "EPSG:4326" or list(info["fields"]) != ["featurecla", "name"]:
            raise ValueError("Natural Earth CRS or fields changed")
        if filename == NE_RIVERS:
            kind, name = fields
            keep = (kind != "Canal") & ~np.isin(name, list(ENGINEERED))
            wkb = wkb[keep]
        parts.extend(shapely.get_parts(shapely.from_wkb(wkb)))
    return shapely.STRtree(parts)


def request(session, url, body):
    query = f'[out:json][timeout:75][date:"{SNAPSHOT}"];({body});out meta geom;'
    for attempt in range(3):
        try:
            r = session.get(url, params={"data": query}, timeout=110)
            r.raise_for_status()
            if "remark" in r.json():
                raise ValueError(r.json()["remark"])
            return r.content
        except (requests.RequestException, ValueError):
            if attempt == 2:
                raise
            time.sleep(15 * (attempt + 1))


def load_ways(cache, url):
    cache.mkdir(parents=True, exist_ok=True)
    needed = sorted(ident for _, _, _, ids, _ in PROJECTS for ident in ids)
    if len(set(needed)) != len(needed):
        raise ValueError("Duplicate way selection")
    ways = {}
    with requests.Session() as session:
        session.headers.update(
            {
                "User-Agent": "TerraAntiquaCanalResearch/1.0 (academic GIS project; Python requests)"
            }
        )
        for offset in range(0, len(needed), 240):
            ids = needed[offset : offset + 240]
            body = "way(id:" + ",".join(map(str, ids)) + ");"
            path = cache / ("selected_" + digest(body.encode())[:10] + ".json")
            new = not path.is_file()
            raw = request(session, url, body) if new else path.read_bytes()
            rows = json.loads(raw)["elements"]
            if sorted(r["id"] for r in rows) != ids:
                raise ValueError(f"Incomplete Overpass response for {path}")
            for row in rows:
                if (
                    row["type"] != "way"
                    or row["timestamp"] > SNAPSHOT
                    or row["tags"]["waterway"] != "canal"
                ):
                    raise ValueError(f"Unexpected way {row['id']}")
                ways[row["id"]] = row
            if new:
                path.write_bytes(raw)
                time.sleep(2)
    # Ignore response ordering and server metadata. Pin the feature version
    # as well as the coordinates: moving a node need not edit its parent way.
    key = []
    for ident in needed:
        row = ways[ident]
        points = [
            (round(p["lon"] * 1e7), round(p["lat"] * 1e7)) for p in row["geometry"]
        ]
        key.append((ident, row["version"], points))
    if digest(json.dumps(key, separators=(",", ":")).encode()) != WAY_DIGEST:
        raise ValueError("Overpass returned different way versions or node positions")
    return ways


def open_cut(tags):
    excluded = (
        "bridge",
        "tunnel",
        "disused",
        "covered",
        "construction",
        "abandoned",
        "proposed",
        "pipeline",
        "intermittent",
        "seasonal",
        "canalized",
    )
    return (
        all(tags.get(k, "no") == "no" for k in excluded)
        and tags.get("location", "surface") == "surface"
        and tags.get("man_made") != "pipeline"
        and tags.get("layer", "0") == "0"
    )


def lines(g):
    if not g.is_empty:
        for line in shapely.get_parts(g):
            if line.geom_type == "LineString" and line.length > 0:
                yield line


def trimmed(g, tree, radius):
    # The local scale is used only to keep a conservative gap around mapped
    # rivers, lakes and lake connectors. It is never a discharge estimate.
    west, south, east, north = g.bounds
    scale = np.array([111320 * math.cos(math.radians((south + north) / 2)), 110570])
    clearance = radius + 125
    area = shapely.box(west - 0.03, south - 0.03, east + 0.03, north + 0.03)
    for i in sorted(tree.query(area, predicate="intersects")):
        obj = tree.geometries[i]
        if not obj.is_valid:
            obj = shapely.make_valid(obj)
        near = shapely.intersection(obj, area)
        mask = shapely.buffer(shapely.transform(near, lambda c: c * scale), clearance)
        g = g.difference(shapely.transform(mask, lambda c: c / scale))
        if g.is_empty:
            break
    for line in lines(g):
        # Drop short stubs between exclusions instead of stitching them.
        if shapely.transform(line, lambda c: c * scale).length >= max(350, 2 * radius):
            yield line


def build(ways, tree):
    for title, url, radius, ids, windows in PROJECTS:
        clip = (
            shapely.union_all([shapely.box(*b) for b in windows]) if windows else None
        )
        pieces = []
        for ident in ids:
            way = ways[ident]
            if not open_cut(way["tags"]):
                continue
            line = shapely.LineString([(p["lon"], p["lat"]) for p in way["geometry"]])
            pieces.extend(lines(line.intersection(clip) if clip is not None else line))
        # Only join ways with the same endpoint. Never bridge an excluded gap.
        merged = shapely.line_merge(shapely.MultiLineString(pieces))
        segments = [s for g in lines(merged) for s in trimmed(g, tree, radius)]
        for line in sorted(segments, key=lambda g: g.bounds):
            xy = []
            for x, y in line.coords:
                pair = f"{x:.6f},{y:.6f}"
                if not xy or xy[-1] != pair:
                    xy.append(pair)
            if len(xy) >= 2:
                yield f"{title}\t{url}\t{radius}\t{' '.join(xy)}\n"


def validate(data, tree=None):
    metadata = {name: (url, hw) for name, url, hw, _, _ in PROJECTS}
    names = set()
    seen = set()
    distance = 0
    shapes = {}
    for row in data.splitlines():
        title, url, width, xy = row.split("\t")
        if (url, int(width)) != metadata[title] or not 150 <= int(width) <= 800:
            raise ValueError(f"Invalid metadata for {title}")
        points = tuple(tuple(map(float, p.split(","))) for p in xy.split(" "))
        if len(points) < 2 or any(
            not (-180 <= x <= 180 and -90 <= y <= 90) for x, y in points
        ):
            raise ValueError(f"Invalid coordinates for {title}")
        line = shapely.LineString(points)
        if (
            not line.is_valid
            or not line.is_simple
            or points in seen
            or points[::-1] in seen
        ):
            raise ValueError(f"Invalid or duplicate line for {title}")
        if tree is not None and len(tree.query(line, predicate="intersects")):
            raise ValueError(f"Canal intersects protected water: {title}")
        seen.add(points)
        shapes.setdefault(title, []).append(line)
        names.add(title)
        for (x, y), (u, v) in pairwise(points):
            distance += 111.2 * math.hypot(
                (u - x) * math.cos(math.radians((v + y) / 2)), v - y
            )
    if names != metadata.keys():
        raise ValueError(f"Missing projects: {metadata.keys() - names}")
    if len(seen) != 536 or not 6072 < distance < 6074:
        raise ValueError("Unexpected line count or route length")
    tests = [
        ("Suez Canal", 32.57, 30.085),
        ("Panama Canal - Culebra Cut", -79.6574, 9.0568),
        ("Kiel Canal", 9.329, 54.099),
        ("Corinth Canal", 22.984, 37.935),
    ]
    for name, x, y in tests:
        if min(g.distance(shapely.Point(x, y)) for g in shapes[name]) > 0.006:
            raise ValueError("Missing land cut: " + name)
    gaps = [
        ("Kiel Canal", 9.71, 54.27, 10.2, 54.4),
        ("Panama Canal - Culebra Cut", -79.95, 9.11, -79.7, 9.3),
        ("Suez Canal", 32.25, 30.175, 32.6, 30.44),
        ("Suez Canal", 32.25, 30.55, 32.4, 30.6),
    ]
    for name, *bounds in gaps:
        if any(g.intersects(shapely.box(*bounds)) for g in shapes[name]):
            raise ValueError("Protected gap was filled: " + name)
    print(
        f"{len(names)} projects, {len(seen)} pieces, {distance:.0f} km of selected axes"
    )
    print("SHA-256", digest(data.encode("ascii")))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output", type=Path, required=True, help="TSV file, not a directory"
    )
    parser.add_argument("--cache", type=Path, help="Overpass data cache")
    parser.add_argument(
        "--natural-earth", type=Path, help="Natural Earth cache from waterways.py"
    )
    parser.add_argument(
        "--overpass",
        default=OVERPASS,
        help="Overpass interpreter supporting historical queries",
    )
    parser.add_argument(
        "--check", action="store_true", help="Validate the existing TSV offline"
    )
    args = parser.parse_args()
    if args.check:
        validate(args.output.read_bytes().decode("ascii"))
        return
    if not args.cache:
        parser.error("--cache is needed to build the inventory")
    ways = load_ways(args.cache, args.overpass)
    tree = protected_water(args.natural_earth or args.cache)
    data = "".join(build(ways, tree))
    validate(data, tree)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data.encode("ascii"))


if __name__ == "__main__":
    main()
