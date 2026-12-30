// Inferred travel corridors. Date windows describe sources. See docs/eastern-roads.md.
easternSection(L"", L"Eastern roads",
    L"From the Nile to the Indus, these corridors trace routes suggested by texts, sites and terrain. Open a region to compare the evidence. Lines that meet can belong to different centuries. Gaps leave uncertain passages open.",
    L"Example · Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm");
connect(easternIndex,hellenicIndex);

[&]() {
easternSection(L"-mesopotamia", L"Mesopotamia and the Zagros",
    L"The Euphrates and Tigris valleys connect the Syrian approaches to the lowlands of Babylonia. Compare routes into the Zagros with the march from Arbela. River channels and ford positions can change.",
    L"Example · Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm");
group(L"mes-ant-zeugma", L"Antioch to Zeugma by the northern uplands", 1, 14, L"Reconstructed corridor",
    L"The long-distance route begins at [[feature-journey-658381:Antioch]]. The station list only becomes detailed at the [[river-62:Euphrates]]. Cyrrhus is one plausible upland approach, not a stop named by Isidore.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{36.16,36.202}, {36.258,36.248}, {36.359,36.304}, {36.49,36.352}, {36.589,36.37}, {36.702,36.384}, {36.77,36.444}, {36.833,36.519}, {36.879,36.583}, {36.911,36.674}, {36.96,36.745}, {37.058,36.81}, {37.184,36.868}, {37.279,36.952}, {37.389,37.009}, {37.506,37.033}, {37.616,37.039}, {37.746,37.05}, {37.87,37.055}},
    });
addReading(L"road-east-mes-ant-zeugma", L"", L"Encyclopaedia Iranica, Isidorus of Charax, Stations and the western route", L"https://www.iranicaonline.org/articles/isidorus-of-charax/");
group(L"mes-balikh", L"Zeugma to the Balikh valley", 1, 14, L"Recorded journey",
    L"The itinerary crosses from [[settlement-pleiades-658636:Zeugma]] to Apamea and passes Anthemusias before the Balikh stations. Batnae and the Harran plain guide the reconstruction. Distances in schoeni cannot fix the well sites.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{37.87,37.055}, {37.887,37.078}, {37.971,37.049}, {38.036,37.023}, {38.133,37.004}, {38.219,36.981}, {38.321,36.969}, {38.424,36.976}, {38.531,36.934}, {38.657,36.915}, {38.789,36.896}, {38.891,36.864}, {39.031,36.864}, {39.043,36.751}, {39.018,36.632}, {39.005,36.523}, {39.026,36.406}, {39.018,36.295}, {39.034,36.222}, {39.063,36.154}, {39.083,36.071}, {39.068,36.005}, {39.057,35.95}},
    });
group(L"mes-callinicum", L"Nicephorium to the Khabur mouth", 1, 14, L"Recorded journey",
    L"The list follows the [[river-62:Euphrates]] past a royal station and a canal to Phaliga. The Khabur mouth is a firmer landmark than the village. The later fortress at Circesium serves as a reference.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{39.057,35.95}, {39.168,35.938}, {39.274,35.948}, {39.394,35.917}, {39.508,35.863}, {39.612,35.794}, {39.734,35.761}, {39.822,35.689}, {39.879,35.607}, {39.952,35.556}, {40.029,35.476}, {40.077,35.393}, {40.159,35.333}, {40.254,35.301}, {40.331,35.236}, {40.43,35.157}},
    });
group(L"mes-dura", L"Khabur junction to Dura-Europos", 1, 14, L"Recorded journey",
    L"The Aburas confluence precedes Asich and Dura in the account. The Euphrates terrace constrains the direction. The change of bank near the confluence remains unlocated.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{40.43,35.157}, {40.438,35.133}},
        {{40.398,35.096}, {40.438,35.049}, {40.481,35.001}, {40.528,34.94}, {40.573,34.905}, {40.601,34.861}, {40.66,34.812}, {40.691,34.777}, {40.727,34.747}},
    });
group(L"mes-anatho", L"Dura-Europos to Anatho", 1, 14, L"Recorded journey",
    L"Fortified places and island settlements punctuate this reach of the [[river-62:Euphrates]]. The line approaches the ancient island at Anatho along the valley edge. It does not identify a landing stage.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{40.727,34.747}, {40.779,34.676}, {40.827,34.613}, {40.868,34.539}, {40.905,34.463}, {40.947,34.401}, {41.037,34.349}, {41.114,34.331}, {41.197,34.337}, {41.302,34.352}, {41.37,34.403}, {41.451,34.423}, {41.544,34.419}, {41.621,34.439}, {41.73,34.432}, {41.854,34.434}, {41.931,34.449}, {41.979,34.468}},
    });
group(L"mes-hit", L"Anatho to the bitumen springs at Hit", 1, 14, L"Recorded journey",
    L"Anatho and other island settlements precede the bitumen springs near [[settlement-pleiades-894008:Hit]] in the account. The ancient valley floor differs from the modern reservoir. The gap avoids choosing a track through inundated ground.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{41.979,34.468}, {42.058,34.433}, {42.123,34.408}, {42.195,34.373}, {42.264,34.334}},
        {{42.374,34.114}, {42.44,34.073}, {42.493,34.009}, {42.514,33.954}, {42.588,33.904}, {42.671,33.866}, {42.725,33.785}, {42.785,33.706}, {42.825,33.643}},
    });
addReading(L"road-east-mes-hit", L"", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
group(L"mes-narmalcha", L"Hit to Seleucia by the Royal Canal", 1, 14, L"Recorded journey",
    L"From [[settlement-pleiades-894008:Hit]] the list names [[feature-besechana:Besechana]] and [[feature-neapolis-euphrates:Neapolis]] before the [[feature-royal-canal:Royal Canal]] and [[settlement-pleiades-894084:Seleucia]]. The approach by [[feature-habbaniyah:Lake Habbaniyah]] is inferred. The gap farther east leaves the crossing of the [[river-62:Euphrates]] unresolved.",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{42.825,33.643}, {42.917,33.571}, {43.009,33.514}, {43.098,33.467}, {43.186,33.439}, {43.282,33.429}, {43.374,33.404}, {43.486,33.379}, {43.588,33.357}, {43.687,33.328}, {43.787,33.309}, {43.863,33.253}},
        {{44.023,33.191}, {44.117,33.157}, {44.212,33.127}, {44.301,33.123}, {44.4,33.103}, {44.524,33.098}},
    });
addReading(L"road-east-mes-narmalcha", L"", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
addReading(L"road-east-mes-narmalcha", L"", L"M. Gawlikowski · La route de l’Euphrate, Besechana and Neapolis", L"https://archiv.ub.uni-heidelberg.de/propylaeumdok/4946/1/Gawlikowski_route_l_euphrate_d_isidore_julien.pdf#page=11");
addReading(L"road-east-mes-narmalcha", L"", L"M. Abdullah and N. Al-Ansari (2021) · Irrigation projects in Iraq, pp. 64–70", L"https://www.diva-portal.org/smash/get/diva2%3A1500370/FULLTEXT01.pdf#page=31");
addReading(L"road-east-mes-narmalcha", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-mes-narmalcha", L"", L"ESA WorldCover 2021 v200 · land cover", L"https://esa-worldcover.org/en/release-worldcover-map-2021");
group(L"mes-diyala", L"The Tigris cities to the Diyala valley", 1, 14, L"Reconstructed corridor",
    L"The itinerary leaves [[settlement-pleiades-894084:Seleucia]] for the east. A route up the Diyala lowlands would start across the [[river-120:Tigris]] near [[settlement-pleiades-893976:Ctesiphon]]. The crossing remains open.",
    L"Isidore of Charax, Parthian Stations 1–3, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{44.524,33.098}, {44.536,33.105}},
        {{44.58,33.09}, {44.61,33.161}, {44.659,33.249}, {44.704,33.366}, {44.744,33.458}, {44.718,33.554}, {44.679,33.631}, {44.647,33.747}, {44.718,33.839}, {44.821,33.93}, {44.927,34.012}, {45.038,34.119}, {45.112,34.19}, {45.171,34.257}, {45.268,34.334}, {45.389,34.389}, {45.475,34.45}, {45.576,34.514}},
    });
addReading(L"road-east-mes-diyala", L"", L"Encyclopaedia Iranica, Commerce iii. In the Parthian and Sasanian periods", L"https://www.iranicaonline.org/articles/commerce-iii/");
group(L"mes-zagros", L"The Zagros ascent to Behistun", 1, 14, L"Recorded journey",
    L"The list puts Chala before the [[region-664:Zagros]] and Bagistana beyond Lower Media. The approach uses the valley near Qasr-e Shirin and the Kermanshah plain. Individual mountain stations are unresolved.",
    L"Isidore of Charax, Parthian Stations 2–5, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{45.576,34.514}, {45.661,34.473}, {45.73,34.442}, {45.805,34.444}, {45.856,34.465}, {45.923,34.449}, {46.004,34.407}, {46.106,34.358}, {46.157,34.307}, {46.211,34.269}, {46.28,34.228}, {46.376,34.164}, {46.467,34.11}, {46.528,34.118}, {46.588,34.126}, {46.642,34.145}, {46.704,34.167}, {46.755,34.193}, {46.788,34.207}, {46.815,34.222}, {46.838,34.255}, {46.953,34.291}, {47.066,34.321}, {47.135,34.341}, {47.189,34.336}, {47.265,34.328}, {47.311,34.338}, {47.36,34.343}, {47.391,34.349}, {47.416,34.364}, {47.431,34.371}, {47.435,34.388}},
    });
group(L"mes-dumeir", L"Strata Diocletiana from Damascus to Palmyra", 284, 305, L"Road evidence",
    L"A desert road by Dumeir linked the Damascus oasis to Palmyra. Late Roman works followed a corridor with earlier tracks. The date refers to the reign associated with the works.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{36.306,33.51}, {36.396,33.524}, {36.479,33.546}, {36.586,33.595}, {36.665,33.648}, {36.744,33.668}, {36.872,33.671}, {36.959,33.711}, {37.036,33.742}, {37.1,33.773}, {37.181,33.822}, {37.218,33.866}, {37.247,33.916}, {37.326,33.984}, {37.392,34.054}, {37.47,34.098}, {37.544,34.148}, {37.607,34.189}, {37.695,34.222}, {37.776,34.257}, {37.832,34.267}, {37.93,34.312}, {38.012,34.352}, {38.082,34.386}, {38.127,34.446}, {38.2,34.501}, {38.27,34.55}},
    });
group(L"mes-sura", L"Strata Diocletiana from Palmyra to Sura", 284, 305, L"Road evidence",
    L"The northward desert road approaches the Euphrates through the Resafa sector. Forts constrain the broad line. The same date cannot be assigned to every surviving structure.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{38.27,34.55}, {38.364,34.605}, {38.459,34.627}, {38.583,34.671}, {38.66,34.716}, {38.733,34.779}, {38.8,34.832}, {38.883,34.901}, {38.945,34.968}, {38.961,35.034}, {38.927,35.099}, {38.933,35.179}, {38.957,35.271}, {38.908,35.356}, {38.861,35.432}, {38.805,35.504}, {38.758,35.629}, {38.743,35.696}, {38.778,35.749}, {38.813,35.802}, {38.803,35.85}, {38.78,35.897}},
    });
group(L"mes-emesa", L"Emesa and the Palmyrene oasis", 1, 272, L"Reconstructed corridor",
    L"Boundary stones suggest tracks west towards the territory of Emesa. The approach along the southern foothills is a working interpretation. Five days is a caravan estimate.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{36.719,34.738}, {36.816,34.721}, {36.926,34.691}, {37.021,34.671}, {37.112,34.64}, {37.207,34.616}, {37.306,34.586}, {37.423,34.554}, {37.542,34.509}, {37.669,34.466}, {37.795,34.445}, {37.903,34.41}, {38.008,34.387}, {38.082,34.386}, {38.127,34.446}, {38.2,34.501}, {38.27,34.55}},
    });
group(L"mes-apamea", L"Apamea towards Palmyra", 1, 272, L"Reconstructed corridor",
    L"Territorial markers support movement towards Apamea. The reconstructed western approach uses the Orontes basin. A gap marks the uncertain way across the uplands towards the oasis.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{36.402,35.421}, {36.476,35.363}, {36.566,35.266}, {36.673,35.217}, {36.749,35.133}, {36.851,35.104}, {36.963,35.063}, {37.057,35.051}, {37.172,35.038}, {37.315,35.04}, {37.475,35.036}, {37.569,35.003}, {37.661,34.968}},
        {{38.137,34.782}, {38.164,34.707}, {38.217,34.636}, {38.27,34.55}},
    });
group(L"mes-seriane", L"Palmyra via Seriane and Chalcis to Beroia", 284, 400, L"Reconstructed corridor",
    L"Itineraries and strongholds suggest a secondary northwest route. The identification of Seriane near Isriya and the path between stations remain tentative.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{38.27,34.55}, {38.217,34.636}, {38.164,34.707}, {38.137,34.782}, {38.099,34.89}, {38.056,34.994}, {38.014,35.077}, {37.987,35.176}, {37.939,35.27}, {37.859,35.332}, {37.8,35.388}, {37.749,35.496}, {37.691,35.586}, {37.651,35.685}, {37.585,35.739}, {37.519,35.81}, {37.395,35.862}, {37.244,35.938}, {37.13,35.981}, {37.01,36.008}, {37.089,36.089}, {37.143,36.154}, {37.163,36.199}},
    });
group(L"mes-antioch-beroea", L"Antioch to Beroia", 284, 400, L"Reconstructed corridor",
    L"The western end of a proposed route through Chalcis and Beroia leads to Antioch. The guide indicates passage from the plain east of Antioch into the limestone hills.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{36.16,36.202}, {36.258,36.248}, {36.359,36.304}, {36.485,36.289}, {36.58,36.245}, {36.651,36.205}, {36.733,36.195}, {36.839,36.179}, {36.953,36.178}, {37.072,36.187}, {37.163,36.199}},
    });
group(L"mes-desert-dura", L"The desert approaches to Dura-Europos", 1, 256, L"Reconstructed corridor",
    L"Palmyrenes lived at Dura. The direct desert crossing remains poorly traced, so only broad approaches are offered. The presence of a community does not date an individual journey.",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{38.27,34.55}, {38.364,34.605}, {38.459,34.627}, {38.583,34.671}, {38.689,34.686}, {38.801,34.682}, {38.912,34.681}, {39.054,34.683}},
        {{40.153,34.714}, {40.264,34.704}, {40.38,34.709}, {40.486,34.725}, {40.612,34.739}, {40.727,34.747}},
    });
group(L"mes-qaara", L"The desert track towards Hit", 98, 272, L"Reconstructed corridor",
    L"Aerial survey identified a cleared track across the desert. A connection towards Hit and another by Wadi Hawran are debated. Inscriptions dated 98 concern herdsmen. They cannot establish an opening date.",
    L"M. Gawlikowski, Tadmor–Palmyra, pp. 43–45, fig. 20", L"https://fundacja.irsa.com.pl/wp-content/uploads/2021/12/Gawlikowski-Tadmor-Palmyra.pdf#page=44",
    {
        {{38.27,34.55}, {38.352,34.49}, {38.469,34.426}, {38.612,34.39}, {38.758,34.358}, {38.931,34.321}, {39.099,34.278}, {39.266,34.238}, {39.428,34.194}, {39.594,34.151}, {39.762,34.113}, {39.934,34.071}, {40.111,34.029}, {40.281,33.983}, {40.441,33.939}, {40.629,33.895}, {40.802,33.856}, {40.98,33.813}},
        {{42.184,33.703}, {42.336,33.683}, {42.488,33.68}, {42.656,33.657}, {42.825,33.643}},
    });
group(L"mes-hierapolis", L"From Beroia to the Euphrates crossing", 363, 363, L"Recorded journey",
    L"From Hierapolis, Julian crossed the [[river-62:Euphrates]] on a bridge of boats and reached [[settlement-pleiades-658405:Batnae]] in Osrhoene. Egeria also mentions crossing by ship before Batnae. The two accounts do not fix a common landing. The near-bank approaches stop short of the channel.",
    L"Ammianus Marcellinus, Res Gestae 23.2–3, trans. J. C. Rolfe", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Ammian/23%2A.html#2.6",
    {
        {{37.163,36.199}, {37.278,36.233}, {37.368,36.281}, {37.452,36.325}, {37.538,36.384}, {37.661,36.413}, {37.78,36.452}, {37.881,36.49}, {37.956,36.526}, {38.01,36.567}, {38.055,36.61}},
        {{38.229,36.711}, {38.288,36.782}, {38.336,36.857}, {38.385,36.919}, {38.424,36.976}},
    });
addReading(L"road-east-mes-hierapolis", L"", L"Egeria · Itinerarium 18–19, Batnae and Edessa", L"https://sophiascriptura.com/fathers/egeria-itinerarium/10-1/");
addReading(L"road-east-mes-hierapolis", L"", L"Ammianus 23.3.1–7 · two highways and Callinicum", L"https://beta.perseus.tufts.edu/urn%3Acts%3AlatinLit%3Astoa0023.stoa001.perseus-eng2%3A23.3/");
group(L"mes-edessa", L"From the Sarug fork to Edessa and Nisibis", 224, 500, L"Road evidence",
    L"At [[settlement-pleiades-658405:Batnae]] in the Sarug plain the northern branch ran through [[feature-tp-edessa:Edessa]] towards [[settlement-pleiades-874623:Nisibis]]. Egeria travelled to Edessa by this approach, then turned south towards [[feature-osr-carrhae:Carrhae]]. The dates bracket a regional comparison under the Sasanians.",
    L"G. Widengren, Arbāyistān, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/arbayistan-name-of-a-mesopotamian-province-in-the-sasanian-empire/",
    {
        {{38.424,36.976}, {38.527,37.021}, {38.625,37.064}, {38.715,37.111}, {38.795,37.15}, {38.945,37.169}, {39.089,37.182}, {39.253,37.189}, {39.387,37.209}, {39.53,37.195}, {39.674,37.192}, {39.816,37.172}, {39.972,37.139}, {40.09,37.128}, {40.215,37.115}, {40.361,37.134}, {40.498,37.128}, {40.63,37.105}, {40.747,37.095}, {40.83,37.099}, {40.93,37.101}, {41.077,37.081}, {41.22,37.07}},
    });
addReading(L"road-east-mes-edessa", L"", L"Egeria · Itinerarium 18–19, Batnae and Edessa", L"https://sophiascriptura.com/fathers/egeria-itinerarium/10-1/");
addReading(L"road-east-mes-edessa", L"", L"Egeria · Itinerarium 20.1–2, Carrhae", L"https://sophiascriptura.com/fathers/egeria-itinerarium/20-1/");
group(L"mes-singara", L"The southern branch to Singara and Mosul", 224, 500, L"Reconstructed corridor",
    L"East of [[settlement-pleiades-658405:Batnae]] the southern branch crossed the plain at [[feature-osr-carrhae:Carrhae]] before continuing towards the Sinjar foothills and the [[river-120:Tigris]]. Julian reached Carrhae in 363 but turned towards Callinicum. His march cannot date the eastern stretch or a particular bridge.",
    L"G. Widengren, Arbāyistān, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/arbayistan-name-of-a-mesopotamian-province-in-the-sasanian-empire/",
    {
        {{38.424,36.976}, {38.531,36.934}, {38.657,36.915}, {38.789,36.896}, {38.891,36.864}, {39.031,36.864}, {39.161,36.837}, {39.324,36.824}, {39.496,36.818}, {39.667,36.815}, {39.83,36.83}, {40.002,36.846}, {40.138,36.821}, {40.294,36.755}, {40.453,36.657}, {40.596,36.571}, {40.744,36.49}, {40.897,36.403}, {41.051,36.34}, {41.204,36.28}, {41.36,36.232}, {41.509,36.228}, {41.672,36.261}, {41.778,36.279}, {41.862,36.322}, {42.028,36.328}, {42.179,36.335}, {42.329,36.358}, {42.483,36.381}, {42.636,36.391}, {42.805,36.395}, {42.976,36.362}, {43.104,36.345}},
    });
addReading(L"road-east-mes-singara", L"", L"Foietta (2020), pp. 156–157, possible stages south of the Sinjar ridge", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=6");
addReading(L"road-east-mes-singara", L"", L"Ammianus 23.3.1–7 · two highways and Callinicum", L"https://beta.perseus.tufts.edu/urn%3Acts%3AlatinLit%3Astoa0023.stoa001.perseus-eng2%3A23.3/");
addReading(L"road-east-mes-singara", L"", L"Encyclopaedia Iranica · Ḥarrān", L"https://www.iranicaonline.org/articles/harran/");
group(L"mes-khorsabad", L"Nineveh to Dur-Sharrukin", -706, -705, L"Reconstructed corridor",
    L"The new capital depended on its connection to Nineveh. The short guide approaches along the Khosr valley. The palace occupation window does not date the road surface.",
    L"ORACC, Dur-Šarruken, the Fortress of Sargon", L"https://oracc2.museum.upenn.edu/saao/aebp/essentials/cities/durarruken/index.html",
    {
        {{43.16,36.36}, {43.173,36.378}, {43.183,36.4}, {43.193,36.423}, {43.202,36.446}, {43.212,36.469}, {43.224,36.486}, {43.232,36.496}},
    });
addReading(L"road-east-mes-khorsabad", L"", L"Scardozzi (2011), figs. 12–16, Khorsabad and Nineveh", L"https://doi.org/10.1155/2011/917306");
group(L"mes-opis", L"The Diyala approach to Opis", -539, -539, L"Recorded journey",
    L"The reconstruction of the Persian advance follows the lower Diyala towards Opis. The ancient city location and the position of the engagement on the Tigris remain approximate.",
    L"Encyclopaedia Iranica, Babylonia i. Median and Achaemenid periods, events of 539 BCE", L"https://www.iranicaonline.org/articles/babylonia/babylonia-i/",
    {
        {{45.171,34.257}, {45.112,34.19}, {45.038,34.119}, {44.927,34.012}, {44.821,33.93}, {44.718,33.839}, {44.647,33.747}, {44.679,33.631}, {44.718,33.554}, {44.744,33.458}, {44.704,33.366}, {44.698,33.285}, {44.702,33.184}},
    });
group(L"mes-sippar", L"Opis via Sippar to Babylon", -539, -539, L"Recorded journey",
    L"The Nabonidus Chronicle records the battle at [[feature-journey-894056:Opis]], the capture of [[feature-sippar:Sippar]] and entry into [[feature-journey-893951:Babylon]]. It locates no ford south of Opis. The approach beyond Sippar is a sketch. The [[road-east-mes-arbela-babylon:331 BCE study]] reuses it across the [[hydro-175140:wetland]] north of Babylon.",
    L"Encyclopaedia Iranica, Babylonia i. Median and Achaemenid periods, events of 539 BCE", L"https://www.iranicaonline.org/articles/babylonia/babylonia-i/",
    {
        {{44.702,33.184}, {44.682,33.141}, {44.636,33.104}},
        {{44.51,33.065}, {44.42,33.057}, {44.328,33.056}, {44.254,33.06}, {44.255,32.993}, {44.294,32.918}, {44.331,32.839}, {44.35,32.768}, {44.385,32.68}, {44.408,32.601}, {44.425,32.537}},
    });
addReading(L"road-east-mes-sippar", L"", L"Nabonidus Chronicle · column III, lines 12–18", L"https://www.livius.org/sources/content/mesopotamian-chronicles-content/abc-7-nabonidus-chronicle");
addReading(L"road-east-mes-sippar", L"", L"Encyclopaedia Iranica · Babylonian Chronicles, 539 BCE", L"https://www.iranicaonline.org/articles/babylonian-chronicles/");
addReading(L"road-east-mes-sippar", L"", L"Avulsions of the Euphrates near Sippar · Quaternary Science Reviews", L"https://www.sciencedirect.com/science/article/pii/S0277379108002163");
group(L"mes-royal-zab", L"The Royal Road towards Arbela", -500, -401, L"Reconstructed corridor",
    L"Herodotus gives river crossings. A later fifth-century itinerary supplies [[feature-journey-874341:Arbela]]. The northern approach across the Navkur plain is one hypothesis. The crossing of the [[feature-greater-zab:Greater Zab]] remains unplaced.",
    L"Catalogue of Archaeological Sites, The Greater Zab Valley, p. 45, route 3", L"https://api.pageplace.de/preview/DT0400.9783447392594_A45105923/preview-9783447392594_A45105923.pdf#page=46",
    {
        {{43.251,36.659}, {43.353,36.627}, {43.437,36.599}, {43.494,36.573}, {43.581,36.552}, {43.663,36.505}, {43.722,36.462}},
        {{43.822,36.392}, {43.857,36.327}, {43.891,36.275}, {43.948,36.218}, {44.01,36.19}},
    });
group(L"mes-royal-arbela", L"From Arbela to the Diyala lowlands", -500, -401, L"Reconstructed corridor",
    L"The sequence of the [[feature-greater-zab:Greater Zab]], [[feature-lesser-zab:Lesser Zab]] and Diyala constrains a southeastern corridor. The Kirkuk foothills provide a possible line. Exact stations south of [[feature-journey-874341:Arbela]] cannot be read from Herodotus.",
    L"Catalogue of Archaeological Sites, The Greater Zab Valley, p. 45, route 3", L"https://api.pageplace.de/preview/DT0400.9783447392594_A45105923/preview-9783447392594_A45105923.pdf#page=46",
    {
        {{44.01,36.19}, {44.051,36.086}, {44.09,35.996}, {44.116,35.923}, {44.147,35.823}, {44.191,35.74}, {44.247,35.668}, {44.319,35.572}, {44.396,35.469}, {44.4,35.366}, {44.456,35.26}, {44.526,35.146}, {44.605,35.041}, {44.67,34.93}, {44.708,34.81}, {44.728,34.697}, {44.768,34.564}, {44.836,34.457}, {44.937,34.358}, {45.039,34.269}, {45.112,34.19}},
    });
group(L"mes-susa-royal", L"The Royal Road towards Susa", -500, -401, L"Reconstructed corridor",
    L"The Royal Road connected Assyria with Susa. The eastern margin of the plain offers a possible continuation below the Diyala. The placement of stations near the marshes remains open.",
    L"Encyclopaedia Iranica, Achaemenid Dynasty ii. The empire, roads", L"https://www.iranicaonline.org/articles/achaemenid-dynasty/achaemenid-dynasty-ii-the-empire/",
    {
        {{45.112,34.19}, {45.157,34.083}, {45.223,33.973}, {45.309,33.854}, {45.446,33.762}, {45.558,33.666}, {45.589,33.543}, {45.639,33.423}, {45.737,33.317}, {45.852,33.209}, {45.937,33.119}, {46.029,33.023}, {46.163,32.943}, {46.29,32.843}, {46.42,32.735}, {46.568,32.667}, {46.708,32.566}, {46.86,32.463}, {46.998,32.38}, {47.123,32.33}, {47.265,32.279}, {47.389,32.231}, {47.554,32.174}, {47.698,32.153}, {47.836,32.137}, {47.97,32.131}, {48.121,32.178}, {48.26,32.19}},
    });
group(L"mes-tigris-royal", L"Tigris east-bank corridor", -500, -401, L"Reconstructed corridor",
    L"A second geographical reading emphasises the eastern bank of the Tigris. The guide follows the terraces. It is a comparison to the foothill interpretation. It cannot independently prove two simultaneous trunk roads.",
    L"Encyclopaedia Iranica, Tigris River, routes on the eastern bank", L"https://www.iranicaonline.org/articles/tigris-river/",
    {
        {{44.647,33.747}, {44.556,33.834}, {44.456,33.938}, {44.357,34.054}, {44.249,34.151}, {44.141,34.257}, {44.012,34.353}, {43.86,34.457}, {43.775,34.585}, {43.672,34.694}, {43.59,34.795}, {43.493,34.891}, {43.431,35.004}, {43.409,35.13}, {43.339,35.236}, {43.316,35.364}, {43.301,35.459}, {43.304,35.565}, {43.324,35.665}, {43.33,35.788}, {43.357,35.906}},
    });
group(L"mes-larissa", L"From the Greater Zab to Larissa and Mespila", -401, -401, L"Recorded journey",
    L"Xenophon describes two ruined cities on the retreat. The usual identifications with [[settlement-pleiades-894019:Nimrud]] and [[settlement-pleiades-874621:Nineveh]] guide the sequence. The crossing at the [[feature-greater-zab:Greater Zab]] has no securely located ford.",
    L"Xenophon, Anabasis 2.4 and 3.4, trans. H. G. Dakyns", L"https://www.gutenberg.org/files/1170/1170-h/1170-h.htm",
    {
        {{43.357,35.906}, {43.401,35.953}},
        {{43.367,36.042}, {43.332,36.1}, {43.313,36.143}, {43.278,36.189}, {43.232,36.238}, {43.191,36.286}, {43.173,36.324}, {43.16,36.36}},
    });
group(L"mes-arbela-plain", L"Approaches to Arbela after Gaugamela", -331, -331, L"Reconstructed corridor",
    L"The pursuit after [[feature-journey-874478:Gaugamela]] crossed the [[feature-greater-zab:Greater Zab]] on the way to [[feature-journey-874341:Arbela]]. The battlefield is disputed. Two approaches start near Tell Gomel in the north and three near Karamleis in the south.",
    L"Marciak, Sobiech & Pirowski, Klio 102 (2020), figs. 2, 6–7 · schematic approaches", L"https://doi.org/10.1515/klio-2020-1005",
    {
        {{43.494,36.573}, {43.575,36.557}, {43.647,36.545}, {43.718,36.54}, {43.79,36.527}, {43.835,36.508}},
        {{43.891,36.482}, {43.908,36.429}, {43.925,36.361}, {43.958,36.309}, {43.978,36.243}, {44.01,36.19}},
        {{43.494,36.573}, {43.558,36.548}, {43.613,36.516}, {43.682,36.492}, {43.745,36.464}, {43.79,36.442}},
        {{43.84,36.412}, {43.869,36.375}, {43.901,36.312}, {43.955,36.253}, {44.01,36.19}},
        {{43.4096,36.30569}, {43.491,36.304}, {43.5576,36.29832}, {43.627,36.299}},
        {{43.678,36.269}, {43.717,36.261}, {43.799,36.234}, {43.874,36.218}, {43.948,36.218}, {44.01,36.19}},
        {{43.4096,36.30569}, {43.436,36.28}, {43.466,36.246}, {43.536,36.199}},
        {{43.6,36.178}, {43.656,36.171}, {43.74,36.177}, {43.842,36.173}, {43.94,36.185}, {44.01,36.19}},
        {{43.4096,36.30569}, {43.416,36.233}, {43.425,36.175}, {43.445,36.115}, {43.47,36.066}},
        {{43.516,36.045}, {43.612,36.065}, {43.694,36.079}, {43.788,36.118}, {43.872,36.146}, {43.95,36.167}, {44.01,36.19}},
    }, {{L"Chammah", 2}, {L"Dahlare", 2}, {L"Manquba", 2}, {L"Wardak", 2}, {L"Al Kuwayr", 2}});
addReading(L"road-east-mes-arbela-plain", L"", L"Encyclopaedia Iranica, Gaugamela, campaign geography", L"https://www.iranicaonline.org/articles/gaugamela-/");
addReading(L"road-east-mes-arbela-plain", L"", L"Edmonds, the Greater Zab crossings · fig. 6", L"https://www.uni-muenster.de/imperia/md/content/altoriental/edmonds_gaugamela_preprint.pdf#page=26");
addReading(L"road-east-mes-arbela-plain", L"", L"Pleiades contributors · Gaugamela (CC BY 3.0)", L"https://pleiades.stoa.org/places/874478");
addReading(L"road-east-mes-arbela-plain", L"", L"GeoNames · modern location checks (CC BY 4.0)", L"https://www.geonames.org/");
group(L"mes-arbela-babylon", L"From Arbela south to Babylon", -331, -331, L"Reconstructed corridor",
    L"Diodorus describes Alexander’s march from [[feature-journey-874341:Arbela]] to [[feature-journey-893951:Babylon]]. The northern line suggests an approach to the [[river-120:Tigris]]. Near the [[hydro-175140:wetland]] north of Babylon, the sketch shares a line with the [[road-east-mes-sippar:539 BCE account]]. The text does not name a halt at [[feature-sippar:Sippar]].",
    L"Diodorus Siculus, Library of History 17.64–65", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Diodorus_Siculus/17D%2A.html#64",
    {
        {{44.01,36.19}, {43.953,36.114}, {43.89,36.047}, {43.809,35.977}, {43.721,35.892}, {43.637,35.803}, {43.555,35.706}, {43.49,35.582}, {43.445,35.457}, {43.394,35.373}, {43.339,35.236}, {43.409,35.13}, {43.431,35.004}, {43.493,34.891}, {43.59,34.795}, {43.672,34.694}, {43.775,34.585}, {43.86,34.457}, {44.012,34.353}, {44.141,34.257}, {44.249,34.151}, {44.357,34.054}, {44.419,33.929}, {44.42,33.802}, {44.396,33.681}, {44.367,33.568}, {44.329,33.457}, {44.318,33.318}},
        {{44.254,33.06}, {44.255,32.993}, {44.294,32.918}, {44.331,32.839}, {44.35,32.768}, {44.385,32.68}, {44.408,32.601}, {44.425,32.537}},
    });
addReading(L"road-east-mes-arbela-babylon", L"", L"Avulsions of the Euphrates near Sippar · Quaternary Science Reviews", L"https://www.sciencedirect.com/science/article/pii/S0277379108002163");
group(L"mes-babylon-susa", L"The twenty-day march to Susa", -331, -331, L"Reconstructed corridor",
    L"Arrian gives twenty days between Babylon and Susa. The bends are a plausible lowland passage. The Tigris crossing is open. The same text supplies no sequence of daily camps.",
    L"Arrian, Anabasis of Alexander 3.16, trans. E. J. Chinnock", L"https://en.wikisource.org/wiki/Page:The_Anabasis_of_Alexander.djvu/194",
    {
        {{44.425,32.537}, {44.498,32.581}, {44.571,32.636}, {44.686,32.698}, {44.781,32.757}, {44.889,32.795}, {44.985,32.818}},
        {{45.166,32.894}, {45.29,32.921}, {45.425,32.949}, {45.571,32.973}, {45.707,32.989}, {45.852,33.014}, {46.029,33.023}, {46.163,32.943}, {46.29,32.843}, {46.42,32.735}, {46.568,32.667}, {46.708,32.566}, {46.86,32.463}, {46.998,32.38}, {47.123,32.33}, {47.265,32.279}, {47.389,32.231}, {47.554,32.174}, {47.698,32.153}, {47.836,32.137}, {47.97,32.131}, {48.121,32.178}, {48.26,32.19}},
    });
group(L"mes-susa-opis", L"The overland column from Susa towards Opis", -324, -324, L"Reconstructed corridor",
    L"Hephaestion led troops overland to meet Alexander at Opis. The intervening route is a foothill hypothesis. Alexander’s own voyage by the Gulf and Tigris must be traced separately.",
    L"W. Heckel, The Conquests of Alexander the Great, ch. 9, pp. 142–152", L"https://www.cambridge.org/core/books/abs/conquests-of-alexander-the-great/long-road-from-susa-to-babylon/181A4158C40CFEE68A254B0BA52C79AF",
    {
        {{48.26,32.19}, {48.121,32.178}, {47.97,32.131}, {47.836,32.137}, {47.698,32.153}, {47.554,32.174}, {47.389,32.231}, {47.265,32.279}, {47.123,32.33}, {46.998,32.38}, {46.86,32.463}, {46.708,32.566}, {46.568,32.667}, {46.42,32.735}, {46.29,32.843}, {46.163,32.943}, {46.029,33.023}, {45.937,33.119}, {45.809,33.149}, {45.681,33.162}, {45.536,33.178}, {45.416,33.191}, {45.264,33.19}, {45.121,33.2}, {44.967,33.224}, {44.829,33.223}, {44.702,33.184}},
    });
group(L"mes-hatra-ashur", L"Hatra to Ashur across the steppe", 50, 240, L"Reconstructed corridor",
    L"A hollow way leads southeast from Hatra towards Ashur. Springs offered water along this approach to the Tigris. The dates approximate the period of intense traffic proposed from Hatra’s growth and fall. Breaks in the tracing follow gaps in the published imagery.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.769,35.566}, {42.823,35.551}, {42.873,35.529}, {42.934,35.518}, {42.978,35.512}},
        {{43.018,35.509}, {43.061,35.496}, {43.113,35.484}},
        {{43.167,35.471}, {43.194,35.463}, {43.225,35.465}, {43.26,35.456}},
    });
addReading(L"road-east-mes-hatra-ashur", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
addReading(L"road-east-mes-hatra-ashur", L"", L"Scardozzi (2011), Ashur, figs. 2–4", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=5");
addReading(L"road-east-mes-hatra-ashur", L"", L"Foietta (2020), northern Hatra, figs. 1–3", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=4");
group(L"mes-hatra-makhul", L"Hatra to Tell Jedaydah beside Jebel Makhul", 50, 240, L"Reconstructed corridor",
    L"A southeast track passes Tell Jedaydah west of the ridge. A photograph from 1969 shows the hollow northwest of the site. The southern extension points towards the Tigris, but the tracks from Ashur only approach it. Their junction is unresolved. The dates refer to traffic around Hatra.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.778,35.554}, {42.836,35.516}, {42.882,35.48}, {42.941,35.441}, {43.005,35.414}, {43.067,35.378}, {43.112,35.327}, {43.15,35.296}},
        {{43.19,35.233}, {43.232,35.178}, {43.262,35.114}, {43.286,35.076}},
    });
addReading(L"road-east-mes-hatra-makhul", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
addReading(L"road-east-mes-hatra-makhul", L"", L"Grout (2016), routes from Hatra, pp. 74–75", L"https://pure.royalholloway.ac.uk/ws/files/27228645/JBG_Palmyrene_Temples_16_11_16_Final.pdf#page=76");
group(L"mes-hatra-tharthar", L"Two tracks west of Wadi Tharthar", 50, 240, L"Reconstructed corridor",
    L"Two roughly parallel traces leave Hatra along the west side of Wadi Tharthar. One points towards Tell Ajri. It fades before reaching the mound, so the map stops short. A continuation to Tikrit remains a hypothesis. The dates describe Hatra’s main period of traffic.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.736,35.55}, {42.779,35.463}, {42.802,35.401}, {42.838,35.344}, {42.85,35.282}},
        {{42.71834,35.58788}, {42.784,35.503}, {42.84,35.442}, {42.874,35.384}, {42.891,35.332}, {42.923,35.276}},
    });
addReading(L"road-east-mes-hatra-tharthar", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
addReading(L"road-east-mes-hatra-tharthar", L"", L"Pleiades · Tell Ajri", L"https://pleiades.stoa.org/places/894113");
group(L"mes-hatra-salt", L"Hatra towards the Ashqar salt flats", 50, 240, L"Reconstructed corridor",
    L"The western track leaves Hatra beside Tell Dibshiya and heads towards saline ground. Modern tracks go on towards the Euphrates. The ancient trace alone does not identify a terminus on that river. The period follows the archaeological interpretation of the routes around Hatra.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.644,35.602}, {42.552,35.597}, {42.507,35.584}, {42.458,35.55}, {42.418,35.51}, {42.377,35.486}, {42.316,35.454}},
    });
addReading(L"road-east-mes-hatra-salt", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
addReading(L"road-east-mes-hatra-salt", L"", L"Grout (2016), routes from Hatra, pp. 74–75", L"https://pure.royalholloway.ac.uk/ws/files/27228645/JBG_Palmyrene_Temples_16_11_16_Final.pdf#page=76");
group(L"mes-hatra-dera", L"Northern approaches from Hatra towards Tell Dera", 50, 240, L"Reconstructed corridor",
    L"Separate sections of hollow way extend north past Tell Turkmaniah towards Tell Dera. The map preserves the break between the northern traces and those beside Hatra. The second and third centuries saw much activity here. The road surface has no independent date.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.705,35.681}, {42.656,35.76}, {42.626,35.816}},
        {{42.61,35.896}, {42.614,35.988}, {42.625,36.062}},
    });
addReading(L"road-east-mes-hatra-dera", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
addReading(L"road-east-mes-hatra-dera", L"", L"Foietta (2020), northern Hatra, figs. 1–3", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=4");
group(L"mes-hatra-nw", L"Northwest from Hatra towards Tell al-Hadhail", 50, 240, L"Reconstructed corridor",
    L"Satellite images show a chain of hollows in the direction of Singara. Tell al-Shukkariah and Tell al-Sin lie beside the track. The northern end is approximate. Its position follows the published site map rather than a gazetteer point that coincides with Singara. Dates are regional estimates.",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.71834,35.58788}, {42.657,35.639}, {42.588,35.695}, {42.509,35.742}, {42.438,35.793}, {42.377,35.858}, {42.322,35.915}, {42.265,35.989}, {42.217,36.039}, {42.159,36.078}, {42.08,36.129}, {42.014,36.154}},
    });
addReading(L"road-east-mes-hatra-nw", L"", L"Altaweel and Hauser (2004), Sinjar approaches, pp. 66–69, figs. 4–6", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=6");
addReading(L"road-east-mes-hatra-nw", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
group(L"mes-hanu-sinjar", L"Tell Hanu and the approaches to Singara", 50, 240, L"Reconstructed corridor",
    L"The tracks diverge near Tell al-Hadhail. One runs past Tell Hanu and another heads towards the vicinity of Narinjuk. Near the Sinjar foothills the hollows disappear from view. Neither these traces nor the proposed station names fix the final approach into Singara.",
    L"Altaweel and Hauser (2004), Sinjar approaches, pp. 66–69, figs. 4–6", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=6",
    {
        {{42.014,36.154}, {41.977,36.16}, {41.93,36.17}, {41.893,36.176}, {41.866,36.184}, {41.854,36.213}, {41.849,36.247}},
        {{42.014,36.154}, {41.962,36.182}, {41.937,36.208}, {41.902,36.24}, {41.881,36.263}, {41.869,36.28}},
    });
addReading(L"road-east-mes-hanu-sinjar", L"", L"Foietta (2020), milestones and road stations, pp. 156–157", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=6");
addReading(L"road-east-mes-hanu-sinjar", L"", L"Altaweel and Hauser (2004), dating the hollow ways, pp. 69–71", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=8");
group(L"mes-karsi", L"Nisibis towards Singara by Karsi", 116, 300, L"Reconstructed corridor",
    L"A milestone dated to 116 CE was found near Karsi northwest of Singara. The regional study associates the road with traffic in the second and third centuries. The pass across the Sinjar ridge remains open on this map. The stone anchors a place and date, not a measured line.",
    L"Foietta (2020), milestones and road stations, pp. 156–157", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=6",
    {
        {{41.22,37.07}, {41.3,36.952}, {41.408,36.827}, {41.469,36.711}, {41.546,36.594}, {41.624,36.473}, {41.68,36.389}},
        {{41.746,36.333}, {41.81,36.322}, {41.862,36.322}},
    });
addReading(L"road-east-mes-karsi", L"", L"Altaweel and Hauser (2004), Sinjar approaches, pp. 66–69, figs. 4–6", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=6");
group(L"mes-babylon-bridge", L"Babylon · the Euphrates bridge and eastward street", -625, -562, L"Road evidence",
    L"At Babylon the bridge over the former Euphrates channel led east along the ziggurat precinct. The bridge and street date broadly to the reigns of Nabopolassar and Nebuchadnezzar II. The river later shifted west. The street cannot establish a land route to Borsippa.",
    L"Pedersén (2021), Babylon, §§5.2–3, Euphrates bridge and eastward street", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=206",
    {
        {{44.418662,32.534397}, {44.419301,32.534481}, {44.41996,32.534574}, {44.422173,32.534873}, {44.423907,32.535197}, {44.425258,32.535447}},
    });
addReading(L"road-east-mes-babylon-bridge", L"", L"Pedersén (2021), Babylon, fig. 5.2, main streets and 200 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=205");
addReading(L"road-east-mes-babylon-bridge", L"", L"Pedersén (2021), Babylon, §2.1.3, gate names and fields in the archives", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=49");
group(L"mes-babylon-procession", L"Babylon · Processional Way through the Ishtar Gate", -604, -562, L"Road evidence",
    L"At [[feature-journey-893951:Babylon]] the Processional Way ran north past [[feature-merkes:Merkes]] to the Ishtar Gate. The two excavated lengths are separated by about 150 m of lost pavement south of the palace. A [[road-east-mes-babylon-crossing:canal crossing]] accounts for passage between them. The comparison follows the reign of Nebuchadnezzar II.",
    L"Pedersén (2021), Babylon, fig. 5.2, main streets and 200 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=205",
    {
        {{44.425258,32.535447}, {44.424608,32.537167}, {44.423871,32.539103}, {44.423739,32.539833}, {44.423243,32.540823}, {44.422983,32.541489}},
        {{44.422666,32.542814}, {44.422383,32.543751}, {44.422218,32.544508}, {44.422107,32.545148}, {44.422053,32.545364}, {44.421617,32.54694}},
    });
addReading(L"road-east-mes-babylon-procession", L"", L"Pedersén (2021), Babylon, §§5.4–5, southern stretch and missing section", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=211");
addReading(L"road-east-mes-babylon-procession", L"", L"Pedersén (2021), Babylon, §§5.6–8, Ištar Gate and northern stretch", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=222");
group(L"mes-nineveh-billa", L"Nineveh · Shibaniba Gate towards Tell Billa", -690, -612, L"Reconstructed corridor",
    L"Traces beyond the east wall of Nineveh fan toward the settlements of the plain. The gate and Tell Billa give this branch its direction. The dates bracket the enlarged walled capital. The traces do not establish an unbroken paved route.",
    L"Scardozzi (2011), Nineveh, figs. 13–16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=14",
    {
        {{43.16681,36.37186}, {43.188,36.381}, {43.217,36.394}, {43.26,36.405}, {43.308,36.417}, {43.34787,36.43328}},
    });
addReading(L"road-east-mes-nineveh-billa", L"", L"Frahm, Sennacherib at Nineveh, city wall and gates", L"https://oracc.museum.upenn.edu/saao/knpp/downloads/frahm_jcsms3.pdf#page=6");
addReading(L"road-east-mes-nineveh-billa", L"", L"Pleiades · Šibaniba Gate", L"https://pleiades.stoa.org/places/719936356");
addReading(L"road-east-mes-nineveh-billa", L"", L"Pleiades · Šibaniba", L"https://pleiades.stoa.org/places/237391811");
group(L"mes-nineveh-karmallis", L"Nineveh · Mullissu Gate towards Karmallis", -690, -612, L"Reconstructed corridor",
    L"Hollow ways run east and southeast from the gates of Nineveh. The route shown towards Kar-Mullissi follows their general bearing. The date range concerns the walled city. The exact choice of gate and the course through the fields remain uncertain.",
    L"Scardozzi (2011), Nineveh, figs. 13–16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=14",
    {
        {{43.17541,36.35068}, {43.209,36.348}, {43.245,36.342}, {43.29,36.334}, {43.331,36.318}, {43.366,36.311}, {43.4096,36.30569}},
    });
addReading(L"road-east-mes-nineveh-karmallis", L"", L"Frahm, Sennacherib at Nineveh, city wall and gates", L"https://oracc.museum.upenn.edu/saao/knpp/downloads/frahm_jcsms3.pdf#page=6");
addReading(L"road-east-mes-nineveh-karmallis", L"", L"Pleiades · Mullissu Gate", L"https://pleiades.stoa.org/places/960751428");
addReading(L"road-east-mes-nineveh-karmallis", L"", L"Pleiades · Kar-Mullissu", L"https://pleiades.stoa.org/places/682032457");
group(L"mes-nineveh-south", L"Nineveh · southern approach towards Kalhu", -690, -612, L"Reconstructed corridor",
    L"A southern approach to Nineveh points towards Kalhu. The gate sector and the lower terraces constrain the sketch. It belongs to the capital’s seventh-century context. The [[road-east-mes-larissa:march described by Xenophon]] gives a later comparison along the same side of the Tigris.",
    L"Scardozzi (2011), Nineveh, figs. 13–16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=14",
    {
        {{43.17443,36.33658}, {43.186,36.318}, {43.207,36.29}, {43.234,36.257}, {43.262,36.223}, {43.292,36.195}, {43.312,36.166}, {43.331,36.14}, {43.339,36.114}},
    });
addReading(L"road-east-mes-nineveh-south", L"", L"Frahm, Sennacherib at Nineveh, city wall and gates", L"https://oracc.museum.upenn.edu/saao/knpp/downloads/frahm_jcsms3.pdf#page=6");
addReading(L"road-east-mes-nineveh-south", L"", L"Pleiades · Aššur Gate", L"https://pleiades.stoa.org/places/960751425");
addReading(L"road-east-mes-nineveh-south", L"", L"Scardozzi (2011), Kalhu, figs. 8–9", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=9");
group(L"mes-nineveh-west", L"West of the Tigris · the Eski Mosul approach", 0, 0, L"Reconstructed corridor",
    L"Several traces on the west bank run northwest towards the route from Eski Mosul. The study reports use in both Assyrian and Roman settings. The sketch stops on the west bank. The ancient crossing by Nineveh cannot be identified with a modern bridge.",
    L"Scardozzi (2011), Nineveh, figs. 13–16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=14",
    {
        {{43.104,36.345}, {43.077,36.366}, {43.038,36.39}, {43.0,36.405}, {42.957,36.421}, {42.914,36.447}, {42.87,36.471}, {42.809,36.489}, {42.756,36.509}},
    });
addReading(L"road-east-mes-nineveh-west", L"", L"Scardozzi (2011), satellite imagery of ancient Assyrian capitals", L"https://doi.org/10.1155/2011/917306");
group(L"mes-kalhu-gates", L"Kalhu · tracks beyond the north and east gates", 0, 0, L"Reconstructed corridor",
    L"Three approach directions are visible around Kalhu in 1969 imagery. The short traces on the terraces lead towards the northern and eastern wall sectors. The nearby channels south of Fort Shalmaneser are left out of the road layer. The date of the walls does not date the tracks.",
    L"Scardozzi (2011), Kalhu, figs. 8–9", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=9",
    {
        {{43.339,36.114}, {43.345,36.12}, {43.356,36.131}, {43.367,36.14}},
        {{43.35,36.105}, {43.36,36.103}, {43.369,36.102}, {43.38,36.104}},
        {{43.349,36.098}, {43.355,36.093}, {43.363,36.089}, {43.375,36.086}},
    });
addReading(L"road-east-mes-kalhu-gates", L"", L"Pleiades · Fort Shalmaneser", L"https://pleiades.stoa.org/places/586635000");
addReading(L"road-east-mes-kalhu-gates", L"", L"ORACC · Kalhu and its archaeological remains", L"https://oracc.museum.upenn.edu/nimrud/ancientkalhu/thecity/index.html");
group(L"mes-ashur-tabira", L"Ashur · the Tabira and western approaches", 0, 0, L"Reconstructed corridor",
    L"West of Ashur the 1967 image preserves hollow ways pointing northwest, west and southwest. Some approach the Tabira gates. The regional directions include Tell Alibat and Tulul al-Bag, but the local traces need not all be of one date.",
    L"Scardozzi (2011), Ashur, figs. 2–4", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=5",
    {
        {{43.26,35.456}, {43.244,35.462}, {43.234,35.47}, {43.227,35.478}, {43.216,35.483}, {43.205,35.487}},
        {{43.26,35.456}, {43.244,35.457}, {43.221,35.457}, {43.207,35.455}},
        {{43.26,35.456}, {43.244,35.446}, {43.229,35.441}, {43.208,35.438}},
    });
addReading(L"road-east-mes-ashur-tabira", L"", L"Scardozzi (2011), satellite imagery of ancient Assyrian capitals", L"https://doi.org/10.1155/2011/917306");
group(L"mes-ashur-isdere", L"East of Ashur · converging tracks by a former meander", 0, 0, L"Reconstructed corridor",
    L"On the opposite side of the Tigris the tracks converge by a former meander near Isdere. Northeastern and eastern branches point towards Tell Ibrahim Bayis and Tell Akrah. A third heads southeast. A ferry or bridge is possible, so the passage across the river is left open.",
    L"Scardozzi (2011), Ashur, figs. 2–4", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=5",
    {
        {{43.285,35.449}, {43.291,35.453}, {43.298,35.457}, {43.306,35.462}},
        {{43.285,35.449}, {43.292,35.448}, {43.3,35.446}, {43.308,35.442}},
        {{43.285,35.449}, {43.293,35.439}, {43.303,35.431}, {43.309,35.428}},
    });
addReading(L"road-east-mes-ashur-isdere", L"", L"Pleiades · Tall Ibrāhīm Bayis", L"https://pleiades.stoa.org/places/779089937");
addReading(L"road-east-mes-ashur-isdere", L"", L"Scardozzi (2011), satellite imagery of ancient Assyrian capitals", L"https://doi.org/10.1155/2011/917306");
group(L"mes-huwaish", L"Tell Huwaish · track from the northern gate", 0, 0, L"Road evidence",
    L"A hollow begins at the northern gate west of the Tigris. The local section follows the published grid, with the northwest continuation generalized from a second map. A first-millennium royal road is possible. Neither the royal name nor a date is secure for this trace.",
    L"Ziegler and Otto (2023), Tell Huwaish, pp. 237–239, fig. 4", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto.pdf#page=25",
    {
        {{43.224,35.6}, {43.221,35.606}, {43.218,35.612}, {43.216,35.618}, {43.213,35.623}, {43.209,35.634}, {43.205,35.646}, {43.197,35.681}, {43.183,35.7}, {43.164,35.72}, {43.145,35.744}, {43.13,35.771}, {43.118,35.801}, {43.104,35.822}},
    });
addReading(L"road-east-mes-huwaish", L"", L"Ziegler, Otto and Fink (2023), Fig. 11 and §5.E.3", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto-fink.pdf#page=39");
addReading(L"road-east-mes-huwaish", L"", L"Scardozzi (2011), fig. 5, road and canals near Ashur", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=8");
group(L"mes-huwaish-high", L"Tell Huwaish · western fork north of the Tigris bend", 0, 0, L"Road evidence",
    L"A second band of hollow ways diverges west of the northbound track and splits again near the hills. The sketch stops at the mapped traces. A proposed link with a station in an older itinerary is too uncertain to supply a road name or a date within the atlas.",
    L"Ziegler, Otto and Fink (2023), Fig. 11 and §5.E.3", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto-fink.pdf#page=39",
    {
        {{43.224,35.6}, {43.207,35.619}, {43.184,35.631}, {43.181,35.648}},
        {{43.197,35.664}, {43.179,35.676}, {43.156,35.7}, {43.139,35.72}, {43.12,35.743}, {43.102,35.77}, {43.09,35.782}, {43.064,35.805}},
        {{43.12,35.743}, {43.091,35.752}, {43.078,35.761}},
    });
addReading(L"road-east-mes-huwaish-high", L"", L"Ziegler and Otto (2023), Tell Huwaish, pp. 237–239, fig. 4", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto.pdf#page=25");
group(L"mes-babylon-crossing", L"Babylon · the lost crossing south of the palace", -604, -562, L"Reconstructed corridor",
    L"The [[road-east-mes-babylon-procession:Processional Way]] crossed the Lībil-ḫegalla canal south of the palace. Nebuchadnezzar II records a bridge for the procession. Flooding removed the pavement here. The dashed segment spans the gap between the excavations. The bridge itself occupied only part of it.",
    L"O. Pedersén · Babylon (2021), §5.5 and figs. 5.20–22", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=220",
    {
        {{44.422983,32.541489}, {44.422666,32.542814}},
    });
addReading(L"road-east-mes-babylon-crossing", L"", L"RIBo · Nebuchadnezzar II, canal and bridge, n. 26", L"https://oracc.museum.upenn.edu/ribo/babylon7/Q005597");
group(L"mes-merkes-temple", L"Babylon · Lower Temple Street in Merkes", -625, -539, L"Road evidence",
    L"A side street left the [[road-east-mes-babylon-procession:Processional Way]] and passed along the south side of the Ishtar temple in [[feature-merkes:Merkes]]. East of the temple it met the [[road-east-mes-merkes-east:eastern lane]]. The excavation plan gives the street alignment. The modern excavation name distinguishes it from the Ishtar Gate further north.",
    L"O. Pedersén · Babylon (2021), fig. 6.9, 50 m UTM plan", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246",
    {
        {{44.423739,32.539833}, {44.424079,32.539915}, {44.424265,32.539936}, {44.42447,32.539961}, {44.424856,32.540009}, {44.425165,32.54002}, {44.425655,32.54004}, {44.425787,32.54005}, {44.426282,32.54025}},
    });
addReading(L"road-east-mes-merkes-temple", L"", L"O. Pedersén · Babylon (2021), fig. 6.10 and §6.3", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
group(L"mes-merkes-east", L"Babylon · Ostweg in Merkes", -625, -539, L"Road evidence",
    L"The lane called Ostweg on the excavators’ plan cuts across [[road-east-mes-merkes-temple:Lower Temple Street]] between house blocks in [[feature-merkes:Merkes]]. The sketch follows the Neo-Babylonian plan and ends where the walls no longer define the lane clearly. The dates select the period represented by the plan.",
    L"O. Pedersén · Babylon (2021), fig. 6.10, streets and houses", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247",
    {
        {{44.425162,32.54048}, {44.425164,32.540416}, {44.425165,32.54002}, {44.425188,32.539677}, {44.425319,32.53929}},
    });
addReading(L"road-east-mes-merkes-east", L"", L"O. Pedersén · Babylon (2021), fig. 6.9, coordinate grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246");
group(L"mes-babylon-east", L"Babylon · towards the Marduk Gate", -625, -539, L"Reconstructed corridor",
    L"A broad street met the [[road-east-mes-babylon-procession:Processional Way]] at the main eastern entrance to the ziggurat precinct. Further east, Pedersén suggests that it may have continued to the Marduk Gate. The line through the intervening blocks follows that proposal. It ends at the gate and leaves the route outside open.",
    L"O. Pedersén · Babylon (2021), §5.1, tentative identification and fig. 5.2", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=204",
    {
        {{44.424608,32.537167}, {44.426988,32.538034}, {44.434429,32.541902}},
    });
addReading(L"road-east-mes-babylon-east", L"", L"O. Pedersén · Babylon (2021), figs. 5.12–14, east entrance", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=214");
group(L"mes-harran", L"Edessa to Carrhae across the Harran plain", 381, 384, L"Recorded journey",
    L"After three days at [[feature-tp-edessa:Edessa]], Egeria travelled southeast to [[feature-osr-carrhae:Carrhae]]. The route across the plain is a relief model between the two towns. No intermediate stage is named here. The dates give one proposed window for the whole pilgrimage.",
    L"Egeria · Itinerarium 20.1–2, Carrhae", L"https://sophiascriptura.com/fathers/egeria-itinerarium/20-1/",
    {
        {{38.795,37.15}, {38.86458,37.07708}, {38.86458,37.06042}, {38.88125,37.03958}, {38.88125,37.02708}, {39.02708,36.87708}, {39.031,36.864}},
    });
addReading(L"road-east-mes-harran", L"", L"Egeria · Itinerarium 18–19, Batnae and Edessa", L"https://sophiascriptura.com/fathers/egeria-itinerarium/10-1/");
addReading(L"road-east-mes-harran", L"", L"The Classical Quarterly · chronology, note 2", L"https://www.cambridge.org/core/journals/classical-quarterly/article/abs/holy-land-pilgrimage-and-western-audiences-some-reflections-on-egeria-and-her-circle/3DD783235C62D3887A5EAF48D542D2FE");
addReading(L"road-east-mes-harran", L"", L"Encyclopaedia Iranica · Ḥarrān", L"https://www.iranicaonline.org/articles/harran/");
addReading(L"road-east-mes-harran", L"", L"NOAA · ETOPO 2022, modern relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"mes-nineveh-halahhi", L"Two possible exits towards Dur-Sharrukin", -690, -612, L"Reconstructed corridor",
    L"The Halahhi Gate faced the [[road-east-mes-khorsabad:road to Dur-Sharrukin]]. Reade considers two openings on the east wall. The more southerly one is labelled [[road-east-mes-nineveh-billa:Shibaniba]] on other plans. The lines show competing identifications. Their meeting point on the Khosr approach is approximate.",
    L"J. E. Reade, The Gates of Nineveh, SAAB 22 (2016), pp. 80–81, Gate 8", L"https://www.academia.edu/120644965/2016_The_Gates_of_Nineveh",
    {
        {{43.1619,36.37636}, {43.1635,36.3796}, {43.1678,36.3855}, {43.1734,36.3913}, {43.183,36.4}},
        {{43.16681,36.37186}, {43.1693,36.3738}, {43.171,36.3774}, {43.1731,36.3848}, {43.177,36.3921}, {43.183,36.4}},
    }, {{L"North opening", 1}, {L"South opening", 1}});
addReading(L"road-east-mes-nineveh-halahhi", L"", L"Pleiades · Halahhu Gate (CC BY 3.0)", L"https://pleiades.stoa.org/places/719936357");
addReading(L"road-east-mes-nineveh-halahhi", L"", L"Pleiades · Šibaniba Gate (CC BY 3.0)", L"https://pleiades.stoa.org/places/719936356");
addReading(L"road-east-mes-nineveh-halahhi", L"", L"Scardozzi (2011), §3.4, fig. 16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=15");
group(L"mes-nineveh-nergal", L"The paved avenue from Kuyunjik to the Nergal Gate", -690, -612, L"Road evidence",
    L"A straight stone-paved avenue led from the north end of Kuyunjik through the lower town of [[settlement-pleiades-874621:Nineveh]]. Lumsden identifies it with the Royal Road. The gate inscription records a ritual procession. The dates refer to the walled capital.",
    L"S. Lumsden, Nineveh, the Great City (2017), p. 185, fig. 36.1", L"https://www.sidestone.com/openaccess/9789088904967.pdf#page=187",
    {
        {{43.15315,36.36255}, {43.15134,36.36541}, {43.14954,36.36827}, {43.14773,36.37113}},
    });
addReading(L"road-east-mes-nineveh-nergal", L"", L"Heidelberg University, Nergal Gate, foundation inscription", L"https://ninive.uni-heidelberg.de/ng_introduction_en.html");
addReading(L"road-east-mes-nineveh-nergal", L"", L"J. Ur, The Topography of Nineveh, p. 61", L"https://www.sidestone.com/openaccess/9789088904967.pdf#page=63");
addReading(L"road-east-mes-nineveh-nergal", L"", L"Pleiades contributors · Nergal Gate (CC BY 3.0)", L"https://pleiades.stoa.org/places/605179374");
group(L"mes-nineveh-tarbisu", L"The Tigris bend between the Nergal Gate and Tarbisu", 0, 0, L"Reconstructed corridor",
    L"Beyond the [[road-east-mes-nineveh-nergal:Nergal Gate]] the approach to Tarbisu skirts a bend of the [[river-120:Tigris]]. The gate took its name from the god worshipped there. Ur suggests the paving might have continued outside the walls. The extent of that surface is unknown. The gate marks the transition from street evidence to a proposed continuation.",
    L"J. Ur, The Topography of Nineveh (2017), p. 61", L"https://www.sidestone.com/openaccess/9789088904967.pdf#page=63",
    {
        {{43.14773,36.37113}, {43.1435,36.3777}, {43.1386,36.3841}, {43.1325,36.3902}, {43.1251,36.3975}, {43.1164,36.4001}, {43.1063,36.4028}, {43.0942,36.4031}, {43.0847,36.4064}, {43.07741,36.40884}},
    });
addReading(L"road-east-mes-nineveh-tarbisu", L"", L"J. E. Reade, The Gates of Nineveh, SAAB 22 (2016), Gate 10, the river bend", L"https://www.academia.edu/120644965/2016_The_Gates_of_Nineveh");
addReading(L"road-east-mes-nineveh-tarbisu", L"", L"L. Salih, The Nergal Gate, p. 94", L"https://www.sidestone.com/openaccess/9789088904967.pdf#page=96");
addReading(L"road-east-mes-nineveh-tarbisu", L"", L"Pleiades · Tarbiṣu (CC BY 3.0)", L"https://pleiades.stoa.org/places/30774368");
addReading(L"road-east-mes-nineveh-tarbisu", L"", L"Pleiades contributors · Nergal Gate (CC BY 3.0)", L"https://pleiades.stoa.org/places/605179374");
group(L"mes-kalhu-quwair", L"Kalhu and Arbela by the Quwair crossing", 0, 0, L"Reconstructed corridor",
    L"The proposed east gate of [[settlement-pleiades-894019:Kalhu]] lay just north of Fort Shalmaneser. The line starts at the outer end of the [[road-east-mes-kalhu-gates:southeastern trace]]. The excavators connect the gate with the road to [[feature-journey-874341:Arbela]] by Quwair. [[road-east-mes-balawat-kilizu:Kilizu]] guides the eastern approach. The ford on the [[feature-greater-zab:Greater Zab]] remains open.",
    L"J. and D. Oates, Nimrud (2001), p. 28, The defences of the city and the citadel", L"https://www.bisi.ac.uk/wp-content/uploads/publications/nimrud_oates.pdf#page=38",
    {
        {{43.375,36.086}, {43.391,36.084}, {43.411,36.082}, {43.431,36.076}, {43.45,36.071}, {43.47,36.066}},
        {{43.516,36.045}, {43.553,36.057}, {43.598,36.066}, {43.647,36.076}, {43.697,36.09}, {43.75179,36.1048}, {43.804,36.12}, {43.851,36.136}, {43.898,36.152}, {43.949,36.169}, {44.01,36.19}},
    });
addReading(L"road-east-mes-kalhu-quwair", L"", L"Scardozzi (2011), §3.2, fig. 8, Kalhu gate approaches", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=9");
addReading(L"road-east-mes-kalhu-quwair", L"", L"A. Invernizzi, Kilizu i. The Site, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/kilizu/kilizu-i-the-site/");
addReading(L"road-east-mes-kalhu-quwair", L"", L"Pleiades contributors · Kilizu (CC BY 3.0)", L"https://pleiades.stoa.org/places/894027");
addReading(L"road-east-mes-kalhu-quwair", L"", L"GeoNames · Al Kuwayr (CC BY 4.0)", L"https://www.geonames.org/99129/");
group(L"mes-nineveh-balawat", L"Southeast of Nineveh towards Balawat", 0, 0, L"Reconstructed corridor",
    L"One axis of the enclosure at Balawat points towards [[settlement-pleiades-874621:Nineveh]]. Reade associates this approach with Gate 4. A viaduct spanned the moat, but the crossing of the canal farther east is unknown. The line begins beyond the canal.",
    L"J. E. Reade, The Gates of Nineveh, SAAB 22 (2016), pp. 71–72, Gate 4 and fig. 20", L"https://www.academia.edu/120644965/2016_The_Gates_of_Nineveh",
    {
        {{43.196,36.331}, {43.223,36.318}, {43.251,36.304}, {43.282,36.287}, {43.312,36.274}, {43.342,36.26}, {43.371,36.244}, {43.4033,36.2294}},
    });
addReading(L"road-east-mes-nineveh-balawat", L"", L"J. Oates, Balawat, Recent Excavations and a New Gate, p. 41", L"https://resources.metmuseum.org/resources/metpublications/pdf/Essays_on_Near_Eastern_Art_and_Archaeology_in_Honor_of_Charles_Kyrle_Wilkinson.pdf#page=42");
addReading(L"road-east-mes-nineveh-balawat", L"", L"CDLI · Imgur-Enlil (Balawat), provenance 275", L"https://cdli.earth/proveniences/275");
addReading(L"road-east-mes-nineveh-balawat", L"", L"Pleiades · Balāwāt (CC BY 3.0)", L"https://pleiades.stoa.org/places/924247288");
group(L"mes-balawat-kilizu", L"Balawat and Kilizu on opposite sides of the Greater Zab", 0, 0, L"Reconstructed corridor",
    L"The enclosure at Balawat also faces the proposed crossing at Tell Abu Sheetha. East of the [[feature-greater-zab:Greater Zab]] the route leads towards Kilizu at Qasr Shemamok. The modern village name helps locate the district. No landing or precise ford is marked.",
    L"J. Oates, Balawat, Recent Excavations and a New Gate, p. 41", L"https://resources.metmuseum.org/resources/metpublications/pdf/Essays_on_Near_Eastern_Art_and_Archaeology_in_Honor_of_Charles_Kyrle_Wilkinson.pdf#page=42",
    {
        {{43.4033,36.2294}, {43.422,36.213}, {43.444,36.189}, {43.463,36.167}, {43.478,36.15}, {43.492,36.135}, {43.503,36.124}},
        {{43.536,36.116}, {43.557,36.114}, {43.597,36.112}, {43.637,36.107}, {43.687,36.105}, {43.721,36.104}, {43.75179,36.1048}},
    });
addReading(L"road-east-mes-balawat-kilizu", L"", L"J. E. Reade, The Gates of Nineveh, SAAB 22 (2016), pp. 71–72, the route via Kilizi", L"https://www.academia.edu/120644965/2016_The_Gates_of_Nineveh");
addReading(L"road-east-mes-balawat-kilizu", L"", L"CDLI · Imgur-Enlil (Balawat), provenance 275", L"https://cdli.earth/proveniences/275");
addReading(L"road-east-mes-balawat-kilizu", L"", L"Pleiades contributors · Kilizu (CC BY 3.0)", L"https://pleiades.stoa.org/places/894027");
addReading(L"road-east-mes-balawat-kilizu", L"", L"GeoNames · Abu Shitah (CC BY 4.0)", L"https://www.geonames.org/7018410/");
group(L"mes-arbela-hiptunu", L"Urzana’s approach to Arbela from the Greater Zab", -722, -705, L"Reconstructed corridor",
    L"Urzana’s letter lists Ḫiptūnu, Muši and Anate or Issēte before [[feature-journey-874341:Arbela]]. Koliński proposes site US 164 for Ḫiptūnu and a route by the Kore valley and Dêrê plain. The other stops remain unplaced. The dates cover the reign of Sargon II.",
    L"R. Koliński, The Greater Zab Valley (2022), pp. 43–44, Route 2, K 1079", L"https://api.pageplace.de/preview/DT0400.9783447392594_A45105923/preview-9783447392594_A45105923.pdf#page=45",
    {
        {{44.154,36.609}, {44.145,36.604}, {44.137,36.597}, {44.131,36.59}, {44.125,36.59}, {44.12,36.596}, {44.116,36.602}, {44.108,36.601}, {44.104,36.598}, {44.109,36.593}, {44.107,36.585}, {44.108,36.579}, {44.111,36.572}, {44.115,36.563}, {44.114,36.555}, {44.116,36.548}, {44.121,36.539}, {44.127,36.533}, {44.128,36.526}, {44.136,36.516}, {44.141,36.512}, {44.143,36.508}, {44.141,36.5}, {44.141,36.493}, {44.143,36.487}, {44.135,36.475}, {44.121,36.461}, {44.108,36.444}, {44.099,36.42}, {44.097,36.404}, {44.102,36.379}, {44.102,36.355}, {44.088,36.326}, {44.075,36.298}, {44.049,36.261}, {44.029,36.228}, {44.01,36.19}},
    });
addReading(L"road-east-mes-arbela-hiptunu", L"", L"Koliński, p. 43, valley route and later mountain alternative", L"https://api.pageplace.de/preview/DT0400.9783447392594_A45105923/preview-9783447392594_A45105923.pdf#page=44");
addReading(L"road-east-mes-arbela-hiptunu", L"", L"G. B. Lanfranchi (1995), pp. 132–134, alternative location of Issēte", L"https://oracc.museum.upenn.edu/saao/aebp/downloads/lanfranchi_assyrian_geography_1995.pdf#page=8");
addReading(L"road-east-mes-arbela-hiptunu", L"", L"GeoNames · Diri (CC BY 4.0)", L"https://www.geonames.org/446360/");
addReading(L"road-east-mes-arbela-hiptunu", L"", L"GeoNames · Pankan (CC BY 4.0)", L"https://www.geonames.org/7539035/");
group(L"mes-arbela-trpa", L"Trpa Spiyan and the farms south of Arbela", 0, 0, L"Reconstructed corridor",
    L"Trpa Spiyan lies south of [[feature-journey-874341:Arbela]]. The excavators of nearby Qach Rresh infer a north–south road and suggest a second connection west towards [[road-east-mes-balawat-kilizu:Kilizu]] by Aliawa. The western link is less certain. Settlement locations guide both lines.",
    L"P. M. Creamer et al., Iraq 86 (2024), pp. 194, 219, fig. 1", L"https://api.repository.cam.ac.uk/server/api/core/bitstreams/33bd7225-ed5c-43a3-b62d-823c762365e9/content#page=27",
    {
        {{44.01,36.19}, {43.991,36.156}, {43.974,36.121}, {43.958,36.084}, {43.945,36.047}, {43.936,36.023}, {43.933,36.006}, {43.9312,35.9872}},
        {{43.9312,35.9872}, {43.897,35.995}, {43.86,36.002}, {43.829,36.008}, {43.808,36.013}, {43.791,36.039}, {43.776,36.071}, {43.75179,36.1048}},
    });
addReading(L"road-east-mes-arbela-trpa", L"", L"Creamer et al., fig. 1 and Trpa Spiyan, p. 194", L"https://api.repository.cam.ac.uk/server/api/core/bitstreams/33bd7225-ed5c-43a3-b62d-823c762365e9/content#page=2");
addReading(L"road-east-mes-arbela-trpa", L"", L"Italian Archaeological Expedition, Helawa and Aliawa, fig. 2", L"https://apeiron.iulm.it/handle/10808/21938");
addReading(L"road-east-mes-arbela-trpa", L"", L"GeoNames · Trpespyan (CC BY 4.0)", L"https://www.geonames.org/90127/");
addReading(L"road-east-mes-arbela-trpa", L"", L"GeoNames · ‘Aliyāwah (CC BY 4.0)", L"https://www.geonames.org/7018313/");
addReading(L"road-east-mes-arbela-trpa", L"", L"Pleiades contributors · Kilizu (CC BY 3.0)", L"https://pleiades.stoa.org/places/894027");
group(L"mes-hatra-northwest-forks", L"The forks northwest of Hatra", 0, 0, L"Reconstructed corridor",
    L"A hollow way northwest of Hatra turns north across the steppe west of Wadi Tharthar. A track from the southwest meets it twice, enclosing a triangle. The northern trace ends well short of the separate [[road-east-mes-hatra-dera:Tell Dera track]]. The junctions follow the published satellite interpretation. The hollows have no independent dates.",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{42.71834,35.58788}, {42.682,35.611}, {42.655,35.62}, {42.631,35.634}, {42.603,35.649}, {42.596,35.668}, {42.589,35.701}, {42.582,35.747}, {42.595,35.77}, {42.608,35.794}},
        {{42.439,35.597}, {42.478,35.63}, {42.519,35.665}, {42.544,35.688}, {42.561,35.714}, {42.582,35.747}},
        {{42.544,35.688}, {42.572,35.667}, {42.603,35.649}},
        {{42.575,35.607}, {42.575,35.643}, {42.572,35.667}},
    });
addReading(L"road-east-mes-hatra-northwest-forks", L"", L"Foietta, Thiasos 9.1 (2020), pp. 154–157, fig. 2, CORONA mapping and chronology", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=5");
addReading(L"road-east-mes-hatra-northwest-forks", L"", L"Altaweel and Hauser (2004), fig. 2, reproduced in Foietta (2020), fig. 6", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
group(L"mes-hatra-ashur-foietta", L"The Ashur approach east of Hatra in Foietta’s survey", 0, 0, L"Reconstructed corridor",
    L"The hollow way east of Hatra runs about three kilometres north of the middle stretch on the [[road-east-mes-hatra-ashur:earlier Ashur map]] near 43° E. Foietta traces a [[road-east-mes-hatra-saadya:northerly branch]] here. The two maps may show the same corridor. The line follows Foietta’s reading and ends west of Ashur. Its date is uncertain.",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{42.71834,35.58788}, {42.776,35.578}, {42.825,35.575}, {42.882,35.562}, {42.919,35.55}, {42.982,35.543}, {43.026,35.539}, {43.061,35.526}, {43.109,35.499}, {43.16,35.487}, {43.195,35.476}},
    });
addReading(L"road-east-mes-hatra-ashur-foietta", L"", L"Altaweel and Hauser (2004), fig. 2, reproduced in Foietta (2020), fig. 6", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-mes-hatra-ashur-foietta", L"", L"Foietta, Thiasos 9.1 (2020), pp. 154–157, fig. 2, CORONA mapping and chronology", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=5");
group(L"mes-hatra-saadya", L"A branch towards Tell Saadya al Gharbi", 0, 0, L"Reconstructed corridor",
    L"A northbound track leaves the [[road-east-mes-hatra-ashur-foietta:Ashur approach]] and forks again. One arm turns northwest and fades south of Tell Saadya al Gharbi. An inscription from the site mentions water and a place to rest. The eastern arm ends on the plain. Neither arm has a secure date.",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{43.026,35.539}, {43.024,35.57}, {43.028,35.603}, {43.024,35.628}, {43.013,35.638}, {42.986,35.658}, {42.962,35.682}, {42.947,35.698}, {42.922,35.709}},
        {{43.028,35.603}, {43.058,35.602}, {43.103,35.6}, {43.132,35.6}, {43.169,35.596}},
    });
addReading(L"road-east-mes-hatra-saadya", L"", L"Foietta, The kingdom of Hatra, p. 308, no. 35, Tell Saadya al Gharbi", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=10");
addReading(L"road-east-mes-hatra-saadya", L"", L"Foietta, Thiasos 9.1 (2020), pp. 154–157, fig. 2, CORONA mapping and chronology", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=5");
addReading(L"road-east-mes-hatra-saadya", L"", L"Pleiades · Tell Saadya al Gharbi", L"https://pleiades.stoa.org/places/894151");
group(L"mes-karsi-gorge", L"The gorge above Karsi and the descent to Singara", 0, 0, L"Reconstructed corridor",
    L"A mule track from [[road-east-mes-karsi:Karsi]] climbs the north side of a valley and crosses the ridge into a valley descending to Singara. Oates thought terraces on the ascent might be Roman. Comfort doubts the main road took so steep a route. The line follows the relief. The precise pass and the date of the terraces are uncertain.",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), pp. 71–72 and pl. V", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=87",
    {
        {{41.68,36.389}, {41.681,36.385}, {41.683,36.382}, {41.688,36.38}, {41.692,36.377}, {41.699,36.377}, {41.706,36.374}, {41.711,36.372}, {41.718,36.371}, {41.725,36.37}, {41.733,36.372}, {41.743,36.373}, {41.753,36.375}, {41.763,36.375}, {41.772,36.377}, {41.78,36.378}, {41.785,36.377}, {41.79,36.372}, {41.795,36.367}, {41.802,36.361}, {41.808,36.353}, {41.815,36.348}, {41.821,36.344}, {41.83,36.339}, {41.837,36.34}, {41.844,36.339}, {41.851,36.336}, {41.855,36.332}, {41.857,36.326}, {41.862,36.322}},
    });
addReading(L"road-east-mes-karsi-gorge", L"", L"Foietta (2020), p. 157, Karsi milestone", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=7");
addReading(L"road-east-mes-karsi-gorge", L"", L"A. Comfort, Travelling between the Euphrates and the Tigris in Late Antiquity, n. 16, Kursi", L"https://www.academia.edu/40686646/Travelling_between_the_Euphrates_and_the_Tigris_in_Late_Antiquity");
addReading(L"road-east-mes-karsi-gorge", L"", L"GeoNames · Karsi (CC BY 4.0)", L"https://www.geonames.org/94091/");
addReading(L"road-east-mes-karsi-gorge", L"", L"Pleiades · Singara (CC BY 3.0)", L"https://pleiades.stoa.org/places/874699");
addReading(L"road-east-mes-karsi-gorge", L"", L"Terrain Tiles · Skadi, N36E041, relief reference", L"https://registry.opendata.aws/terrain-tiles/");
group(L"mes-afar-abu-marya", L"Tell Afar to Eski Mosul by Tell Abu Marya", 0, 0, L"Reconstructed corridor",
    L"The plain northeast of Tell Afar offers a short route to the Tigris via Tell Abu Marya. Oates considered this way to [[road-east-mes-nineveh-west:Eski Mosul]], though the distances on the Peutinger Map led him to favour a crossing farther south at Mosul. The line sketches the alternative across the plain. The river crossing remains unlocated.",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), p. 80, alternative via Tell Abu Marya", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=96",
    {
        {{42.44348,36.37404}, {42.462,36.384}, {42.49,36.394}, {42.523,36.402}, {42.566,36.418}, {42.59727,36.42974}, {42.628,36.443}, {42.656,36.462}, {42.683,36.483}, {42.712,36.497}, {42.735,36.504}, {42.756,36.509}},
    });
addReading(L"road-east-mes-afar-abu-marya", L"", L"Pleiades · Tel Afar / Ad Pontem? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874720");
addReading(L"road-east-mes-afar-abu-marya", L"", L"Pleiades · Tell Abu Marya (CC BY 3.0)", L"https://pleiades.stoa.org/places/874723");
addReading(L"road-east-mes-afar-abu-marya", L"", L"Scardozzi (2011), Nineveh and the Eski Mosul road, figs. 13–16", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=14");
group(L"mes-afar-foothills", L"The piedmont tracks on either side of Tell Afar", 0, 0, L"Reconstructed corridor",
    L"A hollow way southeast of [[road-east-mes-afar-abu-marya:Tell Afar]] follows the foothills past survey site 166 towards Khirbet Sheikh Ibrahim. Shorter traces to the west pass near Ober Mella Yasim. Foietta suggests that some of the small sites beside these tracks served as forts or stopping places. Gaps remain around the town and the tracks have no independent dates.",
    L"E. Foietta, Thiasos 9.1 (2020), pp. 166–167, fig. 17, sites 149–129", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17",
    {
        {{42.329,36.374}, {42.347,36.372}, {42.366,36.37}, {42.379,36.368}},
        {{42.389,36.369}, {42.405,36.369}, {42.424,36.372}, {42.429,36.372}},
        {{42.459,36.361}, {42.472,36.354}, {42.485,36.343}, {42.501,36.327}, {42.524,36.315}, {42.551,36.303}, {42.581,36.294}, {42.607,36.283}, {42.633,36.28}, {42.652,36.284}, {42.676,36.274}, {42.693,36.266}},
    });
addReading(L"road-east-mes-afar-foothills", L"", L"Foietta (2020), p. 166, possible stopping places", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=16");
addReading(L"road-east-mes-afar-foothills", L"", L"Foietta (2020), p. 163, fig. 9, regional grid and site numbers", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=13");
addReading(L"road-east-mes-afar-foothills", L"", L"Foietta (2020), pp. 161–162, nos. 149, 144 and 128", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=11");
group(L"mes-gaulat-singara", L"From Singara to the Gaulat pass", 0, 0, L"Reconstructed corridor",
    L"A track from [[road-east-mes-singara:Singara]] skirted the southern foothills before turning north towards the gap between Jebel Sinjar and Jebel Ishkaft. Oates places it about six kilometres west of the Roman post at Ain Sinu. The turn follows the edge of the hills. The date of the surviving track remains uncertain.",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), pp. 80–81, Ain Sinu–Zagurae, (i) The Site", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=97",
    {
        {{41.862,36.322}, {41.911,36.332}, {41.971,36.342}, {42.021,36.349}, {42.057,36.352}, {42.093,36.36}, {42.11,36.368}, {42.121,36.383}, {42.13,36.396}, {42.138,36.403}},
    });
addReading(L"road-east-mes-gaulat-singara", L"", L"GeoNames · Kawlat / Gaulat (CC BY 4.0)", L"https://www.geonames.org/383556/");
addReading(L"road-east-mes-gaulat-singara", L"", L"Pleiades · Ain Sinu / Zagurae? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874306");
addReading(L"road-east-mes-gaulat-singara", L"", L"Foietta (2020), p. 157, sites 208 and 229", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=7");
group(L"mes-gaulat-afar", L"The caravan track north of Ain Sinu", 0, 0, L"Reconstructed corridor",
    L"The caravan track from [[road-east-mes-afar-abu-marya:Tell Afar]] to the [[road-east-mes-gaulat-singara:Gaulat pass]] ran north of the ridge at Ain Sinu. Oates puts it about a kilometre from the Roman post. A different east–west road ran through the post itself. The track across the plain is approximate and its age uncertain.",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), pp. 80–81, Ain Sinu–Zagurae, (i) The Site", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=96",
    {
        {{42.44348,36.37404}, {42.419,36.378}, {42.386,36.381}, {42.344,36.385}, {42.31,36.384}, {42.27,36.381}, {42.228,36.379}, {42.194,36.378}, {42.177,36.379}, {42.164,36.384}, {42.15,36.393}, {42.138,36.403}},
    });
addReading(L"road-east-mes-gaulat-afar", L"", L"Oates (1968), p. 81, tracks to the pass and station", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=97");
addReading(L"road-east-mes-gaulat-afar", L"", L"GeoNames · Kawlat / Gaulat (CC BY 4.0)", L"https://www.geonames.org/383556/");
addReading(L"road-east-mes-gaulat-afar", L"", L"Pleiades · Ain Sinu / Zagurae? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874306");
addReading(L"road-east-mes-gaulat-afar", L"", L"Pleiades · Tel Afar / Ad Pontem? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874720");
group(L"mes-abrat-forks", L"Short tracks around Tell Abrat al-Saghira", 0, 0, L"Reconstructed corridor",
    L"The [[road-east-mes-afar-foothills:foothill track]] reaches Tell Abrat al-Saghira from the east. Short hollows also fan out south and northwest from the mound. A Hatran inscription and the outline of the ruins led Foietta to suggest a frontier fort here. The inscription cannot date the tracks. The western traces fade before Ain Sinu.",
    L"E. Foietta, Thiasos 9.1 (2020), pp. 165–167, figs. 14 and 17, site 209", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17",
    {
        {{42.329,36.374}, {42.314,36.381}, {42.304,36.387}, {42.297,36.391}, {42.287,36.392}},
        {{42.329,36.374}, {42.328,36.364}, {42.329,36.354}, {42.328,36.346}, {42.322,36.35}},
        {{42.329,36.374}, {42.338,36.377}, {42.347,36.378}},
    });
addReading(L"road-east-mes-abrat-forks", L"", L"Foietta (2020), pp. 165–166, inscription and CORONA image", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=15");
addReading(L"road-east-mes-abrat-forks", L"", L"Foietta (2020), p. 163, fig. 9, regional grid and site numbers", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=13");
group(L"mes-sinu-vicat", L"The proposed stations from Ain Sinu to Tell Afar", 0, 0, L"Recorded journey",
    L"Oates identified Zagurae, Vicat and Ad Pontem with Ain Sinu, Tell Ibra and [[road-east-mes-afar-abu-marya:Tell Afar]]. His distance of fourteen kilometres east of Ain Sinu and the inscribed stone point to [[road-east-mes-abrat-forks:survey site 209]]. The line links proposed stops. The nearby [[road-east-mes-afar-foothills:hollows]] survive only in stretches.",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), pp. 78–81, Zagurae, Vicat and Ad Pontem", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=95",
    {
        {{42.17693,36.36901}, {42.205,36.367}, {42.231,36.365}, {42.261,36.364}, {42.285,36.368}, {42.305,36.372}, {42.329,36.374}, {42.357,36.373}, {42.386,36.371}, {42.412,36.372}, {42.44348,36.37404}},
    });
addReading(L"road-east-mes-sinu-vicat", L"", L"Foietta (2020), pp. 162–166, n. 37 and figs. 13–15, inscribed stone at site 209", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=12");
addReading(L"road-east-mes-sinu-vicat", L"", L"Foietta (2020), p. 163, fig. 9, regional grid and site numbers", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=13");
addReading(L"road-east-mes-sinu-vicat", L"", L"Pleiades · Ain Sinu / Zagurae? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874306");
addReading(L"road-east-mes-sinu-vicat", L"", L"Pleiades · Tel Afar / Ad Pontem? (CC BY 3.0)", L"https://pleiades.stoa.org/places/874720");
group(L"mes-merkes-upper", L"Merkes · Upper Temple Street", -625, -539, L"Road evidence",
    L"The street north of the Ishtar temple in [[feature-merkes:Merkes]] ran between residential blocks. The excavators called it Obere Tempelstrasse. At its eastern crossing it met [[road-east-mes-merkes-east:Ostweg]]. The plotted stretch ends at the edge of the excavated houses.",
    L"O. Pedersén, Babylon (2021) · §6.3 and fig. 6.9, excavated streets and 50 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246",
    {
        {{44.424018,32.540266}, {44.424456,32.540287}, {44.424456,32.540332}, {44.424841,32.54036}, {44.425164,32.540416}, {44.425411,32.540444}, {44.42588,32.540531}},
    });
addReading(L"road-east-mes-merkes-upper", L"", L"O. Pedersén, fig. 6.10 · Reuther’s Neo-Babylonian plan", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
group(L"mes-merkes-flanks", L"Merkes · Lanes west of the temple", -625, -539, L"Road evidence",
    L"Two parallel lanes west of the temple linked [[road-east-mes-merkes-upper:Upper Temple Street]] and [[road-east-mes-merkes-temple:Lower Temple Street]]. The inner lane skirts the temple wall. The other passes a block of houses. The map dates refer to the excavated phase.",
    L"O. Pedersén, Babylon (2021) · §6.3 and fig. 6.9, excavated streets and 50 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246",
    {
        {{44.423929,32.540532}, {44.424018,32.540266}, {44.42407,32.540097}, {44.424079,32.539915}},
        {{44.424446,32.540539}, {44.424456,32.540332}, {44.424456,32.540287}, {44.42447,32.539961}},
    });
addReading(L"road-east-mes-merkes-flanks", L"", L"O. Pedersén, fig. 6.10 · Reuther’s Neo-Babylonian plan", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
group(L"mes-merkes-south", L"Merkes · Lanes beside the southern houses", -625, -539, L"Road evidence",
    L"From [[road-east-mes-merkes-temple:Lower Temple Street]] a lane ran south past a short side street towards the next block. The spur to the west leads towards the [[road-east-mes-babylon-procession:Processional Way]]. These lines follow the space between house walls.",
    L"O. Pedersén, Babylon (2021) · §6.3 and fig. 6.9, excavated streets and 50 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246",
    {
        {{44.424265,32.539936}, {44.424318,32.539572}, {44.424341,32.539403}, {44.424405,32.53913}},
        {{44.423964,32.539537}, {44.424318,32.539572}},
        {{44.424341,32.539403}, {44.424645,32.539438}, {44.424785,32.539453}, {44.424851,32.539263}, {44.425319,32.53929}},
    });
addReading(L"road-east-mes-merkes-south", L"", L"O. Pedersén, fig. 6.10 · Reuther’s Neo-Babylonian plan", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
group(L"mes-merkes-east-block", L"Merkes · Eastern residential crossroads", -625, -539, L"Road evidence",
    L"A lane east of [[road-east-mes-merkes-east:Ostweg]] runs south from the lower temple street and turns beside a residential block. A cross street runs west to Ostweg. The plan gives no continuous route to the city wall.",
    L"O. Pedersén, Babylon (2021) · §6.3 and fig. 6.9, excavated streets and 50 m grid", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246",
    {
        {{44.425787,32.54005}, {44.425847,32.53986}, {44.426032,32.539485}, {44.426161,32.539214}},
        {{44.425847,32.53986}, {44.425612,32.539799}, {44.425188,32.539677}},
        {{44.426032,32.539485}, {44.425634,32.539371}, {44.425319,32.53929}},
    });
addReading(L"road-east-mes-merkes-east-block", L"", L"O. Pedersén, fig. 6.10 · Reuther’s Neo-Babylonian plan", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
group(L"geo-mes-ashur-west", L"Western break on the approach from Hatra to Ashur", 0, 0, L"Modelled road",
    L"The first two hollows east of Hatra face one another across a low rise. A route following the gentler ground could span the break. The published traces stop at its edges, and the separate northern reading stays independent. Compare [[road-east-mes-hatra-ashur:Hatra to Ashur across the steppe]].",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.978,35.512}, {42.98833,35.51056}, {43.01333,35.51056}, {43.018,35.509}},
    });
addReading(L"road-east-geo-mes-ashur-west", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-ashur-west", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-ashur-east", L"Eastern break on the steppe road to Ashur", 0, 0, L"Modelled road",
    L"Across the second gap towards Ashur a shallow bend to the south fits the relief between the middle and eastern traces. The bend is calculated. The image does not establish continuous rutting or a station here. Compare [[road-east-mes-hatra-ashur:Hatra to Ashur across the steppe]].",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{43.113,35.484}, {43.12444,35.47611}, {43.12917,35.47556}, {43.13444,35.4725}, {43.167,35.471}},
    });
addReading(L"road-east-geo-mes-ashur-east", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-ashur-east", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-makhul", L"Gap before Tell Jedaydah at the foot of Jebel Makhul", 0, 0, L"Modelled road",
    L"The southeast trace and the stretch towards Tell Jedaydah point along the same side of the ridge. The inferred path stays on its western apron. A separate junction with tracks from Ashur farther south remains unknown. Compare [[road-east-mes-hatra-makhul:Hatra to Tell Jedaydah beside Jebel Makhul]].",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{43.15,35.296}, {43.1775,35.26528}, {43.18222,35.24972}, {43.18917,35.23917}, {43.19,35.233}},
    });
addReading(L"road-east-geo-mes-makhul", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-makhul", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-dera", L"Interruption in the northern track towards Tell Dera", 0, 0, L"Modelled road",
    L"The ground north of Hatra rises gently between the trace near Tell Turkmaniah and the section towards Tell Dera. The model follows that axis through the interruption. Small seasonal channels and the age of a possible link remain uncertain. Compare [[road-east-mes-hatra-dera:Northern approaches from Hatra towards Tell Dera]].",
    L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4",
    {
        {{42.626,35.816}, {42.62139,35.83028}, {42.62111,35.84028}, {42.61861,35.84972}, {42.61389,35.85972}, {42.61361,35.87389}, {42.61056,35.88417}, {42.61,35.896}},
    });
addReading(L"road-east-geo-mes-dera", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-dera", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-afar-west", L"Break west of Tell Afar near Ober Mella Yasim", 0, 0, L"Modelled road",
    L"The two foothill traces point along nearly the same contour between Tell Abrat al-Saghira and Tell Afar. A short gap could be crossed on gentle ground. The separate station itinerary cannot supply the missing road surface. Compare [[road-east-mes-afar-foothills:The piedmont tracks on either side of Tell Afar]].",
    L"E. Foietta, Thiasos 9.1 (2020), pp. 166–167, fig. 17, sites 149–129", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17",
    {
        {{42.379,36.368}, {42.38389,36.36833}, {42.389,36.369}},
    });
addReading(L"road-east-geo-mes-afar-west", L"", L"Foietta (2020), survey table, site 144 and water sources", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=11");
addReading(L"road-east-geo-mes-afar-west", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-afar-spring", L"Approach to Tell Afar from the western hollows", 0, 0, L"Modelled road",
    L"Water sources near Tell Afar offer a possible destination for the western track. The line climbs towards the settlement reference point. The approach within the built-up area and the ancient entrances remain uncertain. Compare [[road-east-mes-afar-foothills:The piedmont tracks on either side of Tell Afar]] and [[road-east-mes-afar-abu-marya:Tell Afar to Eski Mosul by Tell Abu Marya]].",
    L"E. Foietta, Thiasos 9.1 (2020), pp. 166–167, fig. 17, sites 149–129", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17",
    {
        {{42.429,36.372}, {42.43611,36.37306}, {42.44348,36.37404}},
    });
addReading(L"road-east-geo-mes-afar-spring", L"", L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), p. 80, alternative via Tell Abu Marya", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=96");
addReading(L"road-east-geo-mes-afar-spring", L"", L"Foietta (2020), survey table, site 144 and water sources", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=11");
addReading(L"road-east-geo-mes-afar-spring", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-afar-east", L"From Tell Afar to the Sheikh Ibrahim foothill track", 0, 0, L"Modelled road",
    L"The southeastern hollow way points back towards the water sources at Tell Afar. Extending it to the settlement across the intervening slope gives one possible approach. No passage through the town or dated gate is implied. Compare [[road-east-mes-afar-abu-marya:Tell Afar to Eski Mosul by Tell Abu Marya]] and [[road-east-mes-afar-foothills:The piedmont tracks on either side of Tell Afar]].",
    L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), p. 80, alternative via Tell Abu Marya", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=96",
    {
        {{42.44348,36.37404}, {42.45111,36.3675}, {42.459,36.361}},
    });
addReading(L"road-east-geo-mes-afar-east", L"", L"E. Foietta, Thiasos 9.1 (2020), pp. 166–167, fig. 17, sites 149–129", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17");
addReading(L"road-east-geo-mes-afar-east", L"", L"Foietta (2020), survey table, site 144 and water sources", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=11");
addReading(L"road-east-geo-mes-afar-east", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-kalhu-east", L"A terrace approach east of Kalhu", 0, 0, L"Modelled road",
    L"The middle trace outside the eastern wall turns towards open ground. A southeast turn across the terrace could meet the approach towards Quwair. The meeting point is a model choice. The channels by Fort Shalmaneser and the Greater Zab crossing are excluded. Compare [[road-east-mes-kalhu-gates:Kalhu · tracks beyond the north and east gates]] and [[road-east-mes-kalhu-quwair:Kalhu and Arbela by the Quwair crossing]].",
    L"Scardozzi (2011), Kalhu, figs. 8–9", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=9",
    {
        {{43.38,36.104}, {43.38528,36.10361}, {43.411,36.082}},
    });
addReading(L"road-east-geo-mes-kalhu-east", L"", L"J. and D. Oates, Nimrud (2001), p. 28, The defences of the city and the citadel", L"https://www.bisi.ac.uk/wp-content/uploads/publications/nimrud_oates.pdf#page=38");
addReading(L"road-east-geo-mes-kalhu-east", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-hanu", L"Southern ascent towards Singara from Tell Hanu", 0, 0, L"Modelled road",
    L"North of Tell Hanu the western hollow becomes indistinct before reaching the Sinjar foothills. The line follows the broad ascent towards Singara. It provides one alternative to the approach by Narinjuk, with no identified city gate. Compare [[road-east-mes-hanu-sinjar:Tell Hanu and the approaches to Singara]] and [[road-east-mes-singara:The southern branch to Singara and Mosul]].",
    L"Altaweel and Hauser (2004), Sinjar approaches, pp. 66–69, figs. 4–6", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=6",
    {
        {{41.849,36.247}, {41.85222,36.26667}, {41.85222,36.2775}, {41.85722,36.29833}, {41.8575,36.31167}, {41.862,36.322}},
    });
addReading(L"road-east-geo-mes-hanu", L"", L"G. Widengren, Arbāyistān, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/arbayistan-name-of-a-mesopotamian-province-in-the-sasanian-empire/");
addReading(L"road-east-geo-mes-hanu", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-hanu", L"", L"Roman roads from Singara in the context of the frontier landscape, Economies of the Edge, PDF p. 208", L"https://iris.unive.it/retrieve/dba47b06-84c4-4081-848f-b29310ca6149/heiUP-1582-978-3-96822-326-1.pdf#page=208");
addReading(L"road-east-geo-mes-hanu", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-narinjuk", L"The approach to Singara from the direction of Narinjuk", 0, 0, L"Modelled road",
    L"The eastern branch north of Tell al-Hadhail fades on the approach to the hills. A short climb could bring it to Singara independently of the Tell Hanu branch. Neither the final line nor the simultaneous use of both branches can be established. Compare [[road-east-mes-hanu-sinjar:Tell Hanu and the approaches to Singara]] and [[road-east-mes-singara:The southern branch to Singara and Mosul]].",
    L"Altaweel and Hauser (2004), Sinjar approaches, pp. 66–69, figs. 4–6", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=6",
    {
        {{41.869,36.28}, {41.86583,36.29167}, {41.86333,36.32}, {41.862,36.322}},
    });
addReading(L"road-east-geo-mes-narinjuk", L"", L"G. Widengren, Arbāyistān, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/arbayistan-name-of-a-mesopotamian-province-in-the-sasanian-empire/");
addReading(L"road-east-geo-mes-narinjuk", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-narinjuk", L"", L"Roman roads from Singara in the context of the frontier landscape, Economies of the Edge, PDF p. 208", L"https://iris.unive.it/retrieve/dba47b06-84c4-4081-848f-b29310ca6149/heiUP-1582-978-3-96822-326-1.pdf#page=208");
addReading(L"road-east-geo-mes-narinjuk", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-ashur-westbank", L"Western approach to the Tabira tracks at Ashur", 0, 0, L"Modelled road",
    L"Foietta’s eastbound trace fades west of Ashur. A gentle descent could meet the northwest arm of the Tabira tracks on the same bank. The join and the relative ages of the two traces are unknown. Compare the other reading of the Hatra road separately. Compare [[road-east-mes-hatra-ashur-foietta:The Ashur approach east of Hatra in Foietta’s survey]] and [[road-east-mes-ashur-tabira:Ashur · the Tabira and western approaches]].",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{43.195,35.476}, {43.20611,35.47556}, {43.21583,35.47306}, {43.22972,35.47194}, {43.234,35.47}},
    });
addReading(L"road-east-geo-mes-ashur-westbank", L"", L"Scardozzi (2011), Ashur, figs. 2–4", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=5");
addReading(L"road-east-geo-mes-ashur-westbank", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-ashur-westbank", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-dera-steppe", L"Steppe link northwest of Hatra near Tell Turkmaniah", 0, 0, L"Modelled road",
    L"The northern end of the northwest fork lies near a separately mapped trace towards Tell Dera. The relief allows a short approach across the steppe. The two surveys may show parts of one corridor, so this line cannot establish an additional branch. Compare [[road-east-mes-hatra-northwest-forks:The forks northwest of Hatra]] and [[road-east-mes-hatra-dera:Northern approaches from Hatra towards Tell Dera]].",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{42.608,35.794}, {42.60806,35.79639}, {42.626,35.816}},
    });
addReading(L"road-east-geo-mes-dera-steppe", L"", L"Altaweel and Hauser (2004), Hatra routes, pp. 63–65, fig. 2", L"https://discovery.ucl.ac.uk/id/eprint/1329447/1/Altaweel_Hauser%202004%20Trade%20routes%20to%20Hatra.pdf#page=4");
addReading(L"road-east-geo-mes-dera-steppe", L"", L"Foietta (2020), fig. 6 after Altaweel and Hauser (2004), Hatra hollow ways", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=8");
addReading(L"road-east-geo-mes-dera-steppe", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mes-desert-dura", L"Palmyra towards Dura-Europos across the steppe", 0, 0, L"Modelled road",
    L"East of Palmyra, about 101 km separate two proposed approaches. The dots follow gentle ground between their inner ends. This line lies north of the alternative in Itiner-e. The presence of Palmyrenes at Dura does not establish a caravan road or its date. Compare [[road-east-mes-desert-dura:The desert approaches to Dura-Europos]].",
    L"The Oxford Handbook of Palmyra, Palmyra and Dura-Europos: Contact, Impact, and Differences", L"https://academic.oup.com/edited-volume/55821/chapter-abstract/437563207",
    {
        {{39.054,34.683}, {39.07667,34.68556}, {39.30111,34.68556}, {39.31667,34.69222}, {39.33889,34.69222}, {39.39,34.70111}, {39.42778,34.70333}, {39.44778,34.71222}, {40.153,34.714}},
    });
addReading(L"road-east-geo-mes-desert-dura", L"", L"J. C. Meyer and E. H. Seland, Palmyra and the Trade Route to the Euphrates, ARAM 28, pp. 501–511, figs. 12–13", L"https://www.researchgate.net/publication/329539243_PALMYRA_AND_THE_TRADE_ROUTE_TO_THE_EUPHRATES");
addReading(L"road-east-geo-mes-desert-dura", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mes-desert-dura", L"", L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39");
group(L"geo-mes-qaara", L"Towards Hit · northern gap in the terrain model", 0, 0, L"Modelled road",
    L"About 112 km separate the two ends of the northern sketch. The dotted line tests slope and distance alone. Seasonal channels and long intervals without water could make this way impractical. Compare the [[road-east-geo-mes-qaara-south:southern route by the water sources]]. Compare [[road-east-mes-qaara:The desert track towards Hit]].",
    L"J. C. Meyer and E. H. Seland, Palmyra and the Trade Route to the Euphrates, ARAM 28, pp. 501–511, figs. 12–13", L"https://www.researchgate.net/publication/329539243_PALMYRA_AND_THE_TRADE_ROUTE_TO_THE_EUPHRATES",
    {
        {{40.98,33.813}, {41.03,33.79667}, {41.21667,33.79222}, {41.64556,33.79222}, {41.67667,33.77889}, {41.69222,33.77889}, {41.70111,33.77444}, {41.72556,33.77444}, {41.75,33.76333}, {41.76333,33.76333}, {41.78111,33.75444}, {41.81889,33.75444}, {41.84556,33.74333}, {41.99889,33.74111}, {42.01667,33.73444}, {42.07222,33.73444}, {42.10111,33.72333}, {42.11667,33.72333}, {42.13,33.71667}, {42.184,33.703}},
    });
addReading(L"road-east-geo-mes-qaara", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mes-qaara", L"", L"M. Gawlikowski, Tadmor–Palmyra, pp. 43–45, fig. 20", L"https://fundacja.irsa.com.pl/wp-content/uploads/2021/12/Gawlikowski-Tadmor-Palmyra.pdf#page=44");
group(L"geo-mes-qaara-south", L"Palmyra towards Hit · southern water sources", 0, 0, L"Modelled road",
    L"A longer southern passage links the Qa’ara basin to the approaches to Hit. The alignment tests access to water near Mheywer, Amij and Khabbaz. Traces survive on parts of this corridor. The western water point is uncertain and the structures need not be contemporary. Compare the [[road-east-geo-mes-qaara:northern terrain model]]. Compare [[road-east-mes-qaara:The desert track towards Hit]].",
    L"J. C. Meyer and E. H. Seland, Palmyra and the Trade Route to the Euphrates, ARAM 28, pp. 501–511, figs. 12–13", L"https://www.researchgate.net/publication/329539243_PALMYRA_AND_THE_TRADE_ROUTE_TO_THE_EUPHRATES",
    {
        {{38.612,34.39}, {39.33263,34.02527}, {39.35444,34.00778}, {39.77861,33.79512}, {39.79222,33.79222}, {39.96333,33.71444}, {39.98778,33.71444}, {40.01667,33.70111}, {40.04111,33.69444}, {40.09889,33.69444}, {40.10778,33.69}, {40.13444,33.69}, {40.17444,33.67}, {40.19667,33.67}, {40.36311,33.58916}, {40.70778,33.58778}, {40.77667,33.58111}, {40.79,33.57444}, {40.84778,33.57444}, {40.85667,33.57}, {40.95444,33.56778}, {40.96333,33.56333}, {40.98333,33.56111}, {41.00111,33.55444}, {41.03,33.55222}, {41.03889,33.54778}, {41.07222,33.54778}, {41.08111,33.54333}, {41.09441,33.54355}, {41.12556,33.54333}, {41.20556,33.50556}, {41.23222,33.49889}, {41.25,33.49889}, {41.27222,33.48778}, {41.44333,33.48778}, {41.47222,33.48111}, {41.50333,33.48111}, {41.51667,33.47444}, {41.59667,33.47222}, {41.65667,33.44333}, {41.69,33.43667}, {41.71016,33.43679}, {41.77222,33.43889}, {41.78111,33.44333}, {41.81,33.44556}, {41.85667,33.44556}, {41.88333,33.45444}, {41.92333,33.45889}, {41.95,33.47}, {41.98778,33.47444}, {42.01444,33.48778}, {42.02778,33.48778}, {42.05667,33.50111}, {42.07444,33.50111}, {42.11444,33.51889}, {42.19,33.54333}, {42.24288,33.54593}, {42.28333,33.55667}, {42.29889,33.55667}, {42.32111,33.56778}, {42.54111,33.57}, {42.58111,33.58778}, {42.59889,33.58778}, {42.61849,33.59297}, {42.63444,33.59222}, {42.66111,33.60556}, {42.69444,33.60778}, {42.75444,33.63222}, {42.80333,33.63444}, {42.825,33.643}},
    });
addReading(L"road-east-geo-mes-qaara-south", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mes-qaara-south", L"", L"M. Gawlikowski, Tadmor–Palmyra, pp. 43–45, fig. 20", L"https://fundacja.irsa.com.pl/wp-content/uploads/2021/12/Gawlikowski-Tadmor-Palmyra.pdf#page=44");
group(L"geo-mes-apamea", L"Uplands on the approach to Palmyra from Apamea", 0, 0, L"Modelled road",
    L"Northwest of Palmyra, a high divide interrupts the approach from Apamea. The line tests gentler slopes between the ends of the sketch. Giving more weight to steep ground shifts the path. The markers do not identify a particular pass or date. Compare [[road-east-mes-apamea:Apamea towards Palmyra]].",
    L"E. H. Seland, Climate and Environment, The Oxford Handbook of Palmyra, pp. 19–20", L"https://api.pageplace.de/preview/DT0400.9780190858124_A48410659/preview-9780190858124_A48410659.pdf#page=39",
    {
        {{37.661,34.968}, {37.67889,34.96111}, {37.70111,34.96111}, {37.71,34.96556}, {37.74778,34.96556}, {37.78556,34.94111}, {37.83889,34.91444}, {37.84556,34.90778}, {37.91444,34.87}, {38.07444,34.79222}, {38.137,34.782}},
    });
addReading(L"road-east-geo-mes-apamea", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
group(L"geo-mid-karsi", L"Karsi · high ground above Singara", 0, 0, L"Modelled road",
    L"A milestone near Karsi dates to 116 CE. The steep Sinjar ridge forces a long detour in this trial. Changing the slope cost moves the path considerably. The stone fixes neither the pass nor a route suitable for carts. Compare [[road-east-mes-karsi:Nisibis towards Singara by Karsi]].",
    L"Foietta (2020), milestones and road stations, pp. 156–157", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=6",
    {
        {{41.68,36.389}, {41.68361,36.3825}, {41.68694,36.38139}, {41.69194,36.37639}, {41.69306,36.37583}, {41.69861,36.37583}, {41.70861,36.37083}, {41.71028,36.37139}, {41.7125,36.37028}, {41.71306,36.37139}, {41.71361,36.37028}, {41.71528,36.37083}, {41.71583,36.36972}, {41.71778,36.36972}, {41.71806,36.37028}, {41.71861,36.36917}, {41.71917,36.37028}, {41.72028,36.36972}, {41.71972,36.37028}, {41.72417,36.36806}, {41.72694,36.36917}, {41.72972,36.36917}, {41.73194,36.37028}, {41.73417,36.37028}, {41.73528,36.36972}, {41.74694,36.36972}, {41.74806,36.36917}, {41.75083,36.36972}, {41.75306,36.36861}, {41.75694,36.37028}, {41.76028,36.36806}, {41.76528,36.36917}, {41.77083,36.36472}, {41.77306,36.36361}, {41.77528,36.35917}, {41.77528,36.35694}, {41.77639,36.35472}, {41.77583,36.35306}, {41.77028,36.35028}, {41.77083,36.35028}, {41.76972,36.34861}, {41.76861,36.34806}, {41.76806,36.34639}, {41.76694,36.34694}, {41.76528,36.34583}, {41.76417,36.34639}, {41.76306,36.3425}, {41.76139,36.3425}, {41.76083,36.34139}, {41.75972,36.34083}, {41.75861,36.34139}, {41.75972,36.34028}, {41.75806,36.34083}, {41.75694,36.34028}, {41.75583,36.34083}, {41.75472,36.34028}, {41.75528,36.34028}, {41.75417,36.33972}, {41.75306,36.33806}, {41.75139,36.33917}, {41.75028,36.33861}, {41.74972,36.33528}, {41.7475,36.33528}, {41.74639,36.33472}, {41.746,36.333}},
    });
addReading(L"road-east-geo-mid-karsi", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-karsi", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-huwaish-high", L"Tell Huwaish · western track gap", 0, 0, L"Modelled road",
    L"North of Tell Huwaish the western branch divides near the hills. The two traces could belong to one track, though erosion and repeated travel may have left traces of different dates. Compare [[road-east-mes-huwaish-high:Tell Huwaish · western fork north of the Tigris bend]].",
    L"Ziegler, Otto and Fink (2023), Fig. 11 and §5.E.3", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto-fink.pdf#page=39",
    {
        {{43.181,35.648}, {43.18208,35.65042}, {43.18903,35.65792}, {43.19403,35.66236}, {43.197,35.664}},
    });
addReading(L"road-east-geo-mid-huwaish-high", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-huwaish-high", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-dura", L"Towards Dura · Khabur confluence", 0, 0, L"Modelled road",
    L"Isidore mentions a Roman crossing near the Aburas confluence and lists Asich and Dura farther on. The two approaches suggest a possible change of bank in this reach. Whether travellers used the same crossing is unknown. Compare [[road-east-mes-dura:Khabur junction to Dura-Europos]].",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{40.438,35.133}, {40.43139,35.12694}, {40.42694,35.12417}, {40.42417,35.12361}, {40.39917,35.09806}, {40.398,35.096}},
    });
addReading(L"road-east-geo-span-dura", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-dura", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-hierapolis", L"Euphrates crossing towards Batnae", 0, 0, L"Modelled road",
    L"Ammianus reports that Julian crossed the Euphrates on a bridge of boats between Hierapolis and Batnae. The sketch links the approaches on opposite banks. The site of the pontoon bridge remains uncertain. Compare [[road-east-mes-hierapolis:From Beroia to the Euphrates crossing]].",
    L"Ammianus Marcellinus, Res Gestae 23.2.7, trans. J. C. Rolfe", L"https://beta.perseus.tufts.edu/urn%3Acts%3AlatinLit%3Astoa0023.stoa001.perseus-eng2/section%3A23.2.7/",
    {
        {{38.055,36.61}, {38.09056,36.61056}, {38.09278,36.61167}, {38.13056,36.61167}, {38.13278,36.61278}, {38.14389,36.61278}, {38.14611,36.61389}, {38.16278,36.61389}, {38.17389,36.61944}, {38.18056,36.62056}, {38.19389,36.62611}, {38.19611,36.625}, {38.19833,36.62611}, {38.19944,36.62833}, {38.20389,36.62944}, {38.20722,36.63389}, {38.21278,36.63833}, {38.215,36.66056}, {38.21833,36.67056}, {38.21833,36.67944}, {38.22611,36.69611}, {38.22611,36.70278}, {38.22944,36.70944}, {38.229,36.711}},
    });
addReading(L"road-east-geo-span-hierapolis", L"", L"Ammianus Marcellinus, Res Gestae 23.2–3, trans. J. C. Rolfe", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Ammian/23%2A.html#2.6");
addReading(L"road-east-geo-span-hierapolis", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-hierapolis", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-larissa", L"Greater Zab · approach to Larissa", 0, 0, L"Modelled road",
    L"Xenophon records the army crossing the Zapatas before reaching Larissa. The usual identification of Larissa with Nimrud suggests the broad direction after crossing the Greater Zab. The text gives no precise crossing point. Compare [[road-east-mes-larissa:From the Greater Zab to Larissa and Mespila]].",
    L"Xenophon, Anabasis 3.3–4, trans. H. G. Dakyns", L"https://www.gutenberg.org/files/1170/1170-h/1170-h.htm",
    {
        {{43.401,35.953}, {43.38944,35.965}, {43.385,35.96722}, {43.37944,35.97611}, {43.36944,35.98611}, {43.36278,35.99833}, {43.36389,36.00167}, {43.36278,36.00722}, {43.365,36.015}, {43.365,36.02167}, {43.36722,36.02611}, {43.367,36.042}},
    });
addReading(L"road-east-geo-span-larissa", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-larissa", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-kalhu-quwair", L"Kalhu · Quwair crossing area", 0, 0, L"Modelled road",
    L"The excavators relate the proposed east gate at Kalhu to the route towards Arbela via Quwair. This model links the approaches on the Greater Zab. The actual ford and any connection to later campaigns remain uncertain. Compare [[road-east-mes-kalhu-quwair:Kalhu and Arbela by the Quwair crossing]].",
    L"J. and D. Oates, Nimrud (2001), p. 28, The defences of the city and the citadel", L"https://www.bisi.ac.uk/wp-content/uploads/publications/nimrud_oates.pdf#page=38",
    {
        {{43.47,36.066}, {43.47972,36.06583}, {43.48083,36.06639}, {43.49472,36.06639}, {43.49583,36.06694}, {43.50306,36.06306}, {43.50472,36.05917}, {43.50639,36.05861}, {43.50917,36.05417}, {43.51306,36.05083}, {43.51472,36.04639}, {43.516,36.045}},
    });
addReading(L"road-east-geo-span-kalhu-quwair", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-kalhu-quwair", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-balawat-kilizu", L"Balawat · Tell Abu Sheetha crossing area", 0, 0, L"Modelled road",
    L"The orientation of the enclosure at Balawat led Oates to propose a crossing near Tell Abu Sheetha on the way to Kilizu. The model spans this part of the Greater Zab. Neither bank has a confirmed landing. Compare [[road-east-mes-balawat-kilizu:Balawat and Kilizu on opposite sides of the Greater Zab]].",
    L"J. Oates, Balawat, Recent Excavations and a New Gate, p. 41", L"https://resources.metmuseum.org/resources/metpublications/pdf/Essays_on_Near_Eastern_Art_and_Archaeology_in_Honor_of_Charles_Kyrle_Wilkinson.pdf#page=42",
    {
        {{43.503,36.124}, {43.50736,36.12292}, {43.51319,36.12292}, {43.51597,36.12125}, {43.52069,36.12097}, {43.52181,36.12042}, {43.52458,36.12042}, {43.53014,36.11764}, {43.53208,36.11764}, {43.536,36.116}},
    });
addReading(L"road-east-geo-span-balawat-kilizu", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-balawat-kilizu", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-royal-zab", L"Navkur plain · Royal Road alternative", 0, 0, L"Modelled road",
    L"Herodotus gives a succession of river crossings. The route via the Navkur plain towards Arbela is one reconstruction. Its course across the Greater Zab remains uncertain. Compare [[road-east-mes-royal-zab:The Royal Road towards Arbela]].",
    L"Catalogue of Archaeological Sites, The Greater Zab Valley, p. 45, route 3", L"https://api.pageplace.de/preview/DT0400.9783447392594_A45105923/preview-9783447392594_A45105923.pdf#page=46",
    {
        {{43.722,36.462}, {43.77167,36.435}, {43.775,36.43167}, {43.81722,36.40944}, {43.81833,36.39722}, {43.822,36.392}},
    });
addReading(L"road-east-geo-span-royal-zab", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-royal-zab", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-diyala", L"Seleucia · eastward across the Tigris", 0, 0, L"Modelled road",
    L"Isidore lists stations east of Seleucia. An approach to the Diyala lowlands near Ctesiphon would require crossing the Tigris. The link tests this possibility without specifying a ferry or a bridge. Compare [[road-east-mes-diyala:The Tigris cities to the Diyala valley]].",
    L"Isidore of Charax, Parthian Stations 1–3, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{44.536,33.105}, {44.5425,33.10806}, {44.54861,33.10917}, {44.55194,33.11083}, {44.5525,33.11194}, {44.55361,33.11194}, {44.56083,33.10861}, {44.56639,33.10528}, {44.56917,33.1025}, {44.57139,33.10139}, {44.57917,33.0925}, {44.58,33.09}},
    });
addReading(L"road-east-geo-span-diyala", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-diyala", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-babylon-susa", L"Babylon to Susa · lowland crossing", 0, 0, L"Modelled road",
    L"Arrian gives twenty days for the journey from Babylon to Susa. The lowland approaches constrain one possible route across the Tigris. Neither the daily camps nor the crossing can be located from this account. Compare [[road-east-mes-babylon-susa:The twenty-day march to Susa]].",
    L"Arrian, Anabasis of Alexander 3.16, trans. E. J. Chinnock", L"https://en.wikisource.org/wiki/Page:The_Anabasis_of_Alexander.djvu/194",
    {
        {{44.985,32.818}, {44.99389,32.82278}, {45.00833,32.83611}, {45.015,32.83944}, {45.02833,32.85167}, {45.03278,32.85389}, {45.04056,32.85389}, {45.045,32.85611}, {45.05278,32.85611}, {45.05722,32.85833}, {45.06722,32.85944}, {45.06944,32.86056}, {45.09944,32.86056}, {45.10389,32.86167}, {45.11833,32.86833}, {45.135,32.87833}, {45.166,32.894}},
    });
addReading(L"road-east-geo-span-babylon-susa", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-babylon-susa", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-arbela-babylon", L"Towards Babylon · northern lowlands", 0, 0, L"Modelled road",
    L"Diodorus describes the march to Babylon after Arbela. One southern approach follows the lowlands towards Sippar. Shifting channels complicate the reconstruction, and the text records no halt at Sippar. Compare [[road-east-mes-arbela-babylon:From Arbela south to Babylon]].",
    L"Diodorus Siculus, Library of History 17.64–65", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Diodorus_Siculus/17D%2A.html#64",
    {
        {{44.318,33.318}, {44.31889,33.30111}, {44.31,33.26778}, {44.31,33.24778}, {44.29667,33.22111}, {44.29667,33.20333}, {44.27667,33.15667}, {44.27667,33.14778}, {44.27222,33.13667}, {44.27,33.10556}, {44.26111,33.08333}, {44.26111,33.07444}, {44.254,33.06}},
    });
addReading(L"road-east-geo-span-arbela-babylon", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-arbela-babylon", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-sippar", L"Opis to Sippar · possible crossing area", 0, 0, L"Modelled road",
    L"The Nabonidus Chronicle places the battle at Opis before the capture of Sippar. This sequence suggests a possible westward movement. The chronicle leaves the river crossing and the movements of individual forces unresolved. Compare [[road-east-mes-sippar:Opis via Sippar to Babylon]].",
    L"Nabonidus Chronicle · column III, lines 12–18", L"https://www.livius.org/sources/content/mesopotamian-chronicles-content/abc-7-nabonidus-chronicle?level=3",
    {
        {{44.636,33.104}, {44.62944,33.10611}, {44.62722,33.10278}, {44.60611,33.10278}, {44.57833,33.08944}, {44.56944,33.08722}, {44.565,33.08833}, {44.54944,33.08167}, {44.54278,33.07722}, {44.535,33.07722}, {44.51,33.065}},
    });
addReading(L"road-east-geo-span-sippar", L"", L"Encyclopaedia Iranica, Babylonia i. Median and Achaemenid periods, events of 539 BCE", L"https://www.iranicaonline.org/articles/babylonia/babylonia-i/");
addReading(L"road-east-geo-span-sippar", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-sippar", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-narmalcha", L"Towards the Royal Canal · Euphrates crossing area", 0, 0, L"Modelled road",
    L"Isidore places Besechana and Neapolis before the Royal Canal on the way to Seleucia. The river and canal courses have changed. The crossing is schematic and leaves the locations of both stations open. Compare [[road-east-mes-narmalcha:Hit to Seleucia by the Royal Canal]].",
    L"Isidore of Charax, Parthian Stations 1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{43.863,33.253}, {43.88611,33.24167}, {43.89167,33.24278}, {43.90389,33.23833}, {43.90722,33.23833}, {43.93833,33.22278}, {43.94056,33.22278}, {43.96833,33.20944}, {43.97944,33.20611}, {43.99722,33.19722}, {44.00278,33.19722}, {44.01722,33.19056}, {44.023,33.191}},
    });
addReading(L"road-east-geo-span-narmalcha", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-narmalcha", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-balawat", L"From the northern approach to Kalhu towards Balawat", 0, 0, L"Modelled road",
    L"Balawat, about fifteen kilometres from Nimrud, had a palace occasionally used by Assyrian kings. A short track survives outside the northern wall of Kalhu. The model tests a continuation towards Balawat on the same side of the Greater Zab. Neither the destination nor the date of the visible track is established. Compare [[road-east-mes-kalhu-gates:Kalhu · tracks beyond the north and east gates]] and [[road-east-mes-balawat-kilizu:Balawat and Kilizu on opposite sides of the Greater Zab]].",
    L"Mosul Cultural Museum, Balawat, distance from Nimrud and Assyrian occupation", L"https://archeologie.culture.gouv.fr/mossoul-museum/en/balawat",
    {
        {{43.367,36.14}, {43.36722,36.145}, {43.36944,36.15056}, {43.385,36.18389}, {43.38722,36.19056}, {43.38833,36.20056}, {43.4033,36.2294}},
    });
addReading(L"road-east-geo-mid-balawat", L"", L"Scardozzi (2011), Kalhu, figs. 8–9", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=9");
addReading(L"road-east-geo-mid-balawat", L"", L"J. Oates, Balawat, Recent Excavations and a New Gate, p. 41", L"https://resources.metmuseum.org/resources/metpublications/pdf/Essays_on_Near_Eastern_Art_and_Archaeology_in_Honor_of_Charles_Kyrle_Wilkinson.pdf#page=42");
addReading(L"road-east-geo-mid-balawat", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-balawat", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-huwaish", L"The plain west of Tell Huwaish", 0, 0, L"Modelled road",
    L"An eastern branch of the hollow ways on the Hatra side fades on the plain about five kilometres west of Tell Huwaish. A separate survey records an approach by the northern gate. This model tests a link to the site from the west. No continuous track or common date has been established. Compare [[road-east-mes-hatra-saadya:A branch towards Tell Saadya al Gharbi]] and [[road-east-mes-huwaish:Tell Huwaish · track from the northern gate]].",
    L"Foietta, The kingdom of Hatra, West & East, Monografie 3, p. 307, fig. 4, hollow ways", L"https://www.openstarts.units.it/server/api/core/bitstreams/7b798b3d-a181-48a9-80d2-aef1d4a2ae0d/content#page=9",
    {
        {{43.169,35.596}, {43.17083,35.59583}, {43.17306,35.59694}, {43.18139,35.59694}, {43.18361,35.59806}, {43.1925,35.59806}, {43.19472,35.59917}, {43.21361,35.59917}, {43.21583,35.60028}, {43.224,35.6}},
    });
addReading(L"road-east-geo-mid-huwaish", L"", L"Ziegler and Otto (2023), Tell Huwaish, pp. 237–239, fig. 4", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/professoren/otto/publikationen/bbvo-30_ziegler-otto.pdf#page=25");
addReading(L"road-east-geo-mid-huwaish", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-huwaish", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-isdere", L"The southeast track beyond Isdere", 0, 0, L"Modelled road",
    L"Satellite imagery from 1967 shows tracks fanning out beside a former Tigris meander opposite Ashur. The model extends the southeast trace across the terraces to the proposed approach from Arbela. The point of contact is approximate. There is no evidence that Alexander used this particular track. Compare [[road-east-mes-ashur-isdere:East of Ashur · converging tracks by a former meander]] and [[road-east-mes-arbela-babylon:From Arbela south to Babylon]].",
    L"G. Scardozzi (2011), Ashur, fig. 2E and discussion of the southeast hollow ways near Isdere", L"https://pdfs.semanticscholar.org/7bbd/6be43fdd850fc504182982b6a1b6988ebff4.pdf#page=5",
    {
        {{43.309,35.428}, {43.36278,35.40167}, {43.36611,35.39833}, {43.37056,35.39611}, {43.394,35.373}},
    });
addReading(L"road-east-geo-mid-isdere", L"", L"Diodorus Siculus, Library of History 17.64–65", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Diodorus_Siculus/17D%2A.html#64");
addReading(L"road-east-geo-mid-isdere", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-isdere", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-abrat", L"The east fork at Tell Abrat al-Saghira", 0, 0, L"Modelled road",
    L"A short track east of the mound points towards the caravan approach to Tell Afar. The model tests where it could have met that track north of the foothill road. The date of the hollow way and the position of any junction remain unknown. Compare [[road-east-mes-abrat-forks:Short tracks around Tell Abrat al-Saghira]] and [[road-east-mes-gaulat-afar:The caravan track north of Ain Sinu]].",
    L"E. Foietta (2020), fig. 17, hollow ways near Tell Abrat al-Saghira, and D. Oates (1968), Studies in the Ancient History of Northern Iraq, pp. 78–81", L"https://www.thiasos.eu/wp-content/uploads/2020/04/07-2020-Foietta.pdf#page=17",
    {
        {{42.347,36.378}, {42.34847,36.37792}, {42.35069,36.37903}, {42.35208,36.37903}, {42.35264,36.37931}, {42.35986,36.37931}, {42.36208,36.38014}, {42.36569,36.38042}, {42.36681,36.38097}, {42.37236,36.38097}, {42.37347,36.38153}, {42.37653,36.38153}, {42.37708,36.38181}, {42.38181,36.38125}, {42.38292,36.38125}, {42.38347,36.38097}, {42.386,36.381}},
    });
addReading(L"road-east-geo-mid-abrat", L"", L"D. Oates, Studies in the Ancient History of Northern Iraq (1968), pp. 80–81, Ain Sinu–Zagurae, (i) The Site", L"https://www.bisi.ac.uk/wp-content/uploads/northern_iraq.pdf#page=96");
addReading(L"road-east-geo-mid-abrat", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-abrat", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-mespila", L"Between the Navkur plain and the northern foothills", 0, 0, L"Modelled road",
    L"The march out of Mespila and one proposal for the approach to Gaugamela use the same gap in opposite directions. This single foothill sketch tests both readings. Neither an exact crossing nor a road shared by both armies is known. Compare [[road-east-ca-mespila:From Mespila towards the northern foothills]] and [[road-east-lv-navkur:Gaugamela, the northern plain hypothesis]].",
    L"Xenophon, Anabasis 3.4–5 and 4.1–3, trans. H. G. Dakyns", L"https://www.gutenberg.org/files/1170/1170-h/1170-h.htm",
    {
        {{42.864,36.891}, {42.85889,36.89222}, {42.84333,36.90556}, {42.81222,36.92333}, {42.79,36.94556}, {42.78111,36.95}, {42.75889,36.97222}, {42.74333,36.98111}, {42.73222,36.99222}, {42.70111,37.00778}, {42.66333,37.03889}, {42.63667,37.05444}, {42.62111,37.07667}, {42.60333,37.08333}, {42.59,37.08333}, {42.58556,37.08556}, {42.58778,37.09}, {42.58333,37.09222}, {42.58111,37.09667}, {42.57444,37.09444}, {42.56778,37.09667}, {42.55889,37.09444}, {42.54333,37.10333}, {42.532,37.106}},
    });
addReading(L"road-east-geo-mid-mespila", L"", L"B. Szypuła, P. Głogowski & M. Marciak, In Search of the Plains of Gaugamela, Iranica Antiqua 59 (2024), 63–82", L"https://poj.peeters-leuven.be/content.php?id=3293982&url=article");
addReading(L"road-east-geo-mid-mespila", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-mespila", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-kentrites", L"High ground north of Cizre", 0, 0, L"Modelled road",
    L"Xenophon describes a difficult passage through the mountains towards the Kentrites. This sketch tests the relief between two surviving parts of the itinerary reconstruction. The pass and the later river crossing remain open questions. Compare [[road-east-ca-kentrites:Gordyene towards the Kentrites]].",
    L"Encyclopaedia Iranica, Gordyene, on Xenophon 4.1–3", L"https://www.iranicaonline.org/articles/gordyene/",
    {
        {{42.265,37.493}, {42.27667,37.49889}, {42.28333,37.50556}, {42.29667,37.52556}, {42.29444,37.53444}, {42.29889,37.54333}, {42.31667,37.55444}, {42.32111,37.56778}, {42.33444,37.57444}, {42.33889,37.58111}, {42.34556,37.58556}, {42.35444,37.58556}, {42.35889,37.58333}, {42.35667,37.58556}, {42.36111,37.58333}, {42.37444,37.59222}, {42.38333,37.59444}, {42.38778,37.60333}, {42.39444,37.60556}, {42.39889,37.61222}, {42.38333,37.63}, {42.38556,37.63889}, {42.39222,37.64111}, {42.40556,37.65889}, {42.39222,37.68778}, {42.36111,37.70333}, {42.35667,37.70111}, {42.34111,37.71889}, {42.33667,37.72778}, {42.32333,37.74111}, {42.326,37.745}},
    });
addReading(L"road-east-geo-mid-kentrites", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-kentrites", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
}();

[&]() {
easternSection(L"-iran", L"Iranian plateau and the eastern valleys",
    L"Routes approach the Iranian plateau through the Zagros, skirt the central deserts and follow valleys towards Bactria. A shared valley may have carried different tracks in different centuries.",
    L"Example · J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/");
group(L"ir-zagros", L"Susa and the Luristan shortcut", -317, -317, L"Recorded journey",
    L"Antigonus took the short, difficult route into Media. Separate approaches suggest the Kashgan and Khorramabad valleys. The intervening gorges and mountain camps remain unlocated.",
    L"J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/",
    {
        {{48.26,32.19}, {48.22,32.35}, {48.17,32.49}, {48.13,32.64}, {48.08,32.78}, {48.03,32.89}},
        {{47.76,33.14}, {47.81,33.21}, {47.91,33.29}, {48.04,33.38}, {48.2,33.44}, {48.35,33.49}, {48.48,33.59}, {48.63,33.72}, {48.75,33.84}, {48.83,33.94}, {48.74,34.11}, {48.68,34.24}, {48.69,34.39}, {48.69,34.7}, {48.52,34.8}},
    });
addReading(L"road-east-ir-zagros", L"", L"Ghobadizadeh and Sallaberger (2023), fig. 3, later crossings for comparison", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4");
group(L"ir-bisotun", L"Behistun to Kangavar", 1, 14, L"Recorded journey",
    L"The route from Bagistana to Concobar leads east into Upper Media. The river valley below Behistun offers a way into the Kangavar basin. The intervening village stations have no secure locations.",
    L"Isidore of Charax, Parthian Stations 5–6, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{47.435,34.388}, {47.52,34.42}, {47.61,34.455}, {47.7,34.48}, {47.84,34.48}, {47.96,34.5}},
    });
group(L"ir-asadabad", L"Kangavar to Ecbatana by Asadabad", -550, -330, L"Reconstructed corridor",
    L"One proposed Achaemenid branch ran through the Asadabad valley and approached the north side of Alvand. Snow could affect the crossing. The period covers the attribution, with no opening date.",
    L"J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/",
    {
        {{47.96,34.5}, {48.015,34.56}, {48.07,34.68}, {48.12,34.78}, {48.22,34.83}, {48.32,34.87}, {48.42,34.87}, {48.52,34.8}},
    });
group(L"ir-alvand", L"Southern circuit of Alvand", -550, -330, L"Reconstructed corridor",
    L"A second reconstruction skirts the heights through the valleys of Tuyserkan and Jowkar. This longer alternative may have suited winter travel. Neither seasonal use nor a single surveyed road is established.",
    L"J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/",
    {
        {{47.96,34.5}, {48.035,34.46}, {48.14,34.47}, {48.27,34.5}, {48.44,34.55}, {48.4705,34.5157}, {48.5113,34.4932}, {48.56,34.48}, {48.69,34.39}, {48.69,34.53}, {48.69,34.7}, {48.52,34.8}},
    });
group(L"ir-ardalan", L"The western approach from the Sanandaj basin", -331, -331, L"Reconstructed corridor",
    L"After Gaugamela, Darius made for Ecbatana. One reading brings him through the Sanandaj basin. Only the eastern approach is indicated. The alternative through Baneh remains open.",
    L"J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/",
    {
        {{47.0,35.307}, {47.16,35.25}, {47.37,35.18}, {47.6,35.16}, {47.6482,35.1595}, {47.6973,35.1646}, {47.7445,35.1576}, {47.79,35.14}, {47.98,35.09}, {48.12,35.04}, {48.24,34.99}, {48.32,34.87}},
    });
group(L"ir-susiana", L"Susa to the Ram Hormuz plain", -504, -495, L"Reconstructed corridor",
    L"Official travellers moved between [[feature-journey-912936:Susa]] and [[settlement-pleiades-922695:Persepolis]]. This lowland approach to the [[feature-ramhormoz:Ram Hormuz plain]] passes near the [[road-east-ir-karun:Karun crossing at Shushtar]]. Its later bridge cannot date an earlier crossing.",
    L"Encyclopaedia Iranica, Hidali · Persepolis Fortification archive", L"https://www.iranicaonline.org/articles/hidali/",
    {
        {{48.26,32.19}, {48.35,32.22}, {48.46,32.21}, {48.58,32.18}, {48.72,32.12}, {48.86,32.048}, {48.97,31.98}, {49.12,31.85}, {49.26,31.69}, {49.37,31.5}, {49.46,31.37}, {49.604,31.272}},
    });
addReading(L"road-east-ir-susiana", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1400, 1402 (p. 395)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=405");
addReading(L"road-east-ir-susiana", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1542 (p. 431)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=441");
group(L"ir-hidali", L"Ram Hormuz to the Behbahan basin", -504, -495, L"Reconstructed corridor",
    L"The foothills link the [[feature-ramhormoz:Ram Hormuz plain]] and the [[feature-behbahan:Behbahan plain]]. The ration tablets mention [[feature-hidali:Hidali]] in both directions. Its proposed positions span this approach, so the map leaves the station unmarked.",
    L"Encyclopaedia Iranica, Hidali · Persepolis Fortification archive", L"https://www.iranicaonline.org/articles/hidali/",
    {
        {{49.604,31.272}, {49.73,31.24}, {49.86,31.16}, {50.0,31.03}, {50.12,30.91}, {50.22,30.74}, {50.28,30.61}},
    });
addReading(L"road-east-ir-hidali", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1400, 1402 (p. 395)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=405");
addReading(L"road-east-ir-hidali", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1542 (p. 431)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=441");
addReading(L"road-east-ir-hidali", L"", L"University of Chicago · Persepolis Fortification Tablets, OIP 92", L"https://isac.uchicago.edu/publications/persepolis-fortification-tablets");
group(L"ir-mamasani", L"Behbahan to the Mamasani plains", -504, -495, L"Reconstructed corridor",
    L"From the [[feature-behbahan:Behbahan plain]] the route turns southeast into the [[feature-mamasani:Mamasani plains]]. On the southern side of the [[feature-fahlian:Fahlian River]] the site at [[feature-jenjan:Qaleh Kali]] has evidence for storage and reception. Its position need not mark the main track.",
    L"C. Petrie, Routes and plains · Mamasani and the Kur basin", L"https://www.archatlas.org/journal/cpetrie/routesandplains/",
    {
        {{50.28,30.61}, {50.42,30.58}, {50.56,30.51}, {50.72,30.44}, {50.86,30.39}, {51.01,30.34}, {51.18,30.29}, {51.33,30.23}, {51.508,30.17}},
    });
addReading(L"road-east-ir-mamasani", L"", L"C. Petrie · The Mamasani plains, figs. 30–33", L"https://www.archatlas.org/journal/cpetrie/routesandplains/mamasani/");
addReading(L"road-east-ir-mamasani", L"", L"D. T. Potts · Jenjān, position, finds and interpretation", L"https://www.iranicaonline.org/articles/jenjan/");
addReading(L"road-east-ir-mamasani", L"", L"Mamasani Archaeological Project · excavations at Qaleh Kali (2007)", L"https://www.jstor.org/stable/25651424");
addReading(L"road-east-ir-mamasani", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
group(L"ir-kur", L"Mamasani and the upper Kor basin", -504, -495, L"Reconstructed corridor",
    L"From the [[feature-mamasani:Mamasani plains]], one approach leads north towards the [[road-east-ir-borida:upper crossing]]. A second descends towards [[feature-tal-malyan:Tal-e Malyan]] before reaching the [[feature-fars-kor:Kor]] plain west of [[settlement-pleiades-922695:Persepolis]]. The ration records date journeys between the capitals. They do not identify a pass or ford.",
    L"C. Petrie, Routes and plains · Mamasani and the Kur basin", L"https://www.archatlas.org/journal/cpetrie/routesandplains/",
    {
        {{51.508,30.17}, {51.62,30.18}, {51.729,30.22}, {51.83,30.28}},
        {{52.02,30.32}, {52.14,30.28}, {52.24,30.24}, {52.34,30.147}, {52.43,30.2}},
        {{51.508,30.17}, {51.623,30.173}, {51.652,30.148}, {51.685,30.144}, {51.723,30.11}, {51.765,30.11}, {51.79,30.085}, {52.002,30.09}, {52.048,30.069}, {52.119,30.06}, {52.156,30.023}, {52.19,30.015}, {52.41036,30.00322}, {52.431,29.981}, {52.527,29.981}, {52.56,29.96}, {52.695,29.96}},
        {{52.795,29.955}, {52.877,29.948}, {52.88841,29.935945}},
    }, {{L"North pass", 2}, {L"Via Malyan", 2}});
addReading(L"road-east-ir-kur", L"", L"Encyclopaedia Iranica · Hidali, the Q tablets and proposed locations", L"https://www.iranicaonline.org/articles/hidali/");
addReading(L"road-east-ir-kur", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1400, 1402 (p. 395)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=405");
addReading(L"road-east-ir-kur", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1542 (p. 431)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=441");
addReading(L"road-east-ir-kur", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"road-east-ir-kur", L"", L"D. Salaris · figure 6, modelled corridor (CC BY 4.0)", L"https://api.repository.cam.ac.uk/server/api/core/bitstreams/c32eeb2f-25a7-45a4-b399-d5d2368a7fa3/content#page=7");
addReading(L"road-east-ir-kur", L"", L"C. Petrie · The Kur basin, figs. 35–40", L"https://www.archatlas.org/journal/cpetrie/routesandplains/kur/");
addReading(L"road-east-ir-kur", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-borida", L"The Kor crossing west of Persepolis", -500, -401, L"Road evidence",
    L"A paved approach from [[settlement-pleiades-922695:Persepolis]] led west to Bard-e Borida II in the [[feature-fars-kor:Kor]] basin. Five openings let water pass beneath the causeway. Stonework suggests a fifth-century BCE date. The sketch locates the general approach, beyond the gap in the [[road-east-ir-kur:northern route]].",
    L"Encyclopaedia Iranica, Bridges", L"https://www.iranicaonline.org/articles/bridges/",
    {
        {{52.43,30.2}, {52.47,30.14}, {52.55,30.08}, {52.66,30.02}, {52.76,29.98}, {52.88841,29.935945}},
    });
addReading(L"road-east-ir-borida", L"", L"Barrington Atlas · Map 94, the paved road and the limits of dating", L"https://assets.press.princeton.edu/B_ATLAS/BATL094_.pdf#page=1");
addReading(L"road-east-ir-borida", L"", L"C. Petrie · Routes and plains, figs. 29–41", L"https://www.archatlas.org/journal/cpetrie/routesandplains/");
group(L"ir-uxian", L"Susiana and the Uxian foothills", -331, -330, L"Reconstructed corridor",
    L"Arrian describes an advance from Susa and a detour around a defended approach. The possible foothill passage leaves the night march and exact barrier untraced.",
    L"Arrian, Anabasis 3.17", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_174",
    {
        {{48.86,32.048}, {49.01,32.02}, {49.15,31.99}, {49.29,31.93}, {49.43,31.85}, {49.55,31.77}, {49.64,31.69}},
    });
group(L"ir-cyrus", L"Pasargadae to Persepolis", -325, -324, L"Recorded journey",
    L"Arrian follows the return from [[settlement-pleiades-922693:Pasargadae]] to [[settlement-pleiades-922695:Persepolis]]. South of Pasargadae a short cutting survives. The sketch follows the valley, but the cutting alone cannot identify the whole road.",
    L"Arrian, Anabasis 6.29–30, 7.1", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_364",
    {
        {{53.1727335,30.1914385}, {53.147,30.153}, {53.084,30.105}, {53.06,30.07}, {52.997,30.031}, {52.908,30.005}, {52.88841,29.935945}},
    });
addReading(L"road-east-ir-cyrus", L"", L"Barrington Atlas · Map 94, the paved road and the limits of dating", L"https://assets.press.princeton.edu/B_ATLAS/BATL094_.pdf#page=1");
group(L"ir-paraetacene", L"Persepolis towards Paraetacene", -330, -330, L"Reconstructed corridor",
    L"Alexander passed through Paraetacene on his way north from Persepolis. The Isfahan region provides a broad reference for the district. The trace leaves the uncertain southern mountain crossing open. One proposal places Kabaš near Abadeh. Identifying it with the later winter quarters in [[road-east-ir-gabiene:Gabiene]] would conflate two separate arguments.",
    L"Encyclopaedia Iranica, Achaemenid satrapies · Paraetacene", L"https://www.iranicaonline.org/articles/achaemenid-satrapies/",
    {
        {{52.88841,29.935945}, {52.85,29.994}, {52.877,30.046}, {52.9196,30.0499}, {52.9559,30.0686}, {52.994,30.083}, {53.093,30.19}, {53.134,30.34}},
        {{53.19,30.72}, {53.05,30.92}, {52.8,31.14}, {52.63,31.32}, {52.49,31.53}, {52.24,31.73}, {52.08,31.94}, {51.98,32.2}, {51.9179,32.2981}, {51.8916,32.356}, {51.8604,32.3969}, {51.82,32.43}, {51.669,32.656}},
    });
addReading(L"road-east-ir-paraetacene", L"", L"E. Matin, Eranshahr, fig. 7.1 and n. 3", L"https://www.editricesapienza.it/sites/default/files/6420_9788893773881_Eranshahr_eBook.pdf#page=152");
group(L"ir-median-uplands", L"The central plateau towards Ecbatana", -330, -330, L"Reconstructed corridor",
    L"The march from Paraetacene ended at Ecbatana after news that Darius had left. Separate upland approaches illustrate a possible passage northwest. The account gives no sequence of intermediate towns.",
    L"Arrian, Anabasis 3.19", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_179",
    {
        {{51.669,32.656}, {51.55,32.78}, {51.39,32.97}, {51.2,33.1}, {50.98,33.27}, {50.9427,33.297}, {50.9005,33.3201}, {50.8689,33.3514}, {50.8439,33.3879}, {50.78,33.45}, {50.57,33.62}},
        {{50.16,33.74}, {49.95,33.88}, {49.68,34.03}, {49.42,34.11}, {49.17,34.2}, {48.91,34.27}, {48.69,34.39}},
    });
group(L"ir-stations-media", L"Concobar to Ecbatana", 1, 14, L"Reconstructed corridor",
    L"On the road to [[feature-journey-903021:Ecbatana]], the text lists a customs post and a royal residence after Concobar. The dashed line tests an approach from Kangavar through the Asadabad area. Neither building has been fixed on the map.",
    L"Isidore of Charax, Parthian Stations 6, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{47.96,34.5}, {48.019,34.565}, {48.04,34.619}, {48.115,34.71}, {48.119,34.781}, {48.181,34.831}, {48.294,34.856}, {48.406,34.86}, {48.477,34.802}, {48.52,34.8}},
    });
addReading(L"road-east-ir-stations-media", L"", L"Iranian Studies · Routes on the Kangavar–Asadabad plain", L"https://www.cambridge.org/core/journals/iranian-studies/article/abs/with-the-caravan-of-isidore-of-charax-on-the-road-of-upper-media-reconstruction-of-the-ancient-routes-and-some-old-toponyms-in-the-kangavarasadabad-plain-based-on-historical-texts-and-archaeological-evidence/50BFFDCFD9F1B6E50F554DC36D661B7D");
addReading(L"road-east-ir-stations-media", L"", L"Encyclopaedia Iranica · Adrapana, proposed location", L"https://www.iranicaonline.org/articles/adrapana-the-third-station-from-the-western-border-of-upper-media-recorded-by-isidore-of-charax-in-the-1st-century-a/");
addReading(L"road-east-ir-stations-media", L"", L"Encyclopaedia Iranica · Asadabad and its pass", L"https://www.iranicaonline.org/articles/asadabad-iran/");
addReading(L"road-east-ir-stations-media", L"", L"GeoNames · Asadabad pass, terrain control only", L"https://www.geonames.org/142866/");
addReading(L"road-east-ir-stations-media", L"", L"Pleiades · Kangavar / Concobar", L"https://pleiades.stoa.org/places/903054");
addReading(L"road-east-ir-stations-media", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-media", L"Ecbatana to Rhagae across Media", 1, 14, L"Recorded journey",
    L"From [[feature-journey-903021:Ecbatana]] the road enters the district of [[feature-journey-903104:Rhagae]]. The Saveh basin suggests a possible approach. The unnamed villages cannot be matched to later caravan stops with confidence.",
    L"Isidore of Charax, Parthian Stations 6–7, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{48.52,34.8}, {48.64,34.86}, {48.83,34.93}, {49.04,35.02}, {49.26,35.07}, {49.52,35.12}, {49.75,35.1}, {50.02,35.05}, {50.27,35.05}, {50.5,35.03}, {50.66,35.21}, {50.84,35.37}, {51.06,35.49}, {51.24,35.53}, {51.44,35.59}},
    });
group(L"ir-charax", L"Rhagae and the Caspian Gates", -330, -330, L"Recorded journey",
    L"Alexander rested at [[feature-journey-903104:Rhagae]] before entering the defile. The low saddle east of the plain is one candidate for the [[feature-journey-903004:Caspian Gates]]. No camp or exact pass is identified.",
    L"Arrian, Anabasis 3.20", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_182",
    {
        {{51.44,35.59}, {51.57,35.53}, {51.71,35.49}, {51.86,35.45}, {52.02,35.37}, {52.17,35.29}, {52.31,35.26}, {52.49,35.28}},
    });
group(L"ir-stations-gates", L"Rhagae through the Caspian Gates", 1, 14, L"Reconstructed corridor",
    L"From [[feature-journey-903104:Rhagae]] the station list leads through the [[feature-journey-903004:Caspian Gates]] to the narrow valley of Choarene. The sketch uses a pass east of the plain. Charax is mentioned near the mountain, but its location remains disputed.",
    L"Isidore of Charax, Parthian Stations 7–8, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{51.44,35.59}, {51.473,35.56}, {51.498,35.556}, {51.702,35.373}, {51.931,35.36}, {52.01,35.294}, {52.148,35.29}, {52.21,35.26}, {52.402,35.26}, {52.423,35.281}, {52.49,35.28}},
    });
addReading(L"road-east-ir-stations-gates", L"", L"Encyclopaedia Iranica · Caspian Gates", L"https://www.iranicaonline.org/articles/caspian-gates-an-ancient-toponym-identifying-a-ground-level-pass-that-runs-east-and-west-through-a-southern-spur-of-the-albo/");
addReading(L"road-east-ir-stations-gates", L"", L"Encyclopaedia Iranica · Charax in Rhagiana", L"https://www.iranicaonline.org/articles/charax-town-in-the-seleucid-and-parthian-province-of-rhagiana-the-area-around-modern-ray/");
addReading(L"road-east-ir-stations-gates", L"", L"Encyclopaedia Iranica · Choara and Choarene", L"https://www.iranicaonline.org/articles/choara-and-choarene-latin-forms-of-gk/");
addReading(L"road-east-ir-stations-gates", L"", L"Pleiades · Caspiae Portae, proposed pass", L"https://pleiades.stoa.org/places/903004");
addReading(L"road-east-ir-stations-gates", L"", L"Pleiades · Choarene district", L"https://pleiades.stoa.org/places/942256");
addReading(L"road-east-ir-stations-gates", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-comisena", L"Choarena to the Damghan plain", 1, 14, L"Reconstructed corridor",
    L"Villages provided stages between Choarena and Comisena. Water from the mountains supported movement along the northern desert rim. The eastern junction represents only the proposed area of Hecatompylos.",
    L"Isidore of Charax, Parthian Stations 8–9, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{52.49,35.28}, {52.66,35.3}, {52.89,35.34}, {53.08,35.44}, {53.28,35.52}, {53.45,35.59}, {53.69,35.7}, {53.86,35.84}, {54.038,35.961}},
    });
group(L"ir-hyrkania", L"Hyrcania and the approaches to Sirynx", -209, -209, L"Reconstructed corridor",
    L"Polybius names Tambrax and Sirynx in the Hyrcanian campaign. A coastal plain approach is illustrated west of Gorgan, towards a proposed site near Behshahr. Neither town is identified securely.",
    L"Encyclopaedia Iranica, Gorgan iv · Polybius 10.31", L"https://www.iranicaonline.org/articles/gorgan-iv/",
    {
        {{54.43,36.81}, {54.25,36.793}, {54.09,36.76}, {53.94,36.728}, {53.74,36.697}, {53.54,36.688}, {53.44,36.679}},
    });
group(L"ir-astauene", L"From Comisena towards Astauene", 1, 14, L"Reconstructed corridor",
    L"The station list names [[feature-journey-942333:Hyrcania]] before Astauene. These strokes suggest access to the [[feature-journey-942333:Hyrcania]]n plain from the Damghan side and an eastward continuation. Several crossings of the Alborz are possible.",
    L"Isidore of Charax, Parthian Stations 9–11, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{54.038,35.961}, {54.25,36.1}, {54.44,36.18}, {54.64,36.26}, {54.88,36.34}, {55.0,36.47}},
        {{54.43,36.81}, {54.65,36.91}, {54.89,37.03}, {55.16,37.13}, {55.4,37.22}, {55.65,37.32}, {55.6963,37.3363}, {55.7422,37.3537}, {55.793,37.3584}, {55.89,37.38}, {55.9342,37.3963}, {55.9762,37.4179}, {56.023,37.428}, {56.0727,37.431}, {56.12,37.44}, {56.1672,37.42}, {56.2165,37.41}, {56.3422,37.3969}, {56.42,37.4}, {56.4705,37.4012}, {56.5215,37.4079}, {56.6463,37.3976}, {56.72,37.38}, {56.7646,37.4061}, {56.8132,37.4227}, {56.8647,37.4325}, {56.9187,37.4365}, {57.02,37.46}, {57.31,37.47}},
    });
group(L"ir-nisa", L"Kopet Dag approaches to Nisa", 1, 14, L"Reconstructed corridor",
    L"The itinerary places Parthaunisa after Astauene. Southern valley and northern piedmont strokes illustrate access to Nisa. The mountain crossing and the location of Asaac remain open.",
    L"Isidore of Charax, Parthian Stations 11–12, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{57.31,37.47}, {57.56,37.4}, {57.77,37.27}, {58.02,37.18}, {58.24,37.13}, {58.45,37.08}},
        {{58.49,37.66}, {58.41,37.76}, {58.32,37.85}, {58.194,37.951}},
    });
group(L"ir-abivard", L"Nisa and the northern piedmont", 1, 14, L"Reconstructed corridor",
    L"The station sequence links Nisa with the district usually associated with Abivard. This approach follows the watered strip where the foothills meet the desert. Individual ancient staging posts remain uncertain.",
    L"Isidore of Charax, Parthian Stations 12–13, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{58.194,37.951}, {58.37,37.94}, {58.56,37.89}, {58.73,37.78}, {58.94,37.65}, {59.13,37.55}, {59.32,37.45}, {59.58,37.354}},
    });
group(L"ir-margiana", L"The Tejen fan and Merv oasis", 1, 14, L"Reconstructed corridor",
    L"Margiana and its well-watered Antioch follow the foothill district. A northern approach via the Tejen fan is possible. The line does not trace wells in the intervening dry belt.",
    L"Isidore of Charax, Parthian Stations 13–14, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{59.58,37.354}, {59.77,37.41}, {59.99,37.4}, {60.23,37.4}, {60.44,37.38}, {60.67,37.42}, {60.91,37.46}, {61.16,37.51}, {61.38,37.53}, {61.62,37.56}, {61.82,37.62}, {62.03,37.64}, {62.178,37.667}},
    });
group(L"ir-hari", L"The Merv and Herat oases", 1, 14, L"Reconstructed corridor",
    L"After Margiana the list turns south to Aria. From the Merv oasis one possible route follows the Tejen and Hari Rud valleys towards [[settlement-pleiades-961874:Herat]]. It does not locate a caravan gate at Merv.",
    L"Isidore of Charax, Parthian Stations 14–15, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{62.178,37.667}, {61.98,37.54}, {61.78,37.41}, {61.58,37.27}, {61.36,37.05}, {61.18,36.84}, {61.11,36.56}, {61.15,36.34}, {61.16,36.11}, {61.1933,36.0343}, {61.2243,35.9849}, {61.2387,35.9383}, {61.24,35.89}, {61.2507,35.7433}, {61.2516,35.6725}, {61.27,35.62}, {61.28,35.39}, {61.23,35.15}, {61.18,34.94}, {61.13,34.72}, {61.1,34.53}, {61.26,34.37}, {61.51,34.34}, {61.75,34.33}, {61.99,34.35}, {62.188384,34.345833}},
    });
addReading(L"road-east-ir-hari", L"", L"Encyclopaedia Iranica, Commerce iii · Parthian trade", L"https://www.iranicaonline.org/articles/commerce-iii/");
group(L"ir-ariana", L"Herat to the Farah plain", 1, 14, L"Reconstructed corridor",
    L"The ancient station of Phra has been associated with Farah. The approach from the [[settlement-pleiades-961874:Herat]] oasis follows the Shindand basin and the western edge of the highlands. The name match is uncertain.",
    L"Isidore of Charax, Parthian Stations 15–16, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{62.188384,34.345833}, {62.14,34.2}, {62.07,34.02}, {61.98,33.81}, {61.99,33.59}, {62.08,33.41}, {62.17,33.26}, {62.23,33.07}, {62.2373,33.0322}, {62.246,32.9945}, {62.239,32.9561}, {62.24,32.88}, {62.19,32.7}, {62.12,32.57}, {62.11165,32.38212}},
    });
addReading(L"road-east-ir-ariana", L"", L"Encyclopaedia Iranica, Farah", L"https://www.iranicaonline.org/articles/farah/");
group(L"ir-zarang", L"Farah to the Sistan basin", 1, 14, L"Reconstructed corridor",
    L"After Phra the itinerary leads towards Zarangiana and Sakastan. The western edge of the Farah plain and lower river country suggest a passage. Changing lake margins make the terminal approach uncertain.",
    L"Isidore of Charax, Parthian Stations 16–18, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{62.11165,32.38212}, {62.01,32.26}, {61.89,32.08}, {61.77,31.93}, {61.7,31.76}, {61.9,31.59}, {61.968,31.42}, {61.982,31.2}, {61.882,30.963}},
    });
group(L"ir-helmand", L"The lower Helmand valley", 1, 14, L"Reconstructed corridor",
    L"The itinerary passes through Sakastan before Arachosia. The bend of the lower Helmand offers water in otherwise dry country. No ancient bank or ferry position can be inferred from the current river alone.",
    L"Isidore of Charax, Parthian Stations 18–19, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{61.882,30.963}, {62.02,30.8}, {62.19,30.67}, {62.37,30.55}, {62.61,30.49}, {62.83,30.46}, {63.06,30.45}, {63.31,30.51}, {63.5,30.64}, {63.71,30.79}, {63.91,30.94}, {64.08,31.09}, {64.21,31.31}, {64.35,31.49}},
    });
group(L"ir-arachotus", L"The Arghandab approach to Kandahar", 1, 14, L"Reconstructed corridor",
    L"The eastern terminus of the preserved itinerary lay beside the Arachotus. This interpretation follows the Arghandab towards [[feature-journey-630721027:Old Kandahar]]. The exact Helmand crossing and intermediate towns remain unresolved.",
    L"Isidore of Charax, Parthian Stations 19, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{64.35,31.49}, {64.49,31.54}, {64.68,31.57}, {64.88,31.5}, {65.07,31.47}, {65.27,31.51}, {65.46,31.55}, {65.659,31.603}},
    });
group(L"ir-badghis", L"From the Herat oasis through Badghis", 1, 100, L"Reconstructed corridor",
    L"The Parthian trade corridor branched northeast towards Bactria. These approaches follow the northern edge of the Herat oasis and the Badghis uplands. The precise watershed crossing and overnight stops remain open.",
    L"Encyclopaedia Iranica, Commerce iii · Parthian trade", L"https://www.iranicaonline.org/articles/commerce-iii/",
    {
        {{62.188384,34.345833}, {62.35,34.4}, {62.54,34.47}, {62.72,34.57}},
        {{62.93,34.88}, {63.09,34.98}, {63.29,35.08}, {63.3564,35.133}, {63.3994,35.1709}, {63.4474,35.1948}, {63.53,35.25}, {63.6634,35.33}, {63.7336,35.3622}, {63.7778,35.3931}, {63.81,35.43}, {64.01,35.59}, {64.23,35.78}, {64.45,35.88}, {64.76,35.93}},
    });
group(L"ir-bactra", L"Northern piedmont into Bactra", 1, 100, L"Reconstructed corridor",
    L"An eastern branch of the trade network reached Bactria. The broad route along the foot of the Hindu Kush uses the watered fans north of the mountains. Modern town positions serve only to orient the corridor.",
    L"Encyclopaedia Iranica, Commerce iii · Parthian trade", L"https://www.iranicaonline.org/articles/commerce-iii/",
    {
        {{64.76,35.93}, {64.87,36.08}, {65.0,36.28}, {65.16,36.47}, {65.39,36.6}, {65.61,36.67}, {65.82,36.72}, {66.07,36.78}, {66.26,36.82}, {66.47,36.84}, {66.71,36.8}, {66.901097,36.767941}},
    });
group(L"ir-oxus", L"Bactra towards the Oxus", -329, -329, L"Recorded journey",
    L"The march north from Bactra ended in a difficult river crossing. A lowland route towards the south bank is indicated. Neither the crossing point nor the contemporary river course is fixed.",
    L"Arrian, Anabasis 3.29", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_199",
    {
        {{66.901097,36.767941}, {66.91,36.86}, {66.93,36.954}, {66.89,37.06}, {66.87,37.15}, {66.89,37.24}},
    });
group(L"ir-drapsaca", L"Drapsaca towards Bactra", -329, -329, L"Recorded journey",
    L"Arrian places rest at Drapsaca before the advance on Aornus and Bactra. The line represents the movement west across the plain. The first two cities cannot be assigned exact waypoints.",
    L"Arrian, Anabasis 3.29", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_199",
    {
        {{68.68,36.64}, {68.47,36.62}, {68.24,36.68}, {68.0,36.71}, {67.76,36.68}, {67.53,36.67}, {67.33,36.72}, {67.13,36.74}, {66.901097,36.767941}},
    });
group(L"ir-ghazni", L"Arachosia and the Ghazni approach", -330, -329, L"Reconstructed corridor",
    L"The march from Arachosia continued through snow towards the Hindu Kush. The Tarnak valley offers an approach from the Kandahar basin. Ghazni is a terrain reference, with no claim of a halt.",
    L"Arrian, Anabasis 3.28", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_197",
    {
        {{65.659,31.603}, {65.82,31.63}, {66.01,31.68}, {66.24,31.78}, {66.46,31.92}, {66.68,32.03}, {66.91,32.15}, {67.11,32.31}, {67.32,32.5}, {67.5,32.64}, {67.67,32.83}, {67.86,33.01}, {68.06,33.15}, {68.24,33.34}, {68.41,33.51}},
    });
group(L"ir-kapisa", L"The high basins towards Kapisa", -330, -329, L"Reconstructed corridor",
    L"A proposed northern continuation approaches the Kabul basin and the site usually associated with Alexandria below the Hindu Kush. The actual mountain crossing beyond the basin is untraced.",
    L"Arrian, Anabasis 3.28–29", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_197",
    {
        {{68.41,33.51}, {68.52,33.64}, {68.7,33.84}, {68.81,34.01}, {68.8151,34.0771}, {68.8101,34.1235}, {68.8187,34.163}, {68.84,34.2}, {68.9,34.38}, {68.9463,34.3935}, {68.9814,34.4184}, {69.0103,34.4496}, {69.08,34.5}, {69.14,34.62}, {69.15,34.76}, {69.21,34.89}, {69.310488,34.992542}},
    });
group(L"ir-karun", L"Shushtar and the Karun crossing", 260, 300, L"Road evidence",
    L"A Sasanian bridge and barrage carried traffic across the Karun near Shushtar. The late third century gives the traditional construction context. The short line locates its approaches, without reconstructing the arches.",
    L"Encyclopaedia Iranica, Band · Band-e Qaysar", L"https://www.iranicaonline.org/articles/band-dam/",
    {
        {{48.814,32.068}, {48.83,32.062}, {48.843,32.055}, {48.851,32.053}, {48.86,32.048}},
    });
group(L"ir-gur-west", L"Farrashband to the plain of Gor", 224, 500, L"Reconstructed corridor",
    L"A barrier above the pass overlooks the road joining Sasanian settlements west of Gor with the round city. The broad period is clipped to the atlas. The date of the wall and the precise climb are uncertain.",
    L"Encyclopaedia Iranica, Fortifications", L"https://www.iranicaonline.org/articles/fortifications/",
    {
        {{52.09,28.86}, {52.158,28.853}, {52.23,28.857}, {52.319,28.87}, {52.3602,28.8523}, {52.406,28.852}, {52.486,28.851}, {52.534,28.852}},
    });
group(L"ir-gur-north", L"Northern approach to Gor", 401, 450, L"Road evidence",
    L"The bridge inscription links Mihr-Narseh to the northern access road through the gorge at Firuzabad. The date refers to the bridge. The first road and later repairs may belong to different periods.",
    L"Encyclopaedia Iranica, Bridges", L"https://www.iranicaonline.org/articles/bridges/",
    {
        {{52.539,28.97}, {52.535,28.946}, {52.532,28.92}, {52.528,28.905}, {52.532,28.887}, {52.538,28.87}, {52.534,28.852}},
    });
group(L"ir-zal-bridges", L"Zal and Pol-e Tang to the Dokhtar gorge", 224, 500, L"Reconstructed corridor",
    L"From the Zal crossing the route turns northwest past Pol-e Tang and the Mazhin area to Pol-e Dokhtar. The bridge record supports a Sasanian context, clipped at 500 CE. The gaps on the [[road-east-ir-zagros:earlier march into Media]] remain open.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{48.078,32.805}, {48.069,32.843}, {48.03,32.89}, {47.994,32.903}, {47.95,32.91}, {47.86,32.946}, {47.799,32.957}, {47.754,32.99}, {47.704,33.037}, {47.681,33.073}, {47.704,33.099}, {47.71,33.152}},
    });
addReading(L"road-east-ir-zal-bridges", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-rumeshkan", L"Kashkan valley to the Zaqeh fork", 0, 0, L"Reconstructed corridor",
    L"North of Pol-e Dokhtar the valley narrows. Near Paran Parviz a passage turns northwest into Rumeshkan and divides near Zaqeh. Finds there span several periods, so neither branch has a secure start year.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.71,33.152}, {47.73,33.192}, {47.739,33.221}, {47.714,33.239}, {47.656,33.254}, {47.615,33.273}, {47.567,33.285}, {47.537,33.315}},
    });
addReading(L"road-east-ir-rumeshkan", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-tarhan", L"Zaqeh to Siah Pele through Tarhan", 0, 0, L"Reconstructed corridor",
    L"The northwestern branch follows the fold of the mountains past Sartarhan to the Seymareh gorge. At Siah Pele it meets the route from the Diyala valley. The road diagram places a paved section by Paiasen but does not date the whole valley route.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.537,33.315}, {47.486,33.328}, {47.437,33.373}, {47.374,33.389}, {47.306,33.439}, {47.249,33.468}, {47.137,33.525}, {47.075,33.562}, {47.016,33.583}, {47.007,33.606}},
    });
addReading(L"road-east-ir-tarhan", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-paipol", L"Baweh Heoui and the Madian Rud crossing", 0, 0, L"Reconstructed corridor",
    L"The other branch bends northeast through Baweh Heoui and Sarkan. From Qela Joq it reaches the Paipol crossing of the Madian Rud and approaches Kuhdasht from the south. Occupation beside the river cannot date the crossing itself.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.537,33.315}, {47.596,33.316}, {47.623,33.339}, {47.674,33.354}, {47.658,33.38}, {47.649,33.391}, {47.624,33.431}, {47.6,33.455}, {47.575,33.479}, {47.596,33.506}, {47.61,33.533}},
    });
group(L"ir-shirin-ivan", L"Qasr-e Shirin to the Eyvan uplands", 0, 0, L"Reconstructed corridor",
    L"A southeastern branch leaves the Khorasan road near Qasr-e Shirin and runs through Gilan-e Gharb toward Eyvan. The settlement evidence in this part of the Zagros belongs to several periods. The line gives the order of the valleys.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{45.576,34.514}, {45.629,34.428}, {45.727,34.333}, {45.789,34.246}, {45.848,34.171}, {45.9203,34.1421}, {45.98,34.08}, {46.057,34.038}, {46.123,33.975}, {46.211,33.931}, {46.264,33.867}, {46.3097,33.8272}},
    });
group(L"ir-seymareh", L"Eyvan to the Seymareh gorge", 0, 0, L"Reconstructed corridor",
    L"The proposed western approach descends towards the Seymareh near Siah Pele. The map leaves the intervening mountain crossing open. The bridge fixes the gorge more closely than it fixes the route across the uplands.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{46.3097,33.8272}, {46.37,33.794}, {46.44,33.75}, {46.481,33.724}},
        {{46.809,33.69}, {46.873,33.681}, {46.934,33.647}, {46.981,33.637}, {47.007,33.606}},
    });
addReading(L"road-east-ir-seymareh", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-boluran", L"Siah Pele to Kuhdasht by the Boluran valley", 0, 0, L"Reconstructed corridor",
    L"Upstream of the Siah Pele crossing the route leaves the Seymareh and turns southeast along the Boluran valley. In the Kuhdasht plain it meets the approach from the Madian Rud. The eastern continuation is shared by both routes.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.007,33.606}, {47.02,33.647}, {47.082,33.635}, {47.166,33.61}, {47.226,33.582}, {47.3,33.557}, {47.4,33.519}, {47.454,33.497}, {47.521,33.494}, {47.578,33.524}, {47.61,33.533}},
    });
addReading(L"road-east-ir-boluran", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-somaq", L"Kuhdasht to the Kashkan crossing via Somaq", 224, 500, L"Reconstructed corridor",
    L"The approaches from the south and west share the passage through Somaq. Earlier bridge remains lie south of the standing Kashkan bridge. The Sasanian window refers to crossing evidence in this region, with later structures on the same river.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.61,33.533}, {47.659,33.517}, {47.686,33.493}, {47.711,33.521}, {47.736,33.555}, {47.77,33.561}, {47.82,33.562}, {47.845,33.586}, {47.882,33.5874}},
    });
addReading(L"road-east-ir-somaq", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-gashomar", L"Kashkan to the Gashomar gorge", 0, 0, L"Reconstructed corridor",
    L"The upland branch turns north beside the crossing, then follows a valley northwest toward the gorge through Kuh-e Sefid. The line stops at the mountain passage. A continuous track to Hamadan has not been located.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.882,33.5874}, {47.852,33.631}, {47.818,33.658}, {47.807,33.711}, {47.784,33.754}, {47.803,33.788}, {47.832,33.813}, {47.88,33.851}},
    });
group(L"ir-shapuri", L"Kashkan bridge to the Khorramabad valley", 224, 500, L"Reconstructed corridor",
    L"The eastward passage skirts the hills from the Kashkan crossing to the Shapuri bridge area. Both crossings have Sasanian associations. The approach into the valley is a generalized connection between the two.",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{47.882,33.5874}, {47.955,33.561}, {48.028,33.548}, {48.076,33.527}, {48.128,33.511}, {48.198,33.472}, {48.288,33.451}, {48.34,33.47}, {48.35,33.49}},
    });
addReading(L"road-east-ir-shapuri", L"", L"UNESCO Tentative List · Historic bridges of Lorestan", L"https://whc.unesco.org/en/tentativelists/5273/");
group(L"ir-ganjnameh", L"Tuyserkan to Hamadan by the Ganjnameh pass", -521, -465, L"Reconstructed corridor",
    L"The pass crosses Alvand on the approach to Hamadan. Its inscriptions name Darius I and Xerxes I. The date range brackets their reigns as dated in the cited entry. The line follows the pass direction. It gives no date for the whole route from Susa.",
    L"Encyclopaedia Iranica · Ganj-Nāma, inscribed route across Alvand", L"https://www.iranicaonline.org/articles/ganj-nama-/",
    {
        {{48.44,34.55}, {48.41,34.608}, {48.393,34.66}, {48.402,34.703}, {48.421,34.739}, {48.44,34.76}, {48.469,34.772}, {48.493,34.796}, {48.52,34.8}},
    });
addReading(L"road-east-ir-ganjnameh", L"", L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4");
group(L"ir-fars-joreh", L"Bishapur to Joreh by the Kazerun plain", 266, 500, L"Reconstructed corridor",
    L"From [[settlement-pleiades-922740:Bishapur]] the inland route crosses the [[feature-kazerun:Kazerun plain]] towards [[feature-bid-zard:Bid Zard]] and [[feature-joreh:Joreh]]. The survey sketch places it southwest of [[hydro-15360:Lake Parishan]]. The date around 266 CE refers to the city. The track may be older.",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.57094,29.77763}, {51.602,29.723}, {51.644,29.654}, {51.678,29.599}, {51.7188,29.5437}, {51.7188,29.5229}, {51.805,29.436}, {51.87705,29.352}, {51.949,29.292}, {51.97839,29.24615}},
    });
addReading(L"road-east-ir-fars-joreh", L"", L"Encyclopaedia Iranica · Bishapur, commemorative inscription", L"https://www.iranicaonline.org/articles/bisapur-town/");
addReading(L"road-east-ir-fars-joreh", L"", L"Human impact on the hydroenvironment of Lake Parishan · lake core, late Holocene", L"https://doi.org/10.1177/0959683615594242");
addReading(L"road-east-ir-fars-joreh", L"", L"Encyclopaedia Iranica · Kazerun and Lake Parishan", L"https://www.iranicaonline.org/articles/kazerun-i-geography/");
addReading(L"road-east-ir-fars-joreh", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-ir-fars-joreh", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-ir-fars-joreh", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
group(L"ir-fars-mashhad", L"Joreh to Sar Mashhad and the Bozpar valley", 224, 500, L"Reconstructed corridor",
    L"West of Joreh the route approaches Sar Mashhad. The 2007 survey found roughly four kilometres of stone paving near that site, with cisterns nearby. Its endpoints are not given as coordinates. The dashed line continues across the mountains to Bozpar, a valley occupied in Sasanian times.",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.97839,29.24615}, {51.914,29.234}, {51.865,29.249}, {51.816,29.248}, {51.766,29.274}, {51.70306,29.29089}, {51.673,29.284}, {51.659,29.249}, {51.651,29.217}},
    });
addReading(L"road-east-ir-fars-mashhad", L"", L"Encyclopaedia Iranica · Bozpar valley and its mountain approach", L"https://www.iranicaonline.org/articles/bozpar/");
group(L"ir-fars-dalaki", L"Bozpar to Borazjan by Tang-e Eram and Dalaki", 224, 500, L"Reconstructed corridor",
    L"Beyond Bozpar the published sequence runs through Tang-e Eram and Dalaki before reaching the Borazjan plain. The line follows the order of these places, with a break where the route through the ridges is least constrained. The period reflects the survey’s Sasanian attribution.",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.651,29.217}, {51.598,29.183}, {51.5258,29.1522}, {51.489,29.181}, {51.45,29.23}},
        {{51.359,29.38}, {51.317,29.405}, {51.2931,29.4294}, {51.263,29.393}, {51.241,29.337}, {51.2188,29.2699}},
    });
addReading(L"road-east-ir-fars-dalaki", L"", L"Encyclopaedia Iranica · Bozpar valley and its mountain approach", L"https://www.iranicaonline.org/articles/bozpar/");
group(L"ir-fars-komaraj", L"Bishapur to the Khesht valley by Kamaraj", 266, 500, L"Reconstructed corridor",
    L"The shorter alternative skirts the west edge of the Kazerun plain. The survey places Tang-e Torkan near Kamaraj on the way to Konar Takhteh and Khesht. The line uses those localities to suggest the pass. The date begins with evidence for the city at Bishapur.",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.57094,29.77763}, {51.548,29.727}, {51.52,29.657}, {51.477,29.6101}, {51.458,29.578}, {51.39652,29.53277}, {51.362,29.537}, {51.3369,29.5635}},
    });
addReading(L"road-east-ir-fars-komaraj", L"", L"Encyclopaedia Iranica · Bishapur, commemorative inscription", L"https://www.iranicaonline.org/articles/bisapur-town/");
group(L"ir-fars-moshir", L"Khesht and the Moshir bridge approach to Borazjan", 224, 500, L"Reconstructed corridor",
    L"The western route leaves Khesht towards the Moshir crossing. The survey attributes foundations to the Sasanian period. The surviving bridge includes later work. A break separates the crossing from the approach to the Borazjan plain.",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.3369,29.5635}, {51.32,29.533}, {51.331,29.502}, {51.3391,29.471}},
        {{51.226,29.357}, {51.215,29.313}, {51.2188,29.2699}},
    });
group(L"ir-gorgan-axis", L"Gorgan Wall · the main street inside Fort 4", 0, 0, L"Road evidence",
    L"At Fort 4 a central street runs northwest to southeast between long buildings. Magnetic survey and the excavation plan constrain its axis. Finds date occupation broadly to the later Sasanian period, possibly beyond 500 CE. The separate excavated side street cannot date the main street.",
    L"Omrani Rekavandi et al., Fort 4 plan and trench J, figs. 12–13", L"https://www.pure.ed.ac.uk/ws/files/11872987/Sasanian_walls_hinterland_fortresses_and_abandoned_ancient_irrigated_landscapes.pdf#page=16",
    {
        {{55.419184,37.452946}, {55.419509,37.452634}, {55.42015,37.452027}, {55.420555,37.451636}, {55.421119,37.451114}},
    });
addReading(L"road-east-ir-gorgan-axis", L"", L"2006 geophysical plan, figs. 21–22", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=23");
addReading(L"road-east-ir-gorgan-axis", L"", L"Fort 4 samples and chronology, table of dates", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=33");
addReading(L"road-east-ir-gorgan-axis", L"", L"Magnetometer survey and grid · Archaeology Data Service", L"https://doi.org/10.5284/1000163");
group(L"ir-gorgan-hollows", L"Gorgan plain · three tracks north of Fort 4", 0, 0, L"Road evidence",
    L"Three linear hollows approach the line of the wall. The northwest one could have served the fort. Eastern hollows may be earlier. None points squarely at a gate and the ditch complicates any crossing. These short traces stop before the wall and remain undated.",
    L"Rekavandi et al., 2006 survey, figs. 11–12 and discussion", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=11",
    {
        {{55.41933,37.45339}, {55.41962,37.45536}, {55.41975,37.45785}, {55.42014,37.45958}, {55.42064,37.46106}},
        {{55.42358,37.45524}, {55.42408,37.45718}, {55.42438,37.45926}, {55.42488,37.46096}, {55.42521,37.46293}},
        {{55.42833,37.45734}, {55.42923,37.45874}, {55.42973,37.45992}, {55.43053,37.46115}},
    });
addReading(L"road-east-ir-gorgan-hollows", L"", L"Omrani Rekavandi et al., Fort 4 plan and trench J, figs. 12–13", L"https://www.pure.ed.ac.uk/ws/files/11872987/Sasanian_walls_hinterland_fortresses_and_abandoned_ancient_irrigated_landscapes.pdf#page=16");
addReading(L"road-east-ir-gorgan-hollows", L"", L"Magnetometer survey and grid · Archaeology Data Service", L"https://doi.org/10.5284/1000163");
group(L"ir-gabiene", L"From the Paraetacene uplands to winter quarters in Gabiene", -317, -317, L"Recorded journey",
    L"Diodorus describes Eumenes moving from the uplands into Gabiene for provisions. The sketch takes Faridan as a possible western approach to the Isfahan basin. The mountain crossing remains open. Neither the centre of the city nor a particular winter camp is a recorded stop. The attribution of the Shahrestan Bridge to a later period cannot establish where this army crossed.",
    L"Encyclopaedia Iranica · Isfahan iv, Paraetacene and Gabiene", L"https://www.iranicaonline.org/articles/isfahan-iv-pre-islamic-period/",
    {
        {{50.418,32.993}, {50.499,32.952}, {50.58,32.923}, {50.679,32.892}},
        {{51.122,32.722}, {51.22,32.684}, {51.35,32.651}, {51.467,32.654}, {51.582,32.661}},
    });
addReading(L"road-east-ir-gabiene", L"", L"Encyclopaedia Iranica · Faridan, landscape and historical name", L"https://www.iranicaonline.org/articles/faridan/");
addReading(L"road-east-ir-gabiene", L"", L"Encyclopaedia Iranica · Gabae and the disputed location of Gabiene", L"https://www.iranicaonline.org/articles/gabae/");
addReading(L"road-east-ir-gabiene", L"", L"Encyclopaedia Iranica · Isfahan bridges, attribution of the Jay crossing", L"https://www.iranicaonline.org/articles/isfahan-x5-bridges/");
group(L"ir-susa-zal", L"From Susa to the Zal crossing by Pai-Pol", 224, 500, L"Reconstructed corridor",
    L"North of [[feature-journey-912936:Susa]] the route approaches the Karkheh at Pai-Pol and climbs towards the Zal crossing. Bridges farther up the road suggest a Sasanian context. The terrain suggests a possible approach to them from the plain. The date window reflects the regional context, ending at the atlas limit.",
    L"H. Ghobadizadeh and W. Sallaberger (2023), fig. 3 and §1.2.1, pp. 6–7", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=5",
    {
        {{48.26,32.19}, {48.2563,32.2313}, {48.2437,32.2437}, {48.2437,32.2854}, {48.2271,32.3271}, {48.1479,32.4062}, {48.15,32.417}, {48.1437,32.4521}, {48.1313,32.4688}, {48.1271,32.5187}, {48.1146,32.5312}, {48.1063,32.6187}, {48.0854,32.6396}, {48.078,32.805}},
    });
addReading(L"road-east-ir-susa-zal", L"", L"F. Mokhtari (2022), table 2 · Pai Pol and Pol Zal, modern gauging stations", L"https://assets-eu.researchsquare.com/files/rs-2315078/v1/c4eeca41-4fda-40f4-b646-e4018117150a.pdf?c=1670880069#page=6");
addReading(L"road-east-ir-susa-zal", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-fars-nurabad", L"Fahlian to Bishapur through the Nurabad plain", 266, 500, L"Reconstructed corridor",
    L"South of [[feature-fahlian:Fahlian]] the route crosses the Nurabad plain and follows a series of gorges to Tang-e Chowgan. Here the Shapur River skirts the city wall at [[settlement-pleiades-922740:Bishapur]]. An inscription dates a royal visit to about 266 CE. The road may be older. The date window reflects the regional context, ending at the atlas limit.",
    L"B. Genito et al. (2014), Bishapur and its Territory, pp. 128–129, figs. 17–18", L"https://unora.unior.it/retrieve/dfd1bedc-f884-d55a-e053-3705fe0af723/Genito_Maresca_Cocca%202014%20-%20CISA%20NL5_123-196.pdf#page=6",
    {
        {{51.508,30.17}, {51.5229,30.1521}, {51.522,30.113}, {51.5438,30.0854}, {51.5646,30.0146}, {51.5979,29.9521}, {51.5938,29.9104}, {51.6313,29.8604}, {51.6354,29.8021}, {51.619,29.799}, {51.595,29.782}, {51.57094,29.77763}},
    });
addReading(L"road-east-ir-fars-nurabad", L"", L"Encyclopaedia Iranica · Bishapur, commemorative inscription and reliefs", L"https://www.iranicaonline.org/articles/bisapur-town/");
addReading(L"road-east-ir-fars-nurabad", L"", L"W. Kleiss, Fortifications · the road to Bishapur and Khuzestan", L"https://www.iranicaonline.org/articles/fortifications/");
addReading(L"road-east-ir-fars-nurabad", L"", L"GeoNames · Nurabad, modern reference (CC BY 4.0)", L"https://www.geonames.org/121925/");
addReading(L"road-east-ir-fars-nurabad", L"", L"GeoNames · Tang-e Chowgan-e Olya-ye Kashkuli, modern reference (CC BY 4.0)", L"https://www.geonames.org/7451210/");
addReading(L"road-east-ir-fars-nurabad", L"", L"GeoNames · Tang-e Chowgan-e Sofla, modern reference (CC BY 4.0)", L"https://www.geonames.org/43922/");
addReading(L"road-east-ir-fars-nurabad", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-fars-khani-yek", L"Joreh to Farrashband by Khani Yek", 224, 500, L"Reconstructed corridor",
    L"At [[feature-joreh:Joreh]] one route turns south towards Farrashband and the western approach to Gor. Khani Yek helps locate the shorter route proposed by the survey. The remains along the road span the Sasanian and early Islamic periods. The position of Khushab is uncertain. The date window reflects the regional context, ending at the atlas limit.",
    L"K. Niknami and L. Fazel (2016), Bishapour–Firuz-Abad, pp. 117–134 · English abstract, shorter route", L"https://www.magiran.com/paper/1669370/the-identification-and-introduce-the-bishapour-firuz-abad-rout-in-the-sassanid-era-and-early-islamic-period?lang=en",
    {
        {{51.97839,29.24615}, {51.9771,29.2146}, {52.0229,29.1646}, {52.0229,29.1229}, {52.0354,29.1104}, {52.035,29.067}, {52.0354,28.9396}, {52.0438,28.9312}, {52.0438,28.9104}, {52.09,28.86}},
    });
addReading(L"road-east-ir-fars-khani-yek", L"", L"D. Whitcomb, Before the Roses and Nightingales, p. 15 · routes and sealings", L"https://libmma.contentdm.oclc.org/digital/api/collection/p15324coll10/id/48395/download#page=1");
addReading(L"road-east-ir-fars-khani-yek", L"", L"GeoNames · Khani Yek, modern reference (CC BY 4.0)", L"https://www.geonames.org/127877/");
addReading(L"road-east-ir-fars-khani-yek", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-fars-kavar", L"The Shiraz plain to the bridge at Kavar", 224, 500, L"Reconstructed corridor",
    L"The road south from the Shiraz plain passes near Pul-i Fasa on the way to the Qara Aqaj crossing at Kavar. Sealings found at Qasr-i Abu Nasr record ties with Gor. The later road junction helps locate one possible course across the plain. The date window reflects the regional context, ending at the atlas limit.",
    L"D. Whitcomb, Before the Roses and Nightingales, p. 15 · routes and sealings", L"https://libmma.contentdm.oclc.org/digital/api/collection/p15324coll10/id/48395/download#page=1",
    {
        {{52.54,29.615}, {52.5521,29.5688}, {52.638,29.483}, {52.6396,29.3521}, {52.6729,29.3188}, {52.6729,29.2563}, {52.6979,29.2312}, {52.697,29.182}},
    });
addReading(L"road-east-ir-fars-kavar", L"", L"D. Whitcomb, p. 14, fig. 1 · the Shiraz plain and Pul-i Fasa", L"https://libmma.contentdm.oclc.org/digital/api/collection/p15324coll10/id/48394/download#page=1");
addReading(L"road-east-ir-fars-kavar", L"", L"R. J. J. Voorburg and J. Lendering, Vici 11134 · Kavar bridge location", L"https://vici.org/vici/11134/");
addReading(L"road-east-ir-fars-kavar", L"", L"J. Lendering, Kavar bridge · construction and repairs", L"https://www.livius.org/articles/place/kavar-bridge");
addReading(L"road-east-ir-fars-kavar", L"", L"GeoNames · Pul-i Fasa, modern reference (CC BY 4.0)", L"https://www.geonames.org/120947/");
addReading(L"road-east-ir-fars-kavar", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-fars-zanjiran", L"Kavar to the northern gorge of Firuzabad", 224, 500, L"Reconstructed corridor",
    L"From [[road-east-ir-fars-kavar:Kavar]] the route climbs towards Zanjiran before descending to the gorge of Tang-e Ab. The Sasanian reliefs mark the approach to Gor. The climb follows the terrain near the later caravan road. Repairs make the date of the bridge at Kavar uncertain. The date window reflects the regional context, ending at the atlas limit.",
    L"D. Rossi, A Road to Fīrūzābād · the northern entrance through Tang-āb", L"https://archaeopresspublishing.com/ojs/index.php/EXNOVO/article/view/382",
    {
        {{52.697,29.182}, {52.6938,29.1479}, {52.6729,29.1438}, {52.6604,29.1313}, {52.6521,29.0729}, {52.644,29.062}, {52.6271,29.0437}, {52.6104,29.0437}, {52.539,28.97}},
    });
addReading(L"road-east-ir-fars-zanjiran", L"", L"D. Whitcomb, Before the Roses and Nightingales, p. 15 · routes and sealings", L"https://libmma.contentdm.oclc.org/digital/api/collection/p15324coll10/id/48395/download#page=1");
addReading(L"road-east-ir-fars-zanjiran", L"", L"J. Lendering, Kavar bridge · construction and repairs", L"https://www.livius.org/articles/place/kavar-bridge");
addReading(L"road-east-ir-fars-zanjiran", L"", L"R. J. J. Voorburg and J. Lendering, Vici 11134 · Kavar bridge location", L"https://vici.org/vici/11134/");
addReading(L"road-east-ir-fars-zanjiran", L"", L"Caravanserai gazetteer · Tang-e Zandjiran (large), later topographic reference", L"https://www.peterbrowland.uk/caravanserai.html");
addReading(L"road-east-ir-fars-zanjiran", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tamukkan-dalaki", L"The Borazjan plain and the ascent towards Kazerun", -501, -499, L"Reconstructed corridor",
    L"The Borazjan plain is a candidate for coastal Tamukkan. From Dalaki the road climbs into the hills. The ancient crossing on the way to Konar Takhteh is unlocated. Ration records date journeys between the region and the Persepolis area. Later accounts suggest the way by Kamaraj.",
    L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2",
    {
        {{51.2188,29.2699}, {51.2188,29.3104}, {51.2521,29.3438}, {51.2563,29.3813}, {51.2931,29.4294}},
        {{51.39652,29.53277}, {51.4438,29.5813}, {51.4729,29.5813}, {51.477,29.6101}, {51.4854,29.6187}, {51.4854,29.6479}, {51.4979,29.6729}, {51.5146,29.6896}, {51.5146,29.7021}, {51.5312,29.7146}, {51.5521,29.7063}, {51.5688,29.6812}, {51.645,29.608}},
    });
addReading(L"road-east-ir-tamukkan-dalaki", L"", L"W. F. M. Henkelman (2008), From Gabae to Taoce, pp. 307–308, NN 1177 and n. 23", L"https://research.vu.nl/ws/portalfiles/portal/2523527/Henkelman.Gabae-Taoce.pdf#page=10");
addReading(L"road-east-ir-tamukkan-dalaki", L"", L"W. F. M. Henkelman et al. (2023), p. 231 · PFa 30, lines 11–16, journeys in 501 BCE", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/wiss_mitarbeiter/kaniuth/publikationen/henkelman-et-al2023_resilience.pdf#page=16");
addReading(L"road-east-ir-tamukkan-dalaki", L"", L"E. Matin, Connectivity Network of Southern Fars, pp. 151–156, figs. 7.2–7.3", L"https://www.editricesapienza.it/sites/default/files/6420_9788893773881_Eranshahr_eBook.pdf#page=151");
addReading(L"road-east-ir-tamukkan-dalaki", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tamukkan-mian", L"Kazerun to the Arzan basin by Mian Kotal", -501, -499, L"Reconstructed corridor",
    L"Two steep climbs separate [[feature-kazerun:Kazerun]] from the Arzan basin. Later travellers describe the ascent by Kotal-e Dokhtar and Mian Kotal. The tablets record journeys to and from Tamukkan. They leave the choice of mountain passes open.",
    L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2",
    {
        {{51.645,29.608}, {51.6521,29.5979}, {51.7396,29.5938}, {51.7687,29.5771}, {51.7896,29.5771}, {51.801,29.566}, {51.8062,29.5604}, {51.8646,29.5646}, {51.8896,29.5771}, {51.917,29.56}, {51.926,29.554}, {51.9312,29.5646}, {51.9396,29.5646}, {51.9396,29.6354}, {51.952,29.653}},
    });
addReading(L"road-east-ir-tamukkan-mian", L"", L"W. F. M. Henkelman (2008), From Gabae to Taoce, pp. 307–308, NN 1177 and n. 23", L"https://research.vu.nl/ws/portalfiles/portal/2523527/Henkelman.Gabae-Taoce.pdf#page=10");
addReading(L"road-east-ir-tamukkan-mian", L"", L"W. F. M. Henkelman et al. (2023), p. 231 · PFa 30, lines 11–16, journeys in 501 BCE", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/wiss_mitarbeiter/kaniuth/publikationen/henkelman-et-al2023_resilience.pdf#page=16");
addReading(L"road-east-ir-tamukkan-mian", L"", L"E. Matin, Connectivity Network of Southern Fars, pp. 151–156, figs. 7.2–7.3", L"https://www.editricesapienza.it/sites/default/files/6420_9788893773881_Eranshahr_eBook.pdf#page=151");
addReading(L"road-east-ir-tamukkan-mian", L"", L"GeoNames · Kotal Dokhtar, modern reference (CC BY 4.0)", L"https://www.geonames.org/68556/");
addReading(L"road-east-ir-tamukkan-mian", L"", L"GeoNames · Mian Kotal, modern reference (CC BY 4.0)", L"https://www.geonames.org/124065/");
addReading(L"road-east-ir-tamukkan-mian", L"", L"S. Noori, locality list, nos. 61–64 · Miyan-Kotal and Kotal-e Pirezan", L"https://ediss.sub.uni-hamburg.de/bitstream/ediss/11160/1/Dissertation_Sajad_Noori_Final.pdf#page=76");
addReading(L"road-east-ir-tamukkan-mian", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tamukkan-zenian", L"From the Arzan basin towards Shiraz by Khaneh Zenyan", -501, -499, L"Reconstructed corridor",
    L"The route skirts the northern edge of the [[road-east-gt-arzan:Arzan]] wetland and descends towards the Shiraz plain. Tablet NN 1177 records 29 Egyptians travelling from Tamukkan to [[settlement-pleiades-922695:Persepolis]]. Khaneh Zenyan is a landmark on the later route. The ancient stopping places remain uncertain.",
    L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2",
    {
        {{51.952,29.653}, {51.984,29.661}, {52.0396,29.6729}, {52.0896,29.6687}, {52.1104,29.6562}, {52.143,29.657}, {52.1854,29.6562}, {52.2188,29.6229}, {52.54,29.615}},
    });
addReading(L"road-east-ir-tamukkan-zenian", L"", L"W. F. M. Henkelman (2008), From Gabae to Taoce, pp. 307–308, NN 1177 and n. 23", L"https://research.vu.nl/ws/portalfiles/portal/2523527/Henkelman.Gabae-Taoce.pdf#page=10");
addReading(L"road-east-ir-tamukkan-zenian", L"", L"W. F. M. Henkelman et al. (2023), p. 231 · PFa 30, lines 11–16, journeys in 501 BCE", L"https://www.vorderas-archaeologie.uni-muenchen.de/personen/wiss_mitarbeiter/kaniuth/publikationen/henkelman-et-al2023_resilience.pdf#page=16");
addReading(L"road-east-ir-tamukkan-zenian", L"", L"E. Matin, Connectivity Network of Southern Fars, pp. 151–156, figs. 7.2–7.3", L"https://www.editricesapienza.it/sites/default/files/6420_9788893773881_Eranshahr_eBook.pdf#page=151");
addReading(L"road-east-ir-tamukkan-zenian", L"", L"GeoNames · Dasht-e Arzhan, modern reference (CC BY 4.0)", L"https://www.geonames.org/137271/");
addReading(L"road-east-ir-tamukkan-zenian", L"", L"GeoNames · Khaneh Zenyan, modern reference (CC BY 4.0)", L"https://www.geonames.org/127917/");
addReading(L"road-east-ir-tamukkan-zenian", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-firuzkuh", L"The northern approach to Semnan via Firuzkuh", -330, -330, L"Reconstructed corridor",
    L"The northern route climbs from [[feature-journey-903104:Rhagae]] towards Pardis and Damavand before turning southeast at Firuzkuh. Matthew compared its modern length with the distance preserved by Strabo. Arrian names the Caspian Gates but leaves their position open.",
    L"C. A. Matthew, Eratosthenes (2022), §5.1.1, fig. 67 and table 6", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=294",
    {
        {{51.44,35.59}, {51.4646,35.6146}, {51.4813,35.6146}, {51.5271,35.6604}, {51.5562,35.6604}, {51.5896,35.6812}, {51.6729,35.7062}, {51.7146,35.7479}, {51.812,35.747}, {51.8771,35.7437}, {51.9562,35.7062}, {52.0521,35.7062}, {52.07,35.718}, {52.1187,35.6812}, {52.1396,35.6812}, {52.1729,35.6604}, {52.2021,35.6604}, {52.2396,35.6396}, {52.3771,35.6396}, {52.3854,35.6479}, {52.4438,35.6521}, {52.5104,35.6812}, {52.6187,35.6812}, {52.6812,35.7313}, {52.771,35.757}, {52.7854,35.7687}, {52.8771,35.7687}, {52.9312,35.7479}, {52.9813,35.7437}, {53.0021,35.7271}, {53.0187,35.7271}, {53.0646,35.6896}, {53.0979,35.6896}, {53.1521,35.6479}, {53.2229,35.6479}, {53.2396,35.6313}, {53.2729,35.6313}, {53.3271,35.5854}, {53.392,35.577}},
    });
addReading(L"road-east-ir-firuzkuh", L"", L"Arrian, Anabasis 3.20, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_182");
addReading(L"road-east-ir-firuzkuh", L"", L"J. F. Hansman, Caspian Gates, Tang-e Sar-e Darra interpretation", L"https://www.iranicaonline.org/articles/caspian-gates-an-ancient-toponym-identifying-a-ground-level-pass-that-runs-east-and-west-through-a-southern-spur-of-the-albo/");
addReading(L"road-east-ir-firuzkuh", L"", L"GeoNames · Pardis (CC BY 4.0)", L"https://www.geonames.org/6681051/");
addReading(L"road-east-ir-firuzkuh", L"", L"GeoNames · Damavand (CC BY 4.0)", L"https://www.geonames.org/138042/");
addReading(L"road-east-ir-firuzkuh", L"", L"GeoNames · Firuzkuh (CC BY 4.0)", L"https://www.geonames.org/134462/");
addReading(L"road-east-ir-firuzkuh", L"", L"GeoNames · Semnan (CC BY 4.0)", L"https://www.geonames.org/116402/");
addReading(L"road-east-ir-firuzkuh", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-aradan", L"The southern approach to Semnan from Aradan", -330, -330, L"Reconstructed corridor",
    L"The southern alternative skirts the desert beyond Aradan. Von Stahl used the water supply near Deh Namak and the plain at Lasjerd to interpret the night marches. Arrian gives no names for the camps.",
    L"A. F. von Stahl, Ecbatana to Hyrcania (1924), pp. 320–321", L"https://doi.org/10.2307/1781813",
    {
        {{52.49,35.28}, {52.6604,35.2771}, {52.733,35.254}, {52.7521,35.2521}, {52.7812,35.2771}, {52.9396,35.2854}, {52.951,35.3}, {52.9813,35.3229}, {53.0021,35.3229}, {53.085,35.406}, {53.1021,35.4229}, {53.1437,35.4229}, {53.1854,35.4646}, {53.2563,35.4646}, {53.3312,35.5396}, {53.3604,35.5438}, {53.392,35.577}},
    });
addReading(L"road-east-ir-aradan", L"", L"Arrian, Anabasis 3.20–21, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_182");
addReading(L"road-east-ir-aradan", L"", L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47");
addReading(L"road-east-ir-aradan", L"", L"C. A. Matthew, Eratosthenes (2022), §5.1.1, fig. 67 and table 6", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=294");
addReading(L"road-east-ir-aradan", L"", L"GeoNames · Deh-e Namak (CC BY 4.0)", L"https://www.geonames.org/136671/");
addReading(L"road-east-ir-aradan", L"", L"GeoNames · Abdolabad (CC BY 4.0)", L"https://www.geonames.org/145200/");
addReading(L"road-east-ir-aradan", L"", L"GeoNames · Lasjerd (CC BY 4.0)", L"https://www.geonames.org/125820/");
addReading(L"road-east-ir-aradan", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-ahuan", L"The road across the Ahuan pass towards Qumis", -330, -330, L"Reconstructed corridor",
    L"Alexander ordered the troops left behind to follow the road taken by Bessus. Von Stahl places it at Ahuan and Qusheh. The line continues to the Shahr-i Qumis plain on Rapin’s reading. Alexander’s waterless shortcut and the place of Darius’ death remain unlocated.",
    L"A. F. von Stahl, Ecbatana to Hyrcania (1924), pp. 321–322", L"https://doi.org/10.2307/1781813",
    {
        {{53.392,35.577}, {53.4188,35.5896}, {53.45,35.59}, {53.5146,35.6521}, {53.5479,35.6562}, {53.6354,35.7313}, {53.6688,35.7313}, {53.705,35.754}, {53.7604,35.7729}, {53.7812,35.7938}, {53.8312,35.7938}, {53.8521,35.8062}, {53.9854,35.9354}, {54.0187,35.9438}, {54.038,35.961}, {54.111389,35.951944}},
    });
addReading(L"road-east-ir-ahuan", L"", L"Arrian, Anabasis 3.21, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_184");
addReading(L"road-east-ir-ahuan", L"", L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47");
addReading(L"road-east-ir-ahuan", L"", L"P. Goodarzi et al., Shahr-i Qumis, p. 89 and figs. 1–2", L"https://www.anthropology.uw.edu.pl/12/bne-12-10.pdf#page=1");
addReading(L"road-east-ir-ahuan", L"", L"GeoNames · Ahuan pass (CC BY 4.0)", L"https://www.geonames.org/144466/");
addReading(L"road-east-ir-ahuan", L"", L"GeoNames · Qusheh (CC BY 4.0)", L"https://www.geonames.org/119038/");
addReading(L"road-east-ir-ahuan", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tagae", L"From the Qumis plain towards Yaneh Sar", -209, -209, L"Reconstructed corridor",
    L"Antiochus III learned at Tagae that the passes ahead were defended. Bivar proposes a route from [[road-east-ir-ahuan:Shahr-i Qumis]] past Gerdkuh, a candidate for Tagae, then west from Chahardeh through Tuyeh Rudbar to Yaneh Sar. The descent to Tambrax remains open.",
    L"A. D. H. Bivar, Gorgān v, Alexander and Antiochus III in the Alborz", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.111389,35.951944}, {54.1104,36.0562}, {54.1271,36.0729}, {54.1271,36.0938}, {54.1479,36.1187}, {54.1479,36.1396}, {54.159,36.153}, {54.1646,36.1771}, {54.1604,36.2271}, {54.1479,36.2313}, {54.1146,36.2687}, {54.098,36.27}, {54.084,36.28}, {54.218,36.412}, {54.224,36.427}, {54.2146,36.4354}, {54.1979,36.4354}, {54.1896,36.4438}, {54.165,36.448}, {54.1562,36.4729}, {54.1437,36.4854}, {54.1354,36.4854}, {54.1104,36.5104}, {54.0938,36.5146}, {54.0562,36.5521}, {54.0521,36.5771}, {54.0646,36.5896}, {54.065,36.61}},
    });
addReading(L"road-east-ir-tagae", L"", L"Polybius, Histories 10.29–31, trans. E. S. Shuckburgh", L"https://www.gutenberg.org/files/44126/44126-h/44126-h.htm#b10_29");
addReading(L"road-east-ir-tagae", L"", L"P. Goodarzi et al., Shahr-i Qumis, p. 89 and figs. 1–2", L"https://www.anthropology.uw.edu.pl/12/bne-12-10.pdf#page=1");
addReading(L"road-east-ir-tagae", L"", L"F. Daftary, Gerdkūh, hill west of Damghan", L"https://www.iranicaonline.org/articles/gerdkuh/");
addReading(L"road-east-ir-tagae", L"", L"GeoNames · Dibaj / Chahardeh (CC BY 4.0)", L"https://www.geonames.org/120577/");
addReading(L"road-east-ir-tagae", L"", L"GeoNames · Tuyeh Rudbar (CC BY 4.0)", L"https://www.geonames.org/112423/");
addReading(L"road-east-ir-tagae", L"", L"GeoNames · Yaneh Sar (CC BY 4.0)", L"https://www.geonames.org/111892/");
addReading(L"road-east-ir-tagae", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-shamshir", L"The Damghan plain and the Shamshir Bor pass", -330, -330, L"Reconstructed corridor",
    L"The Damghan approach turns northwest to the open valley at Cheshmeh Ali. Bivar places Alexander’s climb beyond Chahardeh at Tang-e Shamshir Bor. The route reaches the upper [[road-east-up-neka:Neka]] drainage without fixing the riverside camp.",
    L"A. D. H. Bivar, Gorgān v, Alexander and Antiochus III in the Alborz", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.111389,35.951944}, {54.2604,36.1021}, {54.2979,36.1229}, {54.343,36.168}, {54.3188,36.1854}, {54.3062,36.1854}, {54.2396,36.2396}, {54.1812,36.2396}, {54.1229,36.2687}, {54.098,36.27}, {54.084,36.28}, {54.218,36.412}, {54.224,36.427}, {54.2229,36.4604}, {54.2062,36.4854}, {54.2062,36.5063}, {54.192,36.518}, {54.1938,36.5271}, {54.2188,36.5521}, {54.217,36.563}},
    });
addReading(L"road-east-ir-shamshir", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-ir-shamshir", L"", L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47");
addReading(L"road-east-ir-shamshir", L"", L"A. F. von Stahl, Ecbatana to Hyrcania (1924), pp. 323–325", L"https://doi.org/10.2307/1781813");
addReading(L"road-east-ir-shamshir", L"", L"GeoNames · Damghan (CC BY 4.0)", L"https://www.geonames.org/138025/");
addReading(L"road-east-ir-shamshir", L"", L"GeoNames · Cheshmeh Ali district (CC BY 4.0)", L"https://www.geonames.org/5482/");
addReading(L"road-east-ir-shamshir", L"", L"GeoNames · Dibaj / Chahardeh (CC BY 4.0)", L"https://www.geonames.org/120577/");
addReading(L"road-east-ir-shamshir", L"", L"GeoNames · Tang-e Shamshir Bor (CC BY 4.0)", L"https://www.geonames.org/7329771/");
addReading(L"road-east-ir-shamshir", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tapuria", L"The western detachment towards the country of the Tapurians", -330, -330, L"Reconstructed corridor",
    L"Craterus led a separate force against the Tapurians. Von Stahl proposes the valley west from Astaneh through Fulad Mahalleh towards Parvar. The way down to the Caspian plain and the meeting place with Alexander’s column are uncertain.",
    L"A. F. von Stahl, Ecbatana to Hyrcania (1924), pp. 324, 327", L"https://doi.org/10.2307/1781813",
    {
        {{54.098,36.27}, {54.084,36.28}, {54.0271,36.2437}, {53.9354,36.2062}, {53.8563,36.1354}, {53.8062,36.1104}, {53.7812,36.0854}, {53.7563,36.0854}, {53.7229,36.0604}, {53.706,36.061}, {53.6396,36.0312}, {53.5771,35.9729}, {53.4979,35.9688}, {53.483,35.99}},
    });
addReading(L"road-east-ir-tapuria", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-ir-tapuria", L"", L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47");
addReading(L"road-east-ir-tapuria", L"", L"GeoNames · Astaneh (CC BY 4.0)", L"https://www.geonames.org/142680/");
addReading(L"road-east-ir-tapuria", L"", L"GeoNames · Fulad Mahalleh (CC BY 4.0)", L"https://www.geonames.org/134429/");
addReading(L"road-east-ir-tapuria", L"", L"GeoNames · Parvar (CC BY 4.0)", L"https://www.geonames.org/121366/");
addReading(L"road-east-ir-tapuria", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-neka-sari", L"Down the Neka valley towards Sari", -330, -330, L"Reconstructed corridor",
    L"The Neka valley offers a western exit onto the Caspian plain. Rapin places Zadracarta near Sari and takes Alexander down this valley. Bivar favours a site near [[road-east-up-neka:Gorgan]] across the northern ridge. The two readings give different destinations for the same march.",
    L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47",
    {
        {{54.217,36.563}, {54.2271,36.5854}, {54.223,36.628}, {54.0938,36.6271}, {54.044,36.639}, {54.0229,36.6396}, {54.008,36.624}, {53.9604,36.6229}, {53.9271,36.6104}, {53.9146,36.5979}, {53.793,36.602}, {53.6271,36.5979}, {53.5979,36.6021}, {53.5854,36.6146}, {53.5604,36.6146}, {53.5521,36.6229}, {53.4062,36.6313}, {53.3813,36.6396}, {53.3312,36.6437}, {53.3188,36.6521}, {53.299,36.651}, {53.2854,36.6521}, {53.2563,36.6271}, {53.2021,36.6271}, {53.1521,36.5812}, {53.0938,36.5812}, {53.0854,36.5729}, {53.0688,36.5729}, {53.06,36.563}},
    });
addReading(L"road-east-ir-neka-sari", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-ir-neka-sari", L"", L"A. D. H. Bivar, Gorgān v, Alexander and Antiochus III in the Alborz", L"https://www.iranicaonline.org/articles/gorgan-v/");
addReading(L"road-east-ir-neka-sari", L"", L"GeoNames · Asb Neyzeh (CC BY 4.0)", L"https://www.geonames.org/39477/");
addReading(L"road-east-ir-neka-sari", L"", L"GeoNames · Barkala (CC BY 4.0)", L"https://www.geonames.org/39286/");
addReading(L"road-east-ir-neka-sari", L"", L"GeoNames · Neka river (CC BY 4.0)", L"https://www.geonames.org/8044817/");
addReading(L"road-east-ir-neka-sari", L"", L"GeoNames · Neka (CC BY 4.0)", L"https://www.geonames.org/122397/");
addReading(L"road-east-ir-neka-sari", L"", L"GeoNames · Sari (CC BY 4.0)", L"https://www.geonames.org/116996/");
addReading(L"road-east-ir-neka-sari", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-kashaf-east", L"The Kashaf Rud east of the Mashhad basin", -330, -330, L"Reconstructed corridor",
    L"The valley opens southeast from the Mashhad basin. In Rapin’s reconstruction Alexander followed it after leaving Susia, placed near Tus. Arrian describes a change of direction on the way to Bactria. Neither the turn nor the camp can be fixed on this stretch.",
    L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47",
    {
        {{59.67,36.322}, {59.7458,36.3042}, {59.8375,36.2458}, {59.9208,36.2208}, {59.9375,36.2042}, {59.9875,36.2042}, {60.0375,36.1792}, {60.0875,36.1792}, {60.1208,36.1458}, {60.25,36.118}, {60.3042,36.0792}, {60.5,36.074}},
    });
addReading(L"road-east-ir-kashaf-east", L"", L"Arrian, Anabasis 3.25, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_191");
addReading(L"road-east-ir-kashaf-east", L"", L"GeoNames · Kashaf Rud (CC BY 4.0)", L"https://www.geonames.org/7094603/");
addReading(L"road-east-ir-kashaf-east", L"", L"GeoNames · Kashaf Rud, lower reach (CC BY 4.0)", L"https://www.geonames.org/7082220/");
addReading(L"road-east-ir-kashaf-east", L"", L"NOAA NCEI · ETOPO 2022, 30 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-sarakhs", L"From the Kashaf Rud to the Sarakhs and Merv oases", 0, 0, L"Reconstructed corridor",
    L"The road to Merv may have turned northeast from the Kashaf Rud towards Sarakhs. Rapin suggests this course for the merchants associated with Maes Titianus. Ptolemy gives a regional sequence. The date of this passage, the Tejen crossing and the wells between the oases are unknown.",
    L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47",
    {
        {{60.5,36.074}, {60.5042,36.1125}, {60.5292,36.1375}, {60.5375,36.1958}, {60.5708,36.2292}, {60.5708,36.2708}, {60.616,36.313}, {60.6958,36.3375}, {60.8042,36.4458}, {60.9625,36.4458}, {61.0042,36.4875}, {61.0375,36.4875}, {61.11,36.56}},
        {{61.248,36.633}, {61.2458,36.8292}, {61.3125,36.9042}, {61.3375,36.9792}, {61.3875,37.0375}, {61.3875,37.2125}, {61.405,37.23}, {61.6208,37.4125}, {61.6375,37.4125}, {61.83,37.6}, {61.9542,37.6125}, {61.9792,37.6375}, {62.0792,37.6375}, {62.1042,37.6625}, {62.178,37.667}},
    });
addReading(L"road-east-ir-sarakhs", L"", L"O. Defaux (2017), p. 182 n. 96, Ptolemy, Geography 1.12.3–9", L"https://www.edition-topoi.org/download_pdf/bsa_051_00.pdf#page=184");
addReading(L"road-east-ir-sarakhs", L"", L"A. Stein, On Ancient Tracks Past the Pamirs, Maes and his agents", L"https://himalayanclub.org/hj/4/1/on-ancient-tracks-past-the-pamirs/");
addReading(L"road-east-ir-sarakhs", L"", L"A. Lakshminarayanan (2025), p. 133, Serakhs oasis trade context", L"https://brill.com/view/journals/acss/31/1/article-p132_6.pdf#page=2");
addReading(L"road-east-ir-sarakhs", L"", L"GeoNames · Sarakhs oasis (CC BY 4.0)", L"https://www.geonames.org/1159716/");
addReading(L"road-east-ir-sarakhs", L"", L"GeoNames · Shurloq spring, geographic reference (CC BY 4.0)", L"https://www.geonames.org/1159513/");
addReading(L"road-east-ir-sarakhs", L"", L"NOAA NCEI · ETOPO 2022, 30 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-malamir", L"Ram Hormuz to the Izeh plain", 224, 500, L"Reconstructed corridor",
    L"The route climbs from the [[feature-ramhormoz:Ram Hormuz plain]] towards Izeh. Habibi traces a southern branch of the highland roads here. Its precise course is uncertain. Medieval paving and the later Lynch Road belong to separate phases of travel. The dates bracket the proposed Sasanian use within the map period.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{49.604,31.272}, {49.6104,31.3354}, {49.7604,31.4937}, {49.7979,31.5146}, {49.8146,31.5354}, {49.8229,31.6313}, {49.8104,31.6521}, {49.8062,31.7646}, {49.8479,31.7812}, {49.8687,31.8021}, {49.8687,31.8188}, {49.879,31.831}},
    });
addReading(L"road-east-ir-malamir", L"", L"Encyclopaedia Iranica, Iḏeh · medieval paving and the later Lynch Road", L"https://www.iranicaonline.org/articles/ideh/");
addReading(L"road-east-ir-malamir", L"", L"A. Khosrowzadeh et al., Iranica Antiqua 55 · later administrative contacts at Tappe Bardnakoon", L"https://poj.peeters-leuven.be/content.php?id=3289195&url=article");
addReading(L"road-east-ir-malamir", L"", L"GeoNames · Izeh, modern reference (CC BY 4.0)", L"https://www.geonames.org/130697/");
addReading(L"road-east-ir-malamir", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-karun-uplands", L"From Izeh towards the Lordegan plain", 224, 500, L"Reconstructed corridor",
    L"East of Izeh the mountain road leads towards the Lordegan plain, where the routes to Isfahan and northern Fars diverge. The location of the Karun crossing is unknown. The position of the bridge attributed to a Sasanian queen is uncertain.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{49.879,31.831}, {49.8979,31.8354}, {49.9104,31.8479}, {49.9479,31.8479}, {49.9688,31.8313}},
        {{50.4813,31.5896}, {50.5021,31.5771}, {50.5146,31.5813}, {50.5479,31.5729}, {50.5646,31.5604}, {50.6187,31.5562}, {50.6313,31.5437}, {50.6771,31.5479}, {50.7229,31.5229}, {50.7563,31.5229}, {50.7646,31.5146}, {50.83,31.514}},
    });
addReading(L"road-east-ir-karun-uplands", L"", L"Encyclopaedia Iranica, Bridges i · the disputed Qantara Khorrzad on the Izeh road", L"https://www.iranicaonline.org/articles/bridges/");
addReading(L"road-east-ir-karun-uplands", L"", L"Encyclopaedia Iranica, Iḏeh · medieval paving and the later Lynch Road", L"https://www.iranicaonline.org/articles/ideh/");
addReading(L"road-east-ir-karun-uplands", L"", L"GeoNames · Izeh, modern reference (CC BY 4.0)", L"https://www.geonames.org/130697/");
addReading(L"road-east-ir-karun-uplands", L"", L"GeoNames · Lordegan, modern reference (CC BY 4.0)", L"https://www.geonames.org/125609/");
addReading(L"road-east-ir-karun-uplands", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-ardal-farsan", L"The northern route by Ardal to the Farsan plain", 224, 500, L"Reconstructed corridor",
    L"North of Lordegan the route approaches Ardal and the Farsan plain. Habibi associates some stretches of the later Atabaki road with nearby Sasanian settlements. The crossing in the high valleys south of Ardal remains uncertain.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{50.83,31.514}, {50.8771,31.5437}, {50.8813,31.5646}, {50.8354,31.6354}, {50.8188,31.6479}},
        {{50.7062,31.7937}, {50.6063,31.8854}, {50.6021,31.9396}, {50.6104,31.9479}, {50.6271,31.9479}, {50.661,31.998}, {50.6479,32.0146}, {50.6479,32.0354}, {50.6688,32.0688}, {50.6396,32.0979}, {50.6396,32.1729}, {50.562,32.255}},
    });
addReading(L"road-east-ir-ardal-farsan", L"", L"A. Khosrowzadeh and H. Habibi, Interregional developments in the Zayandeh-rud Lower Basin, pp. 127–138", L"https://www.jstor.org/stable/jj.23769327.16");
addReading(L"road-east-ir-ardal-farsan", L"", L"Encyclopaedia Iranica, Iḏeh · medieval paving and the later Lynch Road", L"https://www.iranicaonline.org/articles/ideh/");
addReading(L"road-east-ir-ardal-farsan", L"", L"GeoNames · Lordegan, modern reference (CC BY 4.0)", L"https://www.geonames.org/125609/");
addReading(L"road-east-ir-ardal-farsan", L"", L"GeoNames · Ardal, modern reference (CC BY 4.0)", L"https://www.geonames.org/143070/");
addReading(L"road-east-ir-ardal-farsan", L"", L"GeoNames · Farsan, modern reference (CC BY 4.0)", L"https://www.geonames.org/134762/");
addReading(L"road-east-ir-ardal-farsan", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-chaharmahal", L"Farsan and the high plains on the approach to Isfahan", 224, 500, L"Reconstructed corridor",
    L"From Farsan the corridor leads east through the high plains near Shahrekord towards the Isfahan basin. The survey links settlements with this route. The sketch stops before the uncertain river crossing. Later sealings attest regional contacts.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{50.562,32.255}, {50.6063,32.2563}, {50.6313,32.2896}, {50.6646,32.2896}, {50.6771,32.3021}, {50.7229,32.3062}, {50.7396,32.3188}, {50.7604,32.3188}, {50.7729,32.3271}, {50.85,32.326}, {50.8813,32.3396}, {50.9438,32.4021}, {51.1646,32.4062}, {51.2229,32.4188}},
    });
addReading(L"road-east-ir-chaharmahal", L"", L"A. Khosrowzadeh and H. Habibi, Interregional developments in the Zayandeh-rud Lower Basin, pp. 127–138", L"https://www.jstor.org/stable/jj.23769327.16");
addReading(L"road-east-ir-chaharmahal", L"", L"A. Khosrowzadeh et al., Iranica Antiqua 55 · later administrative contacts at Tappe Bardnakoon", L"https://poj.peeters-leuven.be/content.php?id=3289195&url=article");
addReading(L"road-east-ir-chaharmahal", L"", L"GeoNames · Farsan, modern reference (CC BY 4.0)", L"https://www.geonames.org/134762/");
addReading(L"road-east-ir-chaharmahal", L"", L"GeoNames · Shahrekord, modern reference (CC BY 4.0)", L"https://www.geonames.org/115770/");
addReading(L"road-east-ir-chaharmahal", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-borujen", L"Lordegan to the Shahreza plain by Borujen", 224, 500, L"Reconstructed corridor",
    L"The eastern branch from Lordegan climbs to the Borujen uplands and enters the Shahreza plain south of Isfahan. The reconstruction follows the districts named in the study. The Sasanian date reflects the proposed use of this route. Individual passes remain uncertain.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{50.83,31.514}, {50.8813,31.5437}, {50.9146,31.5437}, {50.9354,31.5312}, {51.0312,31.5312}, {51.0479,31.5479}, {51.1521,31.5562}, {51.1729,31.5771}, {51.1812,31.5729}, {51.1938,31.6062}, {51.1938,31.6604}, {51.2146,31.6854}, {51.2437,31.7021}, {51.2437,31.7937}, {51.2563,31.8104}, {51.2479,31.8271}, {51.2604,31.8396}, {51.2563,31.9021}, {51.2896,31.9354}, {51.292,31.972}, {51.4271,31.9604}, {51.4688,31.9312}, {51.7729,31.9354}, {51.7812,31.9438}, {51.7979,31.9438}, {51.864,32.009}},
    });
addReading(L"road-east-ir-borujen", L"", L"GeoNames · Lordegan, modern reference (CC BY 4.0)", L"https://www.geonames.org/125609/");
addReading(L"road-east-ir-borujen", L"", L"GeoNames · Borujen, modern reference (CC BY 4.0)", L"https://www.geonames.org/140046/");
addReading(L"road-east-ir-borujen", L"", L"GeoNames · Shahreza, modern reference (CC BY 4.0)", L"https://www.geonames.org/418533/");
addReading(L"road-east-ir-borujen", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-izadkhast", L"Shahreza to northern Fars by Izadkhast", 224, 500, L"Reconstructed corridor",
    L"From Shahreza the upland route turns southeast by Izadkhast towards the Abadeh plain. The towns locate the corridor in modern terms. Written itineraries naming the intermediate stages are medieval. The Sasanian use of this branch remains a proposal.",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{51.864,32.009}, {51.8813,31.9271}, {52.0646,31.7396}, {52.0646,31.7063}, {52.1063,31.6479}, {52.1063,31.6062}, {52.1229,31.5896}, {52.125,31.516}, {52.1479,31.5021}, {52.2812,31.4937}, {52.3479,31.4646}, {52.649,31.163}},
    });
addReading(L"road-east-ir-izadkhast", L"", L"V. V. Barthold, An Historical Geography of Iran, ch. X · the later itinerary by Qumish and Yazdikhwast", L"https://www.degruyterbrill.com/document/doi/10.1515/9781400853229.169/html");
addReading(L"road-east-ir-izadkhast", L"", L"GeoNames · Shahreza, modern reference (CC BY 4.0)", L"https://www.geonames.org/418533/");
addReading(L"road-east-ir-izadkhast", L"", L"GeoNames · Izadkhast, modern reference (CC BY 4.0)", L"https://www.geonames.org/130702/");
addReading(L"road-east-ir-izadkhast", L"", L"GeoNames · Abadeh, modern reference (CC BY 4.0)", L"https://www.geonames.org/145449/");
addReading(L"road-east-ir-izadkhast", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-kabas", L"Pasargadae and the proposed district of Kabaš", -500, -498, L"Reconstructed corridor",
    L"The ration journal NN 2261 places journeys between [[settlement-pleiades-922695:Persepolis]] and Media in the district of Kabaš. Henkelman looks for it near or north of Abadeh. Dehbid is a reference on the later road. The gap leaves the mountain crossing north of [[settlement-pleiades-922693:Pasargadae]] unresolved. The dates refer to the journal. The link to Pasargadae is a reconstruction.",
    L"W. F. M. Henkelman, From Gabae to Taoce, pp. 309–311 · NN 2261, lines 4–34", L"https://research.vu.nl/ws/portalfiles/portal/2523527/Henkelman.Gabae-Taoce.pdf#page=11",
    {
        {{53.1727335,30.1914385}, {53.1896,30.2729}, {53.1896,30.3313}},
        {{53.2,30.617}, {53.1646,30.6562}, {53.1604,30.6979}, {53.0688,30.7979}, {53.0354,30.8188}, {53.0187,30.8188}, {52.9438,30.8854}, {52.9271,30.8854}, {52.649,31.163}},
    });
addReading(L"road-east-ir-kabas", L"", L"E. Matin, Connectivity Network of Southern Fars, fig. 7.1 and n. 3 · Izadkhast and Abadeh", L"https://www.editricesapienza.it/sites/default/files/6420_9788893773881_Eranshahr_eBook.pdf#page=152");
addReading(L"road-east-ir-kabas", L"", L"Encyclopaedia Iranica, Dehbid · position on the later road", L"https://www.iranicaonline.org/articles/dehbid/");
addReading(L"road-east-ir-kabas", L"", L"GeoNames · Abadeh, modern reference (CC BY 4.0)", L"https://www.geonames.org/145449/");
addReading(L"road-east-ir-kabas", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-dasht-avenues", L"Dasht Qal‘eh · intersecting rows of brick pillars", 0, 0, L"Reconstructed corridor",
    L"Rows of pillars near the citadel may have lined two intersecting streets. The western end narrows from three rows to two. Trench S confirmed a brick pillar. The lines follow the axes of the rows within the survey area. The streets could be later than 500 CE.",
    L"R. Ainslie, Gorgan Wall 2008, Dasht Qualeh, magnetometer plan, PDF p. 21", L"https://archaeologydataservice.ac.uk/archiveDS/archiveDownload?t=arch-959-1/dissemination/pdf/2008/Gorgan_Wall_2008.pdf#page=21",
    {
        {{55.250162,37.176937}, {55.250302,37.176992}, {55.250382,37.177034}, {55.250512,37.177084}, {55.250666,37.177132}, {55.250801,37.177178}, {55.25094,37.177229}, {55.251101,37.177283}, {55.251291,37.177344}, {55.251491,37.177413}, {55.251648,37.177466}},
        {{55.250806,37.177477}, {55.250857,37.17738}, {55.250904,37.177296}, {55.25094,37.177229}, {55.250981,37.177144}, {55.251035,37.177048}, {55.251088,37.176951}, {55.251139,37.176849}, {55.251176,37.176771}},
    });
addReading(L"road-east-ir-dasht-avenues", L"", L"E. W. Sauer et al., Persia’s Imperial Power (2013), §§13.1–3, 13.7, fig. 13:2 (UTM corners) and table 13:2", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-dasht-avenues", L"", L"Ainslie et al. · Archaeology Data Service, 2008 season, Geophysical survey", L"https://doi.org/10.5284/1000163");
addReading(L"road-east-ir-dasht-avenues", L"", L"Gorgan Plain · radiocarbon dates from Dasht Qal‘eh, table 1", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/290956964/Evolution_of_the_Sasanian_defences_of_the_Gorgan_Plain.pdf#page=6");
group(L"ir-gorgan-lane", L"Gorgan Wall · transverse lane in Fort 4", 0, 0, L"Road evidence",
    L"A shallow hollow crosses the [[road-east-ir-gorgan-axis:main street]] at right angles between the barracks. The survey team traces the lane to the occupation of the fort, though it may have been added after construction. Neither end has a known gate. Only the central stretch is shown.",
    L"Omrani Rekavandi et al., Iran 46 (2008), p. 164, fig. 12, Fort 4, 2007 survey", L"https://www.pure.ed.ac.uk/ws/files/11872987/Sasanian_walls_hinterland_fortresses_and_abandoned_ancient_irrigated_landscapes.pdf#page=16",
    {
        {{55.419653,37.451707}, {55.419861,37.451842}, {55.42015,37.452027}, {55.420405,37.452192}, {55.420626,37.452338}},
    });
addReading(L"road-east-ir-gorgan-lane", L"", L"Sauer et al., Persia’s Imperial Power (2013), ch. 6, pp. 184–186, pl. 6:3, Narrow Lane", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gorgan-lane", L"", L"Nokandeh et al. (2006), Fort 4, figs. 21–22", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=23");
group(L"ir-kharabeh-causeways", L"Qal‘eh Kharabeh · raised crossings inside the camp", 0, 0, L"Reconstructed corridor",
    L"Two raised banks cross in the centre of the camp. Trench R exposed a canal on the east–west bank and a possible path beside it. Both banks may have provided dry routes between the tent rows. The lines mark the bank axes. The exact paths and the dates of their use remain uncertain.",
    L"Omrani Rekavandi et al., Iran 46 (2008), p. 160, fig. 10, Qaleh Kharabeh magnetometer survey", L"https://www.pure.ed.ac.uk/ws/files/11872987/Sasanian_walls_hinterland_fortresses_and_abandoned_ancient_irrigated_landscapes.pdf#page=12",
    {
        {{54.426423,37.104098}, {54.426318,37.103608}, {54.426202,37.103078}, {54.426051,37.102406}, {54.425936,37.101888}, {54.425704,37.100828}},
        {{54.424588,37.103349}, {54.425328,37.103227}, {54.426202,37.103078}, {54.427952,37.102804}, {54.428679,37.102694}, {54.429309,37.102613}},
    });
addReading(L"road-east-ir-kharabeh-causeways", L"", L"R. Ainslie, Gorgan Wall 2008, geophysical survey, PDF p. 17", L"https://archaeologydataservice.ac.uk/archiveDS/archiveDownload?t=arch-959-1/dissemination/pdf/2008/Gorgan_Wall_2008.pdf#page=17");
addReading(L"road-east-ir-kharabeh-causeways", L"", L"Sauer et al., Persia’s Imperial Power (2013), ch. 12, pp. 314–315 and 330–334, fig. 12:11, pegs A–H and Trench R", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-kharabeh-causeways", L"", L"Sauer et al., Qal‘eh Kharabeh in Northern Iran, §§2–3, pp. 6–7, raised canals and traffic", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/298409487/SauerEtal2022TMQal_ehKharabeh.pdf#page=8");
addReading(L"road-east-ir-kharabeh-causeways", L"", L"Ainslie et al. · Archaeology Data Service, 2008 season, Geophysical survey", L"https://doi.org/10.5284/1000163");
group(L"ir-ray-gachin", L"From Ray around the hills southwest of Varamin", 0, 0, L"Reconstructed corridor",
    L"Shokoohy proposes a route from Ray past the area of Tepe Mil and Chal Tarkhan, around the eastern hills to Dayr-e Gachin. He found the fortified inn but no clear roadbed. One tradition dates the inn to Ardashir I. A rival tradition places it under Khusrow I, after 500.",
    L"M. Shokoohy, Studies in the Early Mediaeval Architecture of Iran and Afghanistan (1978), pp. 11–12, figs. 3–4 · field survey and route hypothesis", L"https://era.ed.ac.uk/server/api/core/bitstreams/1c4a2c39-ade6-4ae4-9f43-84af0bb6848c/content#page=27",
    {
        {{51.44,35.59}, {51.4521,35.5771}, {51.4646,35.5312}, {51.49,35.504}, {51.5812,35.4062}, {51.5812,35.3271}, {51.5854,35.3021}, {51.6,35.28}, {51.6021,35.2604}, {51.5104,35.1688}, {51.51,35.159}, {51.4521,35.1021}, {51.420136,35.058353}},
    });
addReading(L"road-east-ir-ray-gachin", L"", L"M. Shokoohy, Encyclopaedia Iranica, Dayr-e Gačīn, paragraphs 1–4 · alternative dates and architectural evidence", L"https://www.iranicaonline.org/articles/dayr-e-gacin/");
addReading(L"road-east-ir-ray-gachin", L"", L"UNESCO, The Persian Caravanserai, component 1668-001 · Deyr-e Gachin", L"https://whc.unesco.org/en/list/1668/maps/");
addReading(L"road-east-ir-ray-gachin", L"", L"Encyclopaedia Iranica, Ray i. Archaeology, fig. 3 · relative positions of the sites", L"https://www.iranicaonline.org/articles/ray-i-archeo/");
addReading(L"road-east-ir-ray-gachin", L"", L"GeoNames · Chal Tarkhan, modern reference (CC BY 4.0)", L"https://www.geonames.org/406438/");
addReading(L"road-east-ir-ray-gachin", L"", L"GeoNames · Varamin, modern reference (CC BY 4.0)", L"https://www.geonames.org/112214/");
addReading(L"road-east-ir-ray-gachin", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-gachin-qom", L"The desert approaches between Dayr-e Gachin and Qom", 0, 0, L"Reconstructed corridor",
    L"The fortified inn and its rainwater cisterns mark the desert route to Qom. The early Sasanian date is disputed. Kāj appears in a later itinerary and serves only to orient the southern approach. The crossing of the low salt basin remains uncertain. The gap marks a low-lying area of uncertain passage.",
    L"M. Shokoohy, Encyclopaedia Iranica, Dayr-e Gačīn, paragraphs 1–4 · alternative dates and architectural evidence", L"https://www.iranicaonline.org/articles/dayr-e-gacin/",
    {
        {{51.420136,35.058353}, {51.4021,35.0562}, {51.3646,35.0187}},
        {{51.2354,34.8896}, {51.1604,34.8146}, {51.14169,34.81178}, {51.0521,34.7354}, {51.0187,34.7354}, {51.0021,34.7188}, {50.9771,34.7188}, {50.9438,34.7062}, {50.8764,34.6401}},
    });
addReading(L"road-east-ir-gachin-qom", L"", L"M. Shokoohy, Studies in the Early Mediaeval Architecture of Iran and Afghanistan (1978), pp. 3–5, figs. 2–4 · later stages and desert drainage", L"https://era.ed.ac.uk/server/api/core/bitstreams/1c4a2c39-ade6-4ae4-9f43-84af0bb6848c/content#page=19");
addReading(L"road-east-ir-gachin-qom", L"", L"UNESCO, The Persian Caravanserai, component 1668-001 · Deyr-e Gachin", L"https://whc.unesco.org/en/list/1668/maps/");
addReading(L"road-east-ir-gachin-qom", L"", L"GeoNames · Kāj, modern reference (CC BY 4.0)", L"https://www.geonames.org/129617/");
addReading(L"road-east-ir-gachin-qom", L"", L"GeoNames · Qom, modern reference (CC BY 4.0)", L"https://www.geonames.org/119208/");
addReading(L"road-east-ir-gachin-qom", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-qom-kashan", L"Qom and the edge of the Kashan oasis", 0, 0, L"Reconstructed corridor",
    L"The southern corridor on Majidzadeh’s map skirts the salt basin between Qom and Kashan. Tepe Sialk lies southwest of modern Kashan in the same oasis. The distribution of settlements suggests a broad passage but cannot date a particular track or prove uninterrupted use.",
    L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309",
    {
        {{50.8764,34.6401}, {50.9854,34.5312}, {50.9937,34.4979}, {51.0438,34.4396}, {51.0521,34.4188}, {51.0896,34.3813}, {51.0896,34.3687}, {51.1063,34.3521}, {51.1104,34.3312}, {51.1354,34.2979}, {51.4429,33.9877}},
    });
addReading(L"road-east-ir-qom-kashan", L"", L"A. Drechsler, Encyclopaedia Iranica, Qom i, Pre-Islamic period · the disputed roadside station", L"https://www.iranicaonline.org/articles/qom/");
addReading(L"road-east-ir-qom-kashan", L"", L"Encyclopaedia Iranica, Kashan iii · the oasis and pre-Islamic remains", L"https://www.iranicaonline.org/articles/kashan-iii-history/");
addReading(L"road-east-ir-qom-kashan", L"", L"GeoNames · Kashan, modern reference (CC BY 4.0)", L"https://www.geonames.org/128476/");
addReading(L"road-east-ir-qom-kashan", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-qom-khorheh", L"From Qom towards the Parthian estate at Khorheh", 101, 224, L"Reconstructed corridor",
    L"Ceramics and architecture place the estate at Khorheh in the second or third century CE. Rahbar associates it with the route from Ray towards Isfahan. The approach by Qom and the turn near modern Do Dehak are inferred. The dates reflect the estate’s Parthian phase.",
    L"A. Mousavi, Encyclopaedia Iranica, Khorheh, opening paragraph and final discussion of the excavations · Rahbar’s proposed axis", L"https://www.iranicaonline.org/articles/khorheh/",
    {
        {{50.8764,34.6401}, {50.6521,34.4104}, {50.6521,34.3937}, {50.5688,34.3104}, {50.57241,34.13972}, {50.5521,34.1313}, {50.4865784,34.0642382}},
    });
addReading(L"road-east-ir-qom-khorheh", L"", L"A. Drechsler, Encyclopaedia Iranica, Qom i, Pre-Islamic period · the disputed roadside station", L"https://www.iranicaonline.org/articles/qom/");
addReading(L"road-east-ir-qom-khorheh", L"", L"National Hellenic Research Foundation, Irano-Hellenica · Ḵurha, coordinates", L"https://iranohellenica.eie.gr/content/catalogue/kurha");
addReading(L"road-east-ir-qom-khorheh", L"", L"GeoNames · Do Dehak, modern reference (CC BY 4.0)", L"https://www.geonames.org/136025/");
addReading(L"road-east-ir-qom-khorheh", L"", L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309");
addReading(L"road-east-ir-qom-khorheh", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-delijan", L"The Delijan uplands on the way to Isfahan", 101, 224, L"Reconstructed corridor",
    L"The route south from the vicinity of Khorheh enters the Isfahan basin from the north. Delijan and Meymeh serve as geographical guides. The late Parthian date comes from the estate. The local junction and passes remain uncertain.",
    L"A. Mousavi, Encyclopaedia Iranica, Khorheh, opening paragraph and final discussion of the excavations · Rahbar’s proposed axis", L"https://www.iranicaonline.org/articles/khorheh/",
    {
        {{50.57241,34.13972}, {50.6396,34.0729}, {50.6396,34.0521}, {50.6771,34.0146}, {50.6771,33.9979}, {50.68629,33.98805}, {50.8146,33.8479}, {50.8188,33.8271}, {50.8563,33.7771}, {51.17336,33.44673}, {51.4604,33.1479}, {51.4604,33.0979}, {51.4771,33.0688}, {51.4771,32.9604}, {51.5354,32.8854}, {51.5354,32.8438}, {51.5646,32.8146}, {51.5771,32.7479}, {51.669,32.656}},
    });
addReading(L"road-east-ir-delijan", L"", L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309");
addReading(L"road-east-ir-delijan", L"", L"GeoNames · Do Dehak, modern reference (CC BY 4.0)", L"https://www.geonames.org/136025/");
addReading(L"road-east-ir-delijan", L"", L"GeoNames · Delijan, modern reference (CC BY 4.0)", L"https://www.geonames.org/136399/");
addReading(L"road-east-ir-delijan", L"", L"GeoNames · Meymeh, modern reference (CC BY 4.0)", L"https://www.geonames.org/124141/");
addReading(L"road-east-ir-delijan", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-median-north", L"The northern approach from Ecbatana to the Qazvin plain", -550, -330, L"Reconstructed corridor",
    L"Henkelman and Jacobs map an Achaemenid road through the Qazvin plain on the way to Rhagae. This route diverges from the alternative through Saveh. The mountain gap marks the uncertain crossing. The dates indicate a period attribution.",
    L"P. Pınarcık, Darius’ Sagartia and Sargon’s Zikirtu (2025), p. 1020 nn. 31, 34 · competing routes through Media", L"https://dergipark.org.tr/tr/download/article-file/4826366#page=10",
    {
        {{48.52,34.8}, {48.5604,34.8021}, {48.5771,34.8188}, {48.6354,34.8188}, {48.6771,34.8604}, {48.7021,34.8687}, {48.7479,34.9146}, {48.7646,34.9146}, {48.7854,34.9354}, {48.7979,34.9354}, {49.2146,35.3521}, {49.2437,35.3563}, {49.2563,35.3687}, {49.3021,35.3687}},
        {{49.7062,35.6271}, {49.7812,35.6896}, {49.8062,35.6896}, {49.8188,35.7021}, {49.8354,35.7021}, {49.9475,35.8164}},
    });
addReading(L"road-east-ir-median-north", L"", L"W. F. M. Henkelman and B. Jacobs, Roads and Communication (2021), p. 721, fig. 53.1", L"https://doi.org/10.1002/9781119071860.ch53");
addReading(L"road-east-ir-median-north", L"", L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309");
addReading(L"road-east-ir-median-north", L"", L"Wikidata Q5881781 · Tepe Ghabristan, geographical reference", L"https://www.wikidata.org/wiki/Q5881781");
addReading(L"road-east-ir-median-north", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-qazvin-ray", L"Southern Qazvin plain to Rhagae", -550, -330, L"Reconstructed corridor",
    L"The proposed northern road runs east along the southern Alborz piedmont. Majidzadeh locates traces of a route near Tepe Ghabristan. The mound is a landmark. The attribution to the Achaemenid period rests on the wider reconstruction of the royal road.",
    L"P. Pınarcık, Darius’ Sagartia and Sargon’s Zikirtu (2025), p. 1020 nn. 31, 34 · competing routes through Media", L"https://dergipark.org.tr/tr/download/article-file/4826366#page=10",
    {
        {{49.9475,35.8164}, {49.9896,35.8146}, {50.0562,35.7563}, {50.2729,35.7563}, {50.2896,35.7396}, {50.7479,35.7396}, {50.7896,35.6979}, {50.8062,35.6979}, {50.8229,35.6812}, {50.9021,35.6771}, {50.9229,35.6688}, {50.9729,35.6271}, {51.1688,35.6271}, {51.1938,35.6021}, {51.4188,35.6021}, {51.44,35.59}},
    });
addReading(L"road-east-ir-qazvin-ray", L"", L"W. F. M. Henkelman and B. Jacobs, Roads and Communication (2021), p. 721, fig. 53.1", L"https://doi.org/10.1002/9781119071860.ch53");
addReading(L"road-east-ir-qazvin-ray", L"", L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309");
addReading(L"road-east-ir-qazvin-ray", L"", L"Wikidata Q5881781 · Tepe Ghabristan, geographical reference", L"https://www.wikidata.org/wiki/Q5881781");
addReading(L"road-east-ir-qazvin-ray", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-abhar-zanjan", L"From the Qazvin plain towards Zanjan", 0, 0, L"Reconstructed corridor",
    L"West of the Qazvin plain, the route towards Azerbaijan follows the uplands around the Abhar Rud. Abhar and Zanjan orient the sketch. Their use as named stages comes from later accounts. The date of the earlier passage remains open.",
    L"Y. Majidzadeh, Lapis lazuli and the Great Khorasan Road, Paléorient 8.1 (1982), pp. 59–60, fig. 2 and n. 1", L"https://www.persee.fr/doc/paleo_0153-9345_1982_num_8_1_4309",
    {
        {{49.9475,35.8164}, {49.8396,35.8146}, {49.7146,35.9229}, {49.6938,35.9229}, {49.6812,35.9354}, {49.6187,35.9354}, {49.5854,35.9688}, {49.5229,35.9729}, {49.5021,35.9813}, {49.4896,35.9937}, {49.4688,35.9979}, {49.4312,36.0354}, {49.3312,36.0729}, {49.2521,36.1354}, {49.213,36.1454}, {49.0063,36.3521}, {48.9688,36.3604}, {48.9229,36.4021}, {48.8979,36.4104}, {48.8813,36.4271}, {48.8396,36.4354}, {48.7146,36.5604}, {48.6771,36.5771}, {48.6229,36.6187}, {48.5187,36.6479}, {48.5021,36.6646}, {48.4795,36.67}},
    });
addReading(L"road-east-ir-abhar-zanjan", L"", L"A. T. Olmstead, History of the Persian Empire, Iranian Origins · western road from Raga", L"https://oi.uchicago.edu/sites/oi.uchicago.edu/files/uploads/shared/docs/history_persian_empire.pdf#page=62");
addReading(L"road-east-ir-abhar-zanjan", L"", L"Encyclopaedia Iranica, Abhar · later stages and water supply", L"https://www.iranicaonline.org/articles/abhar-a-small-town-in-the-qazvin-district/");
addReading(L"road-east-ir-abhar-zanjan", L"", L"GeoNames · Abhar, modern reference (CC BY 4.0)", L"https://www.geonames.org/145034/");
addReading(L"road-east-ir-abhar-zanjan", L"", L"GeoNames · Zanjan, modern reference (CC BY 4.0)", L"https://www.geonames.org/111453/");
addReading(L"road-east-ir-abhar-zanjan", L"", L"Wikidata Q5881781 · Tepe Ghabristan, geographical reference", L"https://www.wikidata.org/wiki/Q5881781");
addReading(L"road-east-ir-abhar-zanjan", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-gamarga", L"East from the Isfahan plain towards Na’in", -317, -317, L"Reconstructed corridor",
    L"After the battle of Paraetacene, Antigonus withdrew into Media. Bosworth proposes a march east from Isfahan to winter quarters near Na’in. The later road through Kuhpaya helps locate the corridor. The identification of Gamarga remains uncertain.",
    L"A. B. Bosworth, The Legacy of Alexander (2002), ch. 4, pp. 141–142 · the proposed eastern winter quarters", L"https://academic.oup.com/book/7670",
    {
        {{51.669,32.656}, {51.8479,32.6562}, {51.8687,32.6771}, {51.9104,32.6771}, {51.9229,32.6854}, {52.1243,32.6907}, {52.1354,32.7021}, {52.2146,32.7062}, {52.2229,32.7146}, {52.44051,32.71383}, {52.5146,32.7146}, {52.5396,32.7354}, {52.68353,32.73394}, {52.7271,32.7771}, {52.7271,32.7896}, {52.7646,32.8188}, {52.8146,32.8188}, {52.8521,32.8438}, {53.0271,32.8438}, {53.0438,32.8604}, {53.08693,32.86004}},
    });
addReading(L"road-east-ir-gamarga", L"", L"Diodorus Siculus 19.32.2, 37.1 and n. 75 · Gamarga and Gadamala", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Diodorus_Siculus/19B%2A.html#32");
addReading(L"road-east-ir-gamarga", L"", L"Encyclopaedia Iranica, Kuhpāya i · the intervening ranges and later road", L"https://www.iranicaonline.org/articles/kuhpaya-i/");
addReading(L"road-east-ir-gamarga", L"", L"GeoNames · Nāʾīn, modern reference (CC BY 4.0)", L"https://www.geonames.org/122869/");
addReading(L"road-east-ir-gamarga", L"", L"GeoNames · Sagzi, modern reference (CC BY 4.0)", L"https://www.geonames.org/418513/");
addReading(L"road-east-ir-gamarga", L"", L"GeoNames · Kuhpaya, modern reference (CC BY 4.0)", L"https://www.geonames.org/418681/");
addReading(L"road-east-ir-gamarga", L"", L"GeoNames · Tudeshk, modern reference (CC BY 4.0)", L"https://www.geonames.org/112535/");
addReading(L"road-east-ir-gamarga", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-gabiene-desert", L"The winter march towards Gabiene across the salt plain", -317, -316, L"Reconstructed corridor",
    L"Antigonus chose a waterless shortcut to surprise Eumenes. Bosworth places it above the Gavkhuni marsh, heading towards the road north of Shahreza. The gap leaves the lower Zayandeh Rud crossing open. The positions of the camps are unknown.",
    L"A. B. Bosworth, The Legacy of Alexander (2002), ch. 4, pp. 143–146 · the salt plain and the approach to Gabiene", L"https://academic.oup.com/book/7670",
    {
        {{53.08693,32.86004}, {52.9062,32.6729}, {52.8937,32.6646}, {52.8604,32.6646}, {52.8479,32.6521}, {52.8271,32.6479}, {52.692,32.532}, {52.6938,32.5104}, {52.6479,32.4646}},
        {{52.4937,32.3729}, {52.4688,32.3479}, {52.4396,32.3479}, {52.3521,32.2687}, {52.2271,32.2687}, {52.1812,32.2313}, {52.0979,32.2146}, {52.0562,32.2146}, {52.0312,32.2021}, {51.98,32.2}},
    });
addReading(L"road-east-ir-gabiene-desert", L"", L"Diodorus Siculus 19.37–39 and nn. 75–78 · the winter of 317/316 BCE", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Diodorus_Siculus/19B%2A.html#37");
addReading(L"road-east-ir-gabiene-desert", L"", L"GeoNames · Nāʾīn, modern reference (CC BY 4.0)", L"https://www.geonames.org/122869/");
addReading(L"road-east-ir-gabiene-desert", L"", L"GeoNames · Varzaneh, modern reference (CC BY 4.0)", L"https://www.geonames.org/112125/");
addReading(L"road-east-ir-gabiene-desert", L"", L"GeoNames · Shahreza, modern reference (CC BY 4.0)", L"https://www.geonames.org/418533/");
addReading(L"road-east-ir-gabiene-desert", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-gangush-south", L"Gangūsh Tappeh 1 · tracks cut by the Gorgan Wall", 0, 0, L"Road evidence",
    L"South of the mound, three hollow ways head towards the bend in the later Gorgan Wall. A diagonal track meets the western branch. The wall ditch cuts the tracks. Pottery at the settlements suggests use in the later Iron Age or Parthian period, possibly into early Sasanian times.",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.47648,37.50496}, {55.47641,37.50423}, {55.47612,37.5023}, {55.47606,37.50131}, {55.47634,37.49972}, {55.47595,37.49852}, {55.47522,37.49745}, {55.47486,37.49486}, {55.47523,37.49308}},
        {{55.47409,37.50413}, {55.475,37.50428}, {55.47641,37.50423}, {55.47849,37.50426}},
        {{55.47409,37.50413}, {55.4732,37.5026}, {55.47257,37.50093}, {55.4712,37.49859}, {55.47049,37.4968}, {55.46897,37.49379}, {55.46975,37.49248}, {55.47118,37.4917}, {55.47202,37.49125}},
        {{55.47814,37.50505}, {55.47849,37.50426}, {55.47935,37.50301}, {55.48013,37.50156}, {55.481,37.49972}, {55.4817,37.49774}},
    });
addReading(L"road-east-ir-gangush-south", L"", L"K. Hopper, Connectivity on a Sasanian Frontier (2017), Local pathways of movement and regional connectivity, fig. 6", L"https://www.academia.edu/161242991/6_Connectivity_on_a_Sasanian_frontier_Route_Systems_in_the_Gorgan_Plain_of_North_East_Iran");
addReading(L"road-east-ir-gangush-south", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-ir-gangush-south", L"", L"Wilkinson et al. (2013), The Landscapes of the Gorgan Wall, §3.15, GWS-25–27, pp. 105–107", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gangush-south", L"", L"Omrani Rekavandi et al., 2006 survey, p. 104, fig. 12, plan of the wall bend", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=12");
group(L"ir-gangush-west", L"Gangūsh Tappeh · paths between the western mounds", 0, 0, L"Road evidence",
    L"One track runs between the edges of the second and third settlements. An eastern fork approaches the hollow ways south of the first mound. The tracks suggest local movement between fields or settlements. The ceramic evidence comes from the mounds and does not date the junctions.",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.45141,37.5106}, {55.45077,37.5094}, {55.44998,37.5076}, {55.44904,37.50467}, {55.4489,37.50308}, {55.44886,37.50142}, {55.44838,37.50035}, {55.44832,37.49896}, {55.44718,37.49788}, {55.44587,37.49674}},
        {{55.44748,37.4955}, {55.4501,37.49726}, {55.45133,37.49834}, {55.45231,37.49941}, {55.45485,37.50123}, {55.4564,37.50264}, {55.45827,37.50452}, {55.45991,37.5058}},
        {{55.45991,37.5058}, {55.4617,37.50397}, {55.46246,37.50292}, {55.46401,37.50082}, {55.46675,37.49662}, {55.46804,37.49484}, {55.46897,37.49379}},
        {{55.45991,37.5058}, {55.45986,37.50806}, {55.45974,37.51024}, {55.45951,37.51296}, {55.45915,37.51434}, {55.45905,37.51527}, {55.45928,37.51607}, {55.45908,37.51812}, {55.45912,37.51978}, {55.45992,37.52144}},
    });
addReading(L"road-east-ir-gangush-west", L"", L"K. Hopper, Connectivity on a Sasanian Frontier (2017), Local pathways of movement and regional connectivity, fig. 6", L"https://www.academia.edu/161242991/6_Connectivity_on_a_Sasanian_frontier_Route_Systems_in_the_Gorgan_Plain_of_North_East_Iran");
addReading(L"road-east-ir-gangush-west", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-ir-gangush-west", L"", L"Wilkinson et al. (2013), The Landscapes of the Gorgan Wall, §3.15, GWS-25–27, pp. 105–107", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gangush-west", L"", L"Omrani Rekavandi et al., 2006 survey, p. 104, fig. 12, plan of the wall bend", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=12");
group(L"ir-gangush-east", L"Gangūsh Tappeh 1 · northern and eastern approaches", 0, 0, L"Road evidence",
    L"A long hollow curves north from the enclosure. Two shorter pairs of tracks fan out eastward. Their traces end in open country. Their destinations and precise dates are unknown.",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.47552,37.51137}, {55.47466,37.51289}, {55.47462,37.51454}, {55.47411,37.51513}, {55.47432,37.51706}, {55.47486,37.51932}, {55.4765,37.52464}, {55.47656,37.52968}, {55.47775,37.53254}, {55.47911,37.53548}, {55.4804,37.53755}, {55.48028,37.53927}, {55.48009,37.54039}},
        {{55.47793,37.5116}, {55.4785,37.51208}, {55.4794,37.51308}, {55.48102,37.51482}, {55.48176,37.51543}, {55.48242,37.51577}},
        {{55.4785,37.51208}, {55.47999,37.51236}, {55.48264,37.51319}, {55.48529,37.51382}},
        {{55.48095,37.51025}, {55.48335,37.51094}, {55.48542,37.5115}, {55.48757,37.51186}, {55.48931,37.51248}},
        {{55.48095,37.51025}, {55.4822,37.50987}, {55.48355,37.50942}, {55.48464,37.50851}},
    });
addReading(L"road-east-ir-gangush-east", L"", L"K. Hopper, Connectivity on a Sasanian Frontier (2017), Local pathways of movement and regional connectivity, fig. 6", L"https://www.academia.edu/161242991/6_Connectivity_on_a_Sasanian_frontier_Route_Systems_in_the_Gorgan_Plain_of_North_East_Iran");
addReading(L"road-east-ir-gangush-east", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-ir-gangush-east", L"", L"Wilkinson et al. (2013), The Landscapes of the Gorgan Wall, §3.15, GWS-25–27, pp. 105–107", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gangush-east", L"", L"Omrani Rekavandi et al., 2006 survey, p. 104, fig. 12, plan of the wall bend", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=12");
group(L"ir-gangush-northwest", L"Gangūsh Tappeh 2 · branches north of the settlement", 0, 0, L"Road evidence",
    L"Two paths near the northern edge of the second mound diverge towards the northwest. A third turns northeast before another branch leaves it. Surveyors found pottery of Iron III and IV at the site. The traces end before the next settlement.",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.45208,37.51438}, {55.4508,37.51576}, {55.44944,37.5172}, {55.44808,37.5187}, {55.44664,37.51981}, {55.44628,37.52107}, {55.44634,37.52266}, {55.44671,37.52478}},
        {{55.45258,37.51419}, {55.45414,37.5152}, {55.45529,37.51615}, {55.45635,37.51702}, {55.45725,37.5179}, {55.45798,37.51883}},
        {{55.45529,37.51615}, {55.45519,37.51701}, {55.45449,37.51839}, {55.45337,37.5203}, {55.45285,37.52155}, {55.45257,37.52294}},
        {{55.45011,37.51303}, {55.44951,37.51382}, {55.44883,37.5148}, {55.44857,37.51513}},
        {{55.44813,37.51234}, {55.44722,37.51226}, {55.44565,37.51158}, {55.44351,37.51029}, {55.44236,37.50975}},
    });
addReading(L"road-east-ir-gangush-northwest", L"", L"K. Hopper, Connectivity on a Sasanian Frontier (2017), Local pathways of movement and regional connectivity, fig. 6", L"https://www.academia.edu/161242991/6_Connectivity_on_a_Sasanian_frontier_Route_Systems_in_the_Gorgan_Plain_of_North_East_Iran");
addReading(L"road-east-ir-gangush-northwest", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-ir-gangush-northwest", L"", L"Wilkinson et al. (2013), The Landscapes of the Gorgan Wall, §3.15, GWS-25–27, pp. 105–107", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gangush-northwest", L"", L"Omrani Rekavandi et al., 2006 survey, p. 104, fig. 12, plan of the wall bend", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=12");
group(L"ir-gangush-southwest", L"Gangūsh Tappeh 3 · paths along the southern margin", 0, 0, L"Road evidence",
    L"Two traces meet just south of the western mound, one heading west and the other curving southwest. A shorter track runs south. Iron Age pottery was recovered on the mound, but the survey could not establish whether occupation continued under the Parthians.",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.44302,37.49398}, {55.4423,37.49245}, {55.44007,37.49176}, {55.43776,37.49093}, {55.4352,37.48997}, {55.43207,37.4888}, {55.42985,37.48758}, {55.42753,37.48715}, {55.42563,37.48647}},
        {{55.44386,37.49373}, {55.4423,37.49245}, {55.44051,37.49051}, {55.43948,37.48804}, {55.43794,37.48616}, {55.43747,37.48497}, {55.4374,37.4841}, {55.43677,37.4827}},
        {{55.44428,37.49334}, {55.44456,37.49215}, {55.44499,37.49123}, {55.44519,37.48957}},
    });
addReading(L"road-east-ir-gangush-southwest", L"", L"K. Hopper, Connectivity on a Sasanian Frontier (2017), Local pathways of movement and regional connectivity, fig. 6", L"https://www.academia.edu/161242991/6_Connectivity_on_a_Sasanian_frontier_Route_Systems_in_the_Gorgan_Plain_of_North_East_Iran");
addReading(L"road-east-ir-gangush-southwest", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-ir-gangush-southwest", L"", L"Wilkinson et al. (2013), The Landscapes of the Gorgan Wall, §3.15, GWS-25–27, pp. 105–107", L"https://www.academia.edu/40502364/Sauer_E_W_Omrani_Rekavandi_H_Wilkinson_T_J_Nokandeh_J_et_al_2013_Persia_s_Imperial_Power_in_Late_Antiquity_the_Great_Wall_of_Gorg%C4%81n_and_Frontier_Landscapes_of_Sasanian_Iran_Text_only_");
addReading(L"road-east-ir-gangush-southwest", L"", L"Omrani Rekavandi et al., 2006 survey, p. 104, fig. 12, plan of the wall bend", L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/11873087/An_Imperial_Frontier_of_the_Sasanian_Empire.pdf#page=12");
group(L"ir-taq-shahrud", L"The baggage train east from Damghan towards Shahrud", -330, -330, L"Reconstructed corridor",
    L"Arrian records that Erigyius took the wagons by the longer public road to Hyrcania. Jackson proposes a route past Taq, north of the other road out of Damghan. Tarn also favours Shahrud. The line follows the plain as far as Shahrud. The crossing of the Alborz remains uncertain.",
    L"A. V. Williams Jackson, From Constantinople to the Home of Omar Khayyam (1911), pp. 183–184, esp. p. 183 n. 4", L"https://en.wikisource.org/wiki/Page:From_Constantinople_to_the_home_of_Omar_Khayyam.djvu/329",
    {
        {{54.343,36.168}, {54.3521,36.1688}, {54.3979,36.2146}, {54.4062,36.2146}, {54.4188,36.2271}, {54.431,36.228}, {54.5604,36.2271}, {54.5646,36.2313}, {54.5938,36.2313}, {54.6104,36.2354}, {54.6354,36.2604}, {54.6771,36.2604}, {54.6812,36.2646}, {54.7104,36.2646}, {54.7188,36.2729}, {54.762,36.275}, {54.7979,36.2729}, {55.0,36.47}},
    });
addReading(L"road-east-ir-taq-shahrud", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock, the baggage column and its arrival at Zadracarta", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-ir-taq-shahrud", L"", L"W. W. Tarn, Alexander the Great I (1948), ch. 2, PDF p. 67, baggage via Shahrud", L"https://avys.omu.edu.tr/storage/app/public/seden.dogan/129950/1948%20Alexander%20the%20Great.pdf#page=67");
addReading(L"road-east-ir-taq-shahrud", L"", L"GeoNames · Taq (CC BY 4.0)", L"https://www.geonames.org/113251/");
addReading(L"road-east-ir-taq-shahrud", L"", L"GeoNames · Dehmolla, topographic reference (CC BY 4.0)", L"https://www.geonames.org/136902/");
addReading(L"road-east-ir-taq-shahrud", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-taq-west", L"The turn west from Taq towards Cheshmeh Ali", -330, -330, L"Reconstructed corridor",
    L"Jackson placed ancient Tagae at Taq and proposed that Alexander turned west here while the baggage train continued east. Other scholars place Tagae near Gerdkuh. This alternative rejoins the approach to Cheshmeh Ali on the plain. The junction is approximate.",
    L"A. V. Williams Jackson, From Constantinople to the Home of Omar Khayyam (1911), p. 183 and n. 4, proposed detour through Tak", L"https://en.wikisource.org/wiki/Page:From_Constantinople_to_the_home_of_Omar_Khayyam.djvu/329",
    {
        {{54.431,36.228}, {54.4271,36.2271}, {54.4229,36.2313}, {54.2604,36.2313}, {54.2479,36.2396}, {54.2396,36.2396}},
    });
addReading(L"road-east-ir-taq-west", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock, the baggage column and its arrival at Zadracarta", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-ir-taq-west", L"", L"A. D. H. Bivar, Gorgān v, Cheshmeh Ali valley and alternative site of Tagae", L"https://www.iranicaonline.org/articles/gorgan-v/");
addReading(L"road-east-ir-taq-west", L"", L"GeoNames · Taq (CC BY 4.0)", L"https://www.geonames.org/113251/");
addReading(L"road-east-ir-taq-west", L"", L"GeoNames · Cheshmeh Ali district (CC BY 4.0)", L"https://www.geonames.org/5482/");
addReading(L"road-east-ir-taq-west", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-choga-kal", L"The northern Izeh plain and the approach to Piyun", 0, 0, L"Reconstructed corridor",
    L"Choga Kal was a large settlement in the northern Izeh plain. Giusto models a route to Shami through the adjoining lowlands. The sketch follows the ground from the Izeh area past Choga Kal towards Piyun. Hellenistic and Parthian finds do not fix the date of the path.",
    L"F. Giusto, The Landscape of Kal-e Chendar, ch. 5 in Shami, Kal-e Chendar, pp. 61–63, fig. 5.37 and n. 79 · seasonal cost models", L"https://iris.unito.it/retrieve/836c0ea0-bfa0-406a-8046-44dc384c9925/9781803279558.pdf#page=81",
    {
        {{49.879,31.831}, {49.8646,31.8313}, {49.8271,31.8687}, {49.7979,31.8687}, {49.79244,31.87438}, {49.8062,31.8938}, {49.8062,31.9438}, {49.7812,31.9688}, {49.77722,31.96722}},
    });
addReading(L"road-east-ir-choga-kal", L"", L"F. Giusto, Man and Environment in the Mountain Region of Ancient Elymais, §14.6 and fig. 14.6, pp. 266–268", L"https://iris.unito.it/retrieve/a668464b-5e5b-4802-803c-37751cdf85ca/Pagine%20da%20Eranshahr_Man_Landscape_and_Society_in_A-2.pdf#page=71");
addReading(L"road-east-ir-choga-kal", L"", L"V. Messina, Human–Environment Interaction in Elymais, p. 226 and n. 24 · the routes north from Izeh", L"https://iris.unito.it/retrieve/a668464b-5e5b-4802-803c-37751cdf85ca/Pagine%20da%20Eranshahr_Man_Landscape_and_Society_in_A-2.pdf#page=30");
addReading(L"road-east-ir-choga-kal", L"", L"Pleiades · Chogha Qal (CC BY 3.0)", L"https://pleiades.stoa.org/places/912830");
addReading(L"road-east-ir-choga-kal", L"", L"GeoNames · Pīān, modern reference (CC BY 4.0)", L"https://www.geonames.org/121153/");
addReading(L"road-east-ir-choga-kal", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-shami", L"The ascent from Piyun to Kal-e Chendar", 0, 0, L"Reconstructed corridor",
    L"A mound near Piyun yielded sherds of possible Parthian date. Giusto’s model of access to the sanctuary at Kal-e Chendar places the difficult ascent in the Shami valley. The village locates the plain approximately. The path is inferred from relief.",
    L"F. Giusto, The Landscape of Kal-e Chendar, ch. 5 in Shami, Kal-e Chendar, pp. 61–63, fig. 5.37 and n. 79 · seasonal cost models", L"https://iris.unito.it/retrieve/836c0ea0-bfa0-406a-8046-44dc384c9925/9781803279558.pdf#page=81",
    {
        {{49.77722,31.96722}, {49.7646,31.9688}, {49.7313,31.9979}, {49.7229,32.0063}, {49.7229,32.0354}, {49.7062,32.0521}, {49.6979,32.0562}, {49.69034,32.05335}},
    });
addReading(L"road-east-ir-shami", L"", L"F. Giusto, Man and Environment in the Mountain Region of Ancient Elymais, §14.6 and fig. 14.6, pp. 266–268", L"https://iris.unito.it/retrieve/a668464b-5e5b-4802-803c-37751cdf85ca/Pagine%20da%20Eranshahr_Man_Landscape_and_Society_in_A-2.pdf#page=71");
addReading(L"road-east-ir-shami", L"", L"GeoNames · Pīān, modern reference (CC BY 4.0)", L"https://www.geonames.org/121153/");
addReading(L"road-east-ir-shami", L"", L"Pleiades · Shami (CC BY 3.0)", L"https://pleiades.stoa.org/places/912934");
addReading(L"road-east-ir-shami", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-tisiyun", L"The eastern path towards Tisiyun on the Susan plain", 0, 0, L"Reconstructed corridor",
    L"The mountain route towards Tisiyun descends to the Susan plain, where a Parthian stele was found. Giusto models a walk of about five hours from Kal-e Chendar. The line branches below the sanctuary. The exact fork and the date of the track are unknown.",
    L"F. Giusto, The Landscape of Kal-e Chendar, ch. 5 in Shami, Kal-e Chendar, pp. 61–63, fig. 5.37 and n. 79 · seasonal cost models", L"https://iris.unito.it/retrieve/836c0ea0-bfa0-406a-8046-44dc384c9925/9781803279558.pdf#page=81",
    {
        {{49.7229,32.0354}, {49.7354,32.0312}, {49.7479,32.0354}, {49.7521,32.0312}, {49.7729,32.0312}, {49.7938,32.0229}, {49.7979,32.0271}, {49.8062,32.0187}, {49.81212,32.02206}},
    });
addReading(L"road-east-ir-tisiyun", L"", L"F. Giusto, Man and Environment in the Mountain Region of Ancient Elymais, §14.6 and fig. 14.6, pp. 266–268", L"https://iris.unito.it/retrieve/a668464b-5e5b-4802-803c-37751cdf85ca/Pagine%20da%20Eranshahr_Man_Landscape_and_Society_in_A-2.pdf#page=71");
addReading(L"road-east-ir-tisiyun", L"", L"Pleiades · Shami (CC BY 3.0)", L"https://pleiades.stoa.org/places/912934");
addReading(L"road-east-ir-tisiyun", L"", L"Pleiades · Tisiyan (CC BY 3.0)", L"https://pleiades.stoa.org/places/912965");
addReading(L"road-east-ir-tisiyun", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-iveh", L"From Shami towards Iveh on the southern bank of the Karun", 0, 0, L"Reconstructed corridor",
    L"Surveyors recorded settlements of the Seleucid and Parthian periods near Iveh. Giusto proposes two routes to the Karun. This sketch follows the valley approach from Shami. The northern crossing remains open because the reported bridge may be Sasanian.",
    L"F. Giusto, The Landscape of Kal-e Chendar, ch. 5 in Shami, Kal-e Chendar, pp. 61–63, fig. 5.37 and n. 79 · seasonal cost models", L"https://iris.unito.it/retrieve/836c0ea0-bfa0-406a-8046-44dc384c9925/9781803279558.pdf#page=81",
    {
        {{49.69034,32.05335}, {49.6979,32.0604}, {49.7021,32.0854}, {49.6896,32.1063}, {49.6896,32.1229}, {49.6771,32.1354}, {49.6771,32.1646}, {49.6854,32.1729}, {49.68528,32.18222}},
    });
addReading(L"road-east-ir-iveh", L"", L"V. Messina, Human–Environment Interaction in Elymais, p. 226 and n. 24 · the routes north from Izeh", L"https://iris.unito.it/retrieve/a668464b-5e5b-4802-803c-37751cdf85ca/Pagine%20da%20Eranshahr_Man_Landscape_and_Society_in_A-2.pdf#page=30");
addReading(L"road-east-ir-iveh", L"", L"Pleiades · Shami (CC BY 3.0)", L"https://pleiades.stoa.org/places/912934");
addReading(L"road-east-ir-iveh", L"", L"GeoNames · Iveh, modern reference (CC BY 4.0)", L"https://www.geonames.org/130709/");
addReading(L"road-east-ir-iveh", L"", L"NOAA · ETOPO 2022, 15 arc-second surface relief", L"https://doi.org/10.25921/fd45-gt74");
group(L"ir-dalgan", L"Bampur plain to the Dalgan fan", 0, 0, L"Reconstructed corridor",
    L"A northern approach leaves the [[road-east-up-bampur:Bampur plain]] and turns towards Dalgan near the edge of the Jaz Murian basin. Stein found wells and seasonal cultivation here. His field journey helps to locate the passable ground. The ancient army’s choice of route remains unknown.",
    L"A. Stein, Archaeological Reconnaissances (1937), chapter V, §1, pp. 132–135 · comparative terrain", L"https://pahar.in/pahar/Books%20and%20Articles/Indian%20Subcontinent/1937%20Archaeological%20Reconnaissances%20in%20North-Western%20India%20and%20South-Eastern%20Iran%20by%20Stein%20s.pdf#page=184",
    {
        {{59.798,27.192}, {59.7437,27.1979}, {59.6479,27.2937}, {59.6229,27.3062}, {59.446,27.482}},
    });
addReading(L"road-east-ir-dalgan", L"", L"Stein on the proposed return through Carmania, pp. 163–164", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=165");
addReading(L"road-east-ir-dalgan", L"", L"M. H. Ganji, Encyclopaedia Iranica · Halil Rud", L"https://www.iranicaonline.org/articles/halil-rud/");
addReading(L"road-east-ir-dalgan", L"", L"ETOPO 2022 · 15 arc-second relief", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-ir-dalgan", L"", L"JRC Global Surface Water · modern comparison", L"https://doi.org/10.1038/nature20584");
group(L"ir-jaz-north", L"Northern margin of Jaz Murian towards Rudbar", 0, 0, L"Reconstructed corridor",
    L"From [[road-east-ir-dalgan:Dalgan]] a possible route skirts the salt flats towards Zeh Kalut and the [[road-east-up-halil:lower Halil Rud]]. Stein surveyed this side of the basin and also noted a southern alternative. The line links regions across higher ground. Neither the precise track nor a date for the crossing is known.",
    L"A. Stein, Archaeological Reconnaissances (1937), chapter V, §1, pp. 132–135 · comparative terrain", L"https://pahar.in/pahar/Books%20and%20Articles/Indian%20Subcontinent/1937%20Archaeological%20Reconnaissances%20in%20North-Western%20India%20and%20South-Eastern%20Iran%20by%20Stein%20s.pdf#page=184",
    {
        {{59.446,27.482}, {59.4104,27.5146}, {59.3896,27.5146}, {59.3521,27.5396}, {59.3312,27.5396}, {59.1354,27.7354}, {59.105,27.735}, {58.9438,27.7354}, {58.9188,27.7604}, {58.8563,27.7604}, {58.8188,27.7979}, {58.587,27.797}, {58.4979,27.7104}, {58.4354,27.6396}, {58.412,27.602}},
    });
addReading(L"road-east-ir-jaz-north", L"", L"Stein on the proposed return through Carmania, pp. 163–164", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=165");
addReading(L"road-east-ir-jaz-north", L"", L"M. H. Ganji, Encyclopaedia Iranica · Halil Rud", L"https://www.iranicaonline.org/articles/halil-rud/");
addReading(L"road-east-ir-jaz-north", L"", L"ETOPO 2022 · 15 arc-second relief", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-ir-jaz-north", L"", L"JRC Global Surface Water · modern comparison", L"https://doi.org/10.1038/nature20584");
group(L"geo-irn-northern-media", L"The upland divide before the Qazvin plain", 0, 0, L"Modelled road",
    L"The proposed northern road from Ecbatana leaves a gap before the Qazvin plain. The relief model turns east along gentler ground, then climbs northeast. The higher part reaches roughly 2,500 m. The ancient pass and the season of travel are unknown. Compare [[road-east-ir-median-north:The northern approach from Ecbatana to the Qazvin plain]].",
    L"P. Pınarcık, Darius’ Sagartia and Sargon’s Zikirtu (2025), p. 1020 nn. 31, 34 · competing routes through Media", L"https://dergipark.org.tr/tr/download/article-file/4826366#page=10",
    {
        {{49.3021,35.3687}, {49.31458,35.36875}, {49.34375,35.39375}, {49.41458,35.39375}, {49.44375,35.40208}, {49.45208,35.41042}, {49.46875,35.41042}, {49.68958,35.62708}, {49.7062,35.6271}},
    });
addReading(L"road-east-geo-irn-northern-media", L"", L"W. F. M. Henkelman and B. Jacobs, Roads and Communication (2021), p. 721, fig. 53.1", L"https://doi.org/10.1002/9781119071860.ch53");
addReading(L"road-east-geo-irn-northern-media", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-northern-media", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-neka", L"A ridge above the upper Neka valley", 0, 0, L"Modelled road",
    L"Bivar places a halt in the Neka catchment. A possible approach to the upper valley turns northwest and then north. Part of it runs close to the separate Tagae sketch. No camps or road remains locate the crossing. Compare [[road-east-up-neka:The Alborz towards Hyrcania]].",
    L"A. D. H. Bivar, Gorgān v · Arrian 3.23–25", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.157,36.478}, {54.09792,36.51875}, {54.094,36.543}},
    });
addReading(L"road-east-geo-irn-neka", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-geo-irn-neka", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-neka", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gorgan", L"The northern ridge above the Gorgan plain", 0, 0, L"Modelled road",
    L"Between the upper Neka and the plain the terrain rises to about 2,050 m on this modelled approach before a steep descent. A greater penalty for climbing shifts the line by several kilometres. The narrative supplies a destination but no precise pass. Compare [[road-east-up-neka:The Alborz towards Hyrcania]].",
    L"A. D. H. Bivar, Gorgān v · Arrian 3.23–25", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.29,36.59}, {54.28958,36.60625}, {54.26875,36.63542}, {54.29375,36.65625}, {54.29375,36.66458}, {54.32292,36.69375}, {54.35625,36.69792}, {54.36042,36.71042}, {54.36875,36.71458}, {54.368,36.724}},
    });
addReading(L"road-east-geo-irn-gorgan", L"", L"Arrian, Anabasis 3.23, trans. E. J. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_188");
addReading(L"road-east-geo-irn-gorgan", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-gorgan", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-shahrud", L"An Alborz crossing northwest of Shahrud", 0, 0, L"Modelled road",
    L"Several later caravan routes crossed between Shahrud and Gorgan. The model uses a western approach, climbing to about 2,700 m. Altering the cost of steep slopes moves the route by over 20 km. The ancient station list does not identify any of the later passes. Compare [[road-east-ir-astauene:From Comisena towards Astauene]].",
    L"Isidore of Charax, Parthian Stations 9–11, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{55.0,36.47}, {54.97292,36.48958}, {54.71875,36.51042}, {54.66042,36.57292}, {54.66042,36.62708}, {54.63958,36.67292}, {54.62708,36.66458}, {54.63542,36.68958}, {54.59792,36.70625}, {54.56875,36.73958}, {54.58125,36.78125}, {54.49375,36.79375}, {54.47708,36.81042}, {54.43,36.81}},
    });
addReading(L"road-east-geo-irn-shahrud", L"", L"M. Nadim and G. Zahedi (2018), Qozloq Route, PDF p. 4 · alternative routes in later records", L"https://www.ccsenet.org/journal/index.php/jpl/article/download/74452/41030#page=4");
addReading(L"road-east-geo-irn-shahrud", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-shahrud", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-nisa", L"A possible Kopet Dagh passage towards Nisa", 0, 0, L"Modelled road",
    L"The itinerary puts Parthaunisa after Astauene. The relief model climbs north through the valleys and then descends towards the piedmont. The location of Asaac and the pass are both debated. The later road to Ashgabat cannot date this line. Compare [[road-east-ir-nisa:Kopet Dag approaches to Nisa]].",
    L"Isidore of Charax, Parthian Stations 11–12, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm",
    {
        {{58.45,37.08}, {58.46458,37.09792}, {58.46875,37.14375}, {58.47708,37.15208}, {58.47708,37.28542}, {58.48958,37.30625}, {58.48958,37.32292}, {58.50208,37.33958}, {58.50208,37.36042}, {58.49375,37.36875}, {58.49375,37.41458}, {58.46458,37.44792}, {58.46875,37.49375}, {58.47708,37.50208}, {58.48125,37.52708}, {58.47708,37.54375}, {58.48125,37.58125}, {58.48958,37.59375}, {58.48542,37.60625}, {58.48958,37.61042}, {58.47708,37.62292}, {58.49375,37.63958}, {58.49,37.66}},
    });
addReading(L"road-east-geo-irn-nisa", L"", L"Mark Luce, Khorasan iii, the northern piedmont and the Neyshabur–Herat link, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/khorasan-iii-historical-geography-in-the-late-sasanid-early-islamic-periods/");
addReading(L"road-east-geo-irn-nisa", L"", L"Encyclopaedia Iranica · Economic geography, 1888 route to Quchan", L"https://www.iranicaonline.org/articles/economy-i/");
addReading(L"road-east-geo-irn-nisa", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-nisa", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-fariman", L"A low divide towards Fariman", 0, 0, L"Modelled road",
    L"The southern approach towards Herat has a gap east of the Neyshabur basin. A low divide around 1,400 m permits one modelled passage towards Fariman. The ancient text does not specify this path. The northern alternative via Tus remains separate. Compare [[road-east-up-neyshabur:Southern alternative along the foot of Binalud]].",
    L"C. A. Matthew, Eratosthenes (2022), §5.1.2, fig. 68 · Strabo", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=301",
    {
        {{59.24,35.986}, {59.26458,35.96875}, {59.28542,35.96875}, {59.29792,35.95625}, {59.41875,35.95625}, {59.45625,35.91875}, {59.57292,35.91875}, {59.6,35.902}},
    });
addReading(L"road-east-geo-irn-fariman", L"", L"Mark Luce, Khorasan iii, the northern piedmont and the Neyshabur–Herat link, Encyclopaedia Iranica", L"https://www.iranicaonline.org/articles/khorasan-iii-historical-geography-in-the-late-sasanid-early-islamic-periods/");
addReading(L"road-east-geo-irn-fariman", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-fariman", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-salt", L"Dry-season hypothesis across the low ground north of Qom", 0, 0, L"Modelled road",
    L"The inn and the southern approach bracket an uncertain stretch of salt ground near 805 m. Even rare modern surface water changes the modelled route. With a stricter water exclusion it shifts east. This comparison assumes firm, dry ground. The ancient drainage and the season of passage are unknown. Compare [[road-east-ir-gachin-qom:The desert approaches between Dayr-e Gachin and Qom]].",
    L"M. Shokoohy, Encyclopaedia Iranica, Dayr-e Gačīn, paragraphs 1–4 · alternative dates and architectural evidence", L"https://www.iranicaonline.org/articles/dayr-e-gacin/",
    {
        {{51.3646,35.0187}, {51.35625,35.01458}, {51.31875,34.97708}, {51.31875,34.96875}, {51.2354,34.8896}},
    });
addReading(L"road-east-geo-irn-salt", L"", L"M. Shokoohy, Studies in the Early Mediaeval Architecture of Iran and Afghanistan (1978), pp. 3–5, figs. 2–4 · later stages and desert drainage", L"https://era.ed.ac.uk/server/api/core/bitstreams/1c4a2c39-ade6-4ae4-9f43-84af0bb6848c/content#page=19");
addReading(L"road-east-geo-irn-salt", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds, terrain comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irn-salt", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-first", L"Gangush 1 · possible approach on the north", 0, 0, L"Modelled road",
    L"A long trace swings north and a shorter branch turns northeast. A short link along the outside of the mound would connect their inner ends. The plotted gap comes from the plan. No gate or continuous track is visible here. Compare [[road-east-ir-gangush-east:Gangūsh Tappeh 1 · northern and eastern approaches]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.47552,37.51137}, {55.47793,37.5116}},
    });
addReading(L"road-east-geo-irn-gangush-first", L"", L"K. Hopper · Gorgan Plain, thesis pp. 146–147, settlement group and relative dating", L"https://www.academia.edu/161242989/The_Gorgan_Plain_of_northeast_Iran_a_diachronic_analysis_of_settlement_and_land_use_patterns_relating_to_urban_rural_and_mobile_populations_on_a_Sasanian_frontier");
addReading(L"road-east-geo-irn-gangush-first", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-geo-irn-gangush-first", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-second", L"Gangush 2 · possible northern fork", 0, 0, L"Modelled road",
    L"The northwestern trace and a fork towards the northeast approach one another at the edge of the second mound. The separation is close to the scale of the strokes on the survey plan. A common approach is possible, but its position is unresolved. Compare [[road-east-ir-gangush-northwest:Gangūsh Tappeh 2 · branches north of the settlement]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.45208,37.51438}, {55.45258,37.51419}},
    });
addReading(L"road-east-geo-irn-gangush-second", L"", L"K. Hopper · Gorgan Plain, thesis pp. 146–147, settlement group and relative dating", L"https://www.academia.edu/161242989/The_Gorgan_Plain_of_northeast_Iran_a_diachronic_analysis_of_settlement_and_land_use_patterns_relating_to_urban_rural_and_mobile_populations_on_a_Sasanian_frontier");
addReading(L"road-east-geo-irn-gangush-second", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-geo-irn-gangush-second", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-second-west", L"Gangush 2 · western approach", 0, 0, L"Modelled road",
    L"A short trace heads northwest from the second mound. A local path around the outer edge could join its foot to the track leading west. Neither the exact junction nor use in the same period is established. Compare [[road-east-ir-gangush-northwest:Gangūsh Tappeh 2 · branches north of the settlement]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.44813,37.51234}, {55.45011,37.51303}},
    });
addReading(L"road-east-geo-irn-gangush-second-west", L"", L"K. Hopper · Gorgan Plain, thesis pp. 146–147, settlement group and relative dating", L"https://www.academia.edu/161242989/The_Gorgan_Plain_of_northeast_Iran_a_diachronic_analysis_of_settlement_and_land_use_patterns_relating_to_urban_rural_and_mobile_populations_on_a_Sasanian_frontier");
addReading(L"road-east-geo-irn-gangush-second-west", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-geo-irn-gangush-second-west", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-second-rim", L"Gangush 2 · northwest rim", 0, 0, L"Modelled road",
    L"Two hollows leave the northwest edge in nearly parallel directions. A path along the outside could have served both. They may also have provided independent access to fields. The plan supplies no evidence of an entrance through the settlement defences. Compare [[road-east-ir-gangush-northwest:Gangūsh Tappeh 2 · branches north of the settlement]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.45011,37.51303}, {55.45208,37.51438}},
    });
addReading(L"road-east-geo-irn-gangush-second-rim", L"", L"K. Hopper · Gorgan Plain, thesis pp. 146–147, settlement group and relative dating", L"https://www.academia.edu/161242989/The_Gorgan_Plain_of_northeast_Iran_a_diachronic_analysis_of_settlement_and_land_use_patterns_relating_to_urban_rural_and_mobile_populations_on_a_Sasanian_frontier");
addReading(L"road-east-geo-irn-gangush-second-rim", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-geo-irn-gangush-second-rim", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-third", L"Gangush 3 · possible southern fork", 0, 0, L"Modelled road",
    L"At the foot of the third mound the southbound hollow approaches the branch running southwest. Their inner ends could join outside the mound. This local comparison does not extend either trace through the wall or its ditch. Compare [[road-east-ir-gangush-southwest:Gangūsh Tappeh 3 · paths along the southern margin]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.44386,37.49373}, {55.44428,37.49334}},
    });
addReading(L"road-east-geo-irn-gangush-third", L"", L"K. Hopper · Gorgan Plain, thesis pp. 146–147, settlement group and relative dating", L"https://www.academia.edu/161242989/The_Gorgan_Plain_of_northeast_Iran_a_diachronic_analysis_of_settlement_and_land_use_patterns_relating_to_urban_rural_and_mobile_populations_on_a_Sasanian_frontier");
addReading(L"road-east-geo-irn-gangush-third", L"", L"Hopper et al., Ancient Arms Race, ch. 2, table 2.1, GWS-25 coordinates (UTM 40N) and surface finds", L"https://api.pageplace.de/preview/DT0400.9781789254655_A47729624/preview-9781789254655_A47729624.pdf#page=32");
addReading(L"road-east-geo-irn-gangush-third", L"", L"JRC Global Surface Water v1.4, 1984–2021, present-day comparison", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-gabiene", L"The descent from Faridan towards the Isfahan basin", 0, 0, L"Modelled road",
    L"The western approach to Gabiene descends roughly a thousand metres. The terrain model follows the less steep slopes between the two separate parts of the sketch. The account of Eumenes describes a move to winter quarters but identifies no pass here. Compare [[road-east-ir-gabiene:From the Paraetacene uplands to winter quarters in Gabiene]].",
    L"Encyclopaedia Iranica · Isfahan iv, Paraetacene and Gabiene", L"https://www.iranicaonline.org/articles/isfahan-iv-pre-islamic-period/",
    {
        {{50.679,32.892}, {50.69375,32.877083}, {50.739583,32.86875}, {50.75625,32.852083}, {50.777083,32.852083}, {50.822917,32.822917}, {50.84375,32.81875}, {50.860417,32.802083}, {50.972917,32.797917}, {51.01875,32.789583}, {51.047917,32.777083}, {51.10625,32.722917}, {51.122,32.722}},
    });
addReading(L"road-east-geo-irs-gabiene", L"", L"Encyclopaedia Iranica · Faridan, landscape and historical name", L"https://www.iranicaonline.org/articles/faridan/");
addReading(L"road-east-geo-irs-gabiene", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-gabiene", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-verge", L"The northern side of the Zayandeh at Isfahan", 0, 0, L"Modelled road",
    L"The western approach ends on nearly level ground north of the Zayandeh. This short modelled continuation reaches the Isfahan reference point on the same side. It locates neither a camp nor the disputed city of Gabae. Compare [[road-east-ir-gabiene:From the Paraetacene uplands to winter quarters in Gabiene]] and [[road-east-ir-paraetacene:Persepolis towards Paraetacene]].",
    L"Encyclopaedia Iranica · Isfahan iv, Paraetacene and Gabiene", L"https://www.iranicaonline.org/articles/isfahan-iv-pre-islamic-period/",
    {
        {{51.582,32.661}, {51.627083,32.660417}, {51.669,32.656}},
    });
addReading(L"road-east-geo-irs-verge", L"", L"Encyclopaedia Iranica · Gabae and the disputed location of Gabiene", L"https://www.iranicaonline.org/articles/gabae/");
addReading(L"road-east-geo-irs-verge", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-verge", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-geo-irs-verge", L"", L"Encyclopaedia Iranica, Achaemenid satrapies · Paraetacene", L"https://www.iranicaonline.org/articles/achaemenid-satrapies/");
group(L"geo-irs-kabas", L"The uplands south of the Dehbid plain", 0, 0, L"Modelled road",
    L"From the country north of Pasargadae the model follows a gentler rise towards the high plain at Dehbid. Travel accounts place a stage here much later. Neither that station nor the Kabaš ration record identifies an ancient path over the ridge. Compare [[road-east-ir-kabas:Pasargadae and the proposed district of Kabaš]].",
    L"Encyclopaedia Iranica, Dehbid · position on the later road", L"https://www.iranicaonline.org/articles/dehbid/",
    {
        {{53.1896,30.3313}, {53.202083,30.34375}, {53.197917,30.372917}, {53.21875,30.397917}, {53.197917,30.422917}, {53.2,30.617}},
    });
addReading(L"road-east-geo-irs-kabas", L"", L"W. F. M. Henkelman, From Gabae to Taoce, pp. 309–311 · NN 2261, lines 4–34", L"https://research.vu.nl/ws/portalfiles/portal/2523527/Henkelman.Gabae-Taoce.pdf#page=11");
addReading(L"road-east-geo-irs-kabas", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-kabas", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-paraetacene", L"A western approach through the highlands of northern Fars", 0, 0, L"Modelled road",
    L"West of Dehbid a strip of gentler ground offers another way into the northern uplands. Its endpoints follow the Paraetacene sketch. Arrian places the district on the march to Ecbatana but does not choose between these approaches. Compare [[road-east-ir-paraetacene:Persepolis towards Paraetacene]].",
    L"Encyclopaedia Iranica, Achaemenid satrapies · Paraetacene", L"https://www.iranicaonline.org/articles/achaemenid-satrapies/",
    {
        {{53.134,30.34}, {53.114583,30.36875}, {53.127083,30.389583}, {53.13125,30.422917}, {53.13125,30.502083}, {53.139583,30.510417}, {53.139583,30.614583}, {53.160417,30.639583}, {53.164583,30.685417}, {53.19,30.72}},
    });
addReading(L"road-east-geo-irs-paraetacene", L"", L"Arrian, Anabasis 3.19", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_179");
addReading(L"road-east-geo-irs-paraetacene", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-paraetacene", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-fars-dalaki", L"Ridge passage on the Tang-e Eram approach to Dalaki", 0, 0, L"Modelled road",
    L"The surveyed sequence places Tang-e Eram between Bozpar and Dalaki. The line uses a lower way through the intervening ridges. Its bends come from relief and do not trace excavated paving. Compare [[road-east-ir-fars-dalaki:Bozpar to Borazjan by Tang-e Eram and Dalaki]].",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.45,29.23}, {51.447917,29.247917}, {51.377083,29.31875}, {51.372917,29.347917}, {51.352083,29.364583}, {51.359,29.38}},
    });
addReading(L"road-east-geo-irs-fars-dalaki", L"", L"Encyclopaedia Iranica · Bozpar valley and its mountain approach", L"https://www.iranicaonline.org/articles/bozpar/");
addReading(L"road-east-geo-irs-fars-dalaki", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-fars-dalaki", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-kur", L"The high divide towards the upper Kor", 0, 0, L"Modelled road",
    L"The northern option from Mamasani climbs into terrain approaching 3,000 metres. The line tests a crossing by comparing gradients. Steep ground and seasonal snow could restrict travel. The tablets give no pass name that fixes this choice. Compare [[road-east-ir-kur:Mamasani and the upper Kor basin]].",
    L"C. Petrie, Routes and plains · Mamasani and the Kur basin", L"https://www.archatlas.org/journal/cpetrie/routesandplains/",
    {
        {{51.83,30.28}, {51.85625,30.285417}, {51.877083,30.310417}, {51.935417,30.310417}, {51.947917,30.33125}, {51.95625,30.322917}, {51.96875,30.34375}, {51.997917,30.322917}, {52.02,30.32}},
    });
addReading(L"road-east-geo-irs-kur", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"road-east-geo-irs-kur", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-kur", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-beyza", L"Across the Ardakan uplands towards Beyza", 0, 0, L"Modelled road",
    L"One reading of the shorter road places the descent on the Beyza side. The model follows a gentler approach from the eastern valley above Fahlian. This tests the southern hypothesis alone. No point on the line marks the battle or the night detour. Compare [[road-east-gt-layleh:Persian Gates alternative above Fahlian]] and [[road-east-gt-beyza:Across the Beyza plain from the west]].",
    L"A. Sh. Shahbazi, Ariobarzanes · Arrian 3.18", L"https://www.iranicaonline.org/articles/ariobarzanes/",
    {
        {{51.834,30.216}, {51.85625,30.202083}, {51.952083,30.20625}, {52.10625,30.060417}, {52.11875,30.060417}, {52.15625,30.022917}, {52.18125,30.022917}, {52.189583,30.014583}, {52.227083,30.010417}, {52.239583,30.014583}, {52.264583,30.010417}, {52.266,30.016}},
    });
addReading(L"road-east-geo-irs-beyza", L"", L"Yu Taishan, Sino-Platonic Papers 381, note 11 after Bosworth", L"https://sino-platonic.org/complete/spp381_greece_central_asia.pdf#page=41");
addReading(L"road-east-geo-irs-beyza", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-beyza", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-northern", L"From the Yasuj plain towards the upper Kor via Komehr", 0, 0, L"Modelled road",
    L"The Yasuj plain offers a departure towards Komehr on the Ardakan road. The model branches south of the Meyran gorge and tests a steep continuation east into the upper Kor country. It does not attempt to reconstruct Alexander’s passage through the gorge. Compare [[road-east-gt-meyran:Persian Gates alternative near Yasuj]] and [[road-east-ir-kur:Mamasani and the upper Kor basin]].",
    L"The Persepolis Fortification Texts and the Royal Road (2008) · Yasuj and Zard Khun", L"https://www.scribd.com/document/244075858/The-Persepolis-Fortification-Texts-and-the-Royal-Road-Potts-2008",
    {
        {{51.551,30.698}, {51.564583,30.69375}, {51.59375,30.664583}, {51.60625,30.664583}, {51.635417,30.635417}, {51.64375,30.635417}, {51.70625,30.56875}, {51.71875,30.572917}, {51.73125,30.560417}, {51.76875,30.560417}, {51.777083,30.572917}, {51.797917,30.552083}, {51.822917,30.54375}, {51.84375,30.522917}, {51.860417,30.49375}, {51.860417,30.460417}, {51.877083,30.44375}, {51.89375,30.464583}, {51.91875,30.464583}, {51.95625,30.45625}, {51.972917,30.439583}, {52.010417,30.427083}, {52.039583,30.402083}, {52.064583,30.372917}, {52.064583,30.364583}, {52.08125,30.352083}, {52.08125,30.33125}, {52.097917,30.310417}, {52.122917,30.297917}, {52.14,30.28}},
    });
addReading(L"road-east-geo-irs-northern", L"", L"Problemas en torno al camino real aqueménida · Komehr and the approach from Yasuj", L"https://www.researchgate.net/publication/272647406_Problemas_en_torno_al_camino_real_aquemenida_entre_Susa_y_Persepolis_rutas_y_estaciones");
addReading(L"road-east-geo-irs-northern", L"", L"GeoNames · Komehr (CC BY 4.0), modern terrain reference", L"https://www.geonames.org/126719/");
addReading(L"road-east-geo-irs-northern", L"", L"C. Petrie, Routes and plains · Mamasani and the Kur basin", L"https://www.archatlas.org/journal/cpetrie/routesandplains/");
addReading(L"road-east-geo-irs-northern", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-northern", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-geo-irs-northern", L"", L"J. Lendering, Persian Gate · Arrian 3.17–18", L"https://www.livius.org/articles/battle/persian-gate-330-bce");
group(L"geo-irs-marvdasht", L"A possible crossing towards the Marvdasht plain", 0, 0, L"Modelled road",
    L"Arrian records the construction of a bridge on the way to Persepolis. A proposed crossing near the Kor and Pulvar would connect the Zarqan approach with the plain. This line represents the passage between banks. Neither the bridge position nor the ancient channels can be recovered from the modern river. Compare [[road-east-gt-zarqan:Shiraz to the Kor by Zarqan]] and [[road-east-gt-marvdasht:The plain approach to Persepolis]].",
    L"Arrian, Anabasis 3.18", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_177",
    {
        {{52.766,29.844}, {52.789583,29.86875}, {52.803,29.872}},
    });
addReading(L"road-east-geo-irs-marvdasht", L"", L"G. G. Aperghis, Managing an Empire, pp. 138–140 · Arrian 3.18", L"https://helios-eie.ekt.gr/EIE/bitstream/10442/16840/2/DARBANDI%20%26%20ZOURNATZI_Ancient%20Greece%20%26%20Ancient%20Iran_2008.pdf#page=172");
addReading(L"road-east-geo-irs-marvdasht", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-marvdasht", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-arzan", L"Western climb into the Arzan basin", 0, 0, L"Modelled road",
    L"Between the Kazerun lowlands and the rim of the Arzan basin the model follows a steep climb. The later road by Mian Kotal gives a separate comparison. Neither route establishes which slopes ancient carts could manage. Compare [[road-east-gt-arzan:The mountain basins west of Shiraz]].",
    L"A. Sh. Shahbazi, Ariobarzanes · Arrian 3.18", L"https://www.iranicaonline.org/articles/ariobarzanes/",
    {
        {{51.781,29.571}, {51.789583,29.577083}, {51.80625,29.560417}, {51.81875,29.560417}, {51.852083,29.589583}, {51.852083,29.61875}, {51.85625,29.63125}, {51.889583,29.63125}, {51.897917,29.639583}, {51.910417,29.63125}, {51.927083,29.63125}, {51.939583,29.635417}, {51.952,29.653}},
    });
addReading(L"road-east-geo-irs-arzan", L"", L"Encyclopaedia Iranica · Dašt-e Aržan, basin and escarpments", L"https://www.iranicaonline.org/articles/dast-e-arzan/");
addReading(L"road-east-geo-irs-arzan", L"", L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2");
addReading(L"road-east-geo-irs-arzan", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-arzan", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-fars-moshir", L"The Moshir bridge approach towards the Borazjan plain", 0, 0, L"Modelled road",
    L"The survey places the Moshir crossing on the route from Khesht. The model follows lower ground southwest from that reference towards the open plain. The bridge preserves evidence of more than one period. It cannot date the entire descent. Compare [[road-east-ir-fars-moshir:Khesht and the Moshir bridge approach to Borazjan]].",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.3391,29.471}, {51.33125,29.460417}, {51.297917,29.45625}, {51.297917,29.435417}, {51.289583,29.41875}, {51.235417,29.360417}, {51.226,29.357}},
    });
addReading(L"road-east-geo-irs-fars-moshir", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-fars-moshir", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irs-arzan2", L"Eastern descent towards Shiraz from the Arzan road", 0, 0, L"Modelled road",
    L"East of the basin the model descends towards the Shiraz plain. It approaches the corridor indicated for journeys from Tamukkan. The two sketches may represent the same passage. No separate road or dated stage is implied. Compare [[road-east-gt-arzan:The mountain basins west of Shiraz]].",
    L"A. Sh. Shahbazi, Ariobarzanes · Arrian 3.18", L"https://www.iranicaonline.org/articles/ariobarzanes/",
    {
        {{52.143,29.657}, {52.185417,29.660417}, {52.222917,29.622917}, {52.314583,29.622917}, {52.317,29.628}},
    });
addReading(L"road-east-geo-irs-arzan2", L"", L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2");
addReading(L"road-east-geo-irs-arzan2", L"", L"NOAA NCEI · ETOPO 2022, 15 arc seconds · slope comparison", L"https://doi.org/10.25921/fd45-gt74");
addReading(L"road-east-geo-irs-arzan2", L"", L"EC Joint Research Centre and Google · surface water occurrence 1984–2021, comparison only", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-iri-median-uplands", L"Across the central uplands towards Ecbatana", 0, 0, L"Modelled road",
    L"The two approaches face across roughly 40 km of uplands. Arrian names the destination and reports a meeting three days short of Ecbatana. Neither detail places the meeting in this gap. The dots test one passage over the divide. Compare [[road-east-ir-median-uplands:The central plateau towards Ecbatana]].",
    L"Arrian, Anabasis 3.19", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_179",
    {
        {{50.57,33.62}, {50.56333,33.61889}, {50.54111,33.63222}, {50.53,33.63222}, {50.52556,33.63444}, {50.49,33.63444}, {50.47,33.64333}, {50.46333,33.64333}, {50.44778,33.65}, {50.43444,33.65}, {50.37667,33.67889}, {50.37222,33.67889}, {50.36333,33.68333}, {50.35667,33.68111}, {50.32778,33.68111}, {50.31889,33.68556}, {50.30556,33.68556}, {50.29667,33.69}, {50.28556,33.69}, {50.25222,33.70333}, {50.20111,33.72778}, {50.19,33.72778}, {50.16,33.74}},
    });
addReading(L"road-east-geo-mid-iri-median-uplands", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-iri-median-uplands", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-iri-badghis", L"The divide northeast of Herat", 0, 0, L"Modelled road",
    L"A northeastern branch from the Herat oasis led towards Bactria. The model compares the climb from the oasis with the descent into Badghis. Neither the saddle nor the availability of drinking water on this stretch is established. Compare [[road-east-ir-badghis:From the Herat oasis through Badghis]].",
    L"Encyclopaedia Iranica, Commerce iii · Parthian trade", L"https://www.iranicaonline.org/articles/commerce-iii/",
    {
        {{62.72,34.57}, {62.72556,34.57}, {62.73444,34.57444}, {62.74111,34.57}, {62.78556,34.57222}, {62.79,34.57444}, {62.79222,34.57889}, {62.80778,34.58556}, {62.82333,34.58556}, {62.83667,34.59222}, {62.84556,34.59222}, {62.85222,34.58778}, {62.85667,34.58778}, {62.86333,34.59}, {62.86778,34.59667}, {62.87667,34.60111}, {62.88111,34.59889}, {62.88556,34.60778}, {62.88333,34.61222}, {62.88778,34.62111}, {62.89222,34.62333}, {62.88556,34.63889}, {62.89667,34.65444}, {62.90333,34.65889}, {62.90778,34.66778}, {62.90556,34.67889}, {62.90778,34.68556}, {62.90556,34.69}, {62.90111,34.69222}, {62.90333,34.69667}, {62.89,34.71667}, {62.89222,34.72556}, {62.88333,34.74111}, {62.88556,34.75222}, {62.88333,34.75667}, {62.88111,34.79}, {62.90556,34.83222}, {62.91222,34.83889}, {62.93,34.88}},
    });
addReading(L"road-east-geo-mid-iri-badghis", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-iri-badghis", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-iri-seymareh", L"High ground between Eyvan and the Seymareh gorge", 0, 0, L"Modelled road",
    L"The Siah Pele bridge helps locate the approach to the Seymareh gorge. Farther west, roughly 31 km separate the two upland approaches. The dots compare one way through the ridges. The bridge cannot establish the alignment or age of this western stretch. Compare [[road-east-ir-seymareh:Eyvan to the Seymareh gorge]].",
    L"Ghobadizadeh and Sallaberger (2023), Western Luristan, fig. 3 and §§1.2.1–2", L"https://www.assyriologie.uni-muenchen.de/personen/professoren/sallaberger/publ_sallaberger/ghobadizadeh_wasa_2023.pdf#page=4",
    {
        {{46.481,33.724}, {46.49222,33.71667}, {46.51889,33.71667}, {46.53667,33.70778}, {46.54333,33.70778}, {46.56333,33.69889}, {46.60111,33.67889}, {46.61222,33.67889}, {46.63444,33.66778}, {46.65444,33.66556}, {46.67667,33.65444}, {46.68333,33.65667}, {46.68778,33.67}, {46.69222,33.66778}, {46.70333,33.67444}, {46.71222,33.67444}, {46.72111,33.67889}, {46.74111,33.68111}, {46.75889,33.69}, {46.809,33.69}},
    });
addReading(L"road-east-geo-mid-iri-seymareh", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-iri-seymareh", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-iri-zagros", L"Luristan uplands on the approach from Susa", 0, 0, L"Modelled road",
    L"The shorter approach to Media passed through difficult mountain country. The dotted link tests the high ground between the southern approach and the Kashgan valley. Gorge crossings, water sources and camps remain unlocated. This is one geographical possibility for a much longer journey. Compare [[road-east-ir-zagros:Susa and the Luristan shortcut]].",
    L"J. Velázquez Muñoz, From Susa to Ecbatana", L"https://iranologia.es/en/2021/01/27/from-susa-to-ecbatana-two-alternatives-to-the-achaemenid-road/",
    {
        {{48.03,32.89}, {48.03,32.89222}, {48.02111,32.89667}, {48.01889,32.90111}, {48.01444,32.90333}, {47.99889,32.90111}, {47.96333,32.91667}, {47.95222,32.92333}, {47.95222,32.92556}, {47.93889,32.93222}, {47.93889,32.93444}, {47.92556,32.94111}, {47.90333,32.96111}, {47.87222,32.97667}, {47.87,32.97889}, {47.87222,32.98333}, {47.88778,32.98778}, {47.89222,32.99667}, {47.89,33.01}, {47.85667,33.02333}, {47.85222,33.03222}, {47.84778,33.03444}, {47.81889,33.08778}, {47.82111,33.09444}, {47.81667,33.10333}, {47.80556,33.10778}, {47.79222,33.11667}, {47.78111,33.12778}, {47.76,33.14}},
    });
addReading(L"road-east-geo-mid-iri-zagros", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-iri-zagros", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-kur", L"A possible passage across the Kor plain east of Malyan", 0, 0, L"Modelled road",
    L"The southern approach from Tal-e Malyan reaches the plain west of Persepolis. The dots test a way across the intervening low ground. Shifting channels and irrigation could change access. The model locates no ancient ford and leaves the northern approach separate. Compare [[road-east-ir-kur:Mamasani and the upper Kor basin]].",
    L"C. Petrie, Routes and plains · Mamasani and the Kur basin", L"https://www.archatlas.org/journal/cpetrie/routesandplains/",
    {
        {{52.695,29.96}, {52.70389,29.95944}, {52.70833,29.95722}, {52.735,29.95722}, {52.73944,29.955}, {52.795,29.955}},
    });
addReading(L"road-east-geo-span-iri-kur", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-kur", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-tamukkan-dalaki", L"From Dalaki towards Konar Takhteh by the Moshir crossing", 0, 0, L"Modelled road",
    L"One possible ascent from Dalaki turns towards the Moshir bridge site before continuing into the hills. This comparison uses the crossing on the route from Khesht as a geographic reference. The later masonry cannot identify the ford used by travellers in the period of the ration tablets. Compare [[road-east-ir-tamukkan-dalaki:The Borazjan plain and the ascent towards Kazerun]].",
    L"Ghasemi (2009), Sassanid road between Bishapur and Borazjan, survey and figs. 2–7", L"https://www.antiquity.ac.uk/projgall/ghasemi321/",
    {
        {{51.2931,29.4294}, {51.29528,29.43083}, {51.30194,29.4375}, {51.30306,29.43972}, {51.30139,29.44306}, {51.30194,29.44417}, {51.30139,29.44528}, {51.29972,29.44639}, {51.29861,29.44861}, {51.29806,29.45083}, {51.29861,29.45194}, {51.30306,29.4525}, {51.30583,29.45417}, {51.30694,29.45417}, {51.30917,29.45306}, {51.31083,29.45361}, {51.31417,29.45194}, {51.31694,29.4525}, {51.31917,29.45139}, {51.3225,29.45139}, {51.32361,29.45194}, {51.32306,29.45306}, {51.32361,29.45361}, {51.32583,29.45417}, {51.32694,29.45583}, {51.32806,29.45639}, {51.32917,29.45861}, {51.3275,29.46139}, {51.33028,29.46194}, {51.33139,29.46417}, {51.33583,29.46417}, {51.33694,29.46472}, {51.33417,29.46972}, {51.33528,29.47139}, {51.33639,29.47194}, {51.33861,29.47194}, {51.3391,29.471}, {51.33972,29.47194}, {51.34083,29.47194}, {51.33972,29.4725}, {51.34194,29.47194}, {51.34583,29.47194}, {51.3475,29.4725}, {51.34861,29.47194}, {51.3525,29.47194}, {51.35306,29.47306}, {51.35139,29.47528}, {51.35361,29.47639}, {51.35694,29.47583}, {51.35972,29.4775}, {51.36083,29.47694}, {51.36194,29.4775}, {51.3625,29.47583}, {51.36306,29.47639}, {51.36361,29.47528}, {51.36639,29.47694}, {51.37139,29.4775}, {51.3725,29.47806}, {51.37528,29.4825}, {51.37583,29.48639}, {51.37806,29.4875}, {51.38028,29.48639}, {51.38194,29.48972}, {51.38639,29.49139}, {51.38861,29.4975}, {51.38917,29.50361}, {51.39139,29.50917}, {51.39194,29.51583}, {51.39361,29.51917}, {51.39361,29.52139}, {51.39472,29.52361}, {51.39583,29.53139}, {51.39652,29.53277}},
    });
addReading(L"road-east-geo-span-iri-tamukkan-dalaki", L"", L"D. T. Potts (2022), They Went to Tamukkan, fig. 1, tables 1–2 and discussion of the northern route", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/Bushehr-Potts2022.pdf#page=2");
addReading(L"road-east-geo-span-iri-tamukkan-dalaki", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-tamukkan-dalaki", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-ardal-farsan", L"High valleys between Lordegan and Ardal", 0, 0, L"Modelled road",
    L"One branch north from Lordegan led towards Ardal and Farsan. The line tests a passage across the intervening high valleys. Nearby settlements can suggest a direction of travel, but the river crossing and the earlier alignment of the later Atabaki road are uncertain. Compare [[road-east-ir-ardal-farsan:The northern route by Ardal to the Farsan plain]].",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{50.8188,31.6479}, {50.81833,31.65278}, {50.81944,31.655}, {50.82944,31.65056}, {50.83278,31.65722}, {50.83056,31.66167}, {50.83056,31.66611}, {50.83278,31.67278}, {50.83944,31.66944}, {50.84167,31.67056}, {50.84278,31.67278}, {50.84722,31.67167}, {50.84944,31.67389}, {50.84833,31.675}, {50.85278,31.67278}, {50.84944,31.67611}, {50.85167,31.675}, {50.85056,31.67611}, {50.85167,31.67611}, {50.85278,31.67944}, {50.85389,31.68833}, {50.86056,31.69167}, {50.86833,31.69167}, {50.87389,31.69389}, {50.875,31.69167}, {50.87833,31.69389}, {50.87722,31.69611}, {50.88278,31.705}, {50.88167,31.71611}, {50.87389,31.72722}, {50.87167,31.73278}, {50.86722,31.73389}, {50.865,31.735}, {50.86389,31.73722}, {50.85389,31.74167}, {50.84944,31.745}, {50.84722,31.74833}, {50.83278,31.755}, {50.825,31.75722}, {50.80722,31.76611}, {50.805,31.76944}, {50.80056,31.76833}, {50.79167,31.77278}, {50.78611,31.76944}, {50.78278,31.76944}, {50.77833,31.77167}, {50.77167,31.77167}, {50.76611,31.77389}, {50.75167,31.78389}, {50.74944,31.78278}, {50.745,31.785}, {50.74167,31.78278}, {50.735,31.78833}, {50.72833,31.78833}, {50.72389,31.79056}, {50.71944,31.79056}, {50.715,31.79278}, {50.7062,31.7937}},
    });
addReading(L"road-east-geo-span-iri-ardal-farsan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-ardal-farsan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-karun-uplands", L"Across the Karun valley towards Lordegan", 0, 0, L"Modelled road",
    L"Between Izeh and the Lordegan plain the traveller would have had to negotiate the Karun valley. The line tests access from both sides. The crossing could have been elsewhere along the river. The position of the bridge attributed to a Sasanian queen is disputed. Modern impoundment obscures part of the valley. The line cannot locate an ancient bank. Compare [[road-east-ir-karun-uplands:From Izeh towards the Lordegan plain]].",
    L"H. Habibi, The Case of Farsan, §4.5.1, maps 4.4–4.5 · the two routes from Lordegan", L"https://academic.oup.com/edinburgh-scholarship-online/book/60384/chapter/520821622",
    {
        {{49.9688,31.8313}, {49.97,31.83667}, {49.98111,31.83222}, {49.97667,31.83889}, {49.99222,31.83}, {50.00111,31.83222}, {50.02111,31.83222}, {50.02333,31.83667}, {50.02111,31.84111}, {50.02333,31.83889}, {50.02111,31.84333}, {50.03444,31.83222}, {50.03889,31.83444}, {50.05,31.82111}, {50.07667,31.80778}, {50.08778,31.81}, {50.08834,31.81111}, {50.09,31.80778}, {50.09444,31.80556}, {50.10333,31.81}, {50.12556,31.79889}, {50.13222,31.77889}, {50.13,31.77667}, {50.14111,31.76111}, {50.15,31.75889}, {50.17667,31.74556}, {50.20111,31.73}, {50.21667,31.72556}, {50.23889,31.71222}, {50.25889,31.69667}, {50.27889,31.68556}, {50.28333,31.67889}, {50.31667,31.65889}, {50.32556,31.65}, {50.33,31.64111}, {50.35,31.63}, {50.35444,31.62111}, {50.36556,31.61444}, {50.37889,31.60778}, {50.38333,31.61}, {50.38333,31.61444}, {50.39222,31.61667}, {50.41889,31.60333}, {50.43,31.59444}, {50.43667,31.59667}, {50.44333,31.59444}, {50.44556,31.59}, {50.46556,31.59}, {50.47,31.59222}, {50.47444,31.59}, {50.47889,31.59222}, {50.4813,31.5896}},
    });
addReading(L"road-east-geo-span-iri-karun-uplands", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-karun-uplands", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-sarakhs", L"Across the Tejen valley at the Sarakhs oasis", 0, 0, L"Modelled road",
    L"The Tejen valley interrupts the proposed route between the Kashaf Rud and the Merv oasis. The dots show how the approaches might meet near Sarakhs. The ancient river course, crossing and sequence of wells remain uncertain. No particular caravan is assigned to this line. Compare [[road-east-ir-sarakhs:From the Kashaf Rud to the Sarakhs and Merv oases]].",
    L"C. Rapin (2018), Alexander’s route in 330 from Media to Aria, in L. Paoletti (2023), fig. 1, p. 47", L"https://amsdottorato.unibo.it/id/eprint/10744/1/Tesi%20Lorenzo%20Paoletti%20Resistance%20and%20opposition%20to%20the%20Macedonian%20kingship%20in%20the%20ancient%20Iranian%20world.pdf#page=47",
    {
        {{61.11,36.56}, {61.22056,36.61611}, {61.248,36.633}},
    });
addReading(L"road-east-geo-span-iri-sarakhs", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-sarakhs", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-iri-gabiene-desert", L"Low ground above the Gavkhuni marsh", 0, 0, L"Modelled road",
    L"In one reading of the winter march towards Gabiene, the route passed upstream of the marsh. The model tests a passage over firm ground towards Shahreza. It assumes a passable channel and dry approaches. Neither the lower Zayandeh crossing nor the seasonal marsh edge has been fixed. Compare [[road-east-ir-gabiene-desert:The winter march towards Gabiene across the salt plain]].",
    L"A. B. Bosworth, The Legacy of Alexander (2002), ch. 4, pp. 143–146 · the salt plain and the approach to Gabiene", L"https://academic.oup.com/book/7670",
    {
        {{52.6479,32.4646}, {52.64056,32.45944}, {52.63167,32.45056}, {52.57167,32.42056}, {52.56944,32.41833}, {52.52722,32.39611}, {52.52056,32.39056}, {52.50944,32.385}, {52.505,32.38056}, {52.4937,32.3729}},
    });
addReading(L"road-east-geo-span-iri-gabiene-desert", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-iri-gabiene-desert", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-irn-gangush-rim", L"Gangush 3 · the northeastern edge of the mound", 0, 0, L"Modelled road",
    L"Two track ends approach the northeastern side of the third mound from different directions. The dots compare a short turn around the outer edge, using the relative positions on the survey plan. Neither an entrance nor a road across the settlement is implied. Compare [[road-east-ir-gangush-west:Gangūsh Tappeh · paths between the western mounds]].",
    L"K. Hopper (2017), Connectivity on a Sasanian Frontier, fig. 6, map and CORONA image of 6 October 1969", L"https://www.academia.edu/figures/6853171/figure-6-earlier-hollow-ways-cut-by-the-gorgan-wall",
    {
        {{55.44587,37.49674}, {55.4466,37.49646}, {55.44715,37.49604}, {55.44748,37.4955}},
    });
group(L"geo-mid-yanisar", L"A possible descent from Yaneh Sar towards Tambrax", 0, 0, L"Modelled road",
    L"Bivar places the march of Antiochus III through Yaneh Sar before a last ridge and a descent to Tambrax. The terrain model tests an outlet onto the Hyrcanian plain. The line meets the coastal route at a comparison point. Both the pass and the identification of Tambrax with a site near Sarkalata remain uncertain. The model takes a relatively direct descent. A stronger preference for gentle slopes gives a longer detour. Compare [[road-east-ir-tagae:From the Qumis plain towards Yaneh Sar]] and [[road-east-ir-hyrkania:Hyrcania and the approaches to Sirynx]].",
    L"A. D. H. Bivar, Encyclopaedia Iranica, Gorgān v, campaign of Antiochus III and the proposed identification of Tambrax", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.065,36.61}, {54.06056,36.61056}, {54.04944,36.60833}, {54.03611,36.60833}, {54.02944,36.61167}, {54.03056,36.615}, {54.02722,36.62167}, {54.03611,36.62722}, {54.04167,36.62722}, {54.04833,36.63056}, {54.04722,36.63278}, {54.04056,36.63611}, {54.03389,36.63944}, {54.03056,36.63944}, {54.02167,36.64389}, {54.02056,36.64611}, {54.02278,36.64833}, {54.02167,36.64833}, {54.025,36.65056}, {54.02833,36.65722}, {54.02722,36.66278}, {54.03389,36.67278}, {54.03278,36.685}, {54.03611,36.68944}, {54.03611,36.69278}, {54.03833,36.69722}, {54.04278,36.69722}, {54.05056,36.70056}, {54.05278,36.69611}, {54.05722,36.69389}, {54.05944,36.695}, {54.05944,36.69944}, {54.06278,36.705}, {54.06389,36.71056}, {54.06722,36.71389}, {54.07056,36.71278}, {54.07278,36.71389}, {54.075,36.71722}, {54.08278,36.72167}, {54.085,36.73389}, {54.08389,36.74389}, {54.09056,36.75722}, {54.09,36.76}},
    });
addReading(L"road-east-geo-mid-yanisar", L"", L"Encyclopaedia Iranica, Gorgan iv · Polybius 10.31", L"https://www.iranicaonline.org/articles/gorgan-iv/");
addReading(L"road-east-geo-mid-yanisar", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-yanisar", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-khorheh", L"A southern approach from Khorheh to the central uplands", 0, 0, L"Modelled road",
    L"Rahbar associated the estate at Khorheh with travel between Hamadan or Ray and Isfahan. The model tests a western alternative to the approach by Delijan, meeting a route across the central uplands. The estate dates to the Parthian period. The junction and the date of the intervening track remain open. Compare [[road-east-ir-qom-khorheh:From Qom towards the Parthian estate at Khorheh]] and [[road-east-ir-median-uplands:The central plateau towards Ecbatana]].",
    L"Ali Mousavi, Encyclopaedia Iranica, Khorheh, discussion of Mehdi Rahbar’s interpretation of the estate", L"https://www.iranicaonline.org/articles/khorheh/",
    {
        {{50.4865784,34.0642382}, {50.47667,34.05}, {50.48111,34.04111}, {50.48778,34.03667}, {50.49,34.03222}, {50.49,34.02556}, {50.50333,33.99667}, {50.50111,33.99222}, {50.50556,33.98333}, {50.51889,33.97222}, {50.52333,33.95889}, {50.51222,33.93667}, {50.51222,33.92111}, {50.50778,33.91222}, {50.50778,33.85889}, {50.49667,33.83444}, {50.49667,33.77444}, {50.50333,33.76111}, {50.50333,33.75222}, {50.51222,33.72556}, {50.53,33.69}, {50.53,33.68333}, {50.53889,33.65667}, {50.55444,33.62556}, {50.57,33.62}},
    });
addReading(L"road-east-geo-mid-khorheh", L"", L"Arrian, Anabasis 3.19", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_179");
addReading(L"road-east-geo-mid-khorheh", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-khorheh", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-marand", L"Northern approach to Marand", 0, 0, L"Modelled road",
    L"One reading of Antony’s march follows a caravan corridor towards Marand. This sketch joins the upland approaches south of the Aras. It leaves both the river crossing and the destination of the siege unresolved. Compare [[road-east-ca-marand:Across the Araxes towards Marand and Lake Urmia]].",
    L"Encyclopaedia Iranica, Antony, Mark, reconstruction of the 36 BCE campaign", L"https://www.iranicaonline.org/articles/antony-mark-roman-gencral-ca/",
    {
        {{45.632,38.949}, {45.63944,38.94611}, {45.63833,38.94389}, {45.64167,38.93722}, {45.64167,38.93056}, {45.645,38.92389}, {45.64611,38.91722}, {45.65278,38.90278}, {45.65278,38.89611}, {45.655,38.89167}, {45.655,38.87944}, {45.65833,38.87278}, {45.661,38.871}},
    });
addReading(L"road-east-geo-mid-marand", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-marand", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-media", L"Between the Tabriz basin and the road south to Ecbatana", 0, 0, L"Modelled road",
    L"The long-distance connection with Ecbatana allows several ways across the highlands east of Lake Urmia. Roughly 126 km separate the two ends here. Relief suggests one way between them, with no secure stations or distances for the intervening stages. Compare [[road-east-ca-media:The Tabriz basin towards Ecbatana]].",
    L"Encyclopaedia Iranica, Bagayarīč, the northern route to Ecbatana", L"https://www.iranicaonline.org/articles/bagayaic-also-bagaic-or-bagainc-gk/",
    {
        {{47.759,37.407}, {47.76667,37.41111}, {47.77556,37.40667}, {47.79778,37.40667}, {47.81111,37.40222}, {47.83333,37.34889}, {47.83333,37.33111}, {47.83778,37.32222}, {47.85556,37.31333}, {47.86889,37.28667}, {47.93111,37.22444}, {47.94,37.20667}, {47.94889,37.19778}, {47.96667,37.18889}, {47.98,37.17556}, {47.98444,37.16667}, {48.08222,37.06889}, {48.09111,37.05111}, {48.14444,36.99333}, {48.16222,36.96667}, {48.18889,36.94}, {48.21111,36.9}, {48.22444,36.88667}, {48.23333,36.86889}, {48.45111,36.65111}, {48.5,36.62444}, {48.51778,36.60667}, {48.52667,36.58889}, {48.53556,36.58444}, {48.56667,36.52222}, {48.56667,36.50444}, {48.574,36.485}},
    });
addReading(L"road-east-geo-mid-media", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-media", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-kotur", L"Between the Özalp plain and Qotur", 0, 0, L"Modelled road",
    L"Two proposed approaches link the Özalp plain with Qotur. The line compares a crossing of the divide with the relief on either side. The survey leaves room for other passes. Compare [[road-east-cas-kotur:From Özalp down the Qotur valley towards Khoy]].",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{44.229,38.607}, {44.22944,38.60278}, {44.23722,38.58611}, {44.23833,38.575}, {44.24167,38.56833}, {44.24722,38.56167}, {44.24611,38.55611}, {44.24833,38.55167}, {44.25833,38.54611}, {44.26944,38.545}, {44.27833,38.53722}, {44.28278,38.535}, {44.28722,38.52944}, {44.29056,38.52278}, {44.29056,38.51944}, {44.29278,38.51389}, {44.29611,38.50944}, {44.31944,38.49722}, {44.32611,38.495}, {44.33056,38.495}, {44.335,38.49278}, {44.34611,38.49278}, {44.35056,38.49056}, {44.35833,38.49056}, {44.36278,38.48833}, {44.365,38.48833}, {44.37389,38.48389}, {44.37833,38.47944}, {44.38389,38.47611}, {44.39722,38.46944}, {44.405,38.46278}, {44.41056,38.46167}, {44.415,38.464}},
    });
addReading(L"road-east-geo-mid-kotur", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-kotur", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-kotur-east", L"Down the Qotur valley towards Khoy", 0, 0, L"Modelled road",
    L"East of Qotur a short gap separates the two approaches along the valley. The sketch follows the terrain between them. The bank in use and any changes of bank remain uncertain. Compare [[road-east-cas-kotur:From Özalp down the Qotur valley towards Khoy]].",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{44.561,38.497}, {44.56028,38.49694}, {44.56083,38.4975}, {44.56194,38.49694}, {44.56528,38.49361}, {44.5675,38.4925}, {44.57139,38.4925}, {44.5725,38.49306}, {44.57361,38.49528}, {44.5725,38.49917}, {44.57361,38.50139}, {44.57806,38.50361}, {44.57917,38.50194}, {44.57861,38.50028}, {44.57917,38.49917}, {44.58083,38.49806}, {44.58139,38.49694}, {44.58528,38.49528}, {44.58417,38.49694}, {44.58639,38.49639}, {44.58806,38.4925}, {44.58917,38.49194}, {44.59528,38.49528}, {44.59917,38.50306}, {44.60028,38.50306}, {44.60417,38.50528}, {44.60555,38.50528}, {44.60528,38.50583}, {44.60639,38.50639}, {44.60694,38.50528}, {44.60639,38.50417}, {44.61028,38.50639}, {44.61028,38.50583}, {44.61083,38.50694}, {44.61083,38.50472}, {44.61139,38.50583}, {44.614,38.501}},
    });
addReading(L"road-east-geo-mid-kotur-east", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-kotur-east", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-pagan", L"From Yeşilalıç towards Qotur", 0, 0, L"Modelled road",
    L"One interpretation of the campaign places the approach to Qotur east of the inscription at Yeşilalıç. The terrain allows this southern alternative to the Özalp approach. Intermediate halts are unknown. Compare [[road-east-cas-pagan:The Yeşilalıç approach to Qotur]].",
    L"R. Dan, The archaeological and geographical landscape of Urartu, p. 333 n. 15, CTU A 3-8", L"https://www.researchgate.net/publication/359932263_The_archaeological_and_geographical_landscape_of_Urartu",
    {
        {{44.02,38.439}, {44.04556,38.46778}, {44.08556,38.48778}, {44.09222,38.49667}, {44.13222,38.51889}, {44.18333,38.51667}, {44.20333,38.50778}, {44.21,38.51}, {44.24111,38.51}, {44.24556,38.51222}, {44.28778,38.51222}, {44.34333,38.48778}, {44.35444,38.49}, {44.37222,38.48111}, {44.37667,38.47444}, {44.40333,38.46111}, {44.41,38.46111}, {44.415,38.464}},
    });
addReading(L"road-east-geo-mid-pagan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-pagan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-mid-salmas", L"Ridge above the Salmas plain", 0, 0, L"Modelled road",
    L"The southern branch approaches the Salmas plain separately from the route to Khoy. This line tests a way through the intervening uplands, where a specific pass has yet to be identified. Compare [[road-east-cas-salmas:The Salmas exit towards Lake Urmia]].",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{44.841,38.396}, {44.835,38.39611}, {44.82722,38.39278}, {44.825,38.39167}, {44.82278,38.38722}, {44.82056,38.37722}, {44.82278,38.36722}, {44.82278,38.35167}, {44.82833,38.34056}, {44.82833,38.33389}, {44.82278,38.325}, {44.81278,38.31278}, {44.80944,38.30944}, {44.804,38.307}},
    });
addReading(L"road-east-geo-mid-salmas", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-mid-salmas", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
}();

[&]() {
easternSection(L"-arabia", L"Arabian caravan routes and the Hauran",
    L"Caravan routes link oases, highland passes and markets. The southern descent towards Aila has uneven evidence. Lines stop where neither the text nor the terrain supports a particular crossing.",
    L"Example · Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1");
group(L"arabia-hauran-west", L"Damascus to Nawa and Adraha", 200, 299, L"Reconstructed corridor",
    L"The western approach avoids the basalt of the Lejja. Third-century testimony helps trace movement south from Nawa. The precise alignment there is disputed.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{36.306,33.51}, {36.30896,33.50075}, {36.30406,33.48425}, {36.2842,33.46697}, {36.27363,33.44686}, {36.25829,33.42365}, {36.25339,33.41256}, {36.25171,33.40147}, {36.25764,33.38239}, {36.26035,33.36305}, {36.25007,33.35308}, {36.2432,33.34642}, {36.23315,33.33172}, {36.20518,33.29379}, {36.18364,33.24959}, {36.16353,33.23541}, {36.14728,33.20408}, {36.1242,33.16592}, {36.12523,33.15689}, {36.10834,33.12234}, {36.10822,33.11254}, {36.10422,33.09398}, {36.10969,33.08126}, {36.10949,33.06414}, {36.09599,33.03231}, {36.06065,32.9913}, {36.05631,32.97953}, {36.05471,32.93209}, {36.04224,32.88916}, {36.03769,32.83766}, {36.03076,32.81929}, {36.03013,32.80355}, {36.02725,32.79193}, {36.03177,32.76029}, {36.02996,32.75518}, {36.02748,32.70774}, {36.05257,32.67431}, {36.08671,32.63532}, {36.10338,32.62632}, {36.10362,32.6189}},
    });
addReading(L"road-east-arabia-hauran-west", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-hauran-east", L"Eastern rim of the Lejja", 100, 299, L"Reconstructed corridor",
    L"The eastern approach to Bostra skirts the lava field and passes through the Suwayda area. The northern alignment is less well fixed.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{36.306,33.51}, {36.32148,33.49929}, {36.33579,33.44788}, {36.34107,33.44353}, {36.36149,33.4173}, {36.36771,33.40559}, {36.37445,33.40186}, {36.37652,33.39823}, {36.37435,33.39346}, {36.37628,33.38478}, {36.38258,33.3806}, {36.38345,33.37815}, {36.38152,33.35818}, {36.3855,33.34253}, {36.38526,33.32135}, {36.40243,33.28266}, {36.40762,33.27541}, {36.41062,33.26131}, {36.42824,33.23788}, {36.447,33.21995}, {36.45208,33.21176}, {36.4667,33.19902}, {36.47323,33.19083}, {36.48257,33.18578}, {36.48791,33.18354}, {36.49536,33.17483}, {36.49854,33.17377}, {36.50086,33.16846}, {36.51106,33.15942}, {36.51635,33.15206}, {36.53117,33.11858}, {36.53179,33.11433}, {36.52329,33.10034}, {36.52319,33.09588}, {36.52609,33.08541}, {36.53158,33.07609}, {36.55594,33.04437}, {36.57416,33.03366}, {36.58398,33.01788}, {36.59207,33.01124}, {36.59307,33.00859}, {36.58955,33.00189}, {36.58982,32.98822}, {36.59632,32.98046}, {36.60508,32.94603}, {36.60295,32.91161}, {36.59909,32.9032}, {36.59719,32.90048}, {36.5965,32.88352}, {36.58419,32.84546}, {36.57639,32.82884}, {36.57843,32.79316}, {36.57911,32.78263}, {36.57567,32.76303}, {36.56654,32.7148}, {36.56529,32.70708}, {36.55675,32.7039}, {36.51187,32.58177}, {36.48916,32.53421}, {36.48362,32.52647}, {36.48,32.52}},
    });
addReading(L"road-east-arabia-hauran-east", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-phaena", L"The basalt crossing at Phaena", 100, 299, L"Road evidence",
    L"Milestones support a transverse route through the lava field. It branches from the western road near Kisweh and rejoins the eastern approach near Suwayda.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{36.25007,33.35308}, {36.25489,33.33496}, {36.26128,33.32498}, {36.29172,33.30057}, {36.30266,33.27758}, {36.30767,33.27079}, {36.30924,33.26684}, {36.30896,33.25175}, {36.30659,33.2391}, {36.31129,33.22727}, {36.38517,33.1435}, {36.39405,33.13582}, {36.39263,33.13094}, {36.40132,33.12453}, {36.40402,33.12056}, {36.4037,33.11713}, {36.42276,33.08485}, {36.42716,33.0727}, {36.43248,33.0648}, {36.43878,33.04565}, {36.44232,33.04308}, {36.46089,33.00866}, {36.47038,32.98146}, {36.46946,32.96979}, {36.46414,32.96189}, {36.46658,32.95361}, {36.55404,32.72133}, {36.55675,32.7039}},
    });
addReading(L"road-east-arabia-phaena", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-adraha", L"Adraha to Bostra", 100, 299, L"Road evidence",
    L"This eastward link allows travellers on the western road from Damascus to reach Bostra. The window marks the Roman context of the comparison.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{36.10362,32.6189}, {36.11204,32.61833}, {36.12128,32.62025}, {36.16159,32.60184}, {36.16891,32.60071}, {36.18103,32.59317}, {36.20829,32.58219}, {36.23135,32.56934}, {36.25396,32.5629}, {36.30091,32.55628}, {36.31621,32.5522}, {36.40219,32.5407}, {36.48,32.52}},
    });
addReading(L"road-east-arabia-adraha", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-gerasa", L"Adraha through Gerasa to Philadelphia", 100, 299, L"Reconstructed corridor",
    L"The western highway turns towards Gerasa, then south towards the site of Amman. The approach from Adraha includes reconstructed sections.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{36.10362,32.6189}, {36.10338,32.61611}, {36.1007,32.61384}, {36.10006,32.61004}, {36.05936,32.59499}, {36.04953,32.58245}, {36.03253,32.5323}, {35.99728,32.48537}, {35.96425,32.45151}, {35.95574,32.43467}, {35.94969,32.42651}, {35.9472,32.40476}, {35.95208,32.39519}, {35.94615,32.38814}, {35.94779,32.38085}, {35.94411,32.3777}, {35.93551,32.377}, {35.92427,32.36338}, {35.91931,32.36106}, {35.91345,32.35171}, {35.91242,32.34365}, {35.90384,32.33725}, {35.89539,32.33501}, {35.88909,32.33042}, {35.89186,32.32256}, {35.89008,32.30584}, {35.89269,32.30154}, {35.8946,32.28575}, {35.89344,32.28258}, {35.89174,32.27931}, {35.88928,32.26662}, {35.88991,32.26134}, {35.88575,32.25455}, {35.88503,32.24639}, {35.88726,32.24088}, {35.88534,32.23669}, {35.88841,32.235}, {35.89303,32.22692}, {35.88922,32.21735}, {35.89381,32.21198}, {35.88424,32.1894}, {35.88374,32.18391}, {35.88589,32.18048}, {35.89562,32.17484}, {35.89727,32.17134}, {35.90618,32.17026}, {35.91277,32.16091}, {35.91021,32.1602}, {35.90396,32.15348}, {35.90504,32.14575}, {35.90703,32.14543}, {35.91511,32.13176}, {35.91353,32.12439}, {35.91878,32.11053}, {35.91386,32.10389}, {35.91733,32.10047}, {35.92653,32.0963}, {35.92725,32.09268}, {35.93295,32.09029}, {35.93004,32.08771}, {35.92686,32.08065}, {35.92254,32.07779}, {35.92034,32.0688}, {35.91385,32.0617}, {35.90797,32.0401}, {35.90899,32.03501}, {35.92001,32.02635}, {35.92143,32.02155}, {35.9183,32.01577}, {35.92003,32.00644}, {35.91777,32.00092}, {35.91881,31.99665}, {35.91697,31.98715}, {35.9189,31.9774}, {35.92356,31.97054}, {35.92618,31.96214}, {35.93211,31.95875}, {35.9359,31.95133}},
    });
addReading(L"road-east-arabia-gerasa", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-bostra-gerasa", L"Gerasa and the Bostra junction", 100, 299, L"Reconstructed corridor",
    L"An eastward branch from Gerasa joins the highway south of Bostra. Its western part is less securely located than the basalt section.",
    L"Habas (Rubin), The Nawa–Dera Road, pp. 139–140", L"https://scriptaclassica.org/index.php/sci/article/download/4401/3891#page=1",
    {
        {{35.89269,32.30154}, {35.9018,32.30664}, {35.91165,32.30786}, {35.92273,32.30166}, {35.92312,32.30007}, {35.92907,32.30007}, {35.93065,32.30825}, {35.93317,32.31186}, {35.94681,32.3094}, {35.95039,32.30733}, {35.95374,32.30893}, {35.96097,32.30846}, {35.96567,32.31273}, {35.97233,32.3125}, {35.97437,32.32145}, {35.98558,32.32097}, {35.98861,32.31807}, {35.9915,32.31855}, {35.99868,32.31299}, {36.00665,32.31175}, {36.01346,32.31547}, {36.03198,32.31484}, {36.0365,32.3163}, {36.05528,32.31636}, {36.08837,32.32101}, {36.09284,32.32311}, {36.11318,32.32929}, {36.14922,32.33108}, {36.20177,32.34441}, {36.27408,32.38457}, {36.28486,32.38856}, {36.31002,32.40633}, {36.33259,32.41733}, {36.38232,32.44529}},
    });
addReading(L"road-east-arabia-bostra-gerasa", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-thantia", L"Via Nova across the basalt plain", 111, 114, L"Road evidence",
    L"Milestones record a road project from the Syrian frontier to the Red Sea. The guide follows the descent from Bostra through Thantia towards the springs near Zarqa and Philadelphia.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{36.48,32.52}, {36.48275,32.51796}, {36.47539,32.51614}, {36.47142,32.51245}, {36.45478,32.50405}, {36.41073,32.46479}, {36.38232,32.44529}, {36.35451,32.39504}, {36.34155,32.38163}, {36.27778,32.32216}, {36.22944,32.27031}, {36.22202,32.26272}, {36.22171,32.24854}, {36.21879,32.2336}, {36.20846,32.21766}, {36.18874,32.19386}, {36.16732,32.17891}, {36.15367,32.16597}, {36.14475,32.16413}, {36.13822,32.155}, {36.12303,32.14894}, {36.1079,32.13855}, {36.10974,32.13464}, {36.11934,32.1261}, {36.12074,32.12017}, {36.1188,32.11048}, {36.11405,32.09344}, {36.1075,32.08134}, {36.09864,32.07287}, {36.09242,32.06088}, {36.08684,32.05559}, {36.08716,32.04537}, {36.08696,32.02731}, {36.07882,32.02204}, {36.07813,32.01837}, {36.07011,32.01505}, {36.06793,32.01035}, {36.06048,32.0076}, {36.05629,32.00925}, {36.05273,32.00843}, {36.04647,32.00603}, {36.04007,32.00074}, {36.02833,31.996}, {36.0212,31.99554}, {36.00418,31.98969}, {35.99258,31.9824}, {35.98741,31.98161}, {35.97754,31.97616}, {35.97147,31.96904}, {35.96525,31.96813}, {35.95535,31.95438}, {35.93911,31.95291}, {35.9359,31.95133}},
    });
addReading(L"road-east-arabia-thantia", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-madaba", L"The Madaba plateau road", 111, 114, L"Reconstructed corridor",
    L"South of Philadelphia the corridor approaches Esbus and Madaba. The section towards Dibon is much better located than the first approach from the north.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{35.9359,31.95133}, {35.92912,31.94449}, {35.92922,31.9386}, {35.93765,31.92712}, {35.93902,31.9132}, {35.93696,31.9049}, {35.93847,31.89648}, {35.93446,31.88926}, {35.93128,31.8741}, {35.92622,31.8609}, {35.92309,31.8577}, {35.91755,31.84413}, {35.88239,31.81925}, {35.85922,31.8138}, {35.84559,31.81802}, {35.83482,31.81748}, {35.8171,31.80712}, {35.80807,31.799}, {35.8059,31.77935}, {35.80009,31.76514}, {35.79639,31.74339}, {35.79082,31.73289}, {35.79408,31.71769}, {35.78536,31.67541}, {35.77215,31.64739}, {35.76868,31.63142}, {35.77136,31.6292}, {35.77212,31.62593}, {35.76085,31.6}, {35.76039,31.58978}, {35.76444,31.58186}, {35.76209,31.58022}, {35.76044,31.57181}, {35.76175,31.56985}, {35.75847,31.56808}, {35.75954,31.56089}, {35.76389,31.55656}, {35.76274,31.55545}, {35.76442,31.55047}, {35.76239,31.54978}, {35.77477,31.54585}, {35.78017,31.53949}, {35.78444,31.5294}, {35.78621,31.51648}, {35.78343,31.51006}, {35.78374,31.50174}, {35.77997,31.4997}},
    });
addReading(L"road-east-arabia-madaba", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-mujib", L"Dibon across Wadi Mujib", 111, 114, L"Reconstructed corridor",
    L"The deep gorge interrupts the plateau between Dibon and Areopolis. Its descent and ascent are reconstructed. The branch at the southern end leads towards Karak.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{35.77997,31.4997}, {35.77989,31.49456}, {35.77862,31.47628}, {35.78136,31.47418}, {35.78133,31.46869}, {35.78349,31.4683}, {35.78304,31.46681}, {35.78485,31.46704}, {35.78606,31.46437}, {35.79311,31.46433}, {35.80033,31.46113}, {35.79928,31.45785}, {35.80146,31.45704}, {35.80282,31.45212}, {35.80094,31.45008}, {35.80168,31.44552}, {35.79805,31.44383}, {35.79451,31.43857}, {35.7947,31.43584}, {35.79661,31.43714}, {35.79037,31.4281}, {35.75387,31.38686}, {35.74337,31.37277}, {35.74114,31.36461}, {35.7404,31.3462}, {35.74372,31.3088}, {35.7395,31.2741}, {35.736,31.27202}, {35.73843,31.26846}, {35.73598,31.2499}, {35.73815,31.23512}, {35.73769,31.19636}, {35.73942,31.18354}, {35.73659,31.17807}, {35.73814,31.17269}, {35.73014,31.16994}},
        {{35.73014,31.16994}, {35.7178,31.17375}, {35.71333,31.17847}, {35.70795,31.18029}, {35.7032,31.17964}, {35.70802,31.18316}, {35.7057,31.18434}},
    });
addReading(L"road-east-arabia-mujib", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-hasa", L"The Wadi Hasa crossing and Petra", 111, 114, L"Reconstructed corridor",
    L"The road continues across Wadi Hasa to the uplands near Shobak, then descends towards Petra. The steeper northern approaches are reconstructed.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{35.73014,31.16994}, {35.73071,31.16026}, {35.71031,31.1187}, {35.70449,31.10236}, {35.70407,31.0842}, {35.70882,31.05012}, {35.71359,31.03551}, {35.7178,31.02784}, {35.74747,31.00895}, {35.76279,31.00182}, {35.78239,30.98187}, {35.78364,30.97908}, {35.77981,30.97898}, {35.78148,30.97811}, {35.77772,30.9748}, {35.77825,30.97049}, {35.77368,30.96928}, {35.77427,30.96235}, {35.77193,30.95589}, {35.77288,30.95389}, {35.77068,30.94963}, {35.77176,30.94784}, {35.77579,30.94696}, {35.77437,30.94412}, {35.77632,30.93973}, {35.77365,30.93913}, {35.7742,30.93493}, {35.77294,30.9355}, {35.77103,30.93373}, {35.77233,30.92779}, {35.76922,30.92941}, {35.76684,30.92684}, {35.76306,30.92584}, {35.75873,30.92097}, {35.76065,30.91423}, {35.75581,30.89473}, {35.76496,30.87143}, {35.76079,30.85778}, {35.76214,30.85314}, {35.76,30.84703}, {35.76392,30.83764}, {35.76073,30.83231}, {35.75913,30.83531}, {35.74899,30.82297}, {35.75031,30.81943}, {35.74781,30.8057}, {35.74023,30.78626}, {35.72613,30.76367}, {35.72592,30.75956}, {35.72873,30.75514}, {35.7266,30.75041}, {35.72327,30.74733}, {35.7248,30.74218}, {35.72278,30.73864}, {35.72419,30.72948}, {35.71903,30.71925}, {35.71336,30.71223}, {35.70742,30.70971}, {35.69349,30.70781}, {35.69423,30.70001}, {35.69101,30.69941}, {35.68554,30.68689}, {35.67609,30.68102}, {35.66451,30.66696}, {35.65691,30.64866}, {35.65147,30.63009}, {35.6497,30.60895}, {35.64395,30.60282}, {35.63739,30.58332}, {35.6284,30.55924}, {35.6282,30.54102}, {35.61753,30.53155}, {35.60533,30.52905}, {35.59992,30.53183}, {35.58155,30.52486}, {35.57661,30.52102}, {35.57216,30.5185}, {35.56191,30.51693}, {35.55746,30.51784}, {35.55472,30.52113}, {35.5501,30.52189}, {35.54158,30.51928}, {35.53589,30.51551}, {35.53119,30.51162}, {35.52704,30.50164}, {35.52324,30.46755}, {35.52547,30.45154}, {35.5191,30.44049}, {35.50358,30.40346}, {35.50317,30.39647}, {35.50596,30.39309}, {35.51358,30.3901}, {35.51559,30.38656}, {35.51571,30.38051}, {35.50806,30.36616}, {35.5076,30.36055}, {35.5099,30.35389}, {35.50043,30.34667}, {35.49991,30.33601}, {35.49422,30.33226}, {35.49232,30.32872}, {35.48919,30.33072}, {35.49392,30.32635}, {35.48371,30.32201}, {35.48228,30.31798}, {35.47495,30.3261}, {35.46953,30.32497}, {35.467,30.32159}, {35.46231,30.32091}, {35.4592,30.32116}, {35.45685,30.32344}, {35.45136,30.32248}, {35.44752,30.32468}, {35.44674,30.32845}, {35.444,30.329}},
    });
addReading(L"road-east-arabia-hasa", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-auara", L"Petra to the wells at Auara", 111, 114, L"Reconstructed corridor",
    L"South of Petra the road crosses high ground and reaches Auara at Humayma. The guide preserves the bend near Zodocatha. Milestones are scarce in this southern sector.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{35.444,30.329}, {35.44674,30.32845}, {35.44752,30.32468}, {35.45136,30.32248}, {35.45685,30.32344}, {35.4592,30.32116}, {35.46231,30.32091}, {35.467,30.32159}, {35.46953,30.32497}, {35.47495,30.3261}, {35.48228,30.31798}, {35.48371,30.32201}, {35.49392,30.32635}, {35.49764,30.32376}, {35.50327,30.29856}, {35.50774,30.2938}, {35.50902,30.28881}, {35.50758,30.28555}, {35.50973,30.27864}, {35.50702,30.25905}, {35.50801,30.25394}, {35.52382,30.23356}, {35.53303,30.23013}, {35.53098,30.22594}, {35.5328,30.2238}, {35.52841,30.21352}, {35.53016,30.21157}, {35.52925,30.20972}, {35.53283,30.20617}, {35.5314,30.20243}, {35.52258,30.19127}, {35.51549,30.19123}, {35.51258,30.18835}, {35.51444,30.18641}, {35.51137,30.18426}, {35.50346,30.16959}, {35.49436,30.16233}, {35.49438,30.14486}, {35.48591,30.12458}, {35.48633,30.11608}, {35.47809,30.11265}, {35.47527,30.10491}, {35.4734,30.09467}, {35.47386,30.09017}, {35.47719,30.08771}, {35.47688,30.08575}, {35.4705,30.07906}, {35.46471,30.07621}, {35.46063,30.06817}, {35.46147,30.06327}, {35.46475,30.05861}, {35.47669,30.05162}, {35.47739,30.04809}, {35.47371,30.03728}, {35.47172,30.035}, {35.46425,30.03305}, {35.46026,30.03031}, {35.45483,30.0309}, {35.45191,30.02838}, {35.44768,30.03018}, {35.44572,30.02827}, {35.43836,30.02954}, {35.44264,30.03354}, {35.44248,30.03523}, {35.44082,30.03301}, {35.42486,30.03449}, {35.42025,30.03319}, {35.41603,30.02523}, {35.41876,30.01763}, {35.42297,30.01643}, {35.42177,30.01517}, {35.41544,30.00291}, {35.41042,30.00073}, {35.4094,29.99702}, {35.40212,29.99269}, {35.39579,29.98644}, {35.39208,29.97842}, {35.38564,29.97463}, {35.38047,29.97767}, {35.37005,29.97709}, {35.3481,29.9532}},
    });
addReading(L"road-east-arabia-auara", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-aila", L"Descent to Aila", 111, 114, L"Road evidence",
    L"The route leaves the high desert, then descends by Wadi Yitm towards the gulf. The endpoint is the port area. The road project dates cannot identify a quay.",
    L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4",
    {
        {{35.3481,29.9532}, {35.34212,29.94552}, {35.33888,29.92683}, {35.33997,29.92029}, {35.33704,29.9066}, {35.33466,29.90268}, {35.33428,29.89246}, {35.33168,29.88991}, {35.33083,29.87773}, {35.33674,29.86342}, {35.33713,29.84997}, {35.3341,29.8404}, {35.32869,29.83132}, {35.30866,29.80377}, {35.30201,29.78019}, {35.29414,29.76268}, {35.28042,29.71883}, {35.25775,29.68624}, {35.23439,29.66069}, {35.22162,29.6523}, {35.21223,29.64262}, {35.20276,29.63847}, {35.2032,29.63138}, {35.19968,29.62697}, {35.19593,29.61628}, {35.19,29.6132}, {35.18584,29.60729}, {35.17635,29.59276}, {35.17539,29.58802}, {35.17164,29.58424}, {35.17097,29.57966}, {35.1697,29.57789}, {35.16565,29.57727}, {35.16122,29.56896}, {35.15444,29.56608}, {35.14971,29.56158}, {35.14707,29.55488}, {35.13997,29.54731}, {35.13612,29.54473}, {35.12815,29.54637}, {35.12425,29.55676}, {35.11917,29.56048}, {35.11377,29.55828}, {35.10893,29.5622}, {35.1071,29.56205}, {35.10138,29.55791}, {35.09566,29.55786}, {35.07993,29.56365}, {35.08012,29.56787}, {35.07485,29.57206}, {35.06217,29.57249}, {35.04364,29.56731}, {35.01621,29.54952}, {35.003,29.529}},
    });
addReading(L"road-east-arabia-aila", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-araba", L"Petra to Moa across the Arabah", -100, 100, L"Reconstructed corridor",
    L"The Nabataean camel track and the later built descent have different histories. This is one possible westward passage to the caravan station at Moa.",
    L"Ben David, Proceedings of the Seminar for Arabian Studies 42 (2012), pp. 17–27", L"https://www.archaeopresspublishing.com/ojs/index.php/PSAS/article/view/1747",
    {
        {{35.444,30.329}, {35.44038,30.33033}, {35.44611,30.33434}, {35.44765,30.33821}, {35.45262,30.34049}, {35.45156,30.34247}, {35.45694,30.3474}, {35.45533,30.34814}, {35.45608,30.35316}, {35.45142,30.35856}, {35.4518,30.36201}, {35.44548,30.3604}, {35.44159,30.36092}, {35.44037,30.36251}, {35.43469,30.36282}, {35.43244,30.36707}, {35.42968,30.36766}, {35.42825,30.36962}, {35.42976,30.37127}, {35.42932,30.37458}, {35.42229,30.37478}, {35.42663,30.37693}, {35.42898,30.38032}, {35.42466,30.39228}, {35.42282,30.3913}, {35.42018,30.39247}, {35.41464,30.39045}, {35.41409,30.38539}, {35.40726,30.37907}, {35.4075,30.37576}, {35.40382,30.37621}, {35.40261,30.3738}, {35.39961,30.36371}, {35.40103,30.35943}, {35.39382,30.35476}, {35.38578,30.35852}, {35.37879,30.35818}, {35.37767,30.36107}, {35.372,30.36289}, {35.36183,30.36929}, {35.34829,30.36797}, {35.3361,30.3637}, {35.32774,30.36349}, {35.32389,30.35815}, {35.32036,30.3574}, {35.32068,30.36812}, {35.316,30.39425}, {35.30095,30.39854}, {35.27635,30.40846}, {35.26091,30.41841}, {35.23467,30.43227}, {35.22764,30.4344}, {35.21816,30.44507}, {35.20459,30.45406}, {35.20253,30.45702}, {35.20287,30.46021}, {35.20073,30.46189}, {35.18795,30.4646}, {35.18453,30.4687}, {35.1848,30.48524}, {35.18229,30.49381}, {35.17897,30.49682}, {35.1702,30.49729}, {35.16743,30.49986}, {35.15592,30.50102}, {35.14233,30.51019}, {35.14721,30.52393}, {35.1499,30.52721}, {35.15315,30.52833}, {35.16033,30.53913}},
    });
addReading(L"road-east-arabia-araba", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-ramon", L"Moa to Oboda through Makhtesh Ramon", 150, 300, L"Road evidence",
    L"Built stretches and milestone stations survive in the basin and on the plateau above. Their dating is debated. The Roman window follows the later interpretation of the masonry.",
    L"Ben David, Proceedings of the Seminar for Arabian Studies 42 (2012), pp. 17–27", L"https://www.archaeopresspublishing.com/ojs/index.php/PSAS/article/view/1747",
    {
        {{35.16033,30.53913}, {35.14755,30.53985}, {35.14484,30.54256}, {35.14666,30.54381}, {35.14484,30.54615}, {35.14261,30.54479}, {35.13949,30.54589}, {35.13839,30.54237}, {35.13177,30.54329}, {35.12345,30.54844}, {35.12151,30.54691}, {35.11694,30.54681}, {35.10477,30.54928}, {35.0984,30.55459}, {35.09217,30.55368}, {35.0898,30.55481}, {35.08682,30.56094}, {35.07771,30.56607}, {35.07293,30.56654}, {35.06062,30.56359}, {35.05065,30.56687}, {35.04433,30.57106}, {35.04286,30.57551}, {35.03168,30.57402}, {35.02683,30.57751}, {35.02278,30.57738}, {35.00942,30.57348}, {35.0054,30.57994}, {34.99795,30.58423}, {34.98332,30.58347}, {34.98166,30.58789}, {34.97509,30.59056}, {34.97009,30.58865}, {34.96703,30.58917}, {34.96446,30.58704}, {34.96285,30.58776}, {34.96417,30.59233}, {34.95897,30.59329}, {34.95718,30.59805}, {34.9546,30.59858}, {34.95203,30.6039}, {34.94971,30.60342}, {34.94619,30.60521}, {34.94218,30.60367}, {34.93977,30.60455}, {34.93179,30.61511}, {34.92487,30.63209}, {34.92376,30.63782}, {34.93204,30.66649}, {34.92887,30.67316}, {34.92888,30.67886}, {34.92535,30.68487}, {34.92855,30.68876}, {34.926,30.69194}, {34.92126,30.69324}, {34.91701,30.70018}, {34.91274,30.69987}, {34.90548,30.70382}, {34.89861,30.70371}, {34.89449,30.70676}, {34.88771,30.70802}, {34.89055,30.71023}, {34.88847,30.71362}, {34.88931,30.71734}, {34.88755,30.71849}, {34.88903,30.72271}, {34.88531,30.7238}, {34.88449,30.7277}, {34.88179,30.72621}, {34.87469,30.73027}, {34.87114,30.73026}, {34.86691,30.73377}, {34.86391,30.73207}, {34.8498,30.72986}, {34.81604,30.75073}, {34.80724,30.7539}, {34.80273,30.76194}, {34.80286,30.7671}, {34.79899,30.77436}, {34.78514,30.78993}, {34.77582,30.79505}, {34.77366,30.79421}},
    });
addReading(L"road-east-arabia-ramon", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-gaza", L"Oboda to Gaza via Elusa", 70, 79, L"Reconstructed corridor",
    L"The road descends from the Negev highlands through Elusa towards the Mediterranean. Pliny gives Gaza as a terminus, leaving the individual intervening stages unnamed.",
    L"Pliny, Natural History 12.63–65", L"https://penelope.uchicago.edu/Holland/pliny12.html",
    {
        {{34.77366,30.79421}, {34.77042,30.79322}, {34.76774,30.79471}, {34.76479,30.79979}, {34.75981,30.81294}, {34.75178,30.82488}, {34.74833,30.82664}, {34.74819,30.83045}, {34.74025,30.8315}, {34.73886,30.83519}, {34.72782,30.84456}, {34.7307,30.85474}, {34.73635,30.85754}, {34.74353,30.86521}, {34.74595,30.87207}, {34.75148,30.88063}, {34.75515,30.89164}, {34.75058,30.89674}, {34.74968,30.90133}, {34.74529,30.90256}, {34.73685,30.89704}, {34.73322,30.89713}, {34.73318,30.90099}, {34.73131,30.9029}, {34.72839,30.90342}, {34.72503,30.90706}, {34.71161,30.911}, {34.71011,30.91719}, {34.70398,30.91832}, {34.70102,30.922}, {34.70284,30.92454}, {34.71907,30.92535}, {34.72171,30.92762}, {34.71372,30.93275}, {34.70659,30.93228}, {34.70216,30.93407}, {34.70273,30.94035}, {34.69569,30.94974}, {34.69457,30.96384}, {34.6997,30.99698}, {34.69674,31.00076}, {34.69599,31.01713}, {34.68975,31.02312}, {34.67725,31.05757}, {34.66231,31.06934}, {34.65293,31.08312}, {34.65512,31.09686}, {34.64357,31.09845}, {34.64062,31.10732}, {34.62514,31.13399}, {34.61582,31.14517}, {34.60668,31.1517}, {34.58393,31.19086}, {34.572,31.1985}, {34.56231,31.21174}, {34.55075,31.23243}, {34.54515,31.27662}, {34.53378,31.30347}, {34.50693,31.35419}, {34.50189,31.3939}, {34.50171,31.40882}, {34.50339,31.41329}, {34.50115,31.4215}, {34.49406,31.43194}, {34.48735,31.44648}, {34.458,31.511}},
    });
addReading(L"road-east-arabia-gaza", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-udruh", L"Udruh and the eastern approach to Petra", -100, 100, L"Reconstructed corridor",
    L"Tracks arriving from the Hijaz could turn west at Udruh. The line joins the Petra approach above the city. Its junction is a geographical approximation.",
    L"Abudanah, Settlement Patterns and Military Organisation, pp. 128–133", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{35.5957,30.32907}, {35.56734,30.32564}, {35.5419,30.32467}, {35.53216,30.32088}, {35.51673,30.32078}, {35.513,30.32233}, {35.50813,30.32071}, {35.49764,30.32376}},
    });
addReading(L"road-east-arabia-udruh", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"arabia-mudawwara", L"Tabuk through Mudawwara to Udruh", -100, 100, L"Reconstructed corridor",
    L"One published alternative follows the eastern edge of the Hisma towards Maan. Other caravans could have entered the highlands farther west. Neither the wells nor the itinerary fixes a single track.",
    L"Abudanah, Settlement Patterns and Military Organisation, pp. 128–133", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{36.565,28.398}, {36.542,28.487}, {36.509,28.59}, {36.485,28.712}, {36.394,28.819}, {36.32,28.956}, {36.23,29.095}, {36.167,29.224}, {36.103,29.33}, {36.058,29.476}, {36.009,29.566}, {35.965,29.695}, {35.906,29.835}, {35.877,30.005}, {35.799,30.134}, {35.734,30.197}, {35.649,30.247}, {35.5957,30.32907}},
    });
group(L"arabia-hijaz", L"Hegra towards Tabuk", -100, 100, L"Reconstructed corridor",
    L"Caravan traffic linked the oasis with the north. The two approaches leave the disputed middle section open. The later railway cannot establish an ancient path.",
    L"Abudanah, Settlement Patterns and Military Organisation, pp. 128–133", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{37.9523,26.7982}, {37.933,26.85}, {37.874,26.942}, {37.814,27.013}, {37.736,27.092}, {37.674,27.192}, {37.583,27.284}, {37.482,27.369}},
        {{36.97,27.893}, {36.88,27.961}, {36.804,28.04}, {36.742,28.153}, {36.646,28.26}, {36.591,28.355}, {36.565,28.398}},
    });
group(L"arabia-dumat", L"Bostra and the Wadi Sirhan corridor", -100, 100, L"Reconstructed corridor",
    L"The comparison follows the approach to Azraq and the long depression towards Dumata. Its water sources allowed several alternatives. The gap marks the poorly constrained desert stretch.",
    L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2",
    {
        {{36.48,32.52}, {36.532,32.443}, {36.598,32.349}, {36.646,32.217}, {36.723,32.113}, {36.735,31.997}, {36.825,31.875}, {36.895,31.782}, {36.942,31.652}, {37.051,31.521}, {37.161,31.432}, {37.302,31.389}, {37.38,31.328}, {37.489,31.288}, {37.68,31.191}, {37.88,31.119}},
        {{38.285,30.991}, {38.424,30.913}, {38.57,30.816}, {38.71,30.67}, {38.868,30.546}, {38.999,30.495}, {39.15,30.431}, {39.275,30.31}, {39.372,30.186}, {39.5,30.029}, {39.663,29.904}, {39.776,29.83}, {39.88222,29.80321}},
    });
group(L"arabia-bayir", L"The three camps east of Bayir", 106, 106, L"Reconstructed corridor",
    L"Three temporary camps suggest movement east-southeast from the wells. An association with the events of 106 is a hypothesis. The guide stops well before the proposed objective at Dumata.",
    L"Fradley et al., Antiquity 97 (2023), fig. 1", L"https://www.cambridge.org/core/journals/antiquity/article/lost-campaign-new-evidence-of-roman-temporary-camps-in-northern-arabia/538421A1D1F89C6EA23F1B757D08CB91",
    {
        {{36.68016,30.76196}, {36.765,30.742}, {36.86,30.695}, {36.975,30.666}, {37.103,30.612}, {37.233,30.573}, {37.337,30.529}, {37.439,30.482}, {37.53,30.46}, {37.642,30.417}, {37.77,30.386}, {37.891,30.33}},
    });
group(L"arabia-tayma-north", L"Dumata to Tayma", -100, 100, L"Reconstructed corridor",
    L"A published caravan network links the two oases. The strokes point into the desert from each end, leaving the interior camps and precise crossing unknown.",
    L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2",
    {
        {{39.88222,29.80321}, {39.786,29.752}, {39.678,29.609}, {39.551,29.466}, {39.485,29.351}, {39.42,29.209}, {39.318,29.097}},
        {{38.987,28.324}, {38.877,28.202}, {38.776,28.034}, {38.72,27.931}, {38.641,27.823}, {38.607,27.731}, {38.55,27.6219}},
    });
group(L"arabia-tayma-dedan", L"Tayma and Dedan in the Harran stele", -552, -552, L"Reconstructed corridor",
    L"Both oases appear in the account of Nabonidus. The comparison follows the southwestward approach to the oasis valley. The list cannot establish the order or exact route of his movements.",
    L"Personal Names in Cuneiform Texts from Babylonia, Harran stele no. 47", L"https://www.cambridge.org/core/books/personal-names-in-cuneiform-texts-from-babylonia-c-750100-bce/nonbabylonian-names/D3B399720C410687B376CCC62DC683B0",
    {
        {{38.55,27.6219}, {38.491,27.557}, {38.467,27.464}, {38.435,27.337}, {38.37,27.214}, {38.258,27.116}, {38.171,27.021}, {38.06,26.965}, {37.988,26.871}, {37.943,26.808}, {37.932,26.733}, {37.94,26.67}, {37.92284,26.61269}},
    });
group(L"arabia-dedan", L"Dedan and Hegra", -100, 100, L"Reconstructed corridor",
    L"The two settlements occupy different parts of the same oasis. Short curves reflect the valley floor and the approaches around sandstone outcrops.",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{37.92284,26.61269}, {37.9321,26.6282}, {37.9386,26.649}, {37.937,26.67}, {37.93,26.693}, {37.931,26.715}, {37.937,26.741}, {37.949,26.762}, {37.953,26.779}, {37.9523,26.7982}},
    });
group(L"arabia-yathrib", L"Yathrib towards Dedan", -100, 100, L"Reconstructed corridor",
    L"The northern oasis sequence is clearer than the approaches from Najran. The sketch leaves a gap across the interior and makes no claim that all caravans followed one valley.",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{39.6163,24.4655}, {39.538,24.514}, {39.427,24.599}, {39.332,24.65}, {39.26,24.762}, {39.213,24.886}, {39.08,24.974}, {38.896,25.049}, {38.716,25.182}, {38.593,25.279}},
        {{38.164,25.899}, {38.091,26.004}, {38.048,26.123}, {38.034,26.248}, {37.983,26.371}, {37.96,26.475}, {37.904,26.536}, {37.92284,26.61269}},
    });
group(L"arabia-qana", L"Qana and the Hajar valley", 1, 100, L"Reconstructed corridor",
    L"Caravans could carry aromatics between the port and Shabwa by the watered Hajar valley. The drawing leaves the uncertain connection across the uplands open.",
    L"Reddy, Arabia and the Indian Ocean, discussion of Qana", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/IndianOcean-Reddy2013a.pdf#page=168",
    {
        {{48.236,13.9922}, {48.252,14.024}, {48.328,14.065}, {48.414,14.109}, {48.512,14.127}, {48.633,14.153}, {48.725,14.199}, {48.806,14.223}, {48.829,14.323}, {48.799,14.397}, {48.754,14.482}, {48.674,14.549}, {48.571,14.581}},
        {{47.563,15.043}, {47.43,15.084}, {47.314,15.133}, {47.193,15.195}, {47.116,15.237}, {47.04,15.302}, {47.026,15.369}},
    });
group(L"arabia-timna", L"Shabwa to Timna", 70, 79, L"Reconstructed corridor",
    L"Pliny associates collection of incense at Sabota with onward traffic through the territory of the Gebbanites. The western approach bends around the desert margin. The checkpoints remain unlocated.",
    L"Pliny, Natural History 12.63–65", L"https://penelope.uchicago.edu/Holland/pliny12.html",
    {
        {{47.026,15.369}, {46.92,15.356}, {46.794,15.375}, {46.646,15.321}, {46.54,15.287}, {46.391,15.272}, {46.239,15.245}, {46.138,15.193}, {46.066,15.118}, {45.954,15.078}, {45.882,15.056}, {45.80508,15.01998}},
    });
group(L"arabia-marib", L"Timna to Marib", 70, 79, L"Reconstructed corridor",
    L"The proposed commercial sequence links the Qatabanian centre with the oasis of Marib. The short line indicates a possible passage between valley mouths.",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{45.80508,15.01998}, {45.777,15.073}, {45.765,15.134}, {45.709,15.194}, {45.614,15.241}, {45.508,15.305}, {45.434,15.368}, {45.4,15.416}, {45.336,15.427}},
    });
group(L"arabia-najran", L"Marib to the oasis of Najran", 70, 79, L"Reconstructed corridor",
    L"The reconstruction turns northwest along the edge of the highlands. It leaves the crossing between the Jawf lowlands and the northern oasis open.",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{45.336,15.427}, {45.277,15.533}, {45.149,15.62}, {45.068,15.716}, {44.998,15.838}, {44.891,15.968}, {44.823,16.083}, {44.762,16.192}},
        {{44.519,16.803}, {44.473,16.931}, {44.405,17.078}, {44.314,17.197}, {44.263,17.288}, {44.212,17.39}, {44.18,17.477}},
    });
group(L"arabia-hima", L"Najran and the wells of Hima", -300, -1, L"Reconstructed corridor",
    L"Access to water made Hima a staging area north of Najran. Inscriptions attest visits over many periods. This comparison concerns the trade of the late first millennium BCE.",
    L"Al-Faw nomination dossier, pp. 43, 92", L"https://whc.unesco.org/document/199119#page=43",
    {
        {{44.18,17.477}, {44.218,17.529}, {44.295,17.582}, {44.361,17.659}, {44.398,17.764}, {44.394,17.869}, {44.426,17.981}, {44.467,18.079}, {44.473,18.166}, {44.45167,18.24861}},
    });
group(L"arabia-faw", L"Hima to Qaryat al-Faw", -300, -1, L"Reconstructed corridor",
    L"The eastern caravan route approaches a narrow gap at the south end of the Tuwaiq ridge. The gap helped concentrate movement along the western edge of the sand sea.",
    L"Al-Faw nomination dossier, pp. 43, 92", L"https://whc.unesco.org/document/199119#page=43",
    {
        {{44.45167,18.24861}, {44.503,18.327}, {44.604,18.441}, {44.678,18.57}, {44.757,18.704}, {44.775,18.816}, {44.819,18.957}, {44.881,19.113}, {44.966,19.233}, {45.035,19.353}, {45.067,19.493}, {45.11,19.592}, {45.132,19.704}, {45.1623,19.79097}},
    });
group(L"arabia-layla", L"Qaryat al-Faw through the Aflaj oases", -50, -25, L"Reconstructed corridor",
    L"A late first-century BCE reconstruction follows the eastern foot of the Tuwaiq towards Layla and the Kharj oasis. The wells used on each journey are unknown.",
    L"Laursen and al-Otaibi §3 on Potts 1988 and Pliny 6.157–159", L"https://doi.org/10.1111/aae.12221",
    {
        {{45.1623,19.79097}, {45.263,19.879}, {45.315,20.046}, {45.438,20.219}, {45.584,20.366}, {45.779,20.536}, {45.958,20.705}, {46.091,20.887}, {46.237,21.08}, {46.368,21.295}, {46.472,21.499}, {46.611,21.732}, {46.692,21.902}, {46.728,22.079}, {46.779,22.284}, {46.826,22.456}, {46.879,22.668}, {46.908,22.884}, {46.981,23.073}, {47.008,23.274}, {47.069,23.47}, {47.127,23.698}, {47.157,23.867}, {47.229,24.009}, {47.312,24.15}},
    });
group(L"arabia-hofuf", L"Al-Kharj and the Hofuf oasis", -50, -25, L"Reconstructed corridor",
    L"A reconstruction based on Pliny links the oases across the sands. Approaches from both ends are shown separately because the actual desert tracks are unknown.",
    L"Laursen and al-Otaibi §3 on Potts 1988 and Pliny 6.157–159", L"https://doi.org/10.1111/aae.12221",
    {
        {{47.312,24.15}, {47.458,24.196}, {47.605,24.26}, {47.738,24.327}, {47.911,24.368}, {48.116,24.454}, {48.271,24.53}},
        {{48.936,24.88}, {49.073,24.938}, {49.223,25.052}, {49.395,25.173}, {49.524,25.257}, {49.613,25.309}, {49.68538,25.35728}},
    });
group(L"arabia-thaj", L"Hofuf towards Thaj", -50, -25, L"Reconstructed corridor",
    L"This reading of Pliny extends the route north to Thaj. The identification of Gerrha remains disputed. No road is drawn across the marshes to Charax.",
    L"Laursen and al-Otaibi §3 on Potts 1988 and Pliny 6.157–159", L"https://doi.org/10.1111/aae.12221",
    {
        {{49.68538,25.35728}, {49.647,25.433}, {49.567,25.51}, {49.474,25.635}, {49.415,25.779}, {49.287,25.954}, {49.177,26.104}, {49.088,26.258}, {48.989,26.395}, {48.902,26.559}, {48.803,26.712}, {48.7266,26.8778}},
    });
group(L"arabia-shisr", L"Shisr and the Dhofar hinterland", -200, -101, L"Reconstructed corridor",
    L"A fortified oasis supplied water for caravans moving between the inland incense country and the coast. The date refers to the Iron Age fort. The mountain crossing remains open.",
    L"ICOMOS, The Land of Frankincense, Shisr and Sumhuram", L"https://whc.unesco.org/archive/advisory_body_evaluation/1010.pdf#page=2",
    {
        {{53.65,18.253}, {53.694,18.173}, {53.752,18.11}, {53.817,18.009}, {53.863,17.906}, {53.912,17.789}, {53.955,17.686}, {54.007,17.592}, {54.04,17.473}, {54.104,17.389}},
        {{54.3,17.192}, {54.355,17.14}, {54.386,17.102}, {54.418,17.083}, {54.425,17.06}, {54.43415,17.03892}},
    });
group(L"geo-four-hegra-tabuk", L"Across the northern Hijaz towards Tabuk", 0, 0, L"Modelled road",
    L"One reconstruction takes caravans north from the oasis of Hegra towards Tabuk. The dots test a passage between the two approaches. The later railway and pilgrimage route cannot establish where ancient travellers crossed the uplands. Compare [[road-east-arabia-hijaz:Hegra towards Tabuk]].",
    L"Abudanah, Settlement Patterns and Military Organisation, pp. 128–133", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{37.482,27.369}, {37.45667,27.38556}, {37.42556,27.42333}, {37.41667,27.44556}, {37.37444,27.48333}, {37.36556,27.49889}, {37.24778,27.62111}, {37.23889,27.62556}, {37.23222,27.63444}, {37.20778,27.65667}, {37.15667,27.68333}, {37.12333,27.71222}, {37.08333,27.73889}, {37.07444,27.75667}, {37.06333,27.76778}, {37.05,27.79444}, {37.01444,27.83667}, {37.00778,27.85}, {37.00111,27.85667}, {36.99667,27.86778}, {36.99222,27.87}, {36.98778,27.87889}, {36.97889,27.88333}, {36.97667,27.88111}, {36.97444,27.88556}, {36.97,27.88778}, {36.97,27.893}},
    });
addReading(L"road-east-geo-four-hegra-tabuk", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-hegra-tabuk", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-sirhan", L"Along the Wadi Sirhan depression", 0, 0, L"Modelled road",
    L"The broad depression of Wadi Sirhan leads southeast from the Azraq region towards Dumata. This comparison follows one possible line within the low ground. The choice of wells and the season could have changed the route. Compare [[road-east-arabia-dumat:Bostra and the Wadi Sirhan corridor]].",
    L"Dolinka, Aila (2003), fig. 45 after Young, and Abudanah, pp. 133–134", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{37.88,31.119}, {37.91667,31.10556}, {37.94778,31.09}, {37.97,31.08778}, {38.01,31.06778}, {38.02556,31.06556}, {38.09222,31.03222}, {38.09667,31.03222}, {38.14111,31.01}, {38.17,30.99889}, {38.19889,30.99889}, {38.23222,30.99222}, {38.285,30.991}},
    });
addReading(L"road-east-geo-four-sirhan", L"", L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2");
addReading(L"road-east-geo-four-sirhan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-sirhan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-dumata-tayma", L"Desert approaches between Dumata and Tayma", 0, 0, L"Modelled road",
    L"A reconstruction of caravan traffic places Tayma on a route towards the Jawf oases. The line tests the roughly 92 km gap between the two approaches. Neither the dune crossings nor the watering places are securely located. Compare [[road-east-arabia-tayma-north:Dumata to Tayma]].",
    L"P. Alpass, The Religious Life of Nabataea (2013), ch. 3, pp. 111–112", L"https://books.google.com/books?id=gLUEOJ-LGc0C&pg=PA111",
    {
        {{39.318,29.097}, {39.29556,29.04667}, {39.29556,29.03778}, {39.29111,29.02889}, {39.29111,29.01111}, {39.26444,28.95778}, {39.26444,28.94444}, {39.26,28.93111}, {39.19778,28.80222}, {39.19778,28.79333}, {39.16667,28.73111}, {39.16667,28.71778}, {39.14889,28.68222}, {39.14889,28.67333}, {39.14,28.65556}, {39.14,28.64222}, {39.11333,28.58}, {39.11333,28.57111}, {38.99333,28.33111}, {38.987,28.324}},
    });
addReading(L"road-east-geo-four-dumata-tayma", L"", L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2");
addReading(L"road-east-geo-four-dumata-tayma", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-dumata-tayma", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-yathrib-dedan", L"Oasis approaches northwest of Yathrib", 0, 0, L"Modelled road",
    L"From Yathrib the northward caravan sequence includes Dedan and Hegra. The line compares a passage through the intervening uplands towards Dedan. It leaves the much longer and less certain connection south to Najran open. Compare [[road-east-arabia-yathrib:Yathrib towards Dedan]].",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{38.593,25.279}, {38.56667,25.30889}, {38.56222,25.31778}, {38.53111,25.34889}, {38.51778,25.37111}, {38.49556,25.39333}, {38.48222,25.42}, {38.47333,25.42889}, {38.42,25.53111}, {38.41111,25.54}, {38.32667,25.70889}, {38.31778,25.72222}, {38.29556,25.74444}, {38.28667,25.76222}, {38.23778,25.81111}, {38.23333,25.82}, {38.20667,25.84667}, {38.18889,25.87333}, {38.164,25.899}},
    });
addReading(L"road-east-geo-four-yathrib-dedan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-yathrib-dedan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-hajar-shabwa", L"From Wadi Hajar towards the Shabwa uplands", 0, 0, L"Modelled road",
    L"Wadi Hajar offered fresh water to caravans travelling inland from Qana. Beyond the valley, about 120 km separate the two mapped approaches towards Shabwa. The dots test one way through the high ground. Intermediate water supplies and stopping places are unknown. Compare [[road-east-arabia-qana:Qana and the Hajar valley]].",
    L"Reddy, Arabia and the Indian Ocean, discussion of Qana", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/IndOc-Gulf/IndianOcean-Reddy2013a.pdf#page=168",
    {
        {{48.571,14.581}, {48.56222,14.58444}, {48.54,14.58444}, {48.51333,14.59778}, {48.46889,14.59778}, {48.42,14.62444}, {48.41111,14.62444}, {48.40222,14.62889}, {48.38889,14.62889}, {48.38,14.63333}, {48.37111,14.62889}, {48.33111,14.62889}, {48.31778,14.63333}, {48.30444,14.64222}, {48.22444,14.68222}, {48.21556,14.67778}, {48.16667,14.70444}, {48.15333,14.70444}, {48.13111,14.71778}, {48.12222,14.71333}, {48.01111,14.76667}, {48.00222,14.77556}, {47.97111,14.79333}, {47.94889,14.81556}, {47.90889,14.83333}, {47.89556,14.84222}, {47.88222,14.85556}, {47.84667,14.87333}, {47.83778,14.88222}, {47.81556,14.89556}, {47.64667,14.98}, {47.64222,14.98889}, {47.62444,14.99778}, {47.59333,15.02444}, {47.56667,15.03778}, {47.563,15.043}},
    });
addReading(L"road-east-geo-four-hajar-shabwa", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-hajar-shabwa", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-jawf-najran", L"From the Jawf lowlands towards Najran", 0, 0, L"Modelled road",
    L"On the incense route north of Marib, Najran offered water at the edge of the highlands. The model tests one way out of the Jawf lowlands towards that oasis. The surviving itinerary does not establish individual passes or daily stages. Compare [[road-east-arabia-najran:Marib to the oasis of Najran]].",
    L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/",
    {
        {{44.762,16.192}, {44.75889,16.29}, {44.75444,16.30111}, {44.74778,16.30556}, {44.73667,16.32778}, {44.73889,16.34111}, {44.74333,16.35}, {44.74111,16.35444}, {44.71667,16.36778}, {44.70111,16.36778}, {44.69667,16.37}, {44.69,16.38556}, {44.69222,16.39}, {44.69,16.39667}, {44.68111,16.41}, {44.66556,16.41889}, {44.65889,16.41667}, {44.64778,16.42333}, {44.65222,16.43222}, {44.65,16.43444}, {44.64333,16.43667}, {44.63667,16.44556}, {44.61,16.45889}, {44.60111,16.47889}, {44.59444,16.48111}, {44.57889,16.51222}, {44.57222,16.51889}, {44.55889,16.54111}, {44.52778,16.60333}, {44.52778,16.61444}, {44.52111,16.63222}, {44.52333,16.64111}, {44.51,16.67444}, {44.51,16.71667}, {44.51222,16.72111}, {44.50556,16.73667}, {44.51,16.74556}, {44.51222,16.78556}, {44.519,16.803}},
    });
addReading(L"road-east-geo-four-jawf-najran", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-jawf-najran", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-kharj-hofuf", L"Across the sands west of Hofuf", 0, 0, L"Modelled road",
    L"One interpretation of Pliny places Hofuf between al-Kharj and Thaj on an inland trade route. The dotted line tests the sandy stretch between the two approaches. Moving dunes and water availability limit what modern relief can tell us. Compare [[road-east-arabia-hofuf:Al-Kharj and the Hofuf oasis]].",
    L"Laursen and al-Otaibi §3 on Potts 1988 and Pliny 6.157–159", L"https://doi.org/10.1111/aae.12221",
    {
        {{48.271,24.53}, {48.31444,24.55444}, {48.32111,24.56111}, {48.33889,24.57}, {48.34333,24.57444}, {48.38111,24.59444}, {48.59889,24.70333}, {48.63667,24.72556}, {48.64333,24.73222}, {48.66111,24.74333}, {48.936,24.88}},
    });
addReading(L"road-east-geo-four-kharj-hofuf", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-kharj-hofuf", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-dhofar-ridge", L"Across the Dhofar uplands towards Sumhuram", 0, 0, L"Modelled road",
    L"Caravans could obtain water at Shisr before crossing the uplands towards the coast. The dots compare a possible descent towards Sumhuram. The fort at the oasis helps date activity there but leaves the pass and its period of use unresolved. Compare [[road-east-arabia-shisr:Shisr and the Dhofar hinterland]].",
    L"ICOMOS, The Land of Frankincense, Shisr and Sumhuram", L"https://whc.unesco.org/archive/advisory_body_evaluation/1010.pdf#page=2",
    {
        {{54.104,17.389}, {54.11222,17.38556}, {54.15667,17.34111}, {54.16556,17.33667}, {54.18111,17.32333}, {54.24111,17.29222}, {54.25,17.27444}, {54.25889,17.27}, {54.27444,17.25444}, {54.28556,17.23222}, {54.29444,17.22333}, {54.30333,17.21889}, {54.30778,17.20778}, {54.3,17.192}},
    });
addReading(L"road-east-geo-four-dhofar-ridge", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-dhofar-ridge", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-bayir-sirhan", L"From the Bayir wells to Wadi Sirhan", 0, 0, L"Modelled road",
    L"Pottery at Bayir and a proposed caravan branch towards Wadi Sirhan suggest comparing the northeastward approach from the wells. The point where it meets the valley route is an estimate. The temporary camps farther east may relate to a different journey. Compare [[road-east-arabia-bayir:The three camps east of Bayir]] and [[road-east-arabia-dumat:Bostra and the Wadi Sirhan corridor]].",
    L"S. L. Rolston, Wadi Bayir survey, ADAJ 26 (1982), pp. 213–214, discussion of the Bayir Wells pottery", L"https://publication.doa.gov.jo/uploads/publications/126/ADAJ_1982_26-211-219.pdf#page=3",
    {
        {{36.68016,30.76196}, {36.71778,30.78}, {36.75778,30.81111}, {36.78,30.82444}, {36.93111,30.9}, {36.94,30.90889}, {37.02889,30.95333}, {37.07778,31.00222}, {37.12222,31.02889}, {37.17556,31.05556}, {37.18889,31.06889}, {37.19778,31.07333}, {37.22,31.09556}, {37.24667,31.10889}, {37.31778,31.18}, {37.34444,31.19333}, {37.37111,31.22}, {37.38889,31.22889}, {37.39778,31.23778}, {37.47778,31.27778}, {37.489,31.288}},
    });
addReading(L"road-east-geo-four-bayir-sirhan", L"", L"Fradley et al., Antiquity 97 (2023), fig. 1", L"https://www.cambridge.org/core/journals/antiquity/article/lost-campaign-new-evidence-of-roman-temporary-camps-in-northern-arabia/538421A1D1F89C6EA23F1B757D08CB91");
addReading(L"road-east-geo-four-bayir-sirhan", L"", L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2");
addReading(L"road-east-geo-four-bayir-sirhan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-bayir-sirhan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-bayir-dumata", L"Beyond the eastern camp towards Dumata", 0, 0, L"Modelled road",
    L"The line of camps east of Bayir points towards the Jawf region. A proposed minor caravan route also leads towards Dumata. No further camps were identified in the published survey. These dots explore roughly 200 km of desert, with no secure water stops, destination for the troops or campaign date. Compare [[road-east-arabia-bayir:The three camps east of Bayir]] and [[road-east-arabia-dumat:Bostra and the Wadi Sirhan corridor]].",
    L"M. Fradley et al., A lost campaign? Antiquity 97 (2023), fig. 1 and Discussion", L"https://www.cambridge.org/core/journals/antiquity/article/lost-campaign-new-evidence-of-roman-temporary-camps-in-northern-arabia/538421A1D1F89C6EA23F1B757D08CB91",
    {
        {{37.891,30.33}, {37.91333,30.32222}, {37.94444,30.32222}, {37.95333,30.31778}, {37.97111,30.31778}, {37.99778,30.30444}, {38.06,30.30444}, {38.07778,30.29556}, {38.14444,30.29556}, {38.17111,30.28667}, {38.21111,30.28667}, {38.22,30.28222}, {38.28667,30.28222}, {38.29556,30.27778}, {38.44667,30.27778}, {38.46889,30.26889}, {38.49111,30.26889}, {38.5,30.26444}, {38.58889,30.26444}, {38.63333,30.24222}, {38.63778,30.24222}, {38.65556,30.23333}, {38.66889,30.23333}, {38.70444,30.21556}, {38.70889,30.21556}, {39.48667,29.82889}, {39.51778,29.82889}, {39.53556,29.82}, {39.54444,29.82}, {39.55333,29.81556}, {39.61556,29.81556}, {39.63333,29.80667}, {39.84667,29.80667}, {39.85556,29.80222}, {39.88222,29.80321}},
    });
addReading(L"road-east-geo-four-bayir-dumata", L"", L"Dolinka, Aila, p. 92, fig. 45 after Young", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=2");
addReading(L"road-east-geo-four-bayir-dumata", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-bayir-dumata", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-bayir-maan", L"From Bayir via al-Jafr towards Maan", 0, 0, L"Modelled road",
    L"One proposed caravan branch leaves Wadi Sirhan for the wells at Bayir, then runs southwest through al-Jafr towards Maan. The sketch uses the al-Jafr area as a guide. Neither the wells used on this journey nor the exact junction with the Hijaz route are secure. Compare [[road-east-arabia-bayir:The three camps east of Bayir]] and [[road-east-arabia-mudawwara:Tabuk through Mudawwara to Udruh]].",
    L"F. Abudanah, Settlement Patterns and Military Organisation, pp. 133–134, routes to Petra from the desert", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{36.68016,30.76196}, {36.67222,30.75667}, {36.65667,30.75222}, {36.63889,30.73444}, {36.63,30.73}, {36.62111,30.72111}, {36.60111,30.71}, {36.57889,30.69}, {36.55667,30.67667}, {36.47222,30.59222}, {36.45889,30.58556}, {36.38778,30.51444}, {36.38333,30.51222}, {36.23222,30.36111}, {36.20556,30.34556}, {36.18,30.32}, {36.04111,30.25222}, {35.99889,30.23889}, {35.96111,30.22111}, {35.92111,30.22111}, {35.91222,30.21667}, {35.89,30.21667}, {35.88111,30.21222}, {35.87222,30.21222}, {35.86778,30.21}, {35.76111,30.20778}, {35.734,30.197}},
    });
addReading(L"road-east-geo-four-bayir-maan", L"", L"Fradley et al., Antiquity 97 (2023), fig. 1", L"https://www.cambridge.org/core/journals/antiquity/article/lost-campaign-new-evidence-of-roman-temporary-camps-in-northern-arabia/538421A1D1F89C6EA23F1B757D08CB91");
addReading(L"road-east-geo-four-bayir-maan", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-bayir-maan", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-hegra-tayma", L"The northeast branch from Hegra towards Tayma", 0, 0, L"Modelled road",
    L"Travellers from Hegra could continue north towards Petra or turn northeast towards Tayma. The short link tests access to the Tayma corridor outside the oasis. Its junction is approximate. Neither the route nor the day of departure can be assigned to Nabonidus. Compare [[road-east-arabia-dedan:Dedan and Hegra]] and [[road-east-arabia-tayma-dedan:Tayma and Dedan in the Harran stele]].",
    L"P. Alpass, The Religious Life of Nabataea (2013), ch. 3, pp. 111–112", L"https://books.google.com/books?id=gLUEOJ-LGc0C&pg=PA111",
    {
        {{37.9523,26.7982}, {37.97306,26.84028}, {37.97306,26.84194}, {37.97972,26.85472}, {37.98028,26.85806}, {37.98139,26.85861}, {37.98361,26.85861}, {37.98472,26.86028}, {37.98806,26.86139}, {37.98917,26.86306}, {37.9875,26.86528}, {37.9875,26.8675}, {37.98861,26.86972}, {37.988,26.871}},
    });
addReading(L"road-east-geo-four-hegra-tayma", L"", L"Livius, Incense Route, From Shabwa to Gaza", L"https://www.livius.org/articles/place/incense-route/");
addReading(L"road-east-geo-four-hegra-tayma", L"", L"Personal Names in Cuneiform Texts from Babylonia, Harran stele no. 47", L"https://www.cambridge.org/core/books/personal-names-in-cuneiform-texts-from-babylonia-c-750100-bce/nonbabylonian-names/D3B399720C410687B376CCC62DC683B0");
addReading(L"road-east-geo-four-hegra-tayma", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-hegra-tayma", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-maan-ayl", L"From Maan towards Ayl and the road to Petra", 0, 0, L"Modelled road",
    L"About two kilometres of paving have been reported east of Ayl. One reconstruction takes travellers west from Maan to Ayl, then north via Basta towards Petra. The line tests the westward approach from Maan. The survey cannot date the entire link or locate its exact junction. Compare [[road-east-arabia-mudawwara:Tabuk through Mudawwara to Udruh]] and [[road-east-arabia-auara:Petra to the wells at Auara]].",
    L"F. Abudanah, Settlement Patterns and Military Organisation, pp. 133–134, Ayl and the roads from Maan", L"https://theses.ncl.ac.uk/jspui/bitstream/10443/232/1/abudanh06v1.pdf#page=145",
    {
        {{35.734,30.197}, {35.65722,30.19722}, {35.655,30.19833}, {35.63611,30.19833}, {35.63389,30.19944}, {35.60833,30.19944}, {35.60611,30.20056}, {35.595,30.20056}, {35.58389,30.20278}, {35.56167,30.20389}, {35.55722,30.20611}, {35.53722,30.205}, {35.53283,30.20617}},
    });
addReading(L"road-east-geo-four-maan-ayl", L"", L"Dolinka, Aila, pp. 94–95 and fig. 47", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/Aila-Dolinka2003.pdf#page=4");
addReading(L"road-east-geo-four-maan-ayl", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-maan-ayl", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
}();

[&]() {
easternSection(L"-egypt", L"Egypt, Sinai and the oases",
    L"Tracks cross Sinai and the eastern Delta. To the west, oases offer several approaches to the Nile. The coastal march, desert itineraries and later road alignments have different dates.",
    L"Example · Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_140");
group(L"eg-gaza", L"Gaza to Pelusium across northern Sinai", -332, -332, L"Recorded journey",
    L"Arrian places the arrival at Pelusium on the seventh day from Gaza. This continuous sketch uses a later road inland of the Bardawil lagoon. The [[road-east-lv-pelusium:two-part sketch]] leaves the uncertain sections of the same journey open.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_140",
    {
        {{34.458,31.511}, {34.42599,31.46506}, {34.37339,31.42392}, {34.36915,31.41819}, {34.35494,31.40558}, {34.34,31.38395}, {34.30423,31.34886}, {34.2951,31.33471}, {34.28149,31.31896}, {34.26394,31.30678}, {34.2542,31.30389}, {34.24272,31.29691}, {34.20041,31.26072}, {34.16538,31.24373}, {34.11151,31.2235}, {34.06761,31.20916}, {34.05131,31.19761}, {34.02092,31.19231}, {34.01528,31.18801}, {33.98346,31.1748}, {33.96351,31.17185}, {33.95737,31.17227}, {33.93961,31.15342}, {33.9221,31.15358}, {33.86241,31.14087}, {33.80913,31.12665}, {33.79414,31.11983}, {33.71803,31.10043}, {33.68305,31.09517}, {33.6641,31.09398}, {33.61846,31.08609}, {33.56217,31.07281}, {33.54691,31.07294}, {33.52823,31.06926}, {33.50456,31.07176}, {33.4939,31.06899}, {33.46589,31.0711}, {33.44589,31.06597}, {33.41988,31.05063}, {33.38781,31.04112}, {33.3481,31.03911}, {33.32591,31.03562}, {33.28151,31.03932}, {33.22993,31.04651}, {33.21225,31.04589}, {33.1508,31.03171}, {33.10826,31.03336}, {33.05031,31.02144}, {33.01229,31.01568}, {32.98249,31.00767}, {32.94097,31.005}, {32.92165,31.00705}, {32.89658,31.01465}, {32.88507,31.01856}, {32.85383,31.01527}, {32.8415,31.00705}, {32.81561,30.99719}, {32.78478,30.98013}, {32.76238,30.9604}, {32.73854,30.94642}, {32.7186,30.94581}, {32.69435,30.97828}, {32.68305,31.00027}, {32.67195,31.00911}, {32.6627,31.01363}, {32.62553,31.01217}, {32.59844,31.01572}, {32.57577,31.02555}, {32.5457,31.04277}},
    });
addReading(L"road-east-eg-gaza", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-on", L"Pelusium to Heliopolis", -332, -332, L"Recorded journey",
    L"Arrian distinguishes the fleet on the Nile from the land force crossing desert towards Heliopolis. The eastern Delta margin is a possible approach. Ancient distributaries and crossings remain uncertain.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_141",
    {
        {{32.5457,31.04277}, {32.53925,31.01187}, {32.42629,30.96828}, {32.40446,30.95507}, {32.36521,30.9365}, {32.32553,30.91413}, {32.29388,30.87741}, {32.28639,30.85034}, {32.27567,30.83272}, {32.26025,30.82318}, {32.23676,30.82641}, {32.20739,30.84007}, {32.18441,30.8485}, {32.1693,30.84933}, {32.14434,30.84477}, {32.01009,30.8418}, {31.96498,30.83532}, {31.93959,30.83424}, {31.89934,30.821}, {31.86666,30.80642}, {31.8518,30.78859}, {31.82749,30.7713}, {31.80885,30.74726}, {31.80059,30.72407}, {31.78105,30.6866}, {31.72727,30.65146}, {31.70039,30.62637}, {31.68743,30.59451}, {31.68145,30.5655}, {31.68284,30.53399}, {31.66443,30.51501}, {31.63498,30.46683}, {31.629,30.46067}, {31.58622,30.43619}, {31.55413,30.39758}, {31.53601,30.38815}, {31.50138,30.3751}, {31.42379,30.34066}, {31.41147,30.32978}, {31.40005,30.32471}, {31.39261,30.3151}, {31.38609,30.31365}, {31.3734,30.31419}, {31.36053,30.30694}, {31.35038,30.29915}, {31.34603,30.28156}, {31.34748,30.25546}, {31.34947,30.24458}, {31.33805,30.21123}, {31.33261,30.20398}, {31.32844,30.18603}, {31.3143,30.14796}, {31.30552,30.1289}},
    });
addReading(L"road-east-eg-on", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-memphis", L"Heliopolis and the Memphis crossing", -332, -332, L"Recorded journey",
    L"The march continued to Memphis across the Nile. A guide follows the eastern bank to the vicinity of the crossing. The far bank and the water passage are left unconnected because the ford or ferry cannot be placed.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_141",
    {
        {{31.30552,30.1289}, {31.30442,30.12541}, {31.29745,30.11849}, {31.28398,30.08667}, {31.25786,30.0556}, {31.24096,30.03972}, {31.23706,30.03031}, {31.23069,30.00628}, {31.22914,30.00327}, {31.22964,30.00001}, {31.23302,29.99173}, {31.25152,29.96842}, {31.26267,29.9587}, {31.27745,29.94169}, {31.29361,29.91184}, {31.29399,29.90217}, {31.29172,29.89611}, {31.29172,29.88411}, {31.2935,29.87108}, {31.29727,29.86649}, {31.30057,29.85488}, {31.3001,29.84515}},
    });
addReading(L"road-east-eg-memphis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-paraetonium", L"Alexandria to Paraetonium", -331, -331, L"Recorded journey",
    L"Aristobulus, quoted by Arrian, places the first part of the journey to Ammon beside the Mediterranean. The coastal track skirts the lagoons before turning inland at Paraetonium. Only the general direction is recorded.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_145",
    {
        {{29.8994,31.19829}, {29.89142,31.189}, {29.88676,31.18095}, {29.83597,31.14032}, {29.79237,31.11365}, {29.76338,31.09333}, {29.731,31.07661}, {29.68655,31.04423}, {29.61777,31.00466}, {29.54306,30.95809}, {29.353,30.86815}, {29.30218,30.85024}, {29.20591,30.82455}, {29.17586,30.81839}, {29.11603,30.81146}, {29.07485,30.81045}, {29.04397,30.81287}, {29.0141,30.81994}, {28.9808,30.82397}, {28.95942,30.8332}, {28.94002,30.84456}, {28.88694,30.86717}, {28.82619,30.90329}, {28.80217,30.9154}, {28.78764,30.92994}, {28.74222,30.96627}, {28.69841,30.98138}, {28.58677,31.01449}, {28.53883,31.02932}, {28.50856,31.04035}, {28.47135,31.04982}, {28.45495,31.06022}, {28.42089,31.06432}, {28.38146,31.05865}, {28.34614,31.05108}, {28.30451,31.05802}, {28.21243,31.06243}, {28.14935,31.07063}, {28.09448,31.06716}, {28.05285,31.07063}, {27.93689,31.08737}, {27.91643,31.09379}, {27.90146,31.10502}, {27.88658,31.11876}, {27.88255,31.12507}, {27.85217,31.12651}, {27.7996,31.14138}, {27.78491,31.14106}, {27.77296,31.13735}, {27.73938,31.13928}, {27.72291,31.14865}, {27.69913,31.15147}, {27.69212,31.15378}, {27.68656,31.15814}, {27.6865,31.16271}, {27.68114,31.17025}, {27.66732,31.16959}, {27.57904,31.18369}, {27.47053,31.19321}, {27.44195,31.2029}, {27.41918,31.21533}, {27.40548,31.22915}, {27.38166,31.2559}, {27.35614,31.26615}, {27.34542,31.28143}, {27.33153,31.29062}, {27.31076,31.30085}, {27.2927,31.30562}, {27.27202,31.32098}, {27.25155,31.33619}, {27.23439,31.35394}},
    });
addReading(L"road-east-eg-paraetonium", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-ammon", L"From Paraetonium to the oracle at Siwa", -331, -331, L"Recorded journey",
    L"Turning south, the party crossed a water-poor desert to the oasis of Ammon. This is one of two possible corridors from the coast. Reports of the return journey disagree, so the line does not assert a retraced path.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_145",
    {
        {{27.23439,31.35394}, {27.22799,31.35272}, {27.21765,31.34335}, {27.16869,31.31339}, {27.1538,31.30033}, {27.14478,31.28721}, {27.13908,31.2819}, {27.13748,31.27522}, {27.11504,31.23477}, {27.09822,31.20784}, {27.00441,31.12304}, {26.98515,31.11629}, {26.95251,31.11267}, {26.94168,31.10222}, {26.93846,31.10145}, {26.8681,31.05111}, {26.83285,31.02938}, {26.81279,31.01332}, {26.80271,31.00777}, {26.80035,31.00004}, {26.78395,30.97526}, {26.77588,30.95614}, {26.76219,30.9322}, {26.75087,30.91616}, {26.74928,30.90191}, {26.74409,30.88611}, {26.73454,30.87481}, {26.72622,30.8596}, {26.70577,30.85236}, {26.69131,30.84225}, {26.68707,30.83418}, {26.67331,30.83004}, {26.666,30.82121}, {26.66351,30.81426}, {26.65361,30.8065}, {26.62874,30.79866}, {26.62131,30.78842}, {26.61537,30.78498}, {26.60864,30.77794}, {26.60137,30.76897}, {26.59594,30.75839}, {26.59075,30.74246}, {26.59009,30.71947}, {26.58257,30.71192}, {26.57883,30.7051}, {26.57473,30.68715}, {26.56299,30.67449}, {26.56071,30.66827}, {26.55502,30.66268}, {26.52739,30.65165}, {26.52152,30.65065}, {26.51996,30.6411}, {26.52306,30.63253}, {26.52206,30.62491}, {26.51823,30.61689}, {26.51713,30.59408}, {26.51494,30.58569}, {26.51421,30.56161}, {26.50673,30.5441}, {26.50528,30.53662}, {26.49652,30.52658}, {26.49251,30.51764}, {26.48612,30.51254}, {26.48357,30.50652}, {26.48046,30.48645}, {26.47473,30.46449}, {26.45255,30.44394}, {26.43525,30.43628}, {26.43386,30.42921}, {26.42912,30.41954}, {26.42029,30.40857}, {26.41407,30.40386}, {26.41055,30.39334}, {26.39499,30.36923}, {26.38448,30.34664}, {26.3766,30.32477}, {26.36258,30.29895}, {26.34535,30.28411}, {26.34323,30.28018}, {26.31434,30.26619}, {26.30104,30.24432}, {26.27145,30.22618}, {26.25998,30.21476}, {26.20304,30.17901}, {26.19363,30.17157}, {26.15473,30.1359}, {26.12108,30.09693}, {26.10367,30.08396}, {26.08199,30.06248}, {26.05838,30.04255}, {26.03806,30.0288}, {26.01832,30.01003}, {25.99568,29.99649}, {25.95194,29.9661}, {25.94497,29.95913}, {25.91807,29.92294}, {25.87491,29.87924}, {25.83392,29.8687}, {25.8198,29.86274}, {25.80942,29.85594}, {25.79327,29.84012}, {25.78459,29.83009}, {25.78136,29.82413}, {25.77337,29.7993}, {25.76197,29.77583}, {25.75159,29.76018}, {25.73186,29.7362}, {25.72676,29.72548}, {25.71077,29.67938}, {25.68849,29.63125}, {25.66892,29.61694}, {25.65005,29.59913}, {25.64075,29.58265}, {25.61683,29.55395}, {25.59875,29.54173}, {25.57829,29.52392}, {25.56978,29.51409}, {25.56341,29.50399}, {25.55596,29.4806}, {25.5456,29.46678}, {25.5254,29.42133}, {25.52225,29.41409}, {25.52138,29.40451}, {25.50779,29.3741}, {25.50819,29.34758}, {25.51258,29.33051}, {25.51155,29.31339}, {25.50873,29.30883}, {25.5094,29.2941}, {25.51689,29.28648}, {25.51903,29.27957}, {25.5246,29.27417}, {25.51867,29.24359}, {25.52048,29.21587}, {25.52177,29.21115}, {25.52483,29.20901}, {25.53481,29.20478}, {25.54069,29.20466}},
    });
addReading(L"road-east-eg-ammon", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-return", L"Siwa to Memphis, alternative return", -331, -331, L"Reconstructed corridor",
    L"Arrian records a return directly to Memphis in Ptolemy’s version, whereas Aristobulus describes retracing the outward journey. A later desert corridor by Qara illustrates one possibility. No intermediate halt is attested here.",
    L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_148",
    {
        {{25.54069,29.20466}, {25.54631,29.2124}, {25.5502,29.22855}, {25.55783,29.23856}, {25.56934,29.24978}, {25.57831,29.25591}, {25.58817,29.258}, {25.61643,29.25964}, {25.63123,29.26443}, {25.64334,29.26607}, {25.6529,29.26532}, {25.65993,29.26293}, {25.68445,29.26413}, {25.71629,29.25112}, {25.7273,29.24987}, {25.75034,29.26658}, {25.76323,29.27272}, {25.78743,29.29941}, {25.80218,29.31071}, {25.83807,29.33344}, {25.88513,29.34753}, {25.89407,29.35155}, {25.91423,29.37215}, {25.96812,29.41319}, {25.98452,29.41968}, {25.99349,29.43054}, {26.01459,29.44347}, {26.02289,29.45205}, {26.03857,29.4577}, {26.08086,29.43242}, {26.12522,29.42435}, {26.20804,29.40553}, {26.25939,29.40956}, {26.29327,29.41467}, {26.36588,29.45234}, {26.41435,29.4858}, {26.42238,29.50148}, {26.46736,29.56572}, {26.48353,29.59815}, {26.49996,29.62391}, {26.5239,29.63157}, {26.53176,29.63851}, {26.53527,29.64446}, {26.56395,29.67609}, {26.6006,29.69451}, {26.63912,29.71753}, {26.66217,29.72701}, {26.74542,29.78473}, {26.82632,29.83552}, {26.84462,29.85484}, {26.88657,29.88713}, {26.9007,29.89248}, {26.90637,29.89697}, {26.91891,29.90228}, {26.93117,29.915}, {26.94005,29.92781}, {26.9428,29.93449}, {26.94524,29.93528}, {26.95157,29.94641}, {26.95783,29.95384}, {26.95836,29.96585}, {26.96411,29.97724}, {26.96339,29.98186}, {26.97264,29.99698}, {26.9844,30.0059}, {26.98517,30.0095}, {26.99078,30.01008}, {26.99991,30.01625}, {27.01169,30.02985}, {27.01388,30.0419}, {27.01348,30.05596}, {27.02702,30.07857}, {27.03144,30.08368}, {27.04369,30.09247}, {27.04982,30.09501}, {27.05776,30.09751}, {27.0657,30.09705}, {27.08046,30.09933}, {27.085,30.10246}, {27.09021,30.11043}, {27.091,30.11833}, {27.09548,30.12183}, {27.1005,30.12966}, {27.09823,30.14922}, {27.10189,30.15437}, {27.10621,30.15694}, {27.10719,30.15972}, {27.12665,30.15961}, {27.13949,30.1681}, {27.14262,30.17274}, {27.14439,30.1799}, {27.14997,30.18468}, {27.1528,30.1862}, {27.16621,30.18745}, {27.17023,30.1944}, {27.18025,30.19381}, {27.2001,30.19972}, {27.21471,30.19523}, {27.2228,30.18566}, {27.2454,30.17856}, {27.24772,30.17352}, {27.24555,30.16517}, {27.24975,30.15982}, {27.25945,30.15587}, {27.26491,30.15575}, {27.27427,30.1583}, {27.27796,30.1635}, {27.28227,30.16459}, {27.28629,30.15902}, {27.29295,30.15971}, {27.30225,30.17494}, {27.30199,30.18308}, {27.30364,30.18791}, {27.31705,30.20761}, {27.3251,30.21307}, {27.3587,30.22896}, {27.36499,30.23031}, {27.37449,30.24026}, {27.38576,30.24479}, {27.39456,30.25334}, {27.40054,30.25429}, {27.40579,30.25859}, {27.4155,30.25887}, {27.4238,30.26652}, {27.43563,30.27062}, {27.4682,30.26733}, {27.47793,30.27062}, {27.49112,30.27247}, {27.5007,30.27288}, {27.51003,30.2703}, {27.52072,30.27062}, {27.52507,30.2736}, {27.534,30.28576}, {27.54646,30.2971}, {27.5562,30.30254}, {27.56828,30.30557}, {27.59713,30.30617}, {27.63213,30.31131}, {27.64248,30.3092}, {27.65211,30.31425}, {27.66374,30.3177}, {27.6746,30.32625}, {27.68747,30.33036}, {27.70956,30.35678}, {27.72124,30.36001}, {27.73689,30.36794}, {27.75068,30.37087}, {27.76697,30.36987}, {27.78978,30.36607}, {27.80179,30.36612}, {27.80999,30.368}, {27.81804,30.37395}, {27.8226,30.37984}, {27.84611,30.38506}, {27.85554,30.38456}, {27.86986,30.37463}, {27.88959,30.37274}, {27.91397,30.36594}, {27.92893,30.36583}, {27.95821,30.38669}, {27.9792,30.39574}, {28.00044,30.40039}, {28.02931,30.40133}, {28.04602,30.39714}, {28.04941,30.39429}, {28.06497,30.38882}, {28.07336,30.38733}, {28.08135,30.38919}, {28.10312,30.39012}, {28.11953,30.38487}, {28.15159,30.36957}, {28.17583,30.36372}, {28.19179,30.36404}, {28.20862,30.36696}, {28.24425,30.37846}, {28.2642,30.38}, {28.28751,30.39473}, {28.29672,30.39626}, {28.31022,30.39288}, {28.32249,30.38583}, {28.33599,30.38613}, {28.35457,30.39294}, {28.36402,30.39267}, {28.38728,30.40009}, {28.39194,30.40018}, {28.40415,30.39316}, {28.4133,30.39272}, {28.41998,30.39065}, {28.42555,30.38986}, {28.43605,30.39463}, {28.44543,30.39113}, {28.45847,30.39002}, {28.47008,30.38159}, {28.49748,30.37274}, {28.50522,30.36805}, {28.52823,30.36267}, {28.53611,30.35864}, {28.551,30.35489}, {28.56063,30.35399}, {28.58379,30.3565}, {28.62947,30.35538}, {28.65513,30.35114}, {28.66012,30.35205}, {28.66448,30.35114}, {28.67675,30.34351}, {28.72626,30.33231}, {28.74933,30.32064}, {28.77261,30.31207}, {28.81129,30.30142}, {28.8465,30.29922}, {28.91155,30.29108}, {28.93317,30.28841}, {28.95191,30.27832}, {28.97188,30.26988}, {29.03039,30.27419}, {29.04989,30.27405}, {29.06375,30.26909}, {29.07843,30.2659}, {29.0911,30.2662}, {29.10768,30.27386}, {29.14754,30.28797}, {29.19258,30.31372}, {29.21945,30.32582}, {29.2453,30.33448}, {29.2612,30.33717}, {29.26719,30.34368}, {29.28581,30.34931}, {29.34449,30.37385}, {29.41271,30.3899}, {29.4893,30.41127}, {29.50827,30.4142}, {29.51961,30.41838}, {29.54104,30.43215}, {29.55502,30.43888}, {29.59177,30.44451}, {29.64363,30.45791}, {29.6705,30.46537}, {29.72975,30.48623}, {29.78013,30.48828}, {29.80922,30.48205}, {29.8287,30.48076}, {29.84618,30.47711}, {29.85177,30.47761}, {29.89373,30.48976}, {29.95052,30.51197}, {29.99876,30.52264}, {30.05384,30.52179}, {30.11404,30.503}, {30.20761,30.46338}, {30.24527,30.45262}, {30.31413,30.42618}, {30.37747,30.37961}, {30.41291,30.3557}, {30.45262,30.33649}, {30.50547,30.31644}, {30.54142,30.24085}, {30.61443,30.20114}, {30.66482,30.17979}, {30.7152,30.14478}, {30.73526,30.13582}, {30.81126,30.126}, {30.85054,30.11788}, {30.89793,30.10605}, {30.92717,30.09266}, {30.97636,30.08501}, {30.9922,30.08064}, {31.04813,30.0566}, {31.08865,30.05279}, {31.11626,30.00905}, {31.14195,29.97981}, {31.15042,29.96423}, {31.16599,29.93882}, {31.18594,29.9186}, {31.20835,29.90084}, {31.22775,29.87952}, {31.22993,29.8645}, {31.2337,29.85256}, {31.25398,29.85139}},
    });
addReading(L"road-east-eg-return", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-aila", L"Aila to the Feiran oasis", 300, 500, L"Reconstructed corridor",
    L"The southern interpretation of a late itinerary takes Pharan to be the Feiran oasis. The mountain passage across Sinai from Aila is a reconstruction. Earlier scholarship put the stations farther north. The coastal sketch overlaps model water in places. Its alignment is uncertain.",
    L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf",
    {
        {{35.003,29.529}, {34.98815,29.53999}, {34.97671,29.54496}, {34.96129,29.55095}, {34.95371,29.5504}, {34.94771,29.54169}, {34.92719,29.51873}, {34.92285,29.51043}, {34.9143,29.49928}, {34.90688,29.49544}, {34.90242,29.49095}, {34.88859,29.49059}, {34.86962,29.48235}, {34.86607,29.47567}, {34.8556,29.47048}, {34.85605,29.46785}, {34.85227,29.45507}, {34.85056,29.45246}, {34.84433,29.45042}, {34.82861,29.45179}, {34.82008,29.45036}, {34.81185,29.45416}, {34.79921,29.45452}, {34.79483,29.45705}, {34.78581,29.46818}, {34.78376,29.46675}, {34.77734,29.46677}, {34.77008,29.45763}, {34.7677,29.45723}, {34.76814,29.45421}, {34.76455,29.4534}, {34.74459,29.45674}, {34.74115,29.45923}, {34.73537,29.4606}, {34.735,29.46252}, {34.73303,29.46306}, {34.72143,29.46355}, {34.71092,29.47159}, {34.70738,29.47213}, {34.70054,29.47027}, {34.69868,29.46613}, {34.69664,29.46565}, {34.69009,29.46541}, {34.68694,29.46695}, {34.67799,29.4653}, {34.67107,29.46737}, {34.66769,29.47221}, {34.65954,29.4758}, {34.64766,29.47339}, {34.64195,29.47471}, {34.60323,29.46786}, {34.59224,29.45657}, {34.58257,29.43078}, {34.57685,29.42433}, {34.56923,29.40631}, {34.56498,29.40089}, {34.56513,29.38945}, {34.56249,29.38374}, {34.55561,29.37949}, {34.54804,29.37165}, {34.54673,29.36931}, {34.54776,29.36293}, {34.53585,29.34905}, {34.53745,29.3438}, {34.54185,29.34173}, {34.54345,29.33751}, {34.53463,29.33311}, {34.53285,29.32963}, {34.52066,29.3302}, {34.51222,29.3271}, {34.50912,29.32326}, {34.505,29.30956}, {34.49449,29.303}, {34.49259,29.29657}, {34.49516,29.28897}, {34.50727,29.28381}, {34.50985,29.27982}, {34.50212,29.27132}, {34.49864,29.26385}, {34.49864,29.25548}, {34.50263,29.25136}, {34.50276,29.24659}, {34.4989,29.23088}, {34.48436,29.21586}, {34.48362,29.21306}, {34.4878,29.20698}, {34.48863,29.1842}, {34.50034,29.18394}, {34.5043,29.18019}, {34.50327,29.16592}, {34.50445,29.16289}, {34.50283,29.1586}, {34.50799,29.15596}, {34.50857,29.15363}, {34.50502,29.14965}, {34.48861,29.15016}, {34.48341,29.14895}, {34.48328,29.14702}, {34.49216,29.1353}, {34.49781,29.1354}, {34.50583,29.12812}, {34.50514,29.12475}, {34.50688,29.12163}, {34.50936,29.12016}, {34.51485,29.12638}, {34.51738,29.12707}, {34.5196,29.12148}, {34.5226,29.11873}, {34.5301,29.11778}, {34.53099,29.11567}, {34.52888,29.11282}, {34.5187,29.10929}, {34.51949,29.10628}, {34.52382,29.1008}, {34.52814,29.09948}, {34.52756,29.08872}, {34.53052,29.0865}, {34.53579,29.08908}, {34.54487,29.08381}, {34.54566,29.07558}, {34.54091,29.07489}, {34.5455,29.06612}, {34.54216,29.06163}, {34.54631,29.0598}, {34.54797,29.06105}, {34.54989,29.05619}, {34.55432,29.05592}, {34.55374,29.0488}, {34.55168,29.045}, {34.54561,29.0435}, {34.54657,29.03959}, {34.54345,29.03371}, {34.53979,29.03437}, {34.53721,29.03119}, {34.52905,29.03383}, {34.53175,29.02843}, {34.53055,29.02693}, {34.52881,29.02573}, {34.52478,29.02933}, {34.51404,29.01871}, {34.51182,29.01907}, {34.50726,29.00832}, {34.50726,29.00394}, {34.48655,28.98515}, {34.47581,28.98076}, {34.4667,28.9798}, {34.46648,28.97234}, {34.46014,28.96108}, {34.45828,28.96084}, {34.44867,28.93755}, {34.43397,28.91708}, {34.4254,28.89889}, {34.4135,28.88235}, {34.40539,28.87565}, {34.37886,28.87423}, {34.35413,28.86225}, {34.3353,28.83143}, {34.31611,28.81424}, {34.28907,28.80857}, {34.26811,28.80151}, {34.25133,28.80262}, {34.24619,28.79489}, {34.24748,28.77338}, {34.25048,28.76845}, {34.24933,28.76482}, {34.24281,28.75444}, {34.23333,28.74479}, {34.22641,28.73136}, {34.2133,28.72386}, {34.19154,28.72633}, {34.18627,28.73045}, {34.17596,28.72989}, {34.17563,28.72567}, {34.17044,28.71611}, {34.16302,28.7157}, {34.15272,28.71248}, {34.15272,28.70951}, {34.14019,28.70993}, {34.1364,28.71405}, {34.12576,28.71751}, {34.12486,28.72081}, {34.12266,28.72116}, {34.12176,28.72348}, {34.11833,28.72333}, {34.11823,28.72475}, {34.11411,28.72686}, {34.10924,28.72662}, {34.10711,28.72294}, {34.10386,28.72355}, {34.10286,28.72057}, {34.09826,28.72187}, {34.0974,28.72075}, {34.09848,28.71973}, {34.09573,28.71794}, {34.09495,28.71355}, {34.09258,28.71243}, {34.09076,28.70927}, {34.0915,28.70826}, {34.08908,28.70689}, {34.08598,28.70052}, {34.08311,28.69968}, {34.08051,28.69387}, {34.07605,28.69174}, {34.07688,28.68536}, {34.06625,28.67036}, {34.05355,28.66088}, {34.04836,28.65453}, {34.04036,28.64884}, {34.0336,28.64736}, {34.02664,28.64841}, {34.01649,28.65273}, {34.01271,28.65261}, {34.00779,28.65039}, {34.00227,28.64355}, {33.9938,28.63689}, {33.99225,28.61421}, {33.99488,28.60146}, {33.99441,28.59527}, {33.987,28.58233}, {33.96449,28.56685}, {33.9598,28.56516}, {33.95093,28.56913}, {33.93725,28.58}, {33.92668,28.59358}, {33.92467,28.59434}, {33.9191,28.58964}, {33.9143,28.59672}, {33.91417,28.5998}, {33.91074,28.60218}, {33.90849,28.60139}, {33.90391,28.60679}, {33.89451,28.61009}, {33.88781,28.61585}, {33.88059,28.62357}, {33.88063,28.62557}, {33.88336,28.62806}, {33.88405,28.63728}, {33.88078,28.64135}, {33.87079,28.64351}, {33.85109,28.63843}, {33.84728,28.63989}, {33.83881,28.63851}, {33.8285,28.63428}, {33.82353,28.63616}, {33.81105,28.62838}, {33.80399,28.62776}, {33.798,28.62945}, {33.7897,28.62541}, {33.77199,28.62545}, {33.76749,28.62384}, {33.75812,28.64308}, {33.75451,28.64408}, {33.74517,28.63997}, {33.74337,28.63759}, {33.73945,28.63794}, {33.72645,28.64545}, {33.72627,28.64798}, {33.73049,28.6537}, {33.72964,28.65586}, {33.72327,28.66008}, {33.72176,28.66561}, {33.7121,28.67621}, {33.70817,28.6748}, {33.70188,28.6808}, {33.70554,28.68437}, {33.70441,28.68653}, {33.69982,28.68728}, {33.68828,28.69834}, {33.67149,28.70069}, {33.66673,28.70802}, {33.66235,28.71018}, {33.65719,28.70796}, {33.65977,28.70129}, {33.65544,28.69835}, {33.64602,28.69949}, {33.64446,28.70142}, {33.64554,28.70436}, {33.64422,28.70634}, {33.63442,28.70441}},
    });
addReading(L"road-east-eg-aila", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-clysma", L"Feiran to Clysma by the Gulf of Suez", 350, 500, L"Reconstructed corridor",
    L"The coastal approach from Clysma meets the wadi system leading inland to Pharan. This reconstruction adopts a southern reading of the route. The coast road and the individual stopping places have different levels of support. The coastal sketch overlaps model water in places. Its alignment is uncertain.",
    L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf",
    {
        {{33.63442,28.70441}, {33.62854,28.70212}, {33.62492,28.7038}, {33.62195,28.70606}, {33.61981,28.71285}, {33.61768,28.71292}, {33.61464,28.7091}, {33.61224,28.71072}, {33.61224,28.71395}, {33.60747,28.72173}, {33.59899,28.71773}, {33.59597,28.72488}, {33.5929,28.72555}, {33.58723,28.71964}, {33.57496,28.7181}, {33.57264,28.7246}, {33.56548,28.73147}, {33.56544,28.74161}, {33.55898,28.74997}, {33.56055,28.75378}, {33.55827,28.75585}, {33.55004,28.75614}, {33.54888,28.75796}, {33.5514,28.76347}, {33.55,28.76678}, {33.53754,28.76897}, {33.52562,28.77576}, {33.52235,28.77373}, {33.52306,28.77669}, {33.50967,28.78568}, {33.49027,28.79596}, {33.48483,28.79745}, {33.47002,28.79776}, {33.46143,28.8021}, {33.45281,28.81508}, {33.45244,28.82158}, {33.44217,28.82365}, {33.43166,28.83752}, {33.42781,28.83963}, {33.42644,28.84203}, {33.42665,28.85043}, {33.4206,28.86325}, {33.40059,28.86808}, {33.37357,28.89025}, {33.36922,28.88816}, {33.36456,28.89015}, {33.36356,28.88778}, {33.35909,28.89148}, {33.35589,28.89103}, {33.35785,28.88499}, {33.35635,28.8829}, {33.33721,28.88775}, {33.33408,28.89087}, {33.32559,28.90494}, {33.32682,28.91304}, {33.32321,28.91832}, {33.32016,28.91932}, {33.31865,28.92482}, {33.29059,28.94238}, {33.28636,28.95841}, {33.28305,28.95951}, {33.27546,28.95649}, {33.26522,28.95486}, {33.26082,28.9504}, {33.25836,28.95046}, {33.22513,28.9674}, {33.19763,28.98646}, {33.17563,29.00654}, {33.16196,29.01367}, {33.15279,29.02373}, {33.12758,29.03708}, {33.11948,29.05148}, {33.10559,29.05687}, {33.09395,29.06416}, {33.0927,29.0689}, {33.09766,29.07406}, {33.09495,29.08174}, {33.10531,29.08898}, {33.09709,29.09669}, {33.10028,29.10075}, {33.09978,29.10256}, {33.09669,29.10491}, {33.09629,29.11131}, {33.09196,29.11446}, {33.09579,29.12502}, {33.08698,29.13759}, {33.08788,29.14668}, {33.09172,29.15422}, {33.09145,29.15726}, {33.08931,29.15957}, {33.07563,29.16239}, {33.04036,29.18067}, {33.03192,29.18758}, {33.02068,29.20095}, {33.017,29.2183}, {33.00103,29.24281}, {32.9885,29.25487}, {32.9839,29.2662}, {32.97575,29.27177}, {32.97826,29.30012}, {32.97747,29.30566}, {32.97401,29.3105}, {32.96206,29.3187}, {32.95356,29.32709}, {32.9422,29.34695}, {32.91938,29.38057}, {32.90842,29.40434}, {32.88006,29.44763}, {32.86889,29.44812}, {32.8597,29.44664}, {32.85009,29.44059}, {32.83579,29.43785}, {32.83688,29.43281}, {32.82887,29.43615}, {32.82462,29.43619}, {32.819,29.43041}, {32.80516,29.43348}, {32.7967,29.4281}, {32.78941,29.43615}, {32.77941,29.45707}, {32.76158,29.58358}, {32.73139,29.66015}, {32.72479,29.72131}, {32.71539,29.75146}, {32.69044,29.78224}, {32.67871,29.80355}, {32.66667,29.82161}, {32.65448,29.86406}, {32.64778,29.87542}, {32.6379,29.88668}, {32.62397,29.89834}, {32.57714,29.9675}, {32.55888,29.97335}},
    });
addReading(L"road-east-eg-clysma", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-gypsaria", L"Northwest from Aila towards Gypsaria", -30, 500, L"Reconstructed corridor",
    L"A second approach leaves the Aila–Pharan corridor and turns towards the interior of Sinai. The identification of Gypsaria remains open. The guide ends in the approach area.",
    L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf",
    {
        {{34.95371,29.5504}, {34.9325,29.55455}, {34.92425,29.56131}, {34.91348,29.55551}, {34.90839,29.55657}, {34.89328,29.56662}, {34.89255,29.57572}, {34.88932,29.57928}, {34.88847,29.57758}, {34.88388,29.58689}, {34.8791,29.58802}, {34.87699,29.59153}, {34.85968,29.60535}, {34.84458,29.60729}, {34.82676,29.61248}, {34.77109,29.62431}, {34.75561,29.627}, {34.73611,29.62712}, {34.72441,29.62943}, {34.71342,29.63576}, {34.70959,29.63989}, {34.69922,29.6466}, {34.68506,29.64992}, {34.68184,29.67364}, {34.67615,29.68628}, {34.67615,29.70483}, {34.68128,29.72399}, {34.68248,29.73982}, {34.68097,29.75113}, {34.67116,29.77563}, {34.6649,29.79846}, {34.6579,29.8143}, {34.66159,29.85038}, {34.65643,29.86364}, {34.6579,29.87211}, {34.66306,29.87984}, {34.66048,29.89346}, {34.66954,29.90821}, {34.66553,29.92376}, {34.66671,29.93413}, {34.66129,29.94356}, {34.65322,29.94886}, {34.65066,29.95716}, {34.6576,29.97948}, {34.68307,29.99243}},
    });
addReading(L"road-east-eg-gypsaria", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-qara", L"Eastern approach to Siwa by Qara", -500, 300, L"Reconstructed corridor",
    L"Two tracks linked the Libyan coast and the oasis of Ammon. This eastern alternative approaches by Qara. The broad dates place it in the classical to Roman comparison, without assigning it to Alexander.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{25.54069,29.20466}, {25.5423,29.20016}, {25.56141,29.19388}, {25.58967,29.17817}, {25.60252,29.16815}, {25.61859,29.15891}, {25.6848,29.14129}, {25.746,29.12041}, {25.75932,29.11223}, {25.77287,29.1106}, {25.78688,29.13022}, {25.80295,29.13645}, {25.8593,29.13635}, {25.86638,29.13807}, {25.87758,29.13807}, {25.88896,29.14152}, {25.90312,29.13501}, {25.92236,29.12965}, {25.97013,29.12659}, {25.98464,29.12226}, {26.01483,29.12016}, {26.02096,29.11822}, {26.03468,29.12076}, {26.06846,29.12037}, {26.07592,29.11894}, {26.08695,29.11176}, {26.10139,29.09729}, {26.14714,29.09849}, {26.17913,29.09609}, {26.20738,29.10222}, {26.22455,29.10932}, {26.25704,29.11425}, {26.27378,29.11406}, {26.28421,29.11693}, {26.29244,29.12181}, {26.29852,29.1234}, {26.30347,29.12909}, {26.30937,29.13176}, {26.32133,29.13233}, {26.3309,29.13482}, {26.34037,29.13472}, {26.35146,29.13068}, {26.36127,29.12928}, {26.37548,29.12219}, {26.39213,29.12133}, {26.40208,29.12573}, {26.4219,29.14973}, {26.44692,29.16489}, {26.45101,29.17422}, {26.44133,29.16355}, {26.44796,29.17259}, {26.45163,29.18522}, {26.45423,29.18668}, {26.45564,29.19514}, {26.4598,29.1993}, {26.46184,29.20501}, {26.46714,29.20834}, {26.46628,29.21249}, {26.46053,29.21786}, {26.45839,29.22456}, {26.46108,29.23027}, {26.46023,29.23213}, {26.46268,29.23345}, {26.46784,29.24261}, {26.47113,29.26068}, {26.47136,29.27468}, {26.47317,29.27814}, {26.46757,29.30758}, {26.46817,29.32892}, {26.46415,29.34032}, {26.46398,29.34517}, {26.46622,29.36862}, {26.46994,29.38581}, {26.47212,29.41374}, {26.47833,29.43391}, {26.47982,29.47913}, {26.47842,29.49176}, {26.48102,29.50026}, {26.48239,29.51429}, {26.48001,29.52916}, {26.46801,29.54956}, {26.46736,29.56572}, {26.48353,29.59815}, {26.49996,29.62391}, {26.49789,29.63196}, {26.49918,29.64526}, {26.51311,29.65324}, {26.52828,29.68243}, {26.54152,29.71995}, {26.57961,29.77839}, {26.58249,29.78719}, {26.60226,29.82765}, {26.61301,29.83504}, {26.63136,29.85441}, {26.64038,29.86718}, {26.64161,29.87258}, {26.64735,29.88169}, {26.65878,29.89509}, {26.66232,29.90405}, {26.67545,29.92557}, {26.69061,29.94522}, {26.70916,29.96441}, {26.71576,29.97883}, {26.72367,29.98949}, {26.72771,30.00266}, {26.72966,30.01619}, {26.73982,30.04319}, {26.76043,30.06963}, {26.7654,30.07808}, {26.77301,30.08734}, {26.7934,30.09965}, {26.80328,30.11117}, {26.81756,30.11943}, {26.8292,30.12355}, {26.83697,30.13218}, {26.85267,30.14318}, {26.85691,30.1509}, {26.86463,30.15958}, {26.8881,30.16687}, {26.90272,30.17804}, {26.91555,30.193}, {26.9228,30.19914}, {26.92909,30.20246}, {26.93579,30.20257}, {26.93997,30.20607}, {26.94675,30.20849}, {26.966,30.22328}, {26.98413,30.2322}, {26.98996,30.24013}, {27.00318,30.25223}, {27.00856,30.27858}, {27.00542,30.29652}, {27.00648,30.30977}, {27.00425,30.31531}, {26.99897,30.32213}, {26.99856,30.33443}, {26.99163,30.35236}, {26.98792,30.3589}, {26.98072,30.36341}, {26.97901,30.3722}, {26.99233,30.37529}, {27.00221,30.37198}, {27.01223,30.37741}, {27.01698,30.38443}, {27.02862,30.39639}, {27.03272,30.40584}, {27.03685,30.41088}, {27.04689,30.41667}, {27.06072,30.4186}, {27.067,30.42128}, {27.08558,30.42514}, {27.10193,30.44686}, {27.10533,30.44885}, {27.11641,30.46127}, {27.12699,30.50836}, {27.14013,30.52214}, {27.13991,30.52645}, {27.14306,30.52982}, {27.14897,30.54878}, {27.15883,30.56664}, {27.16253,30.57829}, {27.16501,30.5799}, {27.16767,30.58522}, {27.17024,30.59722}, {27.17522,30.60705}, {27.17491,30.61592}, {27.18452,30.62594}, {27.18635,30.64495}, {27.19655,30.65445}, {27.19857,30.66377}, {27.20078,30.66538}, {27.20269,30.67258}, {27.20715,30.67621}, {27.21074,30.68524}, {27.20797,30.69895}, {27.20872,30.70449}, {27.2179,30.71625}, {27.21928,30.72045}, {27.22153,30.73652}, {27.21981,30.74832}, {27.23116,30.77604}, {27.23562,30.79382}, {27.24445,30.81296}, {27.25068,30.81835}, {27.25363,30.82893}, {27.25657,30.83338}, {27.26468,30.83751}, {27.26858,30.84919}, {27.27427,30.85178}, {27.27817,30.8582}, {27.28242,30.8628}, {27.28729,30.86457}, {27.28885,30.86812}, {27.2864,30.88016}, {27.28101,30.88547}, {27.2768,30.89809}, {27.26281,30.91875}, {27.2682,30.93064}, {27.26473,30.94052}, {27.26495,30.95064}, {27.2676,30.95498}, {27.27773,30.9639}, {27.29914,30.98821}, {27.29788,30.99405}, {27.31012,31.02254}, {27.31351,31.05067}, {27.31715,31.06587}, {27.31411,31.10325}, {27.29825,31.1235}, {27.2822,31.14063}, {27.27616,31.16333}, {27.27573,31.19967}, {27.27142,31.21202}, {27.27489,31.23273}, {27.27661,31.25832}, {27.28093,31.27375}, {27.28221,31.28675}, {27.27202,31.32098}},
    });
addReading(L"road-east-eg-qara", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-sollum", L"Paraetonium to the escarpment at Sollum", -500, 300, L"Reconstructed corridor",
    L"A coastal corridor continued west to the marked change in relief at Catabathmus Maior. Routes into the interior diverged near the escarpment. The dates cover several ancient phases of the coast road. The coastal sketch overlaps model water in places. Its alignment is uncertain.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{27.23439,31.35394}, {27.21947,31.35612}, {27.20475,31.35563}, {27.19926,31.35356}, {27.17754,31.35429}, {27.16538,31.36047}, {27.14833,31.36365}, {27.11412,31.3647}, {27.09483,31.36988}, {27.07296,31.37881}, {27.05662,31.39069}, {27.04216,31.39598}, {27.01806,31.40844}, {26.95454,31.42683}, {26.94304,31.4362}, {26.93624,31.4381}, {26.91721,31.43682}, {26.90667,31.43418}, {26.87725,31.43336}, {26.84993,31.43674}, {26.82359,31.4463}, {26.8199,31.44964}, {26.81157,31.45302}, {26.78099,31.46024}, {26.76524,31.46636}, {26.76211,31.47198}, {26.75746,31.47522}, {26.74294,31.48049}, {26.73243,31.4816}, {26.70928,31.4808}, {26.65139,31.48909}, {26.59062,31.48761}, {26.57512,31.48987}, {26.55353,31.49568}, {26.532,31.48861}, {26.52926,31.48336}, {26.51914,31.48326}, {26.50392,31.49}, {26.48625,31.49275}, {26.46068,31.50301}, {26.43212,31.5096}, {26.40717,31.51148}, {26.3999,31.51399}, {26.35492,31.51981}, {26.32872,31.52501}, {26.31754,31.52892}, {26.31278,31.5293}, {26.30661,31.5254}, {26.29338,31.52998}, {26.28164,31.5287}, {26.26403,31.52983}, {26.21392,31.53713}, {26.18496,31.53828}, {26.15814,31.5414}, {26.0988,31.56069}, {26.04809,31.56878}, {26.0198,31.57484}, {25.95227,31.59763}, {25.92985,31.60756}, {25.92443,31.60839}, {25.88439,31.59597}, {25.83654,31.58378}, {25.8175,31.5807}, {25.80576,31.57611}, {25.78666,31.564}, {25.77343,31.5629}, {25.74992,31.55794}, {25.67698,31.52909}, {25.60386,31.51862}, {25.58494,31.51238}, {25.55463,31.50815}, {25.48647,31.4918}, {25.4706,31.48346}, {25.43662,31.46994}, {25.40864,31.4657}, {25.38383,31.46547}, {25.25861,31.48499}, {25.22451,31.50157}, {25.21287,31.51356}, {25.20146,31.52014}, {25.18371,31.52732}, {25.16995,31.53566}, {25.15264,31.55271}, {25.163,31.56326}, {25.16585,31.56195}, {25.16656,31.56302}, {25.1551,31.5718}, {25.09235,31.57077}},
    });
addReading(L"road-east-eg-sollum", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-jaghbub", L"Siwa to Jaghbub", -500, 300, L"Reconstructed corridor",
    L"Adjacent depressions form an east–west chain of water sources. The directory lists two routes between the oases. The branches illustrate alternatives around the low ground, without implying a single maintained road.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{25.52048,29.21587}, {25.51073,29.23059}, {25.4989,29.24173}, {25.49155,29.24307}, {25.4788,29.24045}, {25.46839,29.24154}, {25.46198,29.24802}, {25.43891,29.26462}, {25.43566,29.26882}, {25.39748,29.29232}, {25.39209,29.29826}, {25.38426,29.30237}, {25.37798,29.308}, {25.36306,29.31536}, {25.35429,29.32343}, {25.33765,29.34391}, {25.32425,29.34744}, {25.31393,29.35374}, {25.30758,29.36052}, {25.304,29.3676}, {25.29614,29.37165}, {25.29394,29.37547}, {25.2827,29.38275}, {25.27762,29.38825}, {25.26988,29.39193}, {25.26462,29.39958}, {25.25978,29.40178}, {25.25695,29.4054}, {25.25689,29.41176}, {25.25471,29.41512}, {25.23482,29.42091}, {25.22471,29.42857}, {25.21201,29.4312}, {25.2094,29.43502}, {25.20677,29.43531}, {25.20488,29.43758}, {25.20109,29.44545}, {25.18306,29.44854}, {25.18025,29.45161}, {25.17686,29.45166}, {25.17691,29.45446}, {25.163,29.46495}, {25.15899,29.47514}, {25.15105,29.48104}, {25.15344,29.48878}, {25.15175,29.49262}, {25.14578,29.49731}, {25.14266,29.51052}, {25.13632,29.51339}, {25.13042,29.52286}, {25.07339,29.57296}, {25.04278,29.60763}, {25.01945,29.62864}, {25.01271,29.63705}, {25.01283,29.64}, {25.0077,29.65109}, {25.00003,29.66235}, {24.98105,29.68594}, {24.95867,29.70714}, {24.91946,29.72548}, {24.90951,29.7345}, {24.88571,29.76427}, {24.87773,29.77261}, {24.87264,29.77577}, {24.84866,29.77498}, {24.8458,29.77285}, {24.8402,29.7727}, {24.83276,29.77977}, {24.82669,29.78826}, {24.81875,29.79312}, {24.80696,29.79227}, {24.79314,29.78763}, {24.79097,29.77817}, {24.78888,29.77504}, {24.7875,29.76479}, {24.77912,29.75036}, {24.76,29.74198}, {24.74067,29.74191}, {24.73573,29.74392}, {24.72113,29.74468}, {24.70333,29.74819}, {24.67165,29.76021}, {24.65988,29.7615}, {24.64459,29.7596}, {24.6396,29.75708}, {24.62806,29.75501}, {24.60587,29.75244}, {24.58845,29.74592}, {24.56999,29.74763}, {24.56446,29.74498}, {24.52667,29.74381}, {24.52293,29.7469}},
        {{25.4788,29.24045}, {25.46986,29.23632}, {25.45579,29.23348}, {25.44613,29.23501}, {25.41654,29.2233}, {25.40767,29.22462}, {25.3965,29.22853}, {25.39234,29.23179}, {25.38185,29.23313}, {25.36655,29.23793}, {25.35187,29.24896}, {25.3328,29.25862}, {25.30005,29.28862}, {25.29391,29.2991}, {25.2718,29.30737}, {25.26447,29.31355}, {25.25921,29.31586}, {25.2471,29.31781}, {25.23485,29.32492}, {25.2325,29.32937}, {25.22363,29.33381}, {25.20711,29.33842}, {25.19644,29.34444}, {25.17765,29.35904}, {25.17641,29.36256}, {25.16915,29.36883}, {25.16172,29.37339}, {25.15518,29.3811}, {25.15437,29.38493}, {25.14245,29.39292}, {25.13945,29.40343}, {25.12125,29.4093}, {25.1101,29.417}, {25.10707,29.42081}, {25.10332,29.42104}, {25.10168,29.42317}, {25.09235,29.42698}, {25.08584,29.42729}, {25.07992,29.4309}, {25.07184,29.43763}, {25.07132,29.44037}, {25.06691,29.44201}, {25.06817,29.44532}, {25.06698,29.44802}, {25.05532,29.46116}, {25.0456,29.46591}, {25.04082,29.47153}, {25.03503,29.47475}, {25.03363,29.47744}, {25.02172,29.48719}, {25.00721,29.49427}, {25.00535,29.49651}, {25.01111,29.50796}, {25.01252,29.51775}, {25.02332,29.52843}, {25.02741,29.5427}, {25.02295,29.55335}, {25.02242,29.5891}, {25.01885,29.60941}, {25.01945,29.62864}},
    });
addReading(L"road-east-eg-jaghbub", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-escarpment", L"From Jaghbub to the Mediterranean escarpment", -500, 300, L"Reconstructed corridor",
    L"The inland track climbs north towards the Mediterranean at the Sollum escarpment. The alternative towards Antipyrgos branches off on the plateau. The broad date covers the route tradition, not each bend.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{24.52293,29.7469}, {24.51851,29.77432}, {24.51799,29.79099}, {24.52104,29.79837}, {24.52121,29.81206}, {24.53209,29.82386}, {24.55959,29.84486}, {24.57547,29.86412}, {24.57314,29.91009}, {24.5686,29.92557}, {24.56535,29.93141}, {24.56013,29.95418}, {24.56025,29.9679}, {24.55866,29.97444}, {24.56002,29.99615}, {24.55623,30.00659}, {24.55525,30.02062}, {24.57009,30.06011}, {24.56814,30.06587}, {24.57037,30.07558}, {24.56813,30.07928}, {24.56883,30.08177}, {24.56681,30.0895}, {24.57001,30.09648}, {24.56617,30.10587}, {24.56707,30.1048}, {24.56766,30.10754}, {24.57103,30.10905}, {24.57587,30.11829}, {24.58316,30.12457}, {24.58111,30.1324}, {24.58302,30.14144}, {24.58818,30.15126}, {24.58704,30.15955}, {24.59031,30.17123}, {24.59267,30.17359}, {24.59142,30.18418}, {24.59293,30.19919}, {24.60153,30.21872}, {24.61111,30.23456}, {24.61871,30.24585}, {24.62956,30.25571}, {24.64688,30.31209}, {24.65783,30.32275}, {24.67661,30.33371}, {24.69998,30.35462}, {24.70462,30.36329}, {24.71931,30.37282}, {24.72871,30.39185}, {24.72754,30.39563}, {24.73039,30.40329}, {24.72779,30.41215}, {24.73092,30.41746}, {24.76111,30.44209}, {24.77771,30.44064}, {24.78989,30.44393}, {24.81267,30.4668}, {24.82084,30.49201}, {24.82376,30.51807}, {24.82945,30.5325}, {24.84061,30.57106}, {24.84072,30.57803}, {24.84464,30.59244}, {24.85073,30.60342}, {24.85429,30.61535}, {24.8547,30.62737}, {24.85878,30.64078}, {24.86092,30.65581}, {24.86324,30.65907}, {24.8651,30.67343}, {24.8672,30.67736}, {24.86621,30.68919}, {24.86982,30.69341}, {24.8795,30.72812}, {24.88317,30.73634}, {24.89072,30.74659}, {24.89563,30.76054}, {24.90402,30.76745}, {24.90437,30.77154}, {24.91541,30.79395}, {24.91978,30.79876}, {24.92823,30.80395}, {24.94483,30.82149}, {24.94832,30.82763}, {24.9612,30.83892}, {24.96557,30.85498}, {24.97146,30.86242}, {24.97057,30.87387}, {24.97211,30.88017}, {24.98005,30.89604}, {24.97945,30.89928}, {24.97218,30.90837}, {24.92346,30.9628}, {24.8997,31.0164}, {24.8873,31.04013}, {24.86747,31.09031}, {24.85625,31.12445}, {24.84987,31.1352}, {24.84775,31.14169}, {24.83865,31.2167}, {24.84083,31.24517}, {24.83743,31.26965}, {24.8404,31.27516}, {24.84054,31.27899}, {24.8363,31.283}, {24.83301,31.29134}, {24.8332,31.3045}, {24.83534,31.31736}, {24.83665,31.36082}, {24.83911,31.37243}, {24.84694,31.38704}, {24.85326,31.40297}, {24.87395,31.43974}, {24.88909,31.4469}, {24.9129,31.46143}, {24.93369,31.48555}, {24.9687,31.51692}, {24.98185,31.52441}, {25.01837,31.55253}, {25.04362,31.56364}, {25.09235,31.57077}},
    });
addReading(L"road-east-eg-escarpment", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-tobruk", L"The plateau approach to Antipyrgos", -500, 300, L"Reconstructed corridor",
    L"A northwestern branch from the Jaghbub route reaches the vicinity of modern Tobruk. The plateau supports several possible lines. The ancient harbour entrance is outside this reconstruction.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{24.58111,30.1324}, {24.57582,30.13419}, {24.56925,30.14124}, {24.56537,30.14225}, {24.55585,30.15243}, {24.55273,30.16261}, {24.54299,30.1803}, {24.53041,30.21881}, {24.5236,30.22536}, {24.51445,30.23943}, {24.50777,30.24321}, {24.50505,30.25354}, {24.49378,30.27156}, {24.48995,30.28057}, {24.49144,30.29018}, {24.48081,30.30966}, {24.46371,30.37735}, {24.4513,30.41249}, {24.44107,30.45086}, {24.4344,30.46888}, {24.43086,30.47391}, {24.41266,30.53192}, {24.3993,30.55271}, {24.38221,30.58818}, {24.37136,30.61097}, {24.36978,30.62325}, {24.34315,30.67669}, {24.34291,30.69038}, {24.34044,30.69843}, {24.30352,30.79251}, {24.29507,30.82657}, {24.27781,30.8737}, {24.22085,30.97733}, {24.21472,31.00026}, {24.21525,31.01463}, {24.18229,31.09378}, {24.1745,31.11682}, {24.1378,31.20773}, {24.11158,31.31321}, {24.03152,31.53651}, {23.99239,31.57664}, {23.98139,31.5818}, {23.97012,31.59153}, {23.94853,31.61483}, {23.9446,31.62723}, {23.94482,31.64204}, {23.95337,31.65837}, {23.95465,31.66389}, {23.95352,31.6738}, {23.95775,31.67962}, {23.96093,31.69927}, {23.96191,31.71765}, {23.96463,31.72558}, {23.96539,31.73624}, {23.95329,31.79086}, {23.9384,31.81472}, {23.93696,31.8343}, {23.93403,31.84727}, {23.92505,31.86133}, {23.92281,31.87515}, {23.91171,31.89688}, {23.91253,31.912}, {23.91986,31.92322}, {23.92956,31.94417}, {23.95943,31.9928}, {23.96544,32.01059}},
    });
addReading(L"road-east-eg-tobruk", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-bahariya", L"Siwa and the Bahariya depression", -500, 500, L"Reconstructed corridor",
    L"The long eastern route to the Small Oasis leaves the Qara branch southeast of Siwa. The comparison spans multiple periods. Tracks can shift with sand and water supplies, and vertices here do not denote wells.",
    L"Barrington Atlas, map 73 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL073_.pdf",
    {
        {{26.10139,29.09729}, {26.11053,29.09143}, {26.11861,29.08861}, {26.12688,29.08269}, {26.1335,29.07133}, {26.14524,29.06546}, {26.15992,29.0612}, {26.18826,29.06061}, {26.22291,29.04755}, {26.24934,29.02919}, {26.25917,29.01994}, {26.26182,29.01202}, {26.27151,28.99601}, {26.28487,28.96635}, {26.31173,28.93993}, {26.33185,28.92481}, {26.35416,28.90117}, {26.36226,28.89583}, {26.38265,28.89005}, {26.39838,28.88822}, {26.42192,28.87694}, {26.43118,28.87418}, {26.44261,28.88199}, {26.45163,28.88073}, {26.48762,28.85962}, {26.51684,28.84567}, {26.53035,28.84082}, {26.55164,28.82688}, {26.56926,28.82476}, {26.60365,28.80898}, {26.634,28.79836}, {26.66933,28.7822}, {26.7011,28.77461}, {26.71871,28.76125}, {26.78165,28.72501}, {26.79891,28.72009}, {26.8208,28.71699}, {26.83162,28.70605}, {26.84512,28.7034}, {26.88792,28.70159}, {27.00294,28.70734}, {27.0266,28.70554}, {27.06853,28.71379}, {27.10725,28.71666}, {27.15958,28.71522}, {27.17141,28.71164}, {27.2051,28.70913}, {27.25277,28.71415}, {27.3465,28.70342}, {27.38825,28.69172}, {27.39926,28.69493}, {27.4401,28.69356}, {27.48108,28.71163}, {27.50589,28.71182}, {27.51218,28.71736}, {27.52506,28.71934}, {27.53492,28.71501}, {27.53934,28.70862}, {27.54592,28.70543}, {27.56189,28.70261}, {27.59874,28.70193}, {27.62737,28.69606}, {27.69755,28.71118}, {27.71297,28.70986}, {27.72251,28.70208}, {27.72809,28.69298}, {27.73455,28.67565}, {27.74908,28.65554}, {27.75657,28.64233}, {27.76335,28.62368}, {27.7735,28.61128}, {27.78468,28.60498}, {27.79565,28.58611}, {27.80498,28.57529}, {27.84651,28.55791}, {27.86408,28.55847}, {27.88682,28.55668}, {27.91989,28.54607}, {27.95457,28.52342}, {27.97477,28.50557}, {27.99318,28.49439}, {28.00568,28.48931}, {28.05563,28.48142}, {28.08326,28.47399}, {28.10904,28.4755}, {28.116,28.47992}, {28.12891,28.49269}, {28.14192,28.50135}, {28.16534,28.51149}, {28.17052,28.51095}, {28.18705,28.51949}, {28.1977,28.52166}, {28.2161,28.51733}, {28.22375,28.52106}, {28.23916,28.52443}, {28.27234,28.53574}, {28.31404,28.54528}, {28.35383,28.54983}, {28.37864,28.54587}, {28.47968,28.51632}, {28.48169,28.51432}, {28.5246,28.49589}, {28.56461,28.4747}, {28.57397,28.46833}, {28.60308,28.45803}, {28.61793,28.44724}, {28.65592,28.42742}, {28.66696,28.42657}, {28.67343,28.4188}, {28.69456,28.41137}, {28.6973,28.40778}, {28.71198,28.40347}, {28.72538,28.39753}, {28.74205,28.39834}, {28.76388,28.40278}, {28.76784,28.40525}, {28.77993,28.40448}, {28.7951,28.40679}, {28.80646,28.40469}, {28.8143,28.38252}, {28.81425,28.37146}, {28.81635,28.36551}, {28.82576,28.35739}, {28.84117,28.35024}, {28.85278,28.35042}, {28.87064,28.34762}},
    });
addReading(L"road-east-eg-bahariya", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-fayum", L"Bahariya to the Faiyum margin", -30, 300, L"Reconstructed corridor",
    L"Caravans approaching the Faiyum from Bahariya could branch towards Dionysias in the west or reach the southern margin. The marks show the approach to cultivated ground. Their dates refer to the Roman evidence for alternative routes.",
    L"Egypt and the Levant · caravan routes between the Faiyum and Bahariya", L"https://austriaca.at/0xc1aa5572%200x003a440c.pdf#page=3",
    {
        {{28.87064,28.34762}, {28.87568,28.35865}, {28.88489,28.37094}, {28.89211,28.37574}, {28.90706,28.39297}, {28.91561,28.40632}, {28.92509,28.4162}, {28.96546,28.44156}, {28.98048,28.44552}, {28.99468,28.458}, {29.00767,28.46441}, {29.01049,28.46791}, {29.01921,28.46868}, {29.02212,28.47159}, {29.03664,28.47143}, {29.04763,28.4777}, {29.06324,28.4967}, {29.06526,28.49753}, {29.06897,28.49578}, {29.07837,28.49968}, {29.08659,28.50129}, {29.09441,28.50524}, {29.10412,28.50597}, {29.10575,28.50869}, {29.10829,28.50753}, {29.11437,28.50843}, {29.1244,28.51242}, {29.13127,28.51783}, {29.14303,28.5214}, {29.15465,28.52276}, {29.16707,28.5292}, {29.19911,28.53552}, {29.20572,28.53931}, {29.21656,28.54201}, {29.22628,28.549}, {29.25883,28.54616}, {29.27353,28.54771}, {29.29599,28.56028}, {29.30876,28.56389}, {29.33898,28.56853}, {29.34778,28.57435}, {29.36434,28.5782}, {29.36717,28.58092}, {29.3998,28.59278}, {29.41389,28.59989}, {29.4247,28.60078}, {29.43373,28.60561}, {29.44479,28.60539}, {29.45988,28.60995}, {29.46258,28.61275}, {29.47097,28.61508}, {29.48413,28.61659}, {29.49959,28.61555}, {29.55588,28.62003}, {29.6021,28.63197}, {29.60631,28.6361}, {29.62119,28.64353}, {29.66456,28.66087}, {29.67753,28.67044}, {29.69146,28.67354}, {29.69341,28.67641}, {29.73711,28.6932}, {29.77049,28.7083}, {29.8135,28.73772}, {29.83243,28.75366}, {29.86799,28.77155}, {29.87996,28.77936}, {29.88259,28.78286}, {29.93429,28.81356}, {29.97644,28.83191}, {29.99837,28.84838}, {30.00345,28.8512}, {30.00772,28.85077}, {30.02961,28.86172}, {30.03485,28.86685}, {30.04406,28.86966}, {30.04879,28.87672}, {30.05396,28.88}, {30.05442,28.88344}, {30.06003,28.89004}, {30.06871,28.89454}, {30.07429,28.90088}, {30.08468,28.90794}, {30.09213,28.9157}, {30.09349,28.92153}, {30.09592,28.92348}, {30.11498,28.93398}, {30.12393,28.94156}, {30.14862,28.94983}, {30.17147,28.96597}, {30.18684,28.97443}, {30.19915,28.98477}, {30.21829,28.99024}, {30.22923,29.00007}, {30.24607,29.01066}, {30.24957,29.01818}, {30.26666,29.0222}, {30.28145,29.03041}, {30.30384,29.0528}, {30.31286,29.05976}, {30.3235,29.06435}, {30.3525,29.0704}, {30.38547,29.07499}, {30.41092,29.07311}, {30.42991,29.08855}, {30.44368,29.09398}, {30.46287,29.09753}, {30.48831,29.09873}, {30.53139,29.09796}, {30.57051,29.10285}, {30.58844,29.11034}, {30.60637,29.11197}, {30.69211,29.10089}, {30.71987,29.10709}, {30.75178,29.10602}, {30.76278,29.10782}},
        {{30.28145,29.03041}, {30.28253,29.04777}, {30.28813,29.06237}, {30.29214,29.06869}, {30.32547,29.09338}, {30.32614,29.13826}, {30.32941,29.15905}, {30.33119,29.20478}, {30.32405,29.25448}, {30.33143,29.27195}, {30.34951,29.29817}, {30.36065,29.31905}, {30.36505,29.3404}, {30.37782,29.3555}, {30.39121,29.37916}, {30.40162,29.3931}, {30.41842,29.4057}},
    });
addReading(L"road-east-eg-fayum", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-farafra", L"From Bahariya to Farafra", -30, 500, L"Reconstructed corridor",
    L"From the smaller depression the caravan route continues south to Farafra, between the escarpment and sand. Its broad Roman window is a viewing convention for an ancient route with no precise opening date.",
    L"N. Aravecchia, ʿAin el-Gedida, introduction and pl. 1.3", L"https://dlib.nyu.edu/awdl/isaw/idm-amheida_iv/1_introduction.html",
    {
        {{28.87064,28.34762}, {28.84092,28.31872}, {28.83266,28.30541}, {28.81632,28.29271}, {28.801,28.27234}, {28.7754,28.23182}, {28.74818,28.15459}, {28.74455,28.13403}, {28.7387,28.12153}, {28.70422,28.09028}, {28.69192,28.08261}, {28.67257,28.06205}, {28.66107,28.05338}, {28.64535,28.03826}, {28.63103,28.02193}, {28.61519,27.9974}, {28.59998,27.92252}, {28.58909,27.89773}, {28.56571,27.85559}, {28.54655,27.81405}, {28.53647,27.79591}, {28.53423,27.78138}, {28.52717,27.77748}, {28.52202,27.76735}, {28.52263,27.76361}, {28.5181,27.72798}, {28.51965,27.71785}, {28.52598,27.71534}, {28.52703,27.70692}, {28.53059,27.70076}, {28.53332,27.69914}, {28.5332,27.69538}, {28.53526,27.69405}, {28.53747,27.68901}, {28.53982,27.68829}, {28.54384,27.65165}, {28.54667,27.65032}, {28.55255,27.64223}, {28.55214,27.6321}, {28.5552,27.62872}, {28.55536,27.62449}, {28.55954,27.62042}, {28.5625,27.61207}, {28.55966,27.59831}, {28.56275,27.59367}, {28.56275,27.58734}, {28.53798,27.54979}, {28.51927,27.52618}, {28.49449,27.48618}, {28.47578,27.46863}, {28.44312,27.44626}, {28.43829,27.43871}, {28.43538,27.43708}, {28.40135,27.43065}, {28.38647,27.43065}, {28.35887,27.43566}, {28.33546,27.42281}, {28.32046,27.41863}, {28.28908,27.40608}, {28.27587,27.39155}, {28.23425,27.37569}, {28.20617,27.35554}, {28.14968,27.28881}, {28.11268,27.21547}, {28.0628,27.17649}, {27.9945,27.09284}, {27.97134,27.06123}},
    });
addReading(L"road-east-eg-farafra", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-qasr", L"Farafra to the northern Dakhla escarpment", -30, 500, L"Reconstructed corridor",
    L"The route enters Dakhla by the escarpment near El-Qasr. The southern end represents the Bab el-Qasmund approach. The comparison uses the Roman period and does not transfer modern highway geometry to this passage.",
    L"N. Aravecchia, ʿAin el-Gedida, introduction and pl. 1.3", L"https://dlib.nyu.edu/awdl/isaw/idm-amheida_iv/1_introduction.html",
    {
        {{27.97134,27.06123}, {28.13494,27.011}, {28.24996,26.95954}, {28.28023,26.93533}, {28.44538,26.74171}, {28.61008,26.53853}, {28.76451,26.23009}, {28.87449,26.03637}, {28.89251,25.94941}, {28.90012,25.89508}, {28.89572,25.87223}, {28.89623,25.85851}, {28.8891,25.80468}, {28.88621,25.79574}, {28.88416,25.79477}, {28.88147,25.78933}, {28.87872,25.77697}, {28.87856,25.75982}, {28.88167,25.74845}, {28.88861,25.73518}, {28.8901,25.71767}, {28.88723,25.71367}, {28.88212,25.7104}, {28.88102,25.7027}},
    });
addReading(L"road-east-eg-qasr", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-kellis", L"Settlements of the Dakhla depression", -30, 500, L"Reconstructed corridor",
    L"A chain of settlements along the oasis floor connected Mothis, Kellis and the east of Dakhla. The proposed Roman and late antique dates are uncertain. Alternative branches need not have been in use together.",
    L"Barrington Atlas, map 79 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL079_.pdf",
    {
        {{28.88102,25.7027}, {28.87935,25.70165}, {28.88031,25.70034}, {28.87812,25.66893}, {28.8749,25.64676}, {28.89077,25.60083}, {28.91928,25.56694}, {29.0416,25.52727}, {29.10235,25.52107}, {29.14451,25.53016}, {29.17963,25.54008}, {29.2598,25.5562}, {29.297,25.53967}, {29.32303,25.51611}, {29.33667,25.511}},
        {{28.91928,25.56694}, {28.94087,25.52016}, {28.96774,25.49416}, {28.97864,25.48737}, {29.10235,25.52107}},
    });
addReading(L"road-east-eg-kellis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-amur", L"The high route between Dakhla and Kharga", 300, 500, L"Reconstructed corridor",
    L"The Darb Ain Amur crosses the Abu Tartur plateau. A small oasis provides a water source between the two basins. Several surviving tracks approach northern Kharga. The late Roman window reflects sites beside the route.",
    L"C. Rossi and S. Ikram, North Kharga Oasis Survey · desert roads", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf",
    {
        {{29.33667,25.511}, {29.36859,25.4895}, {29.39131,25.48151}, {29.40445,25.47974}, {29.42326,25.48204}, {29.46178,25.49145}, {29.48485,25.5037}, {29.53177,25.52391}, {29.5469,25.53413}, {29.55035,25.53928}, {29.5723,25.5489}, {29.57748,25.55685}, {29.60004,25.56426}, {29.60685,25.56279}, {29.609,25.56392}, {29.6163,25.56291}, {29.64948,25.56455}, {29.66028,25.56148}, {29.66509,25.56185}, {29.6777,25.56722}, {29.6858,25.56641}, {29.69583,25.57005}, {29.70901,25.57226}, {29.71876,25.57699}, {29.75314,25.58073}, {29.77801,25.58701}, {29.80627,25.58978}, {29.84167,25.58932}, {29.84879,25.59143}, {29.85766,25.59863}, {29.87533,25.60241}, {29.90688,25.61273}, {29.91823,25.61918}, {29.94559,25.62541}, {29.97225,25.63435}, {29.97863,25.63421}, {29.98779,25.64323}, {29.99128,25.65062}, {30.00158,25.65017}, {30.00751,25.6469}, {30.0151,25.64621}, {30.01664,25.65489}, {30.02446,25.65099}, {30.03242,25.65704}, {30.03672,25.65753}, {30.04484,25.65491}, {30.05102,25.66315}, {30.06335,25.65738}, {30.08305,25.66208}, {30.09748,25.67417}, {30.10085,25.6754}, {30.13185,25.67631}, {30.1788,25.68473}, {30.21202,25.6848}, {30.2465,25.68952}, {30.27522,25.68949}, {30.28867,25.69276}, {30.30528,25.69401}, {30.3129,25.69869}, {30.32663,25.70316}, {30.33929,25.7052}, {30.36107,25.71205}, {30.36665,25.71539}, {30.3773,25.71712}, {30.39212,25.72519}, {30.4087,25.72303}, {30.42266,25.72912}, {30.42666,25.71961}, {30.43035,25.69889}, {30.43405,25.69821}, {30.44662,25.68045}, {30.51069,25.68314}, {30.52351,25.69239}, {30.5358,25.69707}},
    });
addReading(L"road-east-eg-amur", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-ghubari", L"The low route between Dakhla and Kharga", -30, 500, L"Reconstructed corridor",
    L"The Darb el-Ghubari goes south round the plateau, avoiding the more difficult crossing by Ain Amur. The Roman comparison shows the two route choices side by side. Their individual stages are uncertain.",
    L"N. Aravecchia, ʿAin el-Gedida, introduction and pl. 1.3", L"https://dlib.nyu.edu/awdl/isaw/idm-amheida_iv/1_introduction.html",
    {
        {{29.33667,25.511}, {29.33923,25.48861}, {29.34611,25.45819}, {29.37867,25.39849}, {29.48521,25.33004}, {29.52008,25.30938}, {29.6744,25.24998}, {29.73833,25.2235}, {29.7887,25.21446}, {29.83131,25.21059}, {29.89588,25.22802}, {29.93796,25.23221}, {30.00367,25.22601}, {30.04871,25.22559}, {30.07144,25.23221}, {30.1045,25.25948}, {30.12599,25.27353}, {30.248,25.32383}, {30.3083,25.34023}, {30.36305,25.36615}, {30.45165,25.39339}, {30.50277,25.41706}, {30.53629,25.44736}, {30.55423,25.47258}},
        {{28.97864,25.48737}, {28.9946,25.46902}, {29.05007,25.44779}, {29.17834,25.42006}, {29.26674,25.41182}, {29.31657,25.40272}, {29.37867,25.39849}},
    });
addReading(L"road-east-eg-ghubari", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-tawil", L"Dakhla to the Nile near Manfalut", -323, 500, L"Reconstructed corridor",
    L"Tracks leaving the northern escarpment of Dakhla converge towards the Nile near Manfalut. This is a schematic guide to the Darb el-Tawil system. The directory groups the broad connection from Hellenistic through late Roman times.",
    L"Barrington Atlas, map 77 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL077_.pdf",
    {
        {{29.2598,25.5562}, {29.27228,25.56951}, {29.29489,25.58812}, {29.31195,25.59587}, {29.3484,25.60234}, {29.36469,25.61009}, {29.38531,25.62541}, {29.39351,25.62943}, {29.41071,25.6319}, {29.41982,25.63106}, {29.44011,25.63254}, {29.44994,25.63223}, {29.45525,25.63}, {29.47268,25.63459}, {29.47546,25.63712}, {29.47622,25.64029}, {29.4891,25.64065}, {29.50273,25.64697}, {29.51652,25.64826}, {29.5279,25.65403}, {29.53227,25.65459}, {29.54381,25.66505}, {29.55059,25.66919}, {29.55234,25.67436}, {29.55194,25.67901}, {29.5563,25.68412}, {29.55756,25.68354}, {29.56776,25.69052}, {29.57849,25.69247}, {29.58137,25.69629}, {29.58782,25.69743}, {29.59043,25.70823}, {29.61651,25.71647}, {29.62794,25.72512}, {29.63843,25.72805}, {29.64429,25.73315}, {29.65597,25.73834}, {29.65985,25.7467}, {29.66903,25.75453}, {29.67921,25.76925}, {29.68417,25.77249}, {29.68562,25.77832}, {29.70222,25.80263}, {29.71148,25.81365}, {29.71327,25.81412}, {29.72183,25.82749}, {29.72999,25.83362}, {29.74333,25.85643}, {29.75428,25.8688}, {29.75916,25.87405}, {29.76038,25.87947}, {29.76312,25.88326}, {29.78548,25.91054}, {29.79449,25.92414}, {29.8281,25.95168}, {29.83821,25.95755}, {29.85251,25.96248}, {29.90802,25.97725}, {29.92136,25.98328}, {29.92572,25.98905}, {29.92689,25.99603}, {29.92583,26.00181}, {29.93209,26.02027}, {29.93046,26.02421}, {29.93266,26.03414}, {29.94015,26.0463}, {29.95194,26.05945}, {29.9543,26.06443}, {29.99276,26.09081}, {30.01203,26.10215}, {30.01435,26.11067}, {30.02262,26.11884}, {30.02959,26.12951}, {30.02898,26.13886}, {30.03109,26.14306}, {30.03851,26.1491}, {30.04377,26.16209}, {30.04422,26.17787}, {30.04299,26.18439}, {30.04491,26.18703}, {30.04778,26.19859}, {30.04646,26.23231}, {30.04851,26.23825}, {30.04548,26.25508}, {30.04538,26.26846}, {30.04589,26.29857}, {30.04768,26.3059}, {30.06136,26.32806}, {30.06888,26.34588}, {30.07999,26.35934}, {30.08603,26.37036}, {30.09836,26.38343}, {30.10914,26.39202}, {30.11566,26.40409}, {30.13124,26.41595}, {30.14049,26.42691}, {30.14621,26.43653}, {30.16609,26.45618}, {30.17046,26.4572}, {30.17847,26.4627}, {30.1925,26.48353}, {30.20677,26.49532}, {30.20917,26.49961}, {30.21765,26.50432}, {30.22103,26.50943}, {30.2395,26.52164}, {30.25694,26.53858}, {30.27461,26.5496}, {30.32261,26.58567}, {30.32666,26.59693}, {30.33359,26.60223}, {30.33967,26.61041}, {30.34083,26.61993}, {30.34457,26.63135}, {30.34768,26.63527}, {30.35403,26.65605}, {30.35962,26.66668}, {30.37062,26.67563}, {30.3719,26.67915}, {30.37726,26.68333}, {30.38282,26.69069}, {30.38684,26.6983}, {30.39656,26.70762}, {30.40833,26.72382}, {30.41325,26.72732}, {30.43072,26.74736}, {30.43718,26.75968}, {30.4407,26.76205}, {30.44835,26.77463}, {30.45672,26.78243}, {30.47117,26.80334}, {30.47611,26.80737}, {30.48107,26.81702}, {30.4987,26.84024}, {30.50109,26.84563}, {30.51353,26.86046}, {30.52371,26.86989}, {30.52579,26.87787}, {30.5307,26.88139}, {30.5408,26.89393}, {30.54985,26.9123}, {30.55496,26.91742}, {30.56251,26.91935}, {30.56546,26.92173}, {30.56892,26.9284}, {30.60038,26.96079}, {30.62735,26.9843}, {30.65161,27.00248}, {30.66548,27.01925}, {30.67986,27.03343}, {30.68825,27.0492}, {30.69124,27.0507}, {30.70203,27.06268}, {30.72429,27.09343}, {30.73118,27.09902}, {30.73815,27.10764}, {30.74377,27.11013}, {30.76569,27.12956}, {30.77828,27.1371}, {30.79898,27.15371}, {30.80686,27.16591}, {30.82084,27.1745}, {30.85418,27.21284}, {30.86616,27.22102}, {30.87135,27.22152}, {30.9051,27.24339}, {30.92177,27.25128}, {30.93086,27.26196}},
        {{28.88102,25.7027}, {28.88837,25.70076}, {28.90444,25.7032}, {28.91235,25.69979}, {28.94359,25.70137}, {28.95613,25.69878}, {28.96288,25.70082}, {28.96492,25.69951}, {28.99261,25.69922}, {29.0074,25.69702}, {29.02357,25.70087}, {29.02849,25.69998}, {29.03425,25.70342}, {29.04043,25.70186}, {29.04768,25.69624}, {29.05359,25.69666}, {29.06286,25.69862}, {29.08699,25.70833}, {29.09037,25.71351}, {29.1053,25.71776}, {29.1061,25.71998}, {29.1095,25.72125}, {29.11539,25.71961}, {29.11784,25.72272}, {29.12561,25.71843}, {29.129,25.71945}, {29.13191,25.71826}, {29.13878,25.72096}, {29.15133,25.71978}, {29.15604,25.7237}, {29.16008,25.72378}, {29.16601,25.72836}, {29.16935,25.73505}, {29.17872,25.74308}, {29.19178,25.74861}, {29.26363,25.74717}, {29.2795,25.74844}, {29.31599,25.76509}, {29.32922,25.7727}, {29.34296,25.77794}, {29.37369,25.78247}, {29.41484,25.78497}, {29.44289,25.78886}, {29.49184,25.80203}, {29.54327,25.81276}, {29.55197,25.81723}, {29.57913,25.82042}, {29.5799,25.8232}, {29.58804,25.8268}, {29.59647,25.83371}, {29.61477,25.84374}, {29.61767,25.84663}, {29.62805,25.84933}, {29.63265,25.85243}, {29.64902,25.85502}, {29.6604,25.85312}, {29.68646,25.85342}, {29.71112,25.84983}, {29.7223,25.85063}, {29.72779,25.85522}, {29.74389,25.86233}, {29.75428,25.8688}},
    });
addReading(L"road-east-eg-tawil", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-lycopolis", L"The Asyut approach to Hibis", -323, 500, L"Reconstructed corridor",
    L"A southbound desert route left the Nile valley near Asyut and entered Kharga from the north. The comparison spans Hellenistic to late Roman evidence. Tightly grouped wells near the oasis do not locate every ancient track.",
    L"Barrington Atlas, map 77 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL077_.pdf",
    {
        {{31.0725,27.20973}, {31.02277,27.17748}, {31.01543,27.16081}, {31.01523,27.14888}, {31.02269,27.14183}, {31.03116,27.1385}, {31.03123,27.13586}, {31.01598,27.12705}, {31.0153,27.12074}, {31.00141,27.09661}, {30.99198,27.05233}, {30.99156,27.04375}, {30.98701,27.02924}, {30.98002,27.01399}, {30.96625,26.99821}, {30.93797,26.9568}, {30.93905,26.92558}, {30.93389,26.92036}, {30.93184,26.91168}, {30.92386,26.89984}, {30.91064,26.89007}, {30.90683,26.88425}, {30.89857,26.86116}, {30.89539,26.844}, {30.88982,26.82983}, {30.88253,26.82532}, {30.87255,26.80931}, {30.83313,26.76888}, {30.82271,26.72668}, {30.80564,26.67615}, {30.80022,26.66625}, {30.79054,26.63948}, {30.78977,26.62537}, {30.78449,26.6153}, {30.78492,26.61153}, {30.78235,26.60638}, {30.78088,26.59439}, {30.78099,26.58311}, {30.78418,26.56214}, {30.78359,26.55393}, {30.78506,26.54526}, {30.78766,26.54117}, {30.78635,26.53779}, {30.78743,26.53366}, {30.78503,26.52591}, {30.78807,26.51849}, {30.7869,26.51571}, {30.78935,26.51161}, {30.78556,26.50046}, {30.78897,26.45456}, {30.78746,26.4344}, {30.77842,26.4153}, {30.77575,26.39789}, {30.76267,26.38512}, {30.74236,26.35642}, {30.73874,26.35564}, {30.73222,26.34763}, {30.72078,26.32753}, {30.71895,26.31995}, {30.71775,26.31356}, {30.71821,26.2932}, {30.71312,26.27201}, {30.71435,26.2491}, {30.70961,26.21121}, {30.71066,26.20867}, {30.70923,26.19974}, {30.71259,26.19029}, {30.71269,26.18444}, {30.70812,26.18003}, {30.71007,26.17189}, {30.70717,26.15954}, {30.70745,26.13686}, {30.71036,26.11316}, {30.70932,26.10286}, {30.71436,26.08175}, {30.72527,26.05178}, {30.72672,26.04144}, {30.73422,26.02587}, {30.73933,26.00808}, {30.75471,25.987}, {30.75777,25.97975}, {30.75748,25.97287}, {30.76245,25.9658}, {30.75762,25.95868}, {30.74909,25.96049}, {30.74755,25.95836}, {30.74041,25.95825}, {30.73652,25.95609}, {30.73205,25.9426}, {30.71745,25.9247}, {30.70791,25.91696}, {30.70475,25.90484}, {30.70361,25.90682}, {30.70136,25.90477}, {30.69942,25.90605}, {30.69387,25.90594}, {30.6791,25.90358}, {30.66557,25.9015}, {30.61811,25.86873}, {30.61057,25.8117}, {30.60591,25.79613}, {30.59295,25.77002}, {30.58885,25.74112}, {30.57777,25.73687}, {30.57347,25.73417}, {30.57243,25.7292}, {30.56744,25.72852}, {30.55659,25.71962}, {30.53831,25.71069}, {30.5358,25.69707}, {30.53646,25.65776}, {30.54421,25.62873}, {30.54989,25.61529}, {30.54958,25.60379}, {30.54508,25.59579}, {30.54224,25.56914}, {30.54343,25.56339}, {30.54443,25.51265}, {30.54855,25.49023}, {30.55423,25.47258}},
    });
addReading(L"road-east-eg-lycopolis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-abydos", L"Hibis to Abydos", -323, 500, L"Reconstructed corridor",
    L"A route east from Hibis reaches the Nile valley near Abydos. The western stages share the Kharga approaches with other desert tracks. The long date range refers to evidence for the connection, not a maintained road surface.",
    L"Barrington Atlas, map 77 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL077_.pdf",
    {
        {{30.55423,25.47258}, {30.61233,25.49522}, {30.73469,25.60326}, {30.74399,25.63644}, {30.75079,25.64378}, {30.75341,25.65006}, {30.76589,25.65587}, {30.7685,25.65935}, {30.77841,25.66211}, {30.7827,25.66751}, {30.79499,25.67168}, {30.79915,25.67485}, {30.81373,25.67567}, {30.81657,25.67753}, {30.82292,25.67706}, {30.82358,25.67898}, {30.82856,25.6819}, {30.84161,25.68701}, {30.84533,25.69039}, {30.84604,25.69514}, {30.856,25.696}, {30.87169,25.69031}, {30.88536,25.69741}, {30.8978,25.70054}, {30.90897,25.70532}, {30.92536,25.71961}, {30.95176,25.72904}, {30.95633,25.73325}, {30.95912,25.74144}, {30.96565,25.74904}, {30.96962,25.74821}, {30.97086,25.74995}, {30.97697,25.74838}, {30.97937,25.75202}, {30.98408,25.75127}, {30.98458,25.75722}, {30.99044,25.75681}, {30.994,25.75813}, {30.9959,25.76532}, {31.01929,25.76268}, {31.0259,25.76367}, {31.02994,25.76741}, {31.03466,25.77684}, {31.07128,25.78619}, {31.08332,25.78793}, {31.09326,25.78634}, {31.12038,25.78888}, {31.12677,25.78793}, {31.13217,25.79083}, {31.14317,25.80224}, {31.14872,25.79908}, {31.15214,25.79957}, {31.15464,25.80263}, {31.17484,25.81014}, {31.1948,25.8197}, {31.2072,25.8271}, {31.21583,25.83761}, {31.222,25.84175}, {31.23743,25.8433}, {31.26962,25.84976}, {31.29008,25.84305}, {31.29323,25.84361}, {31.30506,25.85728}, {31.31077,25.85792}, {31.31556,25.86119}, {31.32317,25.863}, {31.36386,25.86445}, {31.37815,25.85778}, {31.38315,25.85712}, {31.4382,25.8853}, {31.44312,25.89866}, {31.44556,25.91054}, {31.44877,25.91624}, {31.49374,25.97073}, {31.51722,25.98823}, {31.55577,26.02069}, {31.5742,26.04167}, {31.58186,26.04833}, {31.59045,26.05175}, {31.60543,26.06116}, {31.62138,26.07481}, {31.63286,26.08143}, {31.63911,26.07859}, {31.64317,26.07859}, {31.64851,26.08137}, {31.65037,26.0845}, {31.65728,26.08648}, {31.65891,26.09496}, {31.6657,26.10587}, {31.67163,26.11272}, {31.68225,26.11934}, {31.71314,26.12213}, {31.74282,26.1356}, {31.74828,26.13316}, {31.76712,26.13201}, {31.77933,26.13601}, {31.79188,26.13803}, {31.801,26.14373}, {31.81773,26.14919}, {31.83184,26.15163}, {31.83462,26.15134}, {31.83681,26.14907}, {31.85591,26.16571}, {31.86281,26.16307}, {31.86783,26.16391}, {31.87687,26.16771}, {31.88369,26.17542}, {31.9254,26.18087}},
    });
addReading(L"road-east-eg-abydos", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-kharga", L"The north–south axis of Kharga", -30, 500, L"Reconstructed corridor",
    L"The low ground runs south from Hibis towards Baris and Dush. The directory treats the period assignment of many tracks here as tentative. This line gives a regional axis through the cultivated pockets.",
    L"Barrington Atlas, map 79 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL079_.pdf",
    {
        {{30.55423,25.47258}, {30.5483,25.4142}, {30.55077,25.31088}, {30.55014,25.27649}, {30.54572,25.23389}, {30.53783,25.18624}, {30.53531,25.14491}, {30.54036,25.0919}, {30.55235,25.03352}, {30.55974,24.96282}, {30.56369,24.88492}, {30.57601,24.79174}, {30.59777,24.68033}, {30.63872,24.63421}, {30.6687,24.60326}, {30.68995,24.58616}, {30.69872,24.57703}},
    });
addReading(L"road-east-eg-kharga", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-farshut", L"The plateau shortcut west of Thebes", -1000, -945, L"Reconstructed corridor",
    L"The Farshut Road crosses high ground behind Thebes to shorten the detour around the Nile bend. The comparison takes the part of the Twenty-first Dynasty within the atlas. Earlier use and changing access are outside this date slice.",
    L"Yale Egyptology, Theban Desert Road Survey · Farshut Road", L"https://egyptology.yale.edu/expeditions/past-and-joint-projects/theban-desert-road-survey-yale-toshka-desert-survey/alamat-tal",
    {
        {{32.60876,25.70918}, {32.57671,25.71243}, {32.56784,25.71972}, {32.54912,25.7512}, {32.54901,25.75654}, {32.5459,25.76594}, {32.54045,25.77109}, {32.53435,25.7732}, {32.52885,25.78077}, {32.53145,25.79053}, {32.52795,25.8001}, {32.52196,25.80788}, {32.52231,25.81138}, {32.51388,25.81978}, {32.51253,25.82459}, {32.50244,25.83332}, {32.50241,25.83818}, {32.4983,25.8491}, {32.47223,25.86947}, {32.46771,25.88163}, {32.46369,25.88792}, {32.45569,25.89073}, {32.45315,25.89386}, {32.44954,25.91391}, {32.45008,25.94921}, {32.44753,25.96446}, {32.41254,25.9755}, {32.3397,25.99315}, {32.31105,26.00814}},
    });
addReading(L"road-east-eg-farshut", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-kurkur", L"From the Aswan bank to Kurkur", -30, 300, L"Reconstructed corridor",
    L"West of Aswan the route from Gebel Tingar passed below Gebel Garra towards Kurkur. The oasis has evidence of activity over many periods. Roman-era comparisons here refer to that landscape, with no date for each turn.",
    L"Yale Egyptology, Kurkur Oasis, Nuq‘ Maneih and the Sinn el-Kiddab", L"https://egyptology.yale.edu/expeditions/past-and-joint-projects/theban-desert-road-survey-yale-toshka-desert-survey/kurkur",
    {
        {{32.89243,24.10645}, {32.89122,24.10151}, {32.88472,24.09584}, {32.88241,24.09118}, {32.87668,24.09135}, {32.87499,24.08622}, {32.86995,24.08593}, {32.86255,24.09052}, {32.85488,24.09418}, {32.83083,24.09072}, {32.82566,24.08805}, {32.78185,24.08169}, {32.75577,24.0733}, {32.73466,24.06398}, {32.7088,24.04921}, {32.6886,24.05059}, {32.67694,24.04252}, {32.66835,24.04214}, {32.66493,24.03975}, {32.6583,24.03892}, {32.65197,24.04041}, {32.63866,24.036}, {32.60397,24.03231}, {32.57488,24.02324}, {32.56892,24.01753}, {32.55871,24.01372}, {32.52856,23.99801}, {32.50891,23.99076}, {32.49142,23.97493}, {32.47905,23.96941}, {32.4666,23.96111}, {32.39224,23.92882}, {32.36569,23.91941}, {32.35404,23.91258}, {32.34444,23.90897}, {32.34123,23.9097}, {32.32814,23.90716}, {32.32574,23.90492}, {32.3256,23.90237}},
    });
addReading(L"road-east-eg-kurkur", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-gallaba", L"The desert bypass west of Kom Ombo", -30, 300, L"Reconstructed corridor",
    L"Tracks parallel the Nile in the desert, bypassing the Kom Ombo basin before meeting the Kurkur approach. The Roman window places them in the wider setting of finds in the eastern foreland. The branch towards the floodplain is approximate.",
    L"Yale Egyptology, Kurkur Oasis, Nuq‘ Maneih and the Sinn el-Kiddab", L"https://egyptology.yale.edu/expeditions/past-and-joint-projects/theban-desert-road-survey-yale-toshka-desert-survey/kurkur",
    {
        {{32.57197,25.24745}, {32.57624,25.23246}, {32.59026,25.2042}, {32.60131,25.19025}, {32.60925,25.16345}, {32.60815,25.12831}, {32.62349,25.07783}, {32.63356,25.02117}, {32.63181,24.97556}, {32.63323,24.96072}, {32.63058,24.94412}, {32.63167,24.93516}, {32.64312,24.90455}, {32.65389,24.86145}, {32.68655,24.79133}, {32.69759,24.73171}, {32.74065,24.64725}, {32.74727,24.60751}, {32.73016,24.52029}, {32.72226,24.42763}, {32.71507,24.39522}, {32.71018,24.38011}, {32.70448,24.37121}, {32.70408,24.36407}, {32.70629,24.36028}, {32.7046,24.3573}, {32.70557,24.35305}, {32.70464,24.35012}, {32.69771,24.34357}, {32.69797,24.33785}, {32.69243,24.32902}, {32.69104,24.30982}, {32.69643,24.30055}, {32.69367,24.29316}, {32.69063,24.28202}, {32.69345,24.26617}, {32.68991,24.25452}, {32.69374,24.24295}, {32.68998,24.23036}, {32.68562,24.22552}, {32.68766,24.21931}, {32.68319,24.21466}, {32.67422,24.18995}, {32.67314,24.17485}, {32.67732,24.16395}, {32.67265,24.16003}, {32.67327,24.15826}, {32.67091,24.15307}, {32.67176,24.14855}, {32.66892,24.14207}, {32.66948,24.13558}, {32.66665,24.1288}, {32.66451,24.11394}, {32.6569,24.1001}, {32.65354,24.08497}, {32.6437,24.0697}, {32.63724,24.04707}, {32.63866,24.036}},
        {{32.89999,24.43156}, {32.88803,24.4058}, {32.88147,24.38215}, {32.85785,24.37198}, {32.85028,24.36298}, {32.84577,24.36119}, {32.83307,24.35958}, {32.82844,24.36179}, {32.82417,24.36081}, {32.81561,24.3526}, {32.8106,24.35388}, {32.80257,24.35227}, {32.78721,24.34441}, {32.7721,24.32891}, {32.76158,24.32704}, {32.75618,24.32364}, {32.72215,24.31356}, {32.70404,24.29874}, {32.69367,24.29316}},
    });
addReading(L"road-east-eg-gallaba", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-dunqul", L"Across the plateau to Dunqul", 0, 0, L"Reconstructed corridor",
    L"The plateau track from Kurkur to Dunqul passes sites well west of the Nile. Finds at the midpoint largely predate the atlas. No secure date for this section within the map period has been established.",
    L"Yale Egyptology, Kurkur Oasis, Nuq‘ Maneih and the Sinn el-Kiddab", L"https://egyptology.yale.edu/expeditions/past-and-joint-projects/theban-desert-road-survey-yale-toshka-desert-survey/kurkur",
    {
        {{32.3256,23.90237}, {32.3227,23.90418}, {32.32007,23.90366}, {32.30589,23.89677}, {32.2952,23.88338}, {32.28781,23.88253}, {32.23622,23.86221}, {32.2101,23.84185}, {32.18888,23.82931}, {32.1735,23.81657}, {32.15127,23.81017}, {32.1381,23.79702}, {32.12291,23.78841}, {32.11751,23.77878}, {32.09556,23.76965}, {32.09437,23.76681}, {32.08679,23.7603}, {32.07617,23.75514}, {32.07196,23.75074}, {32.05187,23.74373}, {32.04506,23.73928}, {32.03442,23.73774}, {32.02561,23.73181}, {32.01467,23.72871}, {32.01109,23.72392}, {32.00819,23.71297}, {31.99913,23.70836}, {31.98739,23.70623}, {31.98672,23.70395}, {31.9816,23.70127}, {31.98467,23.69847}, {31.98388,23.69583}, {31.98709,23.68744}, {31.9907,23.68567}, {31.99212,23.68267}, {31.98668,23.67527}, {31.99022,23.67204}, {31.98794,23.67086}, {31.98755,23.66471}, {31.98522,23.66109}, {31.98041,23.65996}, {31.97983,23.65671}, {31.97562,23.65376}, {31.97184,23.65406}, {31.96826,23.64728}, {31.96115,23.64143}, {31.95953,23.64037}, {31.95626,23.64143}, {31.95346,23.63979}, {31.94705,23.63036}, {31.94063,23.62504}, {31.93858,23.62363}, {31.93168,23.6233}, {31.93006,23.62068}, {31.92726,23.61995}, {31.92578,23.61457}, {31.9231,23.61173}, {31.92511,23.60574}, {31.91893,23.60314}, {31.9122,23.60637}, {31.90092,23.60499}, {31.89683,23.60373}, {31.88872,23.59751}, {31.88666,23.59137}, {31.87986,23.58205}, {31.88161,23.57961}, {31.88032,23.57591}, {31.87788,23.57482}, {31.87325,23.56413}, {31.87367,23.56219}, {31.86856,23.55687}, {31.86694,23.55284}, {31.8576,23.54955}, {31.848,23.5496}, {31.843,23.54459}, {31.83401,23.54177}, {31.81671,23.51661}, {31.81117,23.51277}, {31.80989,23.50901}, {31.80169,23.49935}, {31.80033,23.49161}, {31.78947,23.48625}, {31.78015,23.47942}, {31.7667,23.47386}, {31.763,23.46931}, {31.75491,23.46841}, {31.73943,23.47207}, {31.73764,23.47069}, {31.73022,23.47147}, {31.71787,23.46894}, {31.70974,23.4644}, {31.68413,23.43578}, {31.66978,23.42969}, {31.66441,23.43128}, {31.65326,23.43086}, {31.63996,23.42231}, {31.63763,23.41796}, {31.6386,23.4165}, {31.6345,23.41575}, {31.63362,23.41163}, {31.62065,23.41294}},
    });
addReading(L"road-east-eg-dunqul", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-nilebank", L"Right bank of the Nile south of Memphis", -30, 500, L"Reconstructed corridor",
    L"The eastern valley margin gives a route past Aphroditopolis towards the latitude of Antinoopolis. The broad Roman window refers to the right-bank road. The settlement at Antinoopolis itself belongs to a later part of that span.",
    L"Barrington Atlas, map 75 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL075_.pdf",
    {
        {{31.3001,29.84515}, {31.30202,29.80709}, {31.29793,29.77502}, {31.29936,29.74955}, {31.30548,29.70927}, {31.3087,29.67575}, {31.30709,29.65287}, {31.29581,29.61001}, {31.28295,29.58124}, {31.28058,29.5722}, {31.28647,29.54974}, {31.28453,29.53202}, {31.26455,29.47852}, {31.25682,29.44694}, {31.25389,29.41523}, {31.25189,29.40708}, {31.24876,29.35026}, {31.24196,29.33334}, {31.23417,29.31948}, {31.21981,29.30331}, {31.21813,29.2973}, {31.22008,29.28465}, {31.22417,29.25979}, {31.23057,29.24767}, {31.22938,29.24356}, {31.22754,29.23923}, {31.22132,29.23199}, {31.20294,29.19787}, {31.19537,29.18052}, {31.19153,29.177}, {31.18861,29.17111}, {31.17386,29.15532}, {31.17285,29.15151}, {31.17397,29.13686}, {31.17067,29.12487}, {31.14649,29.09741}, {31.13373,29.07292}, {31.12109,29.05933}, {31.11489,29.05435}, {31.10443,29.05032}, {31.08383,29.0368}, {31.06263,29.01658}, {31.05582,29.00382}, {31.05344,28.99301}, {31.04565,28.98144}, {31.03852,28.97566}, {31.03221,28.96493}, {31.02776,28.94429}, {31.02275,28.93597}, {31.00672,28.92237}, {31.00091,28.91476}, {30.99748,28.9013}, {30.99098,28.89673}, {30.9789,28.89479}, {30.94734,28.87659}, {30.93522,28.86509}, {30.92539,28.85154}, {30.92302,28.84296}, {30.91903,28.80078}, {30.91918,28.78844}, {30.92226,28.77497}, {30.91744,28.76688}, {30.90471,28.73423}, {30.89078,28.69149}, {30.87438,28.66851}, {30.86953,28.62185}, {30.85777,28.60481}, {30.85354,28.5888}, {30.8541,28.57998}, {30.85916,28.56441}, {30.86048,28.55185}, {30.86123,28.53534}, {30.85916,28.52239}, {30.85785,28.48769}, {30.8631,28.4695}, {30.86109,28.46067}, {30.85824,28.45329}, {30.85287,28.44561}, {30.84595,28.4287}, {30.84042,28.4204}, {30.82075,28.40335}, {30.78232,28.37551}, {30.77431,28.36747}, {30.76984,28.358}, {30.76712,28.34173}, {30.74514,28.30799}, {30.74361,28.29086}, {30.74476,28.28517}, {30.75562,28.26184}, {30.75862,28.22957}, {30.76143,28.21888}, {30.771,28.20068}, {30.77401,28.18644}, {30.77644,28.14685}, {30.76931,28.11852}, {30.77013,28.11234}, {30.78646,28.08569}, {30.79486,28.07668}, {30.80855,28.06888}, {30.82235,28.05555}, {30.82847,28.04454}, {30.83795,28.04029}, {30.84396,28.0349}, {30.85153,28.01929}, {30.85417,28.00141}, {30.86602,27.98089}, {30.86897,27.97041}, {30.87418,27.94135}, {30.86989,27.92349}, {30.85429,27.88363}, {30.83927,27.8641}, {30.8375,27.85952}, {30.84704,27.84251}, {30.85486,27.83282}, {30.86494,27.81438}, {30.8704,27.80976}, {30.87844,27.80719}},
    });
addReading(L"road-east-eg-nilebank", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-hadriana", L"Via Hadriana from the Nile to the Red Sea", 137, 300, L"Road evidence",
    L"The Via Hadriana crossed the Eastern Desert from Antinoopolis and turned south by the Red Sea. This section stops near Abu Shaar. The comparison starts with the approximate construction date and uses a Roman horizon, not a closure date.",
    L"Via Hadriana · Journal of the Faculty of Tourism and Hotels 8 (2024)", L"https://journals.ekb.eg/article_380863_9adb675183a851f960bc431fd479ef60.pdf#page=13",
    {
        {{30.87844,27.80719}, {30.88256,27.81105}, {30.90052,27.81378}, {30.90309,27.81562}, {30.90353,27.8202}, {30.90633,27.81769}, {30.90949,27.8298}, {30.91439,27.83317}, {30.93196,27.84021}, {30.93969,27.8459}, {30.94047,27.84864}, {30.94247,27.84814}, {30.94498,27.85048}, {30.94466,27.85446}, {30.94794,27.85173}, {30.95568,27.85879}, {30.96451,27.85634}, {30.97055,27.85899}, {30.97425,27.8617}, {30.99372,27.85572}, {31.00122,27.85115}, {31.00415,27.85095}, {31.01218,27.85215}, {31.01804,27.85588}, {31.02991,27.85259}, {31.03367,27.85488}, {31.05459,27.8553}, {31.06916,27.85801}, {31.08019,27.85634}, {31.08431,27.85185}, {31.10731,27.85678}, {31.12462,27.86591}, {31.15573,27.87793}, {31.16601,27.88134}, {31.19935,27.88714}, {31.22476,27.88309}, {31.23813,27.88639}, {31.24555,27.8857}, {31.25088,27.88872}, {31.25792,27.88742}, {31.26939,27.88838}, {31.27805,27.88795}, {31.2877,27.88432}, {31.30228,27.89021}, {31.30583,27.89522}, {31.30975,27.89832}, {31.36273,27.92255}, {31.40927,27.94849}, {31.42201,27.9532}, {31.42854,27.95627}, {31.43127,27.95943}, {31.45762,27.96772}, {31.46562,27.97371}, {31.46776,27.97606}, {31.4718,27.98867}, {31.47706,27.99668}, {31.50501,28.01715}, {31.51422,28.02738}, {31.51954,28.03015}, {31.51984,28.03803}, {31.53075,28.04234}, {31.53865,28.04923}, {31.53853,28.05149}, {31.55674,28.0555}, {31.56271,28.05381}, {31.56844,28.05485}, {31.57231,28.05694}, {31.57629,28.06195}, {31.5838,28.06196}, {31.58712,28.067}, {31.59764,28.06977}, {31.60758,28.06694}, {31.6217,28.06645}, {31.62868,28.06196}, {31.63775,28.061}, {31.64987,28.06244}, {31.65565,28.06525}, {31.66135,28.06581}, {31.66688,28.06942}, {31.67194,28.06998}, {31.68502,28.08202}, {31.69923,28.08957}, {31.71303,28.09334}, {31.72033,28.09759}, {31.72547,28.10369}, {31.7729,28.1804}, {31.78556,28.19792}, {31.78767,28.2048}, {31.78485,28.21469}, {31.79798,28.23291}, {31.80601,28.25643}, {31.81268,28.26407}, {31.84109,28.2768}, {31.86086,28.27335}, {31.86808,28.2744}, {31.8794,28.28009}, {31.88646,28.28114}, {31.89818,28.28025}, {31.91319,28.27244}, {31.93585,28.26632}, {31.95207,28.26663}, {31.98514,28.28102}, {32.01976,28.28185}, {32.02515,28.29577}, {32.0323,28.29815}, {32.03744,28.29464}, {32.03995,28.28549}, {32.04559,28.28386}, {32.04998,28.28473}, {32.05562,28.28988}, {32.06678,28.29477}, {32.10315,28.31659}, {32.11381,28.3201}, {32.1266,28.3127}, {32.13538,28.31232}, {32.15782,28.32123}, {32.16936,28.32373}, {32.21162,28.31508}, {32.23933,28.29966}, {32.24987,28.289}, {32.27685,28.27014}, {32.32995,28.24251}, {32.35131,28.21841}, {32.36835,28.20999}, {32.3758,28.20274}, {32.41374,28.19446}, {32.4576,28.19329}, {32.4744,28.18995}, {32.49079,28.18276}, {32.50193,28.17542}, {32.51021,28.16782}, {32.52048,28.1622}, {32.52923,28.16067}, {32.53244,28.16276}, {32.56222,28.1634}, {32.58766,28.17311}, {32.60202,28.18042}, {32.60571,28.1817}, {32.61197,28.1809}, {32.62096,28.18427}, {32.63252,28.1988}, {32.6639,28.21236}, {32.67425,28.22151}, {32.68268,28.23202}, {32.71105,28.27896}, {32.72633,28.28719}, {32.74416,28.29209}, {32.77316,28.29209}, {32.84332,28.28645}, {32.92751,28.28836}, {32.98238,28.2813}, {33.00155,28.2401}, {33.01741,28.236}, {33.02648,28.23154}, {33.03848,28.21627}, {33.05244,28.19475}, {33.07759,28.16235}, {33.10837,28.137}, {33.12514,28.1278}, {33.14397,28.11071}, {33.16743,28.07623}, {33.1867,28.05837}, {33.20598,28.05003}, {33.21655,28.0428}, {33.22213,28.04179}, {33.21822,28.03051}, {33.22391,28.02221}, {33.22261,28.00856}, {33.22427,27.99278}, {33.21763,27.97721}, {33.21881,27.97171}, {33.27103,27.92294}, {33.292,27.89766}, {33.33863,27.85809}, {33.36743,27.84319}, {33.39996,27.80342}, {33.41701,27.77834}, {33.44813,27.72512}, {33.45832,27.70246}, {33.46068,27.6797}, {33.46012,27.66598}, {33.46308,27.65197}, {33.47591,27.64093}, {33.47809,27.63115}, {33.48909,27.61429}, {33.4921,27.604}, {33.50026,27.5939}, {33.51642,27.5663}, {33.53574,27.53734}, {33.56004,27.515}, {33.57199,27.49874}, {33.58966,27.46121}, {33.59721,27.4346}, {33.60773,27.41499}, {33.61328,27.39824}, {33.63299,27.369}},
    });
addReading(L"road-east-eg-hadriana", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-nubia", L"From the first cataract towards Talmis", 107, 300, L"Reconstructed corridor",
    L"The west-bank route leads south from opposite Syene towards Talmis in Lower Nubia. The start follows the single date supplied with the linework. The end is a comparison limit. The river valley has since been greatly altered by impoundment.",
    L"Barrington Atlas, map 81 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL081_.pdf",
    {
        {{32.89243,24.10645}, {32.88686,24.1059}, {32.8834,24.10192}, {32.87658,24.09821}, {32.87234,24.09767}, {32.86255,24.09052}, {32.85039,24.08877}, {32.83533,24.08231}, {32.83125,24.08213}, {32.81936,24.07597}, {32.81748,24.07217}, {32.81906,24.05912}, {32.82447,24.04335}, {32.82578,24.02587}, {32.83085,23.99494}, {32.82447,23.95305}, {32.8248,23.93779}, {32.82857,23.93078}, {32.84666,23.91865}, {32.85274,23.90141}, {32.85982,23.89519}, {32.84943,23.88085}, {32.83567,23.86974}, {32.82985,23.85175}, {32.81795,23.82344}, {32.8161,23.80704}, {32.81768,23.78746}, {32.81309,23.77515}, {32.81326,23.76058}, {32.8158,23.74145}, {32.81583,23.7282}, {32.8243,23.67906}, {32.82388,23.66584}, {32.8057,23.64517}, {32.82058,23.59391}, {32.8276,23.58068}, {32.85795,23.57467}, {32.8649,23.55047}},
    });
addReading(L"road-east-eg-nubia", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-pselchis", L"West bank south of Talmis", 107, 300, L"Reconstructed corridor",
    L"A second stretch continues along the west bank towards Pselchis and the approaches to Hierasykaminos. The corridor lies partly in the area of the modern reservoir. The date limit is not a record of abandonment.",
    L"Barrington Atlas, map 81 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL081_.pdf",
    {
        {{32.8649,23.55047}, {32.84915,23.52659}, {32.83561,23.51169}, {32.80513,23.47038}, {32.79057,23.44617}, {32.77483,23.4081}, {32.75207,23.33508}, {32.74176,23.28138}, {32.74414,23.2737}, {32.75578,23.26259}, {32.7616,23.25439}, {32.7623,23.24977}, {32.75993,23.24553}, {32.76348,23.23351}, {32.76077,23.22894}, {32.75688,23.20084}, {32.7457,23.19474}, {32.74486,23.19068}, {32.74672,23.18831}, {32.73961,23.1817}, {32.73267,23.1707}, {32.70948,23.10518}, {32.69308,23.07529}, {32.68938,23.06656}, {32.68832,23.05915}, {32.67826,23.0446}},
    });
addReading(L"road-east-eg-pselchis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-delta", L"Pelusium to Alexandria across the Delta", 200, 300, L"Recorded journey",
    L"The list passes Tanis and Thmuis before continuing west. The line generalises the two arms of the Delta crossing. It cannot resolve the ancient waterways or the approaches to each ferry. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§150–155 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.5457,31.04277}, {32.21147,30.98199}, {32.16996,30.97945}, {32.15138,30.98197}, {32.13164,30.98014}, {32.07859,30.96191}, {32.0474,30.95331}, {32.01514,30.95295}, {31.88759,30.96957}, {31.86409,30.97442}, {31.78499,30.98306}, {31.73982,30.97123}, {31.69143,30.94399}, {31.60288,30.94865}, {31.58979,30.9518}, {31.5553,30.95274}, {31.54102,30.94936}, {31.52627,30.94203}, {31.51698,30.93959}, {31.26662,30.9085}, {31.23814,30.90952}, {31.1813,30.88806}, {31.09419,30.83429}, {31.06121,30.80382}, {31.01676,30.7902}, {31.00027,30.77944}, {30.96765,30.76941}, {30.93252,30.75542}, {30.84236,30.76153}, {30.75782,30.7725}, {30.68922,30.76998}, {30.6005,30.79506}},
        {{30.6005,30.79506}, {30.60307,30.84755}, {30.61096,30.87301}, {30.60927,30.89074}, {30.59844,30.89651}, {30.58425,30.90782}, {30.56813,30.93092}, {30.48418,30.9954}, {30.47216,31.01082}, {30.4713,31.03336}, {30.45795,31.04302}, {30.37808,31.0654}, {30.30662,31.08296}, {30.19558,31.13016}, {30.18411,31.1369}, {30.11915,31.15814}, {30.07403,31.17983}, {30.01786,31.20233}, {29.99846,31.21296}, {29.97244,31.21896}, {29.93672,31.2108}, {29.8994,31.19829}},
    });
addReading(L"road-east-eg-delta", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-letopolis", L"From the western Delta to Memphis", 200, 300, L"Recorded journey",
    L"The southbound sequence passes Leto before Memphis. The course here uses a western Delta approach. Levees and crossing places have changed. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§155 · ToposText", L"https://topostext.org/work/687",
    {
        {{30.6005,30.79506}, {30.61275,30.77084}, {30.63928,30.74539}, {30.67419,30.72146}, {30.76259,30.6812}, {30.77273,30.65962}, {30.77916,30.63668}, {30.79453,30.59561}, {30.81495,30.47769}, {30.8167,30.4333}, {30.82354,30.37973}, {30.81959,30.35607}, {30.81422,30.3403}, {30.82103,30.32739}, {30.8454,30.31306}, {30.88862,30.28298}, {30.93789,30.23562}, {30.96693,30.20193}, {30.99202,30.17898}, {31.00923,30.15998}, {31.03863,30.14923}, {31.13398,30.12235}, {31.14847,30.1042}, {31.16302,30.07093}, {31.17075,30.03559}, {31.17372,29.99846}, {31.18649,29.95272}, {31.20312,29.93728}, {31.2144,29.91976}, {31.23876,29.89718}, {31.25183,29.88085}, {31.25595,29.86716}, {31.25398,29.85139}},
    });
addReading(L"road-east-eg-letopolis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-oxy", L"Memphis to Oxyrhynchus", 200, 300, L"Recorded journey",
    L"Oxyrhynchus lies along the western approach past the entrance to the Faiyum. The connection through the vicinity of Heracleopolis is one possible reconstruction. The intervening names are not all securely identified. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§155 · ToposText", L"https://topostext.org/work/687",
    {
        {{31.25398,29.85139}, {31.24363,29.83509}, {31.24089,29.78903}, {31.23666,29.75493}, {31.24164,29.68995}, {31.23566,29.67925}, {31.23019,29.66107}, {31.23019,29.64116}, {31.2376,29.58678}, {31.23541,29.53162}, {31.23118,29.50548}, {31.22421,29.4898}, {31.18861,29.43254}, {31.17467,29.4064}, {31.17107,29.37371}, {31.15252,29.33993}, {31.12812,29.30831}, {31.10671,29.28417}, {31.05368,29.25081}, {30.99565,29.22522}, {30.97788,29.20752}, {30.95725,29.1779}, {30.9555,29.15989}, {30.94498,29.12803}, {30.94093,29.08711}, {30.92781,29.05565}, {30.88774,28.9868}, {30.84822,28.94117}, {30.82653,28.90798}, {30.80839,28.88895}, {30.79766,28.8801}, {30.79168,28.86107}, {30.78116,28.84004}, {30.75869,28.78511}, {30.75395,28.76104}, {30.75307,28.74334}, {30.74421,28.73626}, {30.73085,28.73198}, {30.70762,28.69119}, {30.69431,28.65465}, {30.67845,28.63284}, {30.6657,28.59658}, {30.6521,28.53838}, {30.64938,28.53746}},
    });
addReading(L"road-east-eg-oxy", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-lycus", L"Oxyrhynchus to Asyut by Hermopolis", 200, 300, L"Recorded journey",
    L"The western series names Hermopolis before Lycus. The valley route meets separate caravan approaches from Dakhla and Kharga. Sharing a junction does not date the caravan traffic. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§155 · ToposText", L"https://topostext.org/work/687",
    {
        {{30.64938,28.53746}, {30.65553,28.52976}, {30.6642,28.52865}, {30.66813,28.51343}, {30.6818,28.48931}, {30.68106,28.46741}, {30.69459,28.43936}, {30.72729,28.39933}, {30.72383,28.38116}, {30.70691,28.34617}, {30.69691,28.3008}, {30.69634,28.24705}, {30.70295,28.14191}, {30.72577,28.06201}, {30.75101,27.95508}, {30.76663,27.88118}, {30.80291,27.78164}, {30.79404,27.76449}, {30.78687,27.7461}, {30.77362,27.67606}, {30.77458,27.6337}, {30.7881,27.537}, {30.78942,27.49163}, {30.81799,27.43818}, {30.83649,27.39125}, {30.8601,27.34327}, {30.93086,27.26196}, {31.05662,27.21746}, {31.0725,27.20973}, {31.13487,27.1792}, {31.1571,27.17684}, {31.1789,27.17847}},
    });
addReading(L"road-east-eg-lycus", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-tentira", L"Asyut to Dendera by Abydos", 200, 300, L"Recorded journey",
    L"The itinerary turns along the Nile bend after Abydos. At Dendera the western approach contrasts with the road through Coptos on the other bank. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§155 · ToposText", L"https://topostext.org/work/687",
    {
        {{31.1789,27.17847}, {31.22397,27.12334}, {31.27103,27.06095}, {31.42836,26.83907}, {31.4907,26.77463}, {31.52888,26.72699}, {31.54569,26.68987}, {31.58106,26.67305}, {31.62099,26.63523}, {31.70855,26.52875}, {31.72432,26.5249}, {31.74638,26.53926}, {31.77939,26.51372}, {31.8028,26.47738}, {31.80205,26.45557}, {31.80667,26.41901}, {31.83486,26.35325}, {31.87139,26.28384}, {31.8954,26.21651}, {31.90595,26.19755}, {31.9254,26.18087}, {31.97995,26.15741}, {32.02888,26.11989}, {32.08841,26.07749}, {32.11777,26.05466}, {32.17566,26.01388}, {32.23438,26.00165}, {32.28347,26.00429}, {32.31105,26.00814}},
    });
addReading(L"road-east-eg-tentira", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-hermonthis", L"Dendera to Esna by the western bank", 200, 300, L"Recorded journey",
    L"The western list names the place opposite Coptos before Hermonthis and Lato. This is the riverside alternative to shorter tracks on the plateau. Individual shifts of the floodplain road are unknown. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§155–160 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.31105,26.00814}, {32.35909,26.02726}, {32.39544,26.04366}, {32.41849,26.06405}, {32.45351,26.08267}, {32.49828,26.0973}, {32.58605,26.11281}, {32.60156,26.12035}, {32.62749,26.13842}, {32.64678,26.14636}, {32.66996,26.14516}, {32.72366,26.12111}, {32.74153,26.10948}, {32.75061,26.09274}, {32.7631,26.03515}, {32.76395,26.01813}, {32.76168,25.996}, {32.74692,25.95515}, {32.73189,25.9333}, {32.72224,25.91514}, {32.71316,25.86266}, {32.71288,25.82635}, {32.71487,25.80535}, {32.70579,25.79259}, {32.6865,25.78095}, {32.66437,25.76337}, {32.63344,25.72819}, {32.60876,25.70918}, {32.58068,25.67712}, {32.54396,25.62288}, {32.50012,25.6108}, {32.47738,25.60681}, {32.46102,25.59604}, {32.44686,25.58187}, {32.44087,25.56252}, {32.44207,25.54756}, {32.44925,25.53021}, {32.47261,25.491}, {32.47913,25.47606}, {32.49254,25.4586}, {32.50271,25.43625}, {32.51408,25.37442}, {32.52106,25.34848}, {32.55,25.3}},
    });
addReading(L"road-east-eg-hermonthis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-syene", L"Esna to the western bank opposite Syene", 200, 300, L"Recorded journey",
    L"The sequence goes south through Edfu and reaches the bank opposite Syene. The desert tracks towards Kurkur and the cataract route diverge in this vicinity. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§160 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.55,25.3}, {32.55533,25.27277}, {32.57197,25.24745}, {32.58716,25.23443}, {32.60042,25.21706}, {32.60983,25.20886}, {32.63443,25.20235}, {32.67615,25.178}, {32.69447,25.15943}, {32.70991,25.14833}, {32.72703,25.14134}, {32.73547,25.13579}, {32.76863,25.10269}, {32.78962,25.09621}, {32.80691,25.08849}, {32.82188,25.0783}, {32.85023,25.04104}, {32.86492,25.01428}, {32.87158,24.99573}, {32.8726,24.97734}, {32.86834,24.96068}, {32.8576,24.94287}, {32.85053,24.91977}, {32.84862,24.90093}, {32.85304,24.88179}, {32.87277,24.84644}, {32.88657,24.817}, {32.91441,24.76993}, {32.91809,24.76007}, {32.92212,24.7388}, {32.9267,24.66874}, {32.92992,24.65383}, {32.92829,24.64111}, {32.92618,24.63775}, {32.91795,24.63422}, {32.90956,24.6222}, {32.8986,24.59389}, {32.89669,24.55801}, {32.87359,24.52096}, {32.87084,24.4987}, {32.86696,24.48449}, {32.86969,24.46879}, {32.87571,24.45279}, {32.88168,24.44446}, {32.89999,24.43156}, {32.90294,24.42423}, {32.90271,24.4133}, {32.90015,24.40004}, {32.8987,24.36664}, {32.89937,24.35778}, {32.90365,24.34131}, {32.90547,24.31394}, {32.90398,24.2985}, {32.90082,24.28645}, {32.89004,24.28026}, {32.8807,24.26929}, {32.87475,24.25223}, {32.86177,24.23339}, {32.85889,24.22198}, {32.86377,24.18377}, {32.87092,24.15536}, {32.88931,24.11623}, {32.89243,24.10645}},
    });
addReading(L"road-east-eg-syene", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-thebes", L"Syene to Thebes on the eastern side", 200, 300, L"Recorded journey",
    L"Ombos and the places opposite Edfu and Esna occur in the east-bank list before Thebes. A stage name on the far bank does not indicate a river crossing. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§164 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.89406,24.0818}, {32.89784,24.09017}, {32.90224,24.11008}, {32.90174,24.11923}, {32.89318,24.13754}, {32.88955,24.15852}, {32.8835,24.16846}, {32.87774,24.18257}, {32.87443,24.20216}, {32.87457,24.22124}, {32.87254,24.23073}, {32.88613,24.24949}, {32.8907,24.26962}, {32.90397,24.27823}, {32.90616,24.2836}, {32.91093,24.30105}, {32.91066,24.31297}, {32.91512,24.32659}, {32.91864,24.34503}, {32.92239,24.35252}, {32.92872,24.37354}, {32.92844,24.38867}, {32.94337,24.42565}, {32.94533,24.43607}, {32.94499,24.45886}, {32.9471,24.47715}, {32.95086,24.57674}, {32.9506,24.62078}, {32.94774,24.64054}, {32.94554,24.6805}, {32.94114,24.6977}, {32.94166,24.70598}, {32.93778,24.74552}, {32.92749,24.7869}, {32.91654,24.80715}, {32.90135,24.83059}, {32.89221,24.84848}, {32.89023,24.87256}, {32.88634,24.87934}, {32.8769,24.91261}, {32.87749,24.9214}, {32.88231,24.93493}, {32.88812,24.95005}, {32.89613,24.96288}, {32.89942,24.98095}, {32.89641,24.9936}, {32.88265,25.0198}, {32.87902,25.0362}, {32.87908,25.0553}, {32.87048,25.06564}, {32.85576,25.07128}, {32.84437,25.08521}, {32.83695,25.09795}, {32.82176,25.10284}, {32.80978,25.11658}, {32.80059,25.11813}, {32.79374,25.12296}, {32.78198,25.12778}, {32.76846,25.13717}, {32.73949,25.15997}, {32.72507,25.17361}, {32.71387,25.1892}, {32.70382,25.19718}, {32.68849,25.20298}, {32.66377,25.22492}, {32.65677,25.22838}, {32.64175,25.22851}, {32.63348,25.23266}, {32.62471,25.24016}, {32.61136,25.25623}, {32.59181,25.27201}, {32.56604,25.30202}, {32.5654,25.3347}, {32.57107,25.392}, {32.55945,25.41747}, {32.54675,25.43828}, {32.50167,25.50158}, {32.48779,25.5396}, {32.49141,25.55368}, {32.5065,25.56555}, {32.53587,25.58125}, {32.55237,25.59493}, {32.57893,25.60901}, {32.59623,25.62149}, {32.60549,25.63295}, {32.61354,25.63436}, {32.64009,25.66675}, {32.6436,25.68858}, {32.64728,25.69478}},
    });
addReading(L"road-east-eg-thebes", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-coptos", L"Thebes to Panopolis by Coptos", 200, 300, L"Recorded journey",
    L"The eastern itinerary follows the great bend of the Nile. At Coptos the river road meets routes leading to Red Sea ports. The record does not specify which port travellers used. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§164 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.64728,25.69478}, {32.65164,25.70329}, {32.66782,25.71713}, {32.69259,25.73173}, {32.75031,25.77058}, {32.76727,25.78374}, {32.78262,25.81044}, {32.77045,25.83943}, {32.75864,25.91745}, {32.78942,25.95073}, {32.81579,25.9964}, {32.80957,26.03137}, {32.78126,26.10688}, {32.75617,26.13978}, {32.72728,26.16822}, {32.69845,26.17228}, {32.68665,26.17612}, {32.66753,26.1864}, {32.63748,26.18985}, {32.58654,26.18035}, {32.47688,26.14927}, {32.36809,26.11344}, {32.3094,26.08412}, {32.30592,26.05878}, {32.29959,26.05912}, {32.2791,26.06614}, {32.25093,26.09208}, {32.24183,26.09557}, {32.23526,26.10132}, {32.21156,26.11406}, {32.18281,26.13349}, {32.16423,26.15075}, {32.15446,26.17295}, {32.14668,26.18661}, {32.13833,26.19628}, {32.13492,26.2034}, {32.0742,26.24515}, {32.01904,26.29484}, {31.92924,26.33941}, {31.88538,26.37029}, {31.87417,26.38038}, {31.82791,26.43032}, {31.82382,26.47548}, {31.82911,26.50804}, {31.81912,26.54266}, {31.81223,26.55771}, {31.80481,26.56438}, {31.79589,26.56897}, {31.78397,26.57322}, {31.76996,26.57489}, {31.74626,26.56518}},
    });
addReading(L"road-east-eg-coptos", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-antinoopolis", L"Panopolis to Antinoopolis", 200, 300, L"Recorded journey",
    L"The eastern course continues north from Panopolis past Antaiopolis towards Antinoopolis. The Via Hadriana offers a separate eastward corridor. Several smaller stations are not securely located. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§164–170 · ToposText", L"https://topostext.org/work/687",
    {
        {{31.74626,26.56518}, {31.74135,26.56728}, {31.73613,26.57259}, {31.73019,26.6251}, {31.71535,26.64718}, {31.69545,26.66961}, {31.6437,26.71665}, {31.61234,26.7496}, {31.59754,26.75652}, {31.58559,26.7547}, {31.56975,26.75721}, {31.56023,26.76355}, {31.54205,26.78337}, {31.53332,26.80177}, {31.52548,26.82469}, {31.52478,26.85595}, {31.51934,26.89741}, {31.49268,26.91843}, {31.48215,26.93364}, {31.4638,26.95199}, {31.45283,26.96631}, {31.44052,26.99183}, {31.42329,27.01331}, {31.41066,27.03432}, {31.38723,27.0588}, {31.368,27.08258}, {31.33116,27.10232}, {31.32777,27.11827}, {31.32356,27.12743}, {31.32337,27.13587}, {31.30826,27.15834}, {31.29214,27.16639}, {31.25902,27.17333}, {31.24947,27.18764}, {31.24729,27.21113}, {31.23964,27.24282}, {31.22161,27.27124}, {31.19374,27.29528}, {31.1624,27.31059}, {31.13738,27.32049}, {31.09314,27.32386}, {31.05747,27.32246}, {31.03544,27.32911}, {31.01411,27.35044}, {30.99281,27.36474}, {30.94761,27.38307}, {30.91253,27.40683}, {30.87882,27.42243}, {30.87315,27.42712}, {30.86361,27.4418}, {30.86003,27.45269}, {30.8592,27.47594}, {30.86964,27.49589}, {30.87052,27.50651}, {30.86389,27.52323}, {30.85474,27.53713}, {30.85298,27.54588}, {30.85298,27.55984}, {30.85751,27.58035}, {30.85677,27.58926}, {30.85935,27.59862}, {30.87252,27.6131}, {30.87704,27.62125}, {30.89482,27.64279}, {30.89768,27.6533}, {30.90472,27.66415}, {30.9046,27.67466}, {30.9028,27.67906}, {30.88885,27.69382}, {30.88727,27.70306}, {30.88637,27.73093}, {30.90098,27.75325}, {30.9112,27.76514}, {30.91099,27.77536}, {30.90807,27.78454}, {30.90202,27.79435}, {30.89074,27.80559}, {30.88634,27.80742}, {30.87844,27.80719}},
    });
addReading(L"road-east-eg-antinoopolis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-hero", L"Heliopolis through the Wadi Tumilat corridor", 200, 300, L"Recorded journey",
    L"The sequence names Heliopolis, Hero, Serapium and Clysma. The lines follow an overland corridor through the eastern Delta to the head of the gulf. They do not trace the canal bed. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§164–170 · ToposText", L"https://topostext.org/work/687",
    {
        {{31.30552,30.1289}, {31.3143,30.14796}, {31.32844,30.18603}, {31.33261,30.20398}, {31.33805,30.21123}, {31.34947,30.24458}, {31.34748,30.25546}, {31.34603,30.28156}, {31.35038,30.29915}, {31.36053,30.30694}, {31.3734,30.31419}, {31.38609,30.31365}, {31.39261,30.3151}, {31.40005,30.32471}, {31.41147,30.32978}, {31.42379,30.34066}, {31.50138,30.3751}, {31.53601,30.38815}, {31.55413,30.39758}, {31.58622,30.43619}, {31.629,30.46067}, {31.63498,30.46683}, {31.66443,30.51501}, {31.68284,30.53399}, {31.70465,30.54221}, {31.73552,30.55042}, {31.80464,30.53994}, {31.84033,30.53682}, {31.8848,30.53569}, {31.993,30.54476}, {32.03038,30.54107}, {32.06239,30.54107}, {32.08109,30.53711}, {32.11139,30.53767}, {32.18213,30.5424}, {32.22152,30.52558}, {32.25826,30.50655}, {32.29189,30.48133}, {32.30714,30.47301}, {32.32124,30.47146}, {32.33774,30.44954}, {32.37711,30.43345}, {32.40457,30.40381}, {32.46778,30.32535}, {32.49219,30.30268}, {32.53709,30.28481}, {32.56281,30.27042}, {32.58286,30.25081}, {32.59201,30.22814}, {32.60029,30.18281}, {32.5955,30.14445}, {32.59463,30.10914}, {32.59114,30.07819}, {32.59027,30.0455}, {32.59419,29.98448}, {32.57694,29.97517}, {32.55888,29.97335}},
    });
addReading(L"road-east-eg-hero", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"eg-sile", L"Serapium to Pelusium by Sile", 200, 300, L"Recorded journey",
    L"The branch passes Sile on the way north towards the coast. The ancient lagoon margins are uncertain. The last leg represents an approach to Pelusium without specifying its harbour. The third century is a comparison window for the itinerary.",
    L"Antonine Itinerary §§170 · ToposText", L"https://topostext.org/work/687",
    {
        {{32.32124,30.47146}, {32.35107,30.52095}, {32.35314,30.56465}, {32.35903,30.61823}, {32.37047,30.69579}, {32.36182,30.71392}, {32.34843,30.75577}, {32.35094,30.79789}, {32.36266,30.83081}, {32.36848,30.8526}, {32.37131,30.86317}, {32.38526,30.89302}, {32.41232,30.9159}, {32.44245,30.92399}, {32.49406,30.93375}, {32.51833,30.96305}, {32.53172,30.99931}, {32.53925,31.01187}, {32.5457,31.04277}},
    });
addReading(L"road-east-eg-sile", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
group(L"geo-span-four-eg-lagoon", L"South of the former lagoon near Hebua", 0, 0, L"Modelled road",
    L"When the eastern lagoon opened to the sea, the road from Hebua had to skirt it. This southern detour tests a larger water extent. Its bend is schematic. The earlier shoreline cannot establish the course of the later Saite road to Tell Qedua. Compare [[road-east-sinai-horus:Ways of Horus, the Saite approach to Tell Qedua]].",
    L"J. K. Hoffmeier, Moving Military Sites, JSSEA 45, pp. 99–100, figs. 12–13", L"https://ssea2020.thessea.org/images/SSEA_assets/journals/JSSEA_45.pdf#page=108",
    {
        {{32.392,30.909}, {32.39264,30.90875}, {32.39292,30.90819}, {32.39403,30.90792}, {32.39625,30.90653}, {32.39986,30.90486}, {32.40236,30.90319}, {32.40347,30.90208}, {32.40458,30.90153}, {32.40569,30.90153}, {32.40625,30.90125}, {32.40792,30.89986}, {32.40986,30.89875}, {32.41347,30.89736}, {32.41847,30.89486}, {32.42181,30.89264}, {32.425,30.891}, {32.42583,30.89139}, {32.42806,30.89583}, {32.43417,30.90194}, {32.43639,30.90583}, {32.43861,30.90806}, {32.45472,30.93972}, {32.45972,30.94861}, {32.462,30.951}},
    });
addReading(L"road-east-geo-span-four-eg-lagoon", L"", L"Oxford, Saite military sites, ch. 5, Tell Qedwa, pp. 122–125", L"https://ora.ox.ac.uk/objects/uuid%3A32da5f27-00f7-4cb7-a853-f783f8cec075/files/m149d958f8c26a300bbf4c43e81e5b99f#page=135");
addReading(L"road-east-geo-span-four-eg-lagoon", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-eg-lagoon", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-eg-ghaba", L"From the Hebua area by Tell el-Ghaba", 0, 0, L"Modelled road",
    L"As the lagoon shrank, a line of sites linked Hebua, Tell el-Ghaba and Tell Qedua. This northern alternative uses an approximate position for the middle site. Neither a causeway nor a specific crossing is established. Compare [[road-east-sinai-horus:Ways of Horus, the Saite approach to Tell Qedua]].",
    L"J. K. Hoffmeier, Moving Military Sites, JSSEA 45, pp. 99–100, figs. 12–13", L"https://ssea2020.thessea.org/images/SSEA_assets/journals/JSSEA_45.pdf#page=108",
    {
        {{32.3669,30.9352}, {32.37194,30.93806}, {32.37972,30.94583}, {32.39639,30.95472}, {32.40806,30.96139}, {32.41139,30.96417}, {32.41667,30.96667}, {32.42694,30.97139}, {32.42861,30.97139}, {32.43194,30.9725}, {32.43639,30.9725}, {32.43861,30.97361}, {32.43972,30.97361}, {32.45361,30.97972}, {32.46028,30.97972}, {32.46417,30.98083}, {32.46917,30.98083}, {32.4755,30.9833}},
    });
addReading(L"road-east-geo-span-four-eg-ghaba", L"", L"Oxford, Saite military sites, ch. 5, Tell Qedwa, pp. 122–125", L"https://ora.ox.ac.uk/objects/uuid%3A32da5f27-00f7-4cb7-a853-f783f8cec075/files/m149d958f8c26a300bbf4c43e81e5b99f#page=135");
addReading(L"road-east-geo-span-four-eg-ghaba", L"", L"Herbich, Tell el-Ghaba · site location", L"https://pcma.uw.edu.pl/wp-content/uploads/pam/PAM_2010_XXII/PAM_22_Tell_el_Ghaba_Herbich.pdf#page=2");
addReading(L"road-east-geo-span-four-eg-ghaba", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-eg-ghaba", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-bardawil", L"Inland of the Bardawil lagoon", 0, 0, L"Modelled road",
    L"Between Gaza and Pelusium the lagoon confines overland movement towards the desert margin. This test meets the two ends of the march sketch. The separate coastal road gives a later comparison. Arrian records the elapsed days but leaves the daily camps unknown. Compare [[road-east-lv-pelusium:Gaza and the approaches to Pelusium]].",
    L"Arrian, Anabasis of Alexander 3.1, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_140",
    {
        {{33.503,31.05}, {33.45667,31.05}, {33.45222,31.04778}, {33.43667,31.04778}, {33.43222,31.04556}, {33.38333,31.04556}, {33.35889,31.03889}, {33.35222,31.03889}, {33.33889,31.03222}, {33.33,31.03222}, {33.32556,31.03}, {33.29,31.03}, {33.28556,31.02778}, {33.12778,31.02778}, {33.11667,31.02333}, {33.09,31.02111}, {33.08556,31.01889}, {33.05222,31.01889}, {33.04778,31.01667}, {33.01,31.01444}, {33.00556,31.01222}, {32.94333,31.01222}, {32.93,31.00556}, {32.92111,31.00556}, {32.91667,31.00333}, {32.90333,31.00333}, {32.88111,30.99889}, {32.854,30.999}},
    });
addReading(L"road-east-geo-four-eg-bardawil", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-bardawil", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-eg-memphis-bank", L"Across the Nile towards Memphis", 0, 0, L"Modelled road",
    L"Arrian describes a crossing on the way from Heliopolis to Memphis. The end of the eastern approach and the western road at Memphis constrain the comparison. The river could have followed a different course. Itiner-e also gives a conjectural approach across the river. The landing and means of crossing remain unknown. Compare [[road-east-eg-memphis:Heliopolis and the Memphis crossing]] and [[road-east-eg-letopolis:From the western Delta to Memphis]].",
    L"Arrian, Anabasis 3.1, after Heliopolis, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_141",
    {
        {{31.3001,29.84515}, {31.29583,29.85083}, {31.29361,29.8525}, {31.29139,29.8525}, {31.29028,29.85194}, {31.27583,29.85194}, {31.27472,29.85139}, {31.25398,29.85139}},
    });
addReading(L"road-east-geo-span-four-eg-memphis-bank", L"", L"Antonine Itinerary §§155 · ToposText", L"https://topostext.org/work/687");
addReading(L"road-east-geo-span-four-eg-memphis-bank", L"", L"Itiner-e, Memphis–Babylon, conjectured, CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-geo-span-four-eg-memphis-bank", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-eg-memphis-bank", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-eg-thebes-banks", L"Between the two banks at Thebes", 0, 0, L"Modelled road",
    L"At Thebes, processions crossed the Nile towards the mortuary temples. Here the western road into the hills is compared with a separate eastern approach. Their dates differ. The alignment cannot identify a procession route or locate a ferry. Compare [[road-east-eg-farshut:The plateau shortcut west of Thebes]] and [[road-east-eg-thebes:Syene to Thebes on the eastern side]].",
    L"Steven Snape, The Complete Cities of Ancient Egypt, Gods of the Nome, Thebes and the Valley Festival", L"https://erenow.org/ancient/the-complete-cities-of-ancient-egypt/10.php",
    {
        {{32.60876,25.70918}, {32.6275,25.69972}, {32.63417,25.69472}, {32.63528,25.69528}, {32.63917,25.69528}, {32.64028,25.69472}, {32.64728,25.69478}},
    });
addReading(L"road-east-geo-span-four-eg-thebes-banks", L"", L"Yale Egyptology, Theban Desert Road Survey · Farshut Road", L"https://egyptology.yale.edu/expeditions/past-and-joint-projects/theban-desert-road-survey-yale-toshka-desert-survey/alamat-tal");
addReading(L"road-east-geo-span-four-eg-thebes-banks", L"", L"Antonine Itinerary §§164 · ToposText", L"https://topostext.org/work/687");
addReading(L"road-east-geo-span-four-eg-thebes-banks", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-eg-thebes-banks", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-eg-syene-banks", L"Opposite Syene at the first cataract", 0, 0, L"Modelled road",
    L"One proposal places Contra Syene near Qubbet el-Hawa on the western bank. This test compares the two bank itineraries near the first cataract. The identification is disputed. Neither a ferry landing nor a road over the intervening islands can be located. Compare [[road-east-eg-syene:Esna to the western bank opposite Syene]] and [[road-east-eg-thebes:Syene to Thebes on the eastern side]].",
    L"Nicolini, Patterns of long-term settlement (2023), discussion of Contra Syene", L"https://amsdottorato.unibo.it/id/eprint/10913/1/Nicolini_2023_Patterns%20of%20long-term%20settlement.pdf#page=164",
    {
        {{32.89243,24.10645}, {32.89125,24.10403}, {32.89153,24.10208}, {32.89125,24.10153}, {32.88875,24.10014}, {32.88764,24.09875}, {32.88625,24.09764}, {32.88375,24.09458}, {32.88292,24.09208}, {32.88458,24.09125}, {32.88569,24.09181}, {32.88625,24.09181}, {32.88736,24.09042}, {32.88542,24.08875}, {32.88431,24.08625}, {32.88486,24.08347}, {32.88431,24.08264}, {32.88486,24.08097}, {32.88903,24.08097}, {32.89014,24.08153}, {32.89069,24.08153}, {32.89236,24.08097}, {32.89292,24.08125}, {32.89319,24.08181}, {32.89375,24.08208}, {32.89406,24.0818}},
    });
addReading(L"road-east-geo-span-four-eg-syene-banks", L"", L"Antonine Itinerary §§160 · ToposText", L"https://topostext.org/work/687");
addReading(L"road-east-geo-span-four-eg-syene-banks", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-eg-syene-banks", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-kharga-scarp", L"Approach to the northern Kharga escarpment", 0, 0, L"Modelled road",
    L"Tracks from the Asyut plateau diverged above several descents into northern Kharga. This line tests one approach to the head of the surveyed corridor. Windblown sand and repeated use limit what the visible tracks can tell us about the position and date of the fork. Compare [[road-east-eg-lycopolis:The Asyut approach to Hibis]] and [[road-east-wd-corridor:The northern descent into Kharga]].",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.1, figs. 5–6, 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=18",
    {
        {{30.70932,26.10286}, {30.70278,26.09056}, {30.69833,26.08611}, {30.685,26.06389}, {30.67944,26.05722}, {30.665,26.02833}, {30.66278,26.02833}, {30.665,26.02722}, {30.66722,26.02278}, {30.675,26.015}},
    });
addReading(L"road-east-geo-four-eg-kharga-scarp", L"", L"Barrington Atlas, map 77 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL077_.pdf");
addReading(L"road-east-geo-four-eg-kharga-scarp", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-kharga-scarp", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-kharga-teir", L"From the plain south of Sumayra towards Gebel el-Teir", 0, 0, L"Modelled road",
    L"South of a westward bend, the survey found a break of nearly thirteen kilometres before recording a cairn near Gebel el-Teir. The model uses the hill area as a guide towards the route to Hibis. The exact cairn and the ancient edge of cultivation remain uncertain. Compare [[road-east-wd-sumayra:Gib and Sumayra to the plain]] and [[road-east-eg-lycopolis:The Asyut approach to Hibis]].",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.1, 5.2, fig. 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=19",
    {
        {{30.558,25.629}, {30.55833,25.62278}, {30.54611,25.59611}, {30.54611,25.58278}, {30.54833,25.57833}, {30.54722,25.57389}, {30.54722,25.54389}, {30.55056,25.53389}, {30.55056,25.53056}, {30.55611,25.51944}, {30.55803,25.5183}, {30.55792,25.51819}, {30.55764,25.51736}, {30.55736,25.51792}, {30.55708,25.51736}, {30.55597,25.51653}, {30.55431,25.51847}, {30.55375,25.51819}, {30.55347,25.51764}, {30.54792,25.51514}, {30.54792,25.51403}, {30.54443,25.51265}},
    });
addReading(L"road-east-geo-four-eg-kharga-teir", L"", L"Barrington Atlas, map 77 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL077_.pdf");
addReading(L"road-east-geo-four-eg-kharga-teir", L"", L"4CARE · Gebel el-Teir", L"https://4care-skos.mf.no/places/74/");
addReading(L"road-east-geo-four-eg-kharga-teir", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-kharga-teir", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-kharga-labakha", L"Western approach to Ayn al-Labakha", 0, 0, L"Modelled road",
    L"At the eastern end of the plateau track from Dakhla, the settlement belt lies close to the transverse track from Ayn al-Labakha. A short western approach could connect the two. The role of the rock shelter and the precise point of convergence are uncertain. Compare [[road-east-eg-amur:The high route between Dakhla and Kharga]] and [[road-east-wd-labakha:Ayn al-Labakha and the plain junction]].",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.2, 5.2, fig. 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=20",
    {
        {{30.5358,25.69707}, {30.53708,25.69764}, {30.54292,25.69764}, {30.54431,25.69708}, {30.54597,25.69764}, {30.54708,25.69708}, {30.55014,25.69708}, {30.55153,25.69792}, {30.553,25.698}},
    });
addReading(L"road-east-geo-four-eg-kharga-labakha", L"", L"C. Rossi and S. Ikram, North Kharga Oasis Survey · desert roads", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf");
addReading(L"road-east-geo-four-eg-kharga-labakha", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-kharga-labakha", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-nasb", L"From the Pharan road into the mining valleys", 0, 0, L"Modelled road",
    L"Traffic between Pharan and the copper mines passed through Wadi Mukattab. This line tests an inland turn from the coastal itinerary towards the valley approach to Bir Nasb. The junction and the locations of individual workings remain uncertain. Compare [[road-east-eg-clysma:Feiran to Clysma by the Gulf of Suez]] and [[road-east-sinai-nasb:The Wadi Nasb copper approach]].",
    L"W. D. Ward, Mirage of the Saracen, ch. 3, pp. 64–65, Pharan and Wadi Mukattab", L"https://almuslih.org/wp-content/uploads/2024/12/Ward-W-%E2%80%93-Mirage-of-the-Saracen.pdf#page=94",
    {
        {{33.28305,28.95951}, {33.28361,28.96083}, {33.2825,28.96306}, {33.2825,28.96528}, {33.28306,28.96639}, {33.28528,28.9675}, {33.28694,28.96694}, {33.28806,28.9675}, {33.28917,28.96694}, {33.29194,28.96861}, {33.2925,28.97028}, {33.29194,28.97139}, {33.29639,28.97639}, {33.29528,28.97972}, {33.29639,28.98139}, {33.2975,28.98194}, {33.30083,28.98194}, {33.30194,28.98139}, {33.30306,28.98194}, {33.30361,28.98083}, {33.30528,28.98028}, {33.30917,28.9825}, {33.30972,28.98361}, {33.31361,28.98583}, {33.31694,28.98861}, {33.3175,28.98806}, {33.31694,28.98917}, {33.3175,28.98917}, {33.31806,28.99028}, {33.32028,28.98861}, {33.32083,28.98917}, {33.32139,28.98861}, {33.32306,28.99028}, {33.3225,28.99306}, {33.32417,28.99694}, {33.32917,29.00028}, {33.33139,29.00417}, {33.33194,29.0075}, {33.33639,29.01028}, {33.338,29.012}},
    });
addReading(L"road-east-geo-four-eg-nasb", L"", L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf");
addReading(L"road-east-geo-four-eg-nasb", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-nasb", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-horeb", L"Valley approach below Horeb", 0, 0, L"Modelled road",
    L"Egeria describes descending towards Horeb and the valley below. Using the traditional identification of the mountain, this short link tests access to the pass route towards Pharan. The precise footpath and its junction are unknown. Compare [[road-east-sinai-horeb:A late antique descent from Jebel Musa]] and [[road-east-eg-aila:Aila to the Feiran oasis]].",
    L"Egeria, Pilgrimage 4, descent from the summit and Horeb", L"https://katholikon.org/egeria/pilgrimage-of-etheria/4",
    {
        {{33.9752,28.5481}, {33.97542,28.54819}, {33.97625,28.54708}, {33.97625,28.54764}, {33.97653,28.54653}, {33.97764,28.54458}, {33.97819,28.54431}, {33.98014,28.54153}, {33.98125,28.54097}, {33.98097,28.54208}, {33.98181,28.54097}, {33.98181,28.54208}, {33.98125,28.54319}, {33.98236,28.54236}, {33.98236,28.54264}, {33.98264,28.54236}, {33.98292,28.54292}, {33.98181,28.54347}, {33.98097,28.54431}, {33.98208,28.54403}, {33.98153,28.54431}, {33.98069,28.54569}, {33.98125,28.54542}, {33.98097,28.54597}, {33.98208,28.54514}, {33.98181,28.54569}, {33.98236,28.54542}, {33.98403,28.54542}, {33.98431,28.54597}, {33.98431,28.54625}, {33.98347,28.54597}, {33.98375,28.54625}, {33.98264,28.54653}, {33.98236,28.54708}, {33.98292,28.54681}, {33.98236,28.54792}, {33.98292,28.54764}, {33.98347,28.54792}, {33.98292,28.54819}, {33.98403,28.54903}, {33.98347,28.54903}, {33.98375,28.54958}, {33.98208,28.55042}, {33.98264,28.55069}, {33.98292,28.55125}, {33.98264,28.55181}, {33.98125,28.55264}, {33.98069,28.55236}, {33.98042,28.55292}, {33.97986,28.55264}, {33.97764,28.55403}, {33.97625,28.55653}, {33.97458,28.55736}, {33.97431,28.55792}, {33.97347,28.55847}, {33.97319,28.55903}, {33.97181,28.55986}, {33.96931,28.56264}, {33.96736,28.56375}, {33.96569,28.56625}, {33.96449,28.56685}},
    });
addReading(L"road-east-geo-four-eg-horeb", L"", L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf");
addReading(L"road-east-geo-four-eg-horeb", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-horeb", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-uvda", L"From Uvda towards the Gaza road", 0, 0, L"Modelled road",
    L"Trails northwest of the Uvda valley connect with the Gaza road. This test brings one branch to the area proposed for Gypsaria. Both the junction and the location of that station remain uncertain. Compare [[road-east-sinai-uvda:The Uvda trails towards the Gaza road]] and [[road-east-eg-gypsaria:Northwest from Aila towards Gypsaria]].",
    L"U. Avner, Nabataeans in the Eilat Region, the Hinterland of Aila, figs. 1, 40–41", L"https://www.researchgate.net/publication/334720751_NABATAEANS_IN_THE_EILAT_REGION_THE_HINTERLAND_OF_AILA",
    {
        {{34.748,30.041}, {34.7475,30.04028}, {34.74306,30.03806}, {34.74083,30.03583}, {34.72972,30.03028}, {34.72583,30.02639}, {34.71861,30.02194}, {34.71139,30.01528}, {34.70917,30.01417}, {34.70028,30.00528}, {34.69583,30.00306}, {34.68972,29.99694}, {34.68307,29.99243}},
    });
addReading(L"road-east-geo-four-eg-uvda", L"", L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf");
addReading(L"road-east-geo-four-eg-uvda", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-uvda", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-ajrud", L"From the heights west of Aila towards the Kuntillet ʿAjrud branch", 0, 0, L"Modelled road",
    L"An inland caravan route linked the Gulf of Aqaba with Gaza. Here it follows a possible line from the proposed area of Gypsaria to the head of the branch serving Kuntillet ʿAjrud. The two approaches come from different periods. The station and fork remain uncertain. Compare [[road-east-eg-gypsaria:Northwest from Aila towards Gypsaria]] and [[road-east-sinai-ajrud:A side track to Kuntillet ʿAjrud]].",
    L"Religion at Kuntillet ʿAjrud, Religions 10 (2019), 211, on the Darb el-Ghazza", L"https://www.mdpi.com/2077-1444/10/3/211",
    {
        {{34.68307,29.99243}, {34.67889,30.00111}, {34.66111,30.01889}, {34.65222,30.03667}, {34.55667,30.13222}, {34.55222,30.14111}, {34.52778,30.16778}, {34.51889,30.18556}, {34.46333,30.25}, {34.44333,30.28111}, {34.423,30.301}},
    });
addReading(L"road-east-geo-four-eg-ajrud", L"", L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf");
addReading(L"road-east-geo-four-eg-ajrud", L"", L"U. Avner, The Desert’s Role in the Formation of Early Israel and the Origin of Yhwh, fig. 9", L"https://vilnay.kinneret.ac.il/wp-content/uploads/2023/03/Avner-Desert-Israel-21-1.pdf#page=24");
addReading(L"road-east-geo-four-eg-ajrud", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-ajrud", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-qudeirat", L"From the Kuntillet ʿAjrud branch to the oasis approach near Quseima", 0, 0, L"Modelled road",
    L"The Gaza road ran north through a region of scattered water sources. This reconstruction joins two possible turnoffs on the inland route. Neither the exact line nor visits to both water points can be inferred for an individual caravan. Compare [[road-east-sinai-ajrud:A side track to Kuntillet ʿAjrud]] and [[road-east-sinai-qudeirat:The Kadesh Barnea oasis and the Gaza road]].",
    L"Religion at Kuntillet ʿAjrud, Religions 10 (2019), 211, on the Darb el-Ghazza", L"https://www.mdpi.com/2077-1444/10/3/211",
    {
        {{34.423,30.301}, {34.40111,30.34333}, {34.39889,30.35444}, {34.39889,30.38556}, {34.39222,30.39889}, {34.39667,30.41}, {34.39444,30.46556}, {34.38556,30.48333}, {34.38333,30.49444}, {34.38333,30.52333}, {34.37889,30.54333}, {34.37889,30.63889}, {34.37667,30.65222}, {34.369,30.665}},
    });
addReading(L"road-east-geo-four-eg-qudeirat", L"", L"U. Avner, The Desert’s Role in the Formation of Early Israel and the Origin of Yhwh, fig. 9", L"https://vilnay.kinneret.ac.il/wp-content/uploads/2023/03/Avner-Desert-Israel-21-1.pdf#page=24");
addReading(L"road-east-geo-four-eg-qudeirat", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-qudeirat", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-quseima-gaza", L"From the Quseima area towards Gaza", 0, 0, L"Modelled road",
    L"One reconstruction brings the Darb el-Ghazza past the oasis near Tell el-Qudeirat towards Gaza. Here the model continues from the proposed turnoff to the Mediterranean coast. The exact course across the northern desert and the staging places are unknown. Compare [[road-east-sinai-qudeirat:The Kadesh Barnea oasis and the Gaza road]] and [[road-east-eg-gaza:Gaza to Pelusium across northern Sinai]].",
    L"Religion at Kuntillet ʿAjrud, Religions 10 (2019), 211, on the Darb el-Ghazza", L"https://www.mdpi.com/2077-1444/10/3/211",
    {
        {{34.369,30.665}, {34.37556,30.68667}, {34.37556,30.75778}, {34.38444,30.77556}, {34.38444,30.78444}, {34.39778,30.81111}, {34.39778,30.83333}, {34.40222,30.84222}, {34.40222,30.86889}, {34.40667,30.87778}, {34.40667,31.04667}, {34.41556,31.06444}, {34.41556,31.07778}, {34.42,31.08667}, {34.42,31.34}, {34.42889,31.35778}, {34.42889,31.44667}, {34.45556,31.5}, {34.458,31.511}},
    });
addReading(L"road-east-geo-four-eg-quseima-gaza", L"", L"Arrian, Anabasis 3.1–5, tr. Chinnock", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_140");
addReading(L"road-east-geo-four-eg-quseima-gaza", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-quseima-gaza", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-yotvata", L"From Aila to the oasis at Yotvata", 0, 0, L"Modelled road",
    L"From the head of the Gulf of Aqaba, caravans could follow the Arabah north to Yotvata. The line tests the approach to the oasis where a path climbs west towards Uvda. Individual tracks along the valley margin cannot be traced continuously. Compare [[road-east-eg-aila:Aila to the Feiran oasis]] and [[road-east-sinai-shaharut:From Yotvata up the Shaharut ascent]].",
    L"U. Avner, Nabataeans in the Eilat Region, the Hinterland of Aila, figs. 1, 40–41", L"https://www.researchgate.net/publication/334720751_NABATAEANS_IN_THE_EILAT_REGION_THE_HINTERLAND_OF_AILA",
    {
        {{35.003,29.529}, {35.00333,29.60556}, {35.01,29.62111}, {35.01,29.69444}, {35.01889,29.71222}, {35.02111,29.73889}, {35.02556,29.74778}, {35.02556,29.76333}, {35.03667,29.78556}, {35.03667,29.80556}, {35.04333,29.81889}, {35.04333,29.83444}, {35.05444,29.85889}, {35.05889,29.87222}, {35.05889,29.88333}, {35.064,29.892}},
    });
addReading(L"road-east-geo-four-eg-yotvata", L"", L"Barrington Atlas, map 76 directory · roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL076_.pdf");
addReading(L"road-east-geo-four-eg-yotvata", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-yotvata", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-eg-moa", L"North along the Arabah towards Moa", 0, 0, L"Modelled road",
    L"From Yotvata one option was to continue north along the valley to the incense route. Moa provides a reference for its northern junction with the route from Petra. The model cannot establish the exact junction or where a caravan stopped. Compare [[road-east-sinai-shaharut:From Yotvata up the Shaharut ascent]] and [[road-east-arabia-araba:Petra to Moa across the Arabah]].",
    L"U. Avner, Nabataeans in the Eilat Region, the Hinterland of Aila, figs. 1, 40–41", L"https://www.researchgate.net/publication/334720751_NABATAEANS_IN_THE_EILAT_REGION_THE_HINTERLAND_OF_AILA",
    {
        {{35.064,29.892}, {35.06556,29.91222}, {35.07444,29.93}, {35.07667,29.94111}, {35.14111,30.07444}, {35.14111,30.08111}, {35.16111,30.12333}, {35.16111,30.33444}, {35.17,30.35444}, {35.16556,30.36333}, {35.16556,30.38111}, {35.15889,30.41667}, {35.15889,30.47222}, {35.15444,30.48111}, {35.15667,30.49667}, {35.14233,30.51019}},
    });
addReading(L"road-east-geo-four-eg-moa", L"", L"Ben David, Proceedings of the Seminar for Arabian Studies 42 (2012), pp. 17–27", L"https://www.archaeopresspublishing.com/ojs/index.php/PSAS/article/view/1747");
addReading(L"road-east-geo-four-eg-moa", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-eg-moa", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-he-pelusium", L"Marsh margin on the way to Raphia", 0, 0, L"Modelled road",
    L"Polybius describes the detour round Mount Casius and the marshes. The model stays inland of the modern lagoon. It cannot reconstruct the ancient shoreline or the location of a camp. Compare [[road-hellenistic-pelusium:Pelusium towards Raphia]].",
    L"Polybius, Histories 5.80", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#80",
    {
        {{32.863,30.995}, {32.86889,30.99333}, {33.05111,30.99333}, {33.06,30.99778}, {33.10444,30.99778}, {33.11333,31.00222}, {33.13111,31.00222}, {33.14,31.00667}, {33.16667,31.00667}, {33.18444,31.01556}, {33.33111,31.01556}, {33.34889,31.02444}, {33.69556,31.02444}, {33.70444,31.02889}, {33.73,31.03}},
    });
addReading(L"road-east-geo-span-four-he-pelusium", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-he-pelusium", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"eg-sikait", L"Mining paths from Sikait towards Nugrus", 0, 0, L"Road evidence",
    L"Two paths crossed the hills west of the mining settlement at Sikait. The longer northern trail approached Nugrus past small camps. A southern path reached hill workings on foot. The sketch shows how the paths meet. Occupation dates at the mines cannot date each trail.",
    L"Oller et al. · Wadi Sikait, 2022 survey, plate X", L"https://www.academia.edu/figures/5754361/figure-17-trails-connecting-wadi-sikait-with-zone-and-wadi",
    {
        {{34.7955,24.6325}, {34.7937,24.6334}, {34.7896,24.6323}, {34.7853,24.6297}, {34.7813,24.6294}, {34.7771,24.6267}, {34.77317,24.61983}},
        {{34.7955,24.6325}, {34.7951,24.6278}, {34.7923,24.6274}, {34.7908,24.625}, {34.7849,24.6261}, {34.7813,24.6294}},
    });
addReading(L"road-east-eg-sikait", L"", L"Wadi El Gemal management plan, appendix 14", L"https://www.abughosoun.org/wp-content/uploads/2019/04/7-Management-Plan-for-Wadi-El-Gemal%E2%80%93Hamata.pdf#page=160");
group(L"sinai-horus", L"Ways of Horus, the Saite approach to Tell Qedua", -630, -550, L"Reconstructed corridor",
    L"The Saite fortress at Tell Qedua overlooked the eastern Delta corridor. Only the approaches near Hebua and the fortress are outlined. The position of a lagoon crossing and the alignment of the earlier New Kingdom road remain open.",
    L"Oxford, Saite military sites, ch. 5, Tell Qedwa, pp. 122–125", L"https://ora.ox.ac.uk/objects/uuid%3A32da5f27-00f7-4cb7-a853-f783f8cec075/files/m149d958f8c26a300bbf4c43e81e5b99f#page=135",
    {
        {{32.3669,30.9352}, {32.373,30.927}, {32.382,30.918}, {32.392,30.909}},
        {{32.462,30.951}, {32.467,30.959}, {32.471,30.971}, {32.4755,30.9833}},
    });
group(L"sinai-ajrud", L"A side track to Kuntillet ʿAjrud", -800, -751, L"Reconstructed corridor",
    L"Avner places Kuntillet ʿAjrud on a branch west of the main Gaza road. This sketch follows that reading. Finds at the site alone cannot establish that every caravan stopped there.",
    L"U. Avner, The Desert’s Role in the Formation of Early Israel and the Origin of Yhwh, fig. 9", L"https://vilnay.kinneret.ac.il/wp-content/uploads/2023/03/Avner-Desert-Israel-21-1.pdf#page=24",
    {
        {{34.423,30.301}, {34.414,30.286}, {34.409,30.267}, {34.408,30.247}, {34.411,30.227}, {34.416,30.207}, {34.421,30.193}},
    });
group(L"sinai-qudeirat", L"The Kadesh Barnea oasis and the Gaza road", -800, -751, L"Reconstructed corridor",
    L"The proposed caravan corridor ran towards the oasis of Tell el-Qudeirat and the Mediterranean. The approach leaves the highland track near Quseima. The longer run towards Gaza has no securely placed junction here.",
    L"Religion at Kuntillet ʿAjrud, Religions 10 (2019), 211, on the Darb el-Ghazza", L"https://www.mdpi.com/2077-1444/10/3/211",
    {
        {{34.369,30.665}, {34.385,30.661}, {34.399,30.651}, {34.414,30.643}},
    });
group(L"sinai-shaharut", L"From Yotvata up the Shaharut ascent", 1, 100, L"Reconstructed corridor",
    L"From the oasis a caravan could climb west to the Uvda valley instead of continuing north along the Arabah. The surveyed cairns indicate one of several ascents. The guide omits the precise switchbacks.",
    L"U. Avner, Nabataeans in the Eilat Region, the Hinterland of Aila, figs. 1, 40–41", L"https://www.researchgate.net/publication/334720751_NABATAEANS_IN_THE_EILAT_REGION_THE_HINTERLAND_OF_AILA",
    {
        {{35.064,29.892}, {35.052,29.892}, {35.042,29.89}, {35.031,29.889}, {35.021,29.89}, {35.012,29.894}, {35.0,29.897}, {34.988,29.899}, {34.972,29.9}, {34.956,29.903}, {34.939,29.908}},
    });
group(L"sinai-uvda", L"The Uvda trails towards the Gaza road", 1, 100, L"Reconstructed corridor",
    L"Avner identifies bands of trails northwest of the Uvda valley and a connection with Darb Ghazza. The bundle is represented by one direction of travel. The precise merge with the main route is unknown.",
    L"U. Avner, Nabataeans in the Eilat Region, the Hinterland of Aila, figs. 1, 40–41", L"https://www.researchgate.net/publication/334720751_NABATAEANS_IN_THE_EILAT_REGION_THE_HINTERLAND_OF_AILA",
    {
        {{34.939,29.908}, {34.914,29.922}, {34.895,29.941}, {34.87,29.962}, {34.851,29.982}, {34.83,30.001}, {34.802,30.019}, {34.777,30.03}, {34.748,30.041}},
    });
group(L"sinai-nasb", L"The Wadi Nasb copper approach", 1, 100, L"Reconstructed corridor",
    L"Transport from Pharan used Wadi Mukattab to reach the mining district near Bir Nasb. Only the last wadi approach is added here. The exact working face and the origin of individual copper loads are unknown.",
    L"W. D. Ward, Mirage of the Saracen, pp. 64–65, Wadi Mukattab and the mines", L"https://almuslih.org/wp-content/uploads/2024/12/Ward-W-%E2%80%93-Mirage-of-the-Saracen.pdf#page=94",
    {
        {{33.338,29.012}, {33.332,29.02}, {33.329,29.028}, {33.326,29.037}, {33.325,29.046}, {33.325,29.057}},
    });
group(L"sinai-horeb", L"A late antique descent from Jebel Musa", 381, 384, L"Reconstructed corridor",
    L"Egeria describes descending from the summit towards Horeb. This short comparison uses the traditional Jebel Musa identification. It leaves the precise path and the later monastery buildings out of the fourth-century scene.",
    L"Egeria, Pilgrimage 4, descent from the summit and Horeb", L"https://katholikon.org/egeria/pilgrimage-of-etheria/4",
    {
        {{33.9749,28.5394}, {33.9742,28.541}, {33.974,28.543}, {33.9744,28.545}, {33.9749,28.5467}, {33.9752,28.5481}},
    });
group(L"wd-oxy", L"Oxyrhynchos to Bahariya", 70, 365, L"Reconstructed corridor",
    L"A customs receipt in 70 CE records a donkey load of barley and garlic. An Oxyrhynchos list of 359–365 records wine from the Small Oasis. These separated observations support exchange across the desert. The alignment follows the proposed Darb al-Bahnasawi corridor.",
    L"Caputo & De Troia, Ceramics trade networks, §9.1.2, nn. 13–15 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=162",
    {
        {{30.64938,28.53746}, {30.57495,28.54141}, {30.4884,28.55111}, {30.44618,28.56846}, {30.43339,28.57031}, {30.42928,28.56941}, {30.41308,28.57355}, {30.40317,28.56837}, {30.39565,28.56049}, {30.39056,28.55986}, {30.38296,28.563}, {30.36976,28.55352}, {30.35847,28.55322}, {30.35013,28.54571}, {30.33389,28.5398}, {30.32832,28.53534}, {30.31825,28.53107}, {30.31469,28.53203}, {30.3095,28.54025}, {30.30229,28.54481}, {30.29767,28.54597}, {30.28036,28.54052}, {30.27129,28.53927}, {30.26849,28.54024}, {30.26766,28.53726}, {30.23097,28.52534}, {30.20351,28.51067}, {30.18321,28.50869}, {30.04573,28.48478}, {29.83609,28.45105}, {29.74937,28.44344}, {29.70096,28.43547}, {29.66028,28.43236}, {29.59962,28.43604}, {29.58099,28.43306}, {29.56316,28.42807}, {29.5398,28.42504}, {29.51264,28.42499}, {29.46925,28.41924}, {29.44575,28.42724}, {29.44135,28.42779}, {29.42902,28.42472}, {29.40665,28.43344}, {29.39354,28.42765}, {29.37933,28.42371}, {29.35652,28.42576}, {29.33878,28.42211}, {29.33642,28.42086}, {29.33435,28.41614}, {29.32963,28.4138}, {29.32301,28.41546}, {29.3178,28.41414}, {29.31491,28.41581}, {29.30776,28.41542}, {29.30502,28.41143}, {29.29835,28.40788}, {29.27634,28.40707}, {29.26107,28.40893}, {29.23984,28.4031}, {29.23923,28.40187}, {29.22769,28.40125}, {29.21938,28.39753}, {29.19465,28.398}, {29.18757,28.39523}, {29.17077,28.3959}, {29.15046,28.38532}, {29.14434,28.38471}, {29.12301,28.37584}, {29.09476,28.35271}, {29.07681,28.34485}, {29.06109,28.34494}, {29.04801,28.351}, {29.03554,28.35389}, {28.99745,28.35157}, {28.98045,28.34302}, {28.95244,28.33518}, {28.91725,28.33218}, {28.87064,28.34762}},
    });
addReading(L"road-east-wd-oxy", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-oxy", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-panopolis", L"Panopolis toward the Kharga escarpment", 201, 300, L"Reconstructed corridor",
    L"A third-century guard list from Panopolis names supervisors of an oasis road. The identification with this corridor is provisional. The line ends on the desert approach shared with the Abydos route. Which pass led down to al-Dayr remains open.",
    L"Caputo & De Troia, Ceramics trade networks, §9.2.1, n. 21 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=166",
    {
        {{31.72432,26.5249}, {31.67878,26.48238}, {31.67453,26.43499}, {31.66837,26.41551}, {31.66041,26.40246}, {31.66054,26.39602}, {31.65347,26.38855}, {31.64549,26.37301}, {31.64569,26.36323}, {31.64197,26.35827}, {31.6419,26.33306}, {31.6407,26.32897}, {31.63869,26.32542}, {31.63305,26.32256}, {31.62932,26.31393}, {31.62565,26.31257}, {31.62646,26.31001}, {31.62364,26.30373}, {31.62331,26.29168}, {31.61601,26.28963}, {31.61355,26.2767}, {31.612,26.27516}, {31.5954,26.27511}, {31.5865,26.25886}, {31.57349,26.25142}, {31.56582,26.24541}, {31.56139,26.23961}, {31.54871,26.23546}, {31.54447,26.22847}, {31.53779,26.22523}, {31.53432,26.21679}, {31.51552,26.20848}, {31.50006,26.2059}, {31.49401,26.20957}, {31.48963,26.20924}, {31.48617,26.21207}, {31.48062,26.21291}, {31.47236,26.21182}, {31.46693,26.20356}, {31.45563,26.20577}, {31.45293,26.20537}, {31.45077,26.20289}, {31.44337,26.20469}, {31.44141,26.20328}, {31.42712,26.20701}, {31.42254,26.20542}, {31.42068,26.20272}, {31.41711,26.2026}, {31.41328,26.19195}, {31.40547,26.18852}, {31.4041,26.17665}, {31.39259,26.16836}, {31.38818,26.16759}, {31.38502,26.1582}, {31.38014,26.15265}, {31.37943,26.14944}, {31.38098,26.14337}, {31.37973,26.14076}, {31.37837,26.13867}, {31.37261,26.13847}, {31.36663,26.12698}, {31.3642,26.12202}, {31.36074,26.09393}, {31.35638,26.0921}, {31.35481,26.09308}, {31.34347,26.08695}, {31.3335,26.07326}, {31.30924,26.04666}, {31.29653,26.0378}, {31.2758,26.01818}, {31.25748,25.99595}, {31.24132,25.98506}, {31.22847,25.9732}, {31.17619,25.9378}, {31.16511,25.92737}, {31.15742,25.91681}, {31.15186,25.91326}, {31.14318,25.91422}, {31.13529,25.91122}, {31.12917,25.91215}, {31.12926,25.90733}, {31.12419,25.90363}, {31.12269,25.89378}, {31.11842,25.88898}, {31.11334,25.88687}, {31.10987,25.88191}, {31.10506,25.8806}, {31.10234,25.87253}, {31.09831,25.87208}, {31.08923,25.86583}, {31.05924,25.85435}, {31.04307,25.84555}, {31.03845,25.84119}, {31.03851,25.8393}, {31.0303,25.83643}, {31.01987,25.82345}, {31.01061,25.80794}, {30.98264,25.78512}, {30.97775,25.77834}, {30.96582,25.76752}, {30.95663,25.7597}, {30.94151,25.7552}, {30.9288,25.7464}, {30.91256,25.73134}, {30.90533,25.7271}, {30.89777,25.71446}, {30.89316,25.71243}, {30.88489,25.70444}, {30.88536,25.69741}},
    });
addReading(L"road-east-wd-panopolis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-panopolis", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-kysis", L"Kysis and the eastern desert fork", 301, 400, L"Reconstructed corridor",
    L"Fourth-century texts from Kysis and nearby Munesis connect the oasis with several Nile towns. The common approach shown here follows a proposed convergence of desert trails. Separate direct tracks have also been suggested. The exact junction is uncertain.",
    L"Caputo & De Troia, Ceramics trade networks, §9.2.1, figs. 9.2–3 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=166",
    {
        {{30.69872,24.57703}, {30.70301,24.58222}, {30.70763,24.58438}, {30.72044,24.58796}, {30.7419,24.59112}, {30.77165,24.60126}, {30.77808,24.60679}, {30.79007,24.60531}, {30.79796,24.60816}, {30.82454,24.61324}, {30.83657,24.61825}, {30.8608,24.62214}, {30.86716,24.62184}, {30.87756,24.61835}, {30.89544,24.61515}, {30.90977,24.61484}, {30.92102,24.6126}, {30.97521,24.62191}, {30.98968,24.62801}, {31.00733,24.63061}, {31.01771,24.63492}, {31.03311,24.63866}, {31.03861,24.6376}, {31.05115,24.63983}, {31.09114,24.6332}, {31.13525,24.63106}, {31.14479,24.63464}, {31.1534,24.63452}, {31.17006,24.63798}, {31.21291,24.63592}, {31.22087,24.63755}, {31.22843,24.64193}, {31.24938,24.6393}, {31.30037,24.64552}, {31.39414,24.67}, {31.41857,24.68185}, {31.43192,24.6829}, {31.48755,24.67966}, {31.54344,24.68813}, {31.58887,24.70244}, {31.63388,24.71351}, {31.64758,24.71862}, {31.67005,24.7228}, {31.67477,24.72609}, {31.74346,24.7438}, {31.77026,24.75441}},
    });
addReading(L"road-east-wd-kysis", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-kysis", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-edfu", L"Edfu branch of the Kysis tracks", 301, 400, L"Reconstructed corridor",
    L"The southern branch crosses the desert toward the Nile at Edfu, ancient Apollonopolis Magna. Soldiers from that town appear in the fourth-century southern Kharga evidence. Their origins support the connection but leave individual journeys and the fork uncertain.",
    L"Caputo & De Troia, Ceramics trade networks, §9.2.1, figs. 9.2–3 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=166",
    {
        {{31.77026,24.75441}, {31.79654,24.75408}, {31.80613,24.75601}, {31.81194,24.75489}, {31.8296,24.75605}, {31.83469,24.75797}, {31.85493,24.7572}, {31.88145,24.76256}, {31.88659,24.76169}, {31.94543,24.77056}, {31.96154,24.77435}, {32.02023,24.78243}, {32.07686,24.78267}, {32.08356,24.78916}, {32.08761,24.79742}, {32.09272,24.80283}, {32.09865,24.80651}, {32.10624,24.80809}, {32.12359,24.80501}, {32.13223,24.7996}, {32.15221,24.7954}, {32.15964,24.79562}, {32.17316,24.79126}, {32.17834,24.79074}, {32.18392,24.79395}, {32.19572,24.79518}, {32.20846,24.79854}, {32.21704,24.79679}, {32.22108,24.8057}, {32.22429,24.80643}, {32.22782,24.80491}, {32.22899,24.80698}, {32.23187,24.80781}, {32.23001,24.81869}, {32.23471,24.82}, {32.23886,24.82769}, {32.2538,24.82644}, {32.26221,24.83026}, {32.26356,24.83218}, {32.2724,24.82983}, {32.28178,24.83088}, {32.28998,24.84035}, {32.29053,24.84407}, {32.29438,24.84515}, {32.29592,24.84746}, {32.30259,24.84646}, {32.30687,24.8478}, {32.31091,24.85194}, {32.31014,24.85747}, {32.31324,24.86342}, {32.31945,24.86921}, {32.33231,24.87561}, {32.33656,24.88133}, {32.37283,24.89757}, {32.40675,24.92034}, {32.43585,24.92985}, {32.48444,24.93015}, {32.50906,24.93292}, {32.53514,24.94237}, {32.57038,24.94581}, {32.5983,24.93975}, {32.63167,24.93516}, {32.64093,24.93509}, {32.64845,24.93733}, {32.664,24.94757}, {32.74023,24.97881}, {32.76476,24.98624}, {32.8206,24.99827}, {32.83901,24.99308}, {32.86026,24.98204}, {32.8726,24.97734}},
    });
addReading(L"road-east-wd-edfu", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-edfu", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-esna", L"Esna branch of the Kysis tracks", 301, 400, L"Reconstructed corridor",
    L"The northern branch turns toward Latopolis, now Esna. Fourth-century evidence for men from Latopolis in southern Kharga is consistent with this link. The line models one possible approach to the Nile and does not specify their marching route.",
    L"Caputo & De Troia, Ceramics trade networks, §9.2.1, figs. 9.2–3 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=166",
    {
        {{31.77026,24.75441}, {31.78387,24.75882}, {31.84258,24.78796}, {31.88744,24.80761}, {31.93051,24.83428}, {31.93445,24.83846}, {31.95743,24.85359}, {31.99111,24.87239}, {32.00548,24.88465}, {32.03915,24.90561}, {32.05903,24.92374}, {32.06299,24.92574}, {32.07296,24.92717}, {32.0793,24.93295}, {32.11073,24.94908}, {32.13664,24.96011}, {32.15375,24.96926}, {32.17229,24.97642}, {32.18511,24.98499}, {32.21063,24.99869}, {32.22427,25.00983}, {32.24326,25.01714}, {32.24772,25.0208}, {32.25764,25.02499}, {32.27241,25.02988}, {32.27648,25.04134}, {32.28581,25.04924}, {32.29282,25.05126}, {32.29275,25.05482}, {32.30132,25.05913}, {32.30644,25.06615}, {32.31281,25.06538}, {32.32761,25.06792}, {32.32849,25.07202}, {32.33055,25.07364}, {32.33436,25.07476}, {32.34261,25.07374}, {32.34861,25.07663}, {32.35535,25.07515}, {32.36104,25.07177}, {32.36705,25.07329}, {32.41537,25.14175}, {32.44196,25.15845}, {32.45335,25.17076}, {32.46148,25.18385}, {32.47984,25.19866}, {32.49315,25.21747}, {32.50042,25.23799}, {32.52048,25.27}, {32.55,25.3}},
    });
addReading(L"road-east-wd-esna", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-esna", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-amur", L"Ayn Amur to Hibis", 301, 400, L"Reconstructed corridor",
    L"From the spring on the northern Kharga–Dakhla crossing, travellers could turn southeast toward Hibis instead of following the northern settlements. The fourth century gives context for exchange between the oases. The spring branch lacks an independent date for each stretch.",
    L"Caputo & De Troia, Ceramics trade networks, §9.2.2, figs. 9.3–4 · Itiner-e", L"https://re.public.polimi.it/retrieve/70a8fc6f-f0f8-4718-b506-2d4baa45ac31/Rossi_Remote_investigation_2025_compresso.pdf#page=166",
    {
        {{30.06335,25.65738}, {30.11644,25.63891}, {30.13392,25.63073}, {30.16552,25.62319}, {30.19335,25.62262}, {30.20823,25.62512}, {30.2155,25.6241}, {30.26173,25.60629}, {30.29688,25.58588}, {30.32634,25.57274}, {30.34178,25.56174}, {30.4213,25.51985}, {30.45822,25.49411}, {30.47526,25.48488}, {30.50206,25.47778}, {30.55423,25.47258}},
    });
addReading(L"road-east-wd-amur", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-wd-amur", L"", L"Sidestone Press · The Late Roman Settlement of Umm al-Dabadib, ch. 9", L"https://www.sidestone.com/books/the-late-roman-settlement-of-umm-al-dabadib");
group(L"wd-corridor", L"The northern descent into Kharga", 175, 300, L"Reconstructed corridor",
    L"Several descents from the scarp converge on a hard playa and a sandy passage. Late second- and third-century pottery gives a broad horizon for the approach. The central track is shown schematically. The visible animal trails accumulated over many centuries.",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.1, figs. 5–6, 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=18",
    {
        {{30.675,26.015}, {30.663,25.995}, {30.645,25.951}, {30.628,25.913}, {30.619,25.888}, {30.608,25.85}},
    });
group(L"wd-gib", L"North Gib and the northwestern cairns", 300, 425, L"Reconstructed corridor",
    L"Successive cairns lead northwest from North Gib, then west and through two narrow openings. The survey could not date the cairns directly. Late Roman use is a hypothesis based on the nearby outpost. The reconstruction stops before the uncertain onward crossing.",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.3, 5.2, fig. 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=21",
    {
        {{30.608,25.85}, {30.591,25.877}, {30.548,25.915}, {30.513,25.925}, {30.458,25.94}, {30.421,25.961}, {30.398,25.99}, {30.359,26.029}},
    });
group(L"wd-sumayra", L"Gib and Sumayra to the plain", 300, 425, L"Reconstructed corridor",
    L"A compressed wadi and cairns mark the western side of the late Roman settlement complex. Beyond an isolated cairn the survey followed the plain for about six kilometres to a westward turn. A gap of nearly thirteen kilometres precedes the next evidence near Gebel el-Teir.",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.1, 5.2, fig. 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=19",
    {
        {{30.608,25.85}, {30.612,25.824}, {30.603,25.792}, {30.596,25.764}, {30.589,25.728}, {30.582,25.688}, {30.576,25.658}, {30.57,25.634}, {30.558,25.629}},
    });
group(L"wd-labakha", L"Ayn al-Labakha and the plain junction", 300, 425, L"Reconstructed corridor",
    L"An isolated rock shelter aligns with a cairn on the north–south track. Its function remains disputed. The late Roman date is inferred from the neighbouring settlements. The short transverse track stops at the cairn because ancient traces farther east remain unclear.",
    L"Rossi & Ikram, Desert routes across northern Kharga, §4.2, 5.2, fig. 9", L"https://www.qattara.it/files/foto/download/it/654_Rossi_Ikram_Desert_Roads.pdf#page=20",
    {
        {{30.553,25.698}, {30.562,25.694}, {30.573,25.69}, {30.582,25.688}},
    });
}();

[&]() {
easternSection(L"-caucasus", L"Caucasus and Armenian highlands",
    L"Mountain passes, river valleys and the Caspian shore offer different ways through the highlands. Compare the evidence for each pass separately from the approaches to it.",
    L"Example · Barrington Atlas, Map 67 Syria, road directory, p. 10 of PDF", L"https://assets.press.princeton.edu/B_ATLAS/BATL067_.pdf#page=10");
group(L"ca-edessa", L"Edessa to Samosata", 1, 500, L"Recorded journey",
    L"The road from [[feature-tp-edessa:Edessa]] approached [[feature-tp-samosata:Samosata]] from the southeast. The town and the crossing area lie under a reservoir. The approaches on the west bank continue in the separate study of the [[road-east-ca-melitene:road via Perre]].",
    L"Barrington Atlas, Map 67 Syria, road directory, p. 10 of PDF", L"https://assets.press.princeton.edu/B_ATLAS/BATL067_.pdf#page=10",
    {
        {{38.795,37.15}, {38.759,37.191}, {38.712,37.239}, {38.692,37.297}, {38.68,37.345}, {38.658,37.386}, {38.637,37.43}, {38.615,37.467}},
    });
addReading(L"road-east-ca-edessa", L"", L"Pleiades · Samosata (CC BY 3.0)", L"https://pleiades.stoa.org/places/658587");
group(L"ca-zeugma", L"Zeugma to Samosata via Apamea", 1, 500, L"Recorded journey",
    L"The road directory places Apamea first on the approach to [[feature-tp-samosata:Samosata]]. Only the uplands east of the river and the southern approach to the flooded valley are traced.",
    L"Barrington Atlas, Map 67 Syria, road directory, p. 10 of PDF", L"https://assets.press.princeton.edu/B_ATLAS/BATL067_.pdf#page=10",
    {
        {{37.87,37.055}, {37.887,37.078}, {37.946,37.112}, {37.998,37.177}, {38.043,37.232}, {38.097,37.28}, {38.181,37.345}, {38.276,37.384}, {38.353,37.407}, {38.426,37.421}, {38.499,37.418}, {38.559,37.424}, {38.615,37.467}},
    });
group(L"ca-melitene", L"Samosata to Melitene by the Taurus approaches", 79, 138, L"Reconstructed corridor",
    L"From [[feature-tp-samosata:Samosata]] the road turned northwest towards [[settlement-pleiades-658568:Perre]], then east into the mountains before reaching [[settlement-pleiades-629040:Melitene]]. The map follows thirteen Itiner-e sections. Two carry a date of 79 CE at one end of their records. The wider military context dates the comparison. Most of the line remains conjectural.",
    L"T. B. Mitford, Some Inscriptions from the Cappadocian Limes, Journal of Roman Studies 64", L"https://www.cambridge.org/core/journals/journal-of-roman-studies/article/abs/some-inscriptions-from-the-cappadocian-limes/7C5A6D7FEABCAAA55E1391B2598F0B23",
    {
        {{38.5138774,37.5160022}, {38.5133196,37.5184369}, {38.4873719,37.5362079}, {38.4823261,37.5381163}, {38.4807751,37.5417878}, {38.4777473,37.5430356}, {38.4777905,37.5558016}, {38.4745093,37.568065}, {38.4766582,37.5902106}, {38.4667022,37.5962118}, {38.4565876,37.5979666}, {38.4513507,37.6040188}, {38.4381824,37.6078049}, {38.4295187,37.61242}, {38.4240607,37.6178089}, {38.4224276,37.6257481}, {38.4179368,37.6303252}, {38.4050106,37.6304552}, {38.3962655,37.6353682}, {38.3941834,37.6353839}, {38.3887595,37.6323025}, {38.3801154,37.637016}, {38.3818295,37.6450248}, {38.3815167,37.6529114}, {38.3748813,37.6762584}, {38.3686948,37.6862583}, {38.3559591,37.6959427}, {38.3551344,37.7021949}, {38.3479677,37.7124652}, {38.3445942,37.7145343}, {38.3397139,37.7208924}, {38.3380272,37.724711}, {38.3302729,37.7279204}, {38.3263025,37.7423317}, {38.3280867,37.757295}, {38.3268924,37.7614074}, {38.3209208,37.7686153}, {38.303461,37.7823474}, {38.3014843,37.7857036}, {38.303809,37.7884317}, {38.303842,37.7932454}, {38.298435,37.79908}, {38.3022023,37.801032}, {38.306817,37.8063459}, {38.3325728,37.8202916}, {38.3615831,37.8254657}, {38.3682954,37.8282497}, {38.3821521,37.8314406}, {38.3967335,37.8395513}, {38.4159271,37.8441553}, {38.4187503,37.8436427}, {38.429662,37.8523481}, {38.4329209,37.8575933}, {38.4426354,37.8626833}, {38.4630886,37.8687975}, {38.4705917,37.8735229}, {38.4857706,37.8779844}, {38.5059859,37.8800156}, {38.5232489,37.8797709}, {38.5267449,37.8829689}, {38.5283278,37.8901198}, {38.530252,37.8931614}, {38.550519,37.9039311}, {38.5601404,37.9051415}, {38.5651373,37.9079038}, {38.5772804,37.9083907}, {38.5878562,37.9108213}, {38.6038749,37.9165581}, {38.6078438,37.9210013}, {38.6067886,37.924943}, {38.6078438,37.9286363}, {38.6061194,37.9297276}, {38.6094565,37.9306413}, {38.608364,37.9336208}, {38.6089314,37.9376209}, {38.6066605,37.9384164}, {38.6058216,37.9418444}, {38.5988348,37.9462398}, {38.5976036,37.956404}, {38.6036917,37.9630398}, {38.6218617,37.969716}, {38.6263345,37.9723231}, {38.6257243,37.9736005}, {38.6274572,37.9739666}, {38.6282709,37.9758379}, {38.6290601,37.9807033}, {38.6255062,37.9963299}, {38.6274052,38.0001318}, {38.6302092,38.0016599}, {38.6278302,38.0027855}, {38.6227055,38.008685}, {38.623202,38.0106118}, {38.6204308,38.0175961}, {38.6291714,38.0282958}, {38.6313948,38.0371401}, {38.6280024,38.0409022}, {38.6295726,38.0431477}, {38.6288078,38.0465324}, {38.6346577,38.0488593}, {38.637245,38.0486722}, {38.6430216,38.0545383}, {38.645291,38.0572679}, {38.6443803,38.0651233}, {38.646154,38.0669946}, {38.6614462,38.0773837}, {38.669681,38.0790987}, {38.6672283,38.0816373}, {38.6716475,38.0823881}, {38.6760239,38.0855488}, {38.6827033,38.0880218}, {38.6836964,38.0902643}, {38.6822451,38.0968257}, {38.682764,38.0987175}, {38.684507,38.0993544}, {38.6803059,38.1024606}, {38.6773785,38.1066729}, {38.6809984,38.1107021}, {38.6854622,38.1123743}, {38.6850711,38.1157054}, {38.6869996,38.1167438}, {38.6880111,38.1207626}, {38.6939449,38.1222731}, {38.6965747,38.1249028}, {38.6933853,38.1255519}, {38.6918226,38.1288214}, {38.6902978,38.1292538}, {38.6911156,38.1301635}, {38.6888192,38.1303043}, {38.6884065,38.131819}, {38.6858747,38.1328036}, {38.6865519,38.1350621}, {38.6847993,38.1372857}, {38.6815402,38.1386078}, {38.6796676,38.1409415}, {38.6778897,38.140505}, {38.6750649,38.1421692}, {38.6721782,38.1460568}, {38.673705,38.1474769}, {38.666831,38.1506792}, {38.6574353,38.152361}, {38.6564633,38.1540034}, {38.6498987,38.1565955}, {38.6478427,38.159658}, {38.6459158,38.160118}, {38.6414312,38.1620645}, {38.6348987,38.1689056}, {38.6349801,38.1717704}, {38.6286142,38.1759595}, {38.625574,38.1750861}, {38.6221586,38.1767325}, {38.6206559,38.1857854}, {38.6190334,38.1868584}, {38.6193667,38.1888794}, {38.6177832,38.1909317}, {38.6186375,38.1932652}, {38.6120431,38.1975885}, {38.6101055,38.197599}, {38.6091054,38.1994637}, {38.6085845,38.2036308}, {38.6127125,38.208753}, {38.6109708,38.2132619}, {38.608464,38.2147268}, {38.6093756,38.2164685}, {38.6069339,38.2189264}, {38.6069256,38.2224237}, {38.5927829,38.2307986}, {38.5863194,38.2302888}, {38.5853818,38.2324511}, {38.5807232,38.2359905}, {38.5806763,38.2374613}, {38.5768754,38.2370281}, {38.578432,38.2381634}, {38.5787067,38.2409744}, {38.581034,38.2444468}, {38.5794873,38.2466659}, {38.5796633,38.2511918}, {38.5776892,38.2509662}, {38.5775383,38.2523871}, {38.5740553,38.2524122}, {38.5723955,38.2545373}, {38.5651137,38.256111}, {38.5606525,38.2609765}, {38.5483639,38.2614966}, {38.5465458,38.2640872}, {38.5373744,38.2687132}, {38.5362956,38.2724049}, {38.5301594,38.2735994}, {38.5304361,38.274706}, {38.5266956,38.2787402}, {38.5219074,38.2798185}, {38.51963,38.2829248}, {38.5148498,38.2851379}, {38.5146889,38.2883568}, {38.5104399,38.2886385}, {38.5072531,38.2908756}, {38.4903462,38.2910286}, {38.4785581,38.2966672}, {38.4690576,38.3088741}, {38.4666324,38.3146454}, {38.4567169,38.3221664}, {38.4499239,38.3361455}, {38.4245662,38.349227}, {38.4067328,38.3651244}, {38.4046551,38.3688045}, {38.4042904,38.3756232}, {38.4007266,38.381361}, {38.3984228,38.3936569}, {38.3919474,38.3982501}, {38.3909632,38.401013}, {38.3855411,38.4044147}, {38.3746451,38.4192305}, {38.3645942,38.422023}},
    });
addReading(L"road-east-ca-melitene", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-ca-melitene", L"", L"T. A. Sinclair · eastern Euphrates roads and traces near the pass, p. 42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=49");
addReading(L"road-east-ca-melitene", L"", L"Itiner-e · road sources, dating and precision", L"https://www.nature.com/articles/s41597-025-06140-z");
group(L"ca-dascusa", L"The Euphrates road north of Melitene", 69, 138, L"Road evidence",
    L"North of [[settlement-pleiades-629040:Melitene]], Mitford traced substantial stretches of a military road on the right bank of the [[river-62:Euphrates]]. The approach to [[feature-tp-dascusa:Dascusa]] is generalised. A gap leaves the connection across the flooded valley open.",
    L"T. B. Mitford, Some Inscriptions from the Cappadocian Limes, Journal of Roman Studies 64", L"https://www.cambridge.org/core/journals/journal-of-roman-studies/article/abs/some-inscriptions-from-the-cappadocian-limes/7C5A6D7FEABCAAA55E1391B2598F0B23",
    {
        {{38.3645942,38.422023}, {38.364647,38.424114}, {38.3617221,38.431918}, {38.3549568,38.4609543}, {38.3494754,38.4902067}, {38.3499731,38.4926878}, {38.3461139,38.500064}, {38.340688,38.5174677}, {38.3399111,38.5342938}, {38.3410077,38.5408766}, {38.3493869,38.5558483}},
        {{38.248,38.634}, {38.31,38.7}, {38.386,38.76}, {38.446,38.785}, {38.512,38.796}, {38.569,38.786}, {38.633,38.828}, {38.616,38.873}, {38.598,38.934}, {38.638,38.973}, {38.708,39.006}, {38.677,39.07}, {38.613,39.134}, {38.527,39.194}, {38.443,39.241}, {38.342,39.294}},
    });
addReading(L"road-east-ca-dascusa", L"", L"Generalized alignment after Itiner-e · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"road-east-ca-dascusa", L"", L"Barrington Atlas · Map 64, Eski Malatya, crossings and roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL064_.pdf#page=5");
addReading(L"road-east-ca-dascusa", L"", L"Itiner-e · road sources, dating and precision", L"https://www.nature.com/articles/s41597-025-06140-z");
group(L"ca-eriza", L"Satala via Eriza to Ani on the Euphrates", 1, 500, L"Recorded journey",
    L"The road list connects Satala with the Erzincan plain and Ani on the Euphrates. This Ani lies far west of the medieval city with the same name on the Akhurian.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{39.598,40.028}, {39.571,39.992}, {39.545,39.949}, {39.525,39.897}, {39.53,39.84}, {39.511,39.796}, {39.5,39.75}, {39.412,39.745}, {39.304,39.751}, {39.233,39.743}, {39.165,39.727}, {39.099,39.675}, {39.084,39.635}, {39.036,39.603}},
    });
group(L"ca-zigana", L"Satala to Trapezus over Zigana", 1, 500, L"Recorded journey",
    L"One itinerary from the inland fortress reached the Black Sea through Zigana. The route north of the crest follows the descending valley. The directory also lists a different approach through Bylae.",
    L"Barrington Atlas, Map 87, roads of Pontus, p. 13 of PDF", L"https://assets.press.princeton.edu/B_ATLAS/BATL087_.pdf#page=13",
    {
        {{39.598,40.028}, {39.561,40.069}, {39.495,40.103}, {39.421,40.136}, {39.353,40.177}, {39.309,40.237}, {39.321,40.295}, {39.381,40.354}, {39.443,40.423}, {39.482,40.45}, {39.438,40.496}, {39.399,40.543}, {39.369,40.598}, {39.412,40.638}, {39.446,40.674}, {39.553,40.742}, {39.61,40.809}, {39.667,40.87}, {39.708,40.94}, {39.723,41.004}},
    });
group(L"ca-apsaros", L"Trapezus to Apsaros along the Black Sea", 1, 500, L"Reconstructed corridor",
    L"The coastal itinerary continues east to Apsaros. River mouths and projecting ridges complicate the route. The line stays on the inland side of the coastal strip without locating bridges.",
    L"Barrington Atlas, Map 87, roads of Pontus, p. 13 of PDF", L"https://assets.press.princeton.edu/B_ATLAS/BATL087_.pdf#page=13",
    {
        {{39.723,41.004}, {39.784,40.984}, {39.86,40.946}, {39.956,40.943}, {40.039,40.921}, {40.112,40.899}, {40.187,40.906}, {40.264,40.908}, {40.327,40.925}, {40.411,40.977}, {40.503,41.028}, {40.576,41.014}, {40.661,41.041}, {40.734,41.083}, {40.803,41.117}, {40.874,41.172}, {40.937,41.166}, {41.009,41.144}, {41.09,41.181}, {41.154,41.238}, {41.229,41.291}, {41.329,41.313}, {41.405,41.353}, {41.48,41.407}, {41.552,41.477}, {41.57,41.524}, {41.574,41.573}},
    });
group(L"ca-basaro", L"Satala to Lucus Basaro", 1, 500, L"Recorded journey",
    L"The western sequence of stations on the Artaxata road includes Salmalasso, Darucinte and Aegea. Their plotted positions follow one reading of a problematic distance table.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{39.598,40.028}, {39.672,40.006}, {39.748,39.977}, {39.809,39.946}, {39.865,39.929}, {39.959,39.945}, {40.047,39.947}, {40.125,39.915}, {40.194,39.866}, {40.244,39.816}, {40.316,39.797}, {40.385,39.779}},
    });
group(L"ca-karin", L"Lucus Basaro to the upper Araxes", 1, 500, L"Reconstructed corridor",
    L"A northern route reached the plain of Karin before following the upper Araxes eastward. The itinerary distances cannot settle all the station identifications near Erzurum.",
    L"Encyclopaedia Iranica, Bagayarīč, the northern route to Ecbatana", L"https://www.iranicaonline.org/articles/bagayaic-also-bagaic-or-bagainc-gk/",
    {
        {{40.385,39.779}, {40.468,39.813}, {40.542,39.872}, {40.602,39.91}, {40.692,39.92}, {40.786,39.941}, {40.889,39.955}, {40.988,39.934}, {41.081,39.906}, {41.169,39.907}, {41.276,39.908}, {41.374,39.939}, {41.488,39.988}, {41.58,39.998}, {41.666,39.985}, {41.773,39.981}, {41.858,39.982}},
    });
group(L"ca-bagauna", L"From the Araxes confluence towards Bagauna", 1, 500, L"Reconstructed corridor",
    L"The station list turns towards the uplands around Chadas and Colchion. Alternative distances yield different alignments. A stretch east of the confluence remains open.",
    L"Roads of Armenia, Artaxata–Satala, pp. 67–84, route alternatives in the Peutinger Table", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=67",
    {
        {{41.858,39.982}, {41.947,39.992}, {42.045,40.023}, {42.135,40.041}},
        {{42.357,39.919}, {42.439,39.866}, {42.52,39.86}, {42.608,39.836}, {42.7,39.823}, {42.794,39.798}, {42.91,39.759}, {42.99,39.731}, {43.057,39.722}, {43.157,39.697}, {43.262,39.666}, {43.326,39.649}, {43.414,39.62}, {43.52,39.604}},
    });
group(L"ca-arat", L"Bagauna towards Artaxata", 1, 500, L"Reconstructed corridor",
    L"Here the western itinerary meets the approach from Lake Van. The descent to the Araxes plain follows the proposed Hariza and Coloceia identifications. The ford remains uncertain.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{43.52,39.604}, {43.614,39.633}, {43.712,39.664}, {43.8,39.697}, {43.877,39.749}, {43.957,39.804}, {44.02,39.884}, {44.108,39.938}, {44.227,39.969}, {44.322,39.968}, {44.418,39.967}, {44.504,39.93}, {44.58,39.88}},
    });
group(L"ca-sardebar", L"Nisibis across the uplands to Amida", 1, 500, L"Recorded journey",
    L"The directory connects Nisibis to the Tigris at Amida by way of Sardebar. The guide skirts the high plateau on the west and approaches the river at the city.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{41.22,37.07}, {41.121,37.091}, {41.037,37.133}, {40.948,37.18}, {40.859,37.237}, {40.779,37.276}, {40.694,37.315}, {40.609,37.377}, {40.55,37.459}, {40.519,37.544}, {40.499,37.609}, {40.439,37.672}, {40.363,37.736}, {40.308,37.805}, {40.25,37.859}, {40.233,37.912}},
    });
group(L"ca-upper-tigris", L"Amida and the western headwaters", 1, 500, L"Reconstructed corridor",
    L"From [[settlement-pleiades-874298:Amida]], the shorter map list leads through [[feature-tp-arsinia:Arsinia]] towards [[feature-tp-colchis:Colchis]]. The Peutinger itinerary also names [[feature-tp-coissa:Coissa]] and [[feature-tp-corvilu:Corvilu]]. Alternative identifications give different approaches to [[hydro-14682:Lake Hazar]]. The date range is a broad Roman comparison.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{40.233,37.912}, {40.141,37.94}, {40.044,37.984}, {39.971,38.048}, {39.894,38.112}, {39.841,38.188}, {39.767,38.267}, {39.7479,38.2687}, {39.7354,38.2812}, {39.7062,38.2896}, {39.6688,38.2896}, {39.6521,38.3021}, {39.6187,38.3021}, {39.5896,38.3271}, {39.5688,38.3312}, {39.5396,38.3687}, {39.5146,38.3687}, {39.4729,38.4021}, {39.4354,38.4062}, {39.3896,38.4396}, {39.3104,38.4396}, {39.2396,38.5021}, {39.2396,38.5146}, {39.229,38.526}},
        {{40.233,37.912}, {40.1354,38.0063}, {40.1229,38.0063}, {40.0938,38.0271}, {40.0729,38.0271}, {40.0396,38.0479}, {39.9312,38.1479}, {39.8937,38.1688}, {39.8687,38.1938}, {39.8396,38.1938}, {39.79767,38.22984}, {39.7229,38.3062}, {39.7229,38.3188}, {39.6771,38.3604}, {39.66408,38.38669}, {39.6646,38.4021}, {39.6146,38.4604}, {39.5771,38.4854}, {39.5479,38.4896}, {39.55071,38.5129}, {39.5312,38.4979}, {39.5104,38.4979}, {39.4813,38.4854}, {39.4521,38.4646}, {39.4104,38.4646}, {39.4021,38.4562}, {39.3646,38.4521}, {39.3521,38.4396}, {39.2646,38.4396}, {39.23827,38.42525}, {39.2229,38.4146}, {39.1896,38.4146}, {39.1646,38.4312}, {39.0938,38.4396}, {39.0729,38.4521}, {39.03744,38.45725}},
    }, {{L"Via Ergani", 1}, {L"Via Gezin", 1}});
addReading(L"road-east-ca-upper-tigris", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"road-east-ca-upper-tigris", L"", L"Pleiades · Colchis (CC BY 3.0)", L"https://pleiades.stoa.org/places/874432");
addReading(L"road-east-ca-upper-tigris", L"", L"GeoNames · Kömürtaş (CC BY 4.0)", L"https://www.geonames.org/306657/");
addReading(L"road-east-ca-upper-tigris", L"", L"GeoNames · Ergani (CC BY 4.0)", L"https://www.geonames.org/315468/");
addReading(L"road-east-ca-upper-tigris", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-ca-upper-tigris", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
group(L"ca-charcha", L"Amida via Charcha to the Arzanene plain", 1, 500, L"Reconstructed corridor",
    L"Several roads served the upper Tigris plain. This branch takes the Erzen identification of Tigranocerta for comparison. Other proposed locations of that city give different approaches.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{40.233,37.912}, {40.325,37.869}, {40.439,37.848}, {40.54,37.826}, {40.65,37.823}, {40.77,37.809}, {40.902,37.839}, {41.006,37.878}, {41.131,37.907}, {41.231,37.932}, {41.313,37.947}, {41.382,37.977}},
    });
group(L"ca-bitlis", L"The Bitlis valley to Dauduana", 1, 500, L"Reconstructed corridor",
    L"The approach from the southern plain reaches Lake Van by the Bitlis corridor. The pass is a natural bottleneck. The stations on the plain depend on the debated site of Tigranocerta.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{41.382,37.977}, {41.49,38.006}, {41.586,38.034}, {41.679,38.076}, {41.766,38.115}, {41.852,38.145}, {41.938,38.172}, {42.018,38.194}, {42.063,38.242}, {42.09,38.288}, {42.117,38.341}, {42.166,38.402}, {42.226,38.455}, {42.298,38.477}},
    });
group(L"ca-van-south", L"Southern shore of Lake Van towards Artemita", 1, 500, L"Reconstructed corridor",
    L"The road list places Artemita beyond Dauduana. The shore is steep and deeply indented. The two approaches leave the course around the central headlands unresolved.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{42.298,38.477}, {42.33,38.427}, {42.395,38.375}, {42.468,38.347}, {42.528,38.329}, {42.604,38.322}},
        {{42.915,38.279}, {43.003,38.271}, {43.083,38.277}, {43.146,38.294}, {43.213,38.335}, {43.27,38.374}, {43.295,38.419}},
    });
group(L"ca-van-east", L"From Artemita past Isumbo towards Bagauna", 1, 500, L"Reconstructed corridor",
    L"The itinerary turns north beside the lake. The line passes the Van plain and the eastern bays. The northern climb uses one possible location for Isumbo. The approach from Lake Van joins the route across the eastern highlands at Bagauna. A gap preserves the uncertain choice of pass between the two basins.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{43.295,38.419}, {43.344,38.453}, {43.365,38.512}, {43.385,38.592}, {43.355,38.661}, {43.348,38.733}, {43.408,38.805}, {43.565,38.865}, {43.648,38.898}, {43.703,38.959}, {43.647,39.023}, {43.581,39.04}, {43.493,39.041}, {43.398,39.024}, {43.298,39.049}, {43.19,39.059}, {43.096,39.082}, {42.994,39.129}, {42.917,39.183}, {42.863,39.233}, {42.903,39.306}, {42.988,39.372}, {43.086,39.438}},
        {{43.27,39.51}, {43.344,39.553}, {43.426,39.587}, {43.52,39.604}},
    });
group(L"ca-ad-tigrim", L"Nisibis to the eastern Tigris crossing", 1, 500, L"Recorded journey",
    L"From Nisibis one itinerary follows the edge of the uplands to Ad flumen Tigrim. The Cizre approach here is distinct from Ad Tygrem at Amida.",
    L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{41.22,37.07}, {41.336,37.095}, {41.452,37.113}, {41.551,37.116}, {41.628,37.132}, {41.755,37.157}, {41.835,37.189}, {41.909,37.225}, {41.982,37.264}, {42.069,37.288}, {42.136,37.302}, {42.191,37.325}},
    });
group(L"ca-mespila", L"From Mespila towards the northern foothills", -401, -401, L"Reconstructed corridor",
    L"The retreat passed the ruins usually identified with Nineveh before approaching the mountains. The stage distances do not establish which tributaries were crossed at which points. The northern gap is deliberate.",
    L"Xenophon, Anabasis 3.4–5 and 4.1–3, trans. H. G. Dakyns", L"https://www.gutenberg.org/files/1170/1170-h/1170-h.htm",
    {
        {{43.16,36.36}, {43.129,36.434}, {43.093,36.509}, {43.059,36.587}, {42.998,36.654}, {42.956,36.728}, {42.912,36.805}, {42.864,36.891}},
        {{42.532,37.106}, {42.462,37.141}, {42.384,37.175}, {42.313,37.227}, {42.246,37.287}, {42.191,37.325}},
    });
group(L"ca-kentrites", L"Gordyene towards the Kentrites", -401, -401, L"Reconstructed corridor",
    L"Xenophon describes a difficult passage across the mountains north of Cizre towards the river often identified with the Bohtan. The central ridges and the exact crossing are left open.",
    L"Encyclopaedia Iranica, Gordyene, on Xenophon 4.1–3", L"https://www.iranicaonline.org/articles/gordyene/",
    {
        {{42.191,37.325}, {42.213,37.377}, {42.238,37.431}, {42.265,37.493}},
        {{42.326,37.745}, {42.283,37.786}, {42.216,37.838}, {42.147,37.853}},
    });
group(L"ca-trapezus", L"Xenophon’s final approach to Trapezus", -400, -400, L"Reconstructed corridor",
    L"The sighting of the sea precedes the descent through the coastal mountains. This guide stops at Trapezus. It does not equate Mount Theches with any one modern summit or with the later Zigana road.",
    L"Xenophon, Anabasis 4.7–8, trans. H. G. Dakyns", L"https://www.gutenberg.org/files/1170/1170-h/1170-h.htm",
    {
        {{39.848,40.757}, {39.832,40.811}, {39.81,40.882}, {39.779,40.936}, {39.723,41.004}},
    });
group(L"ca-naxouana", L"Artaxata via Naxouana to the Julfa reach", -36, -36, L"Reconstructed corridor",
    L"One reconstruction of Antony’s outbound march takes the Araxes valley from Artaxata. Another starts in the Karin district. This line shows the valley option without fixing a muster site.",
    L"Encyclopaedia Iranica, Antony, Mark, reconstruction of the 36 BCE campaign", L"https://www.iranicaonline.org/articles/antony-mark-roman-gencral-ca/",
    {
        {{44.58,39.88}, {44.636,39.848}, {44.705,39.795}, {44.784,39.754}, {44.836,39.678}, {44.905,39.604}, {44.98,39.553}, {45.041,39.478}, {45.101,39.417}, {45.181,39.369}, {45.271,39.296}, {45.367,39.212}, {45.418,39.16}, {45.492,39.092}, {45.561,39.039}, {45.613,38.977}},
    });
group(L"ca-marand", L"Across the Araxes towards Marand and Lake Urmia", -36, -36, L"Reconstructed corridor",
    L"The proposed caravan approach to Atropatene passes Marand and skirts the salt lake. The guide ends at the northern lowlands. Neither the final siege site nor a specific river crossing is asserted.",
    L"Encyclopaedia Iranica, Antony, Mark, reconstruction of the 36 BCE campaign", L"https://www.iranicaonline.org/articles/antony-mark-roman-gencral-ca/",
    {
        {{45.613,38.977}, {45.632,38.949}},
        {{45.661,38.871}, {45.616,38.783}, {45.676,38.692}, {45.73,38.63}, {45.757,38.538}, {45.774,38.429}, {45.76,38.342}, {45.708,38.279}, {45.612,38.237}, {45.512,38.221}, {45.438,38.243}},
    });
group(L"ca-tabriz", L"Marand to the Tabriz basin", 301, 400, L"Reconstructed corridor",
    L"A proposed reading of the Artaxata to Media route uses the Tabriz basin. The shared trunk south of Marand is for comparison. The guide does not put Antony in the later city.",
    L"The Route from Iran to the Caucasus and the Black Sea, CA&C, 2012, no. 4", L"https://ca-c.org.ru/c-g-online/2012/journal_eng/c-g-4/15.shtml",
    {
        {{45.757,38.538}, {45.774,38.429}, {45.76,38.342}, {45.825,38.293}, {45.892,38.25}, {45.981,38.195}, {46.059,38.138}, {46.154,38.107}, {46.224,38.085}, {46.29,38.08}},
    });
group(L"ca-media", L"The Tabriz basin towards Ecbatana", 301, 400, L"Reconstructed corridor",
    L"The road between Artaxata and Ecbatana is attested in broad terms. These approaches test one option via the high valleys east of Lake Urmia. The central mountain link and intermediate stations remain unresolved.",
    L"Encyclopaedia Iranica, Bagayarīč, the northern route to Ecbatana", L"https://www.iranicaonline.org/articles/bagayaic-also-bagaic-or-bagainc-gk/",
    {
        {{46.29,38.08}, {46.393,38.068}, {46.512,38.038}, {46.629,38.011}, {46.736,37.96}, {46.843,37.914}, {46.987,37.879}, {47.066,37.836}, {47.156,37.805}, {47.244,37.749}, {47.362,37.704}, {47.49,37.632}, {47.597,37.554}, {47.707,37.472}, {47.759,37.407}},
        {{48.574,36.485}, {48.593,36.388}, {48.637,36.279}, {48.674,36.165}, {48.717,36.061}, {48.733,35.947}, {48.718,35.821}, {48.698,35.712}, {48.702,35.593}, {48.674,35.484}, {48.646,35.36}, {48.578,35.207}, {48.535,35.084}, {48.487,34.971}, {48.498,34.876}, {48.52,34.8}},
    });
group(L"ca-dvin", L"Artaxata and Dvin towards Mtskheta", 301, 400, L"Reconstructed corridor",
    L"Exchange linked the Araxes and Kura basins. This guide uses the Dvin district and a northern approach through the Debed drainage. The intervening pass and sequence of halts remain uncertain.",
    L"Iberia and Rome, Kartli in Hellenistic and Roman Times, pp. 24–25", L"https://iverieli.nplg.gov.ge/bitstream/1234/31283/1/Iberia_And_Rome.pdf#page=35",
    {
        {{44.58,39.88}, {44.589,39.944}, {44.581,40.012}, {44.549,40.083}, {44.538,40.141}, {44.502,40.222}, {44.437,40.316}, {44.39,40.412}, {44.362,40.513}},
        {{44.443,40.811}, {44.528,40.824}, {44.603,40.912}, {44.653,40.988}, {44.645,41.084}, {44.745,41.152}, {44.831,41.224}, {44.856,41.303}, {44.8,41.385}, {44.785,41.492}, {44.824,41.583}, {44.818,41.662}, {44.781,41.718}, {44.743,41.777}, {44.675,41.839}},
    });
group(L"ca-sarapana", L"Sarapana via Surami and Urbnisi to Mtskheta", -30, 23, L"Reconstructed corridor",
    L"Strabo describes a narrow passage out of Colchis. Four days of land travel have suggested Urbnisi as a point of arrival on the Kura. The topography admits alternatives. The Kura valley linked the western approaches to a junction near the Aragvi confluence. The trace uses valley terraces. The location of any ferry is unknown.",
    L"Iberia and Rome, Kartli in Hellenistic and Roman Times, pp. 24–25", L"https://iverieli.nplg.gov.ge/bitstream/1234/31283/1/Iberia_And_Rome.pdf#page=35",
    {
        {{43.066,42.101}, {43.119,42.07}, {43.159,42.027}, {43.198,41.991}, {43.251,41.974}, {43.299,41.995}, {43.359,42.014}, {43.415,42.034}, {43.5,42.027}, {43.545,41.997}, {43.594,41.981}, {43.67,42.001}, {43.748,42.014}, {43.812,42.018}, {43.894,42.023}, {43.981,42.013}, {44.058,41.995}, {44.128,41.981}, {44.211,41.954}, {44.289,41.942}, {44.377,41.919}, {44.447,41.906}, {44.506,41.915}, {44.543,41.86}, {44.606,41.847}, {44.675,41.839}},
    });
group(L"ca-phasis", L"Colchian approaches to the Phasis", -65, -65, L"Reconstructed corridor",
    L"Plutarch places Pompey’s meeting with the fleet at the Phasis. The eastern upland and lowland approaches illustrate the setting. The meeting place and the route through wetlands remain open.",
    L"Plutarch, Life of Pompey 34, expedition to the Phasis", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Plutarch/Lives/Pompey%2A.html#34",
    {
        {{43.066,42.101}, {42.987,42.127}, {42.897,42.148}, {42.818,42.163}, {42.742,42.185}, {42.66,42.165}, {42.572,42.153}, {42.491,42.14}, {42.394,42.157}, {42.317,42.148}, {42.215,42.187}, {42.095,42.177}},
        {{41.856,42.17}, {41.784,42.163}, {41.72,42.15}},
    });
group(L"ca-goderdzi", L"From Apsaros towards the Goderdzi Pass", 1, 500, L"Reconstructed corridor",
    L"The Adcharistsqali valley offers an inland route from the Black Sea towards southwestern Iberia. The mountain section shows an approach to the pass. A constructed Roman road has not been demonstrated.",
    L"Barrington Atlas, Map 88 Caucasia, discussion of passes, p. 1257", L"https://assets.press.princeton.edu/B_ATLAS/BATL088_.pdf#page=3",
    {
        {{41.574,41.573}, {41.635,41.549}, {41.706,41.535}, {41.781,41.531}, {41.847,41.57}, {41.921,41.597}, {41.989,41.627}, {42.068,41.638}, {42.131,41.646}, {42.199,41.639}, {42.263,41.637}, {42.322,41.653}, {42.397,41.646}, {42.466,41.635}, {42.519,41.647}},
    });
group(L"ca-darial", L"The Aragvi valley towards the Darial Gates", -30, 23, L"Reconstructed corridor",
    L"Strabo describes the narrow northern approach. The high saddle south of Kazbegi and the Darial gorge to the north pose different obstacles. No individual ancient bridge is located.",
    L"Strabo, Geography 11.3.4–5, approaches to Iberia", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Strabo/11C%2A.html#3.4",
    {
        {{44.675,41.839}, {44.7,41.893}, {44.72,41.971}, {44.731,42.051}, {44.754,42.129}, {44.697,42.171}, {44.628,42.226}, {44.574,42.279}, {44.529,42.333}, {44.514,42.398}, {44.479,42.46}, {44.45,42.506}, {44.478,42.546}, {44.542,42.585}, {44.602,42.612}, {44.643,42.657}, {44.64,42.701}, {44.623,42.745}, {44.632,42.788}, {44.635,42.846}, {44.633,42.905}},
    });
group(L"ca-chabala", L"Mtskheta towards Chabala", -30, 23, L"Reconstructed corridor",
    L"The trade connection between Iberia and Caucasian Albania led towards Chabala. Strabo describes a marsh on the Alazani approach. Its precise crossing and the ancient shoreline of the wetland are unresolved.",
    L"Iberia and Rome, Kartli in Hellenistic and Roman Times, pp. 24–25", L"https://iverieli.nplg.gov.ge/bitstream/1234/31283/1/Iberia_And_Rome.pdf#page=35",
    {
        {{44.675,41.839}, {44.743,41.777}, {44.781,41.718}, {44.882,41.687}, {44.992,41.693}, {45.105,41.713}, {45.209,41.731}, {45.333,41.733}, {45.45,41.718}, {45.539,41.699}, {45.677,41.681}, {45.8,41.637}, {45.931,41.596}, {46.027,41.57}},
        {{46.306,41.552}, {46.422,41.531}, {46.538,41.493}, {46.656,41.432}, {46.778,41.381}, {46.91,41.349}, {47.038,41.27}, {47.178,41.237}, {47.301,41.126}, {47.44,41.055}, {47.57,41.022}, {47.707,41.029}, {47.846,40.981}},
    });
group(L"ca-derbent", L"The Caspian passage at Darband", 450, 484, L"Reconstructed corridor",
    L"The coastal strip narrows between the sea and the eastern Caucasus. Fifth-century events attest passage and fortifications. The later stone walls and the exact ancient shoreline are excluded.",
    L"Encyclopaedia Iranica, Darband, ancient evidence for the coastal passage", L"https://www.iranicaonline.org/articles/darband-i-ancient-city/",
    {
        {{48.796,41.562}, {48.697,41.623}, {48.617,41.672}, {48.541,41.747}, {48.462,41.822}, {48.382,41.89}, {48.333,41.962}, {48.309,42.022}, {48.297,42.058}, {48.235,42.096}, {48.155,42.144}, {48.062,42.204}, {47.961,42.264}, {47.879,42.329}, {47.786,42.396}},
    });
group(L"ca-euphrates-bank", L"The river approach from Samosata to Melitene", 0, 0, L"Reconstructed corridor",
    L"A second approach from [[feature-tp-samosata:Samosata]] to [[settlement-pleiades-629040:Melitene]] followed bends of the [[river-62:Euphrates]]. Three sections in the road archive meet the [[road-east-ca-melitene:Perre route]] near both ends. The long middle section is conjectural. None of the three has a secure date. Parts of this valley are now submerged.",
    L"Itiner-e · A. Pažout, selected station and approach geometry (CC BY 4.0)", L"https://doi.org/10.5281/zenodo.17122148",
    {
        {{38.5133196,37.5184369}, {38.5171054,37.5265666}, {38.5256926,37.5304811}, {38.5385645,37.5401262}, {38.5642202,37.5463682}, {38.5635678,37.5516581}, {38.5740946,37.5602805}, {38.5810771,37.576308}, {38.5882431,37.5810251}, {38.5953752,37.5833724}, {38.5967294,37.5856971}, {38.6114563,37.5921859}, {38.6130926,37.5957181}, {38.6221883,37.602523}, {38.6281355,37.6128149}, {38.6405828,37.6258603}, {38.6568896,37.6301148}, {38.6699689,37.6281286}, {38.6758709,37.6291163}, {38.7002126,37.6287493}, {38.7055956,37.6302389}, {38.7220491,37.6285236}, {38.7322055,37.6290991}, {38.7441902,37.6310288}, {38.747192,37.6341435}, {38.7470756,37.64107}, {38.7508227,37.6446857}, {38.7521375,37.6508652}, {38.7512382,37.652301}, {38.7537836,37.6586751}, {38.7629346,37.6602528}, {38.7697295,37.6654068}, {38.7774079,37.6678471}, {38.7920705,37.6682047}, {38.8045663,37.6715075}, {38.8051343,37.672959}, {38.8026309,37.6777975}, {38.8025888,37.6808478}, {38.8012004,37.6834143}, {38.7984025,37.6848027}, {38.7953884,37.6908562}, {38.7975291,37.699244}, {38.8048802,37.7020309}, {38.8043012,37.7043601}, {38.814345,37.7070259}, {38.8238637,37.7062585}, {38.8368146,37.6981911}, {38.8439595,37.6955518}, {38.8453277,37.6935919}, {38.8527974,37.6912623}, {38.8566987,37.6920388}, {38.8625783,37.6958661}, {38.8765007,37.7095112}, {38.8826946,37.7116005}, {38.8926234,37.7103248}, {38.8978374,37.7140596}, {38.8995199,37.7216032}, {38.8978558,37.7255599}, {38.8948421,37.7284443}, {38.890682,37.7422373}, {38.8897021,37.7500583}, {38.8878716,37.7511861}, {38.884562,37.7599316}, {38.8761309,37.7633521}, {38.8744484,37.7654599}, {38.8763343,37.7687879}, {38.8758875,37.7769528}, {38.8741526,37.7796596}, {38.8709354,37.7805656}, {38.8672745,37.784208}, {38.8650403,37.7914299}, {38.8666023,37.7936664}, {38.8719035,37.7950154}, {38.8704954,37.7971099}, {38.8710042,37.798944}, {38.8750038,37.8005533}, {38.8765994,37.8034363}, {38.8748954,37.8046783}, {38.8775233,37.8050419}, {38.8817014,37.8097003}, {38.887192,37.812706}, {38.893286,37.8131674}, {38.896676,37.8162351}, {38.9043855,37.8193855}, {38.9080964,37.8204912}, {38.9052612,37.8193207}, {38.9122309,37.8195218}, {38.9190261,37.8239785}, {38.91653,37.8307826}, {38.9139231,37.8328534}, {38.9124912,37.8361948}, {38.9091543,37.8376384}, {38.9075511,37.8424536}, {38.9030072,37.8481638}, {38.9048707,37.852844}, {38.9132249,37.8624644}, {38.9174138,37.8707831}, {38.9176623,37.8736112}, {38.9149999,37.8783563}, {38.9119632,37.8816282}, {38.9098554,37.881924}, {38.909615,37.8859916}, {38.9116489,37.8897635}, {38.9108908,37.8925923}, {38.9093192,37.8924074}, {38.9093377,37.8937941}, {38.9075133,37.8948375}, {38.9122484,37.8957842}, {38.911119,37.8972285}, {38.9144882,37.898662}, {38.9124665,37.900791}, {38.9143292,37.9083254}, {38.913072,37.910817}, {38.9194132,37.9144386}, {38.9176498,37.9182555}, {38.9216694,37.9189451}, {38.9241265,37.9207002}, {38.9238749,37.9221569}, {38.9257528,37.9221335}, {38.9242903,37.9241554}, {38.9261184,37.9236618}, {38.9250947,37.9252158}, {38.9260819,37.9246216}, {38.9255791,37.9256819}, {38.9271879,37.9257094}, {38.9245554,37.9285796}, {38.9239334,37.9318915}, {38.9439474,37.9384527}, {38.960567,37.9391079}, {38.9737232,37.9438713}, {38.9824341,37.9444095}, {39.0032142,37.9486417}, {39.0054934,37.9516084}, {39.0090684,37.9531684}, {39.0113597,37.9580435}, {39.0105869,37.9612196}, {39.015137,37.9644949}, {39.0163254,37.9685467}, {39.0195037,37.9721168}, {39.0272883,37.9735463}, {39.0257999,37.9761645}, {39.0278418,37.9791337}, {39.0355992,37.9829054}, {39.0425769,37.9919317}, {39.0704829,38.0001795}, {39.0757213,38.0037182}, {39.075602,38.0061416}, {39.0793681,38.006947}, {39.0824375,38.0135647}, {39.0900992,38.0149893}, {39.0954631,38.0131224}, {39.1054663,38.01772}, {39.1129757,38.0188903}, {39.1213907,38.0231535}, {39.1357229,38.0256423}, {39.1397531,38.0278804}, {39.1408259,38.0315267}, {39.1439327,38.0332542}, {39.1551481,38.0342016}, {39.1573772,38.0358735}, {39.1646497,38.0365979}, {39.1669207,38.0387156}, {39.166238,38.0421708}, {39.1681049,38.0453194}, {39.1724099,38.0475903}, {39.1846924,38.0473986}, {39.1938653,38.0498055}, {39.1980918,38.0587454}, {39.1964084,38.0595215}, {39.1954396,38.0629574}, {39.1977587,38.0657103}, {39.2133336,38.0693975}, {39.2139457,38.0716584}, {39.2217376,38.0762931}, {39.2234951,38.0836406}, {39.2322119,38.1025331}, {39.2323615,38.1035432}, {39.2294233,38.1049409}, {39.2291599,38.1081732}, {39.2251868,38.1094743}, {39.2316687,38.1123014}, {39.2282745,38.1149294}, {39.2246658,38.1142399}, {39.2264049,38.115987}, {39.2247646,38.1170359}, {39.2290382,38.1178727}, {39.2254617,38.118294}, {39.2246684,38.1197323}, {39.2274057,38.1219117}, {39.2251653,38.1241608}, {39.2305265,38.1252504}, {39.2320782,38.1284323}, {39.240351,38.1337324}, {39.2391687,38.1393491}, {39.2425194,38.1414195}, {39.2441539,38.1442527}, {39.2430779,38.1478213}, {39.2404626,38.1506136}, {39.2397816,38.1556942}, {39.2427918,38.1596307}, {39.2426692,38.1647794}, {39.2412254,38.164003}, {39.2407078,38.165869}, {39.2389099,38.1635535}, {39.2375614,38.1665773}, {39.2364445,38.1655149}, {39.2316363,38.1696556}, {39.2255069,38.1706772}, {39.2219246,38.1726931}, {39.2083309,38.1730881}, {39.1996544,38.1694513}, {39.1955545,38.1657601}, {39.1891102,38.1626567}, {39.1683977,38.1597799}, {39.1648149,38.1605384}, {39.1577157,38.1587862}, {39.1538065,38.1594672}, {39.1479032,38.1581324}, {39.1398895,38.1601346}, {39.1373566,38.1577188}, {39.1329442,38.15876}, {39.1302941,38.1576529}, {39.1287598,38.1541572}, {39.1263015,38.1529019}, {39.1263364,38.1492406}, {39.1215616,38.1490625}, {39.1213087,38.1478673}, {39.1191711,38.1482121}, {39.1154245,38.1463503}, {39.1141833,38.1467334}, {39.114574,38.1487331}, {39.1105549,38.1485002}, {39.1109259,38.1511678}, {39.1031172,38.1540122}, {39.1085812,38.1592526}, {39.1129979,38.1611021}, {39.1164026,38.1650716}, {39.1196887,38.1665026}, {39.11877,38.1677835}, {39.1197947,38.1697533}, {39.1179926,38.1704953}, {39.1157401,38.1692675}, {39.1102952,38.1692791}, {39.107559,38.1709978}, {39.1018378,38.1675379}, {39.0957303,38.1681783}, {39.089015,38.1734608}, {39.0908241,38.1750818}, {39.0929371,38.1815655}, {39.0904292,38.1895748}, {39.0933916,38.1926446}, {39.0871616,38.1948211}, {39.0831773,38.1924287}, {39.077988,38.1933722}, {39.073599,38.1978455}, {39.0799424,38.2019565}, {39.079538,38.2034981}, {39.0748512,38.2053457}, {39.0823375,38.2115363}, {39.0942383,38.2139977}, {39.0986734,38.2121245}, {39.097896,38.2131981}, {39.0989621,38.2157895}, {39.1050164,38.2165854}, {39.1041834,38.2212246}, {39.1065897,38.2244638}, {39.1089845,38.2249382}, {39.107153,38.2267624}, {39.1015493,38.2280459}, {39.1016892,38.2322106}, {39.1118013,38.2331246}, {39.118457,38.2289684}, {39.1185141,38.2303681}, {39.121342,38.2311679}, {39.1214134,38.2328104}, {39.1225275,38.2308966}, {39.1223561,38.2348814}, {39.1277977,38.2357526}, {39.1273978,38.2396518}, {39.1253224,38.2436875}, {39.1234701,38.2445355}, {39.1256125,38.2470573}, {39.1289261,38.2465502}, {39.1266694,38.2526774}, {39.1331251,38.2527489}, {39.129683,38.2542771}, {39.1340249,38.2549912}, {39.1316112,38.2556197}, {39.1323682,38.2566766}, {39.1308114,38.2573764}, {39.1330252,38.2590617}, {39.1312541,38.2597616}, {39.1398379,38.2627181}, {39.1429087,38.2699165}, {39.1391381,38.2743584}, {39.1365529,38.2749582}, {39.1394951,38.2758437}, {39.1375276,38.2764613}, {39.1386336,38.2767721}, {39.1374727,38.2772017}, {39.138076,38.2781067}, {39.1370431,38.2777502}, {39.1389901,38.2810592}, {39.1369791,38.2796332}, {39.1358,38.2806295}, {39.1373539,38.281178}, {39.135736,38.2819824}, {39.1366683,38.2821286}, {39.1325733,38.2855016}, {39.1347488,38.2850628}, {39.1351053,38.2865894}, {39.1334416,38.2863426}, {39.1333594,38.2888471}, {39.1298127,38.2922018}, {39.1295751,38.2964249}, {39.1235056,38.3008491}, {39.1251418,38.3025401}, {39.1248584,38.3088199}, {39.1222698,38.3102195}, {39.1215522,38.3085867}, {39.1156968,38.3072866}, {39.1120426,38.3091113}, {39.1041671,38.3091097}, {39.1014066,38.3128754}, {39.0981009,38.3134718}, {39.0997538,38.3147328}, {39.0978283,38.3198617}, {39.0961243,38.321702}, {39.0932957,38.3220428}, {39.092989,38.3241558}, {39.0853552,38.3218983}, {39.0814947,38.3224654}, {39.0785938,38.3189102}, {39.0757584,38.320557}, {39.0695532,38.317318}, {39.066805,38.3177325}, {39.0653982,38.3161948}, {39.0617994,38.3163147}, {39.06024,38.3148534}, {39.0565203,38.3159439}, {39.0469148,38.3140456}, {39.0455654,38.3125705}, {39.0399622,38.3133023}, {39.0375036,38.3110039}, {39.0310893,38.3134313}, {39.0312289,38.3113654}, {39.0287107,38.3124397}, {39.0223856,38.3104743}, {39.0158104,38.3132616}, {39.0070375,38.3092593}, {39.0031602,38.3065434}, {39.0019095,38.3041671}, {38.9978949,38.3031296}, {38.995131,38.3007008}, {38.987984,38.2991932}, {38.9867556,38.3001983}, {38.9834613,38.2998912}, {38.9763233,38.2960374}, {38.9765734,38.2947688}, {38.9736432,38.2930714}, {38.9736432,38.2914097}, {38.9664247,38.2827797}, {38.9546679,38.2846201}, {38.9486466,38.2880327}, {38.9464113,38.2910846}, {38.9436009,38.2912719}, {38.9446689,38.2923773}, {38.9426829,38.2939323}, {38.9396665,38.2948504}, {38.938074,38.2968363}, {38.9369686,38.295937}, {38.934252,38.2983539}, {38.929081,38.2958246}, {38.9238538,38.2966115}, {38.9209311,38.2945506}, {38.9161114,38.2935986}, {38.9147356,38.2881244}, {38.9026746,38.2850213}, {38.8960692,38.2893047}, {38.8919662,38.2898668}, {38.8889498,38.2947005}, {38.8764533,38.2980729}, {38.8684907,38.3036935}, {38.8674978,38.3079089}, {38.8708889,38.3112438}, {38.873287,38.312012}, {38.8762097,38.3110565}, {38.877821,38.3134172}, {38.8804556,38.3124804}, {38.8828854,38.313505}, {38.8826805,38.3151736}, {38.8843784,38.3159933}, {38.8854322,38.314793}, {38.8897648,38.3158469}, {38.8907601,38.3185108}, {38.8900575,38.3208235}, {38.8914041,38.3206478}, {38.8928678,38.3228141}, {38.891492,38.3236631}, {38.8926044,38.3243656}, {38.8919018,38.3258879}, {38.8953269,38.3272638}, {38.8952098,38.3292544}, {38.8968198,38.3310987}, {38.8930142,38.3344945}, {38.8915798,38.3348165}, {38.8907016,38.3334699}, {38.8832952,38.3363973}, {38.8834709,38.3385636}, {38.8774463,38.342738}, {38.8773338,38.3449488}, {38.8790575,38.3455858}, {38.8782706,38.3465226}, {38.8707495,38.3460744}, {38.873951,38.3489042}, {38.8719845,38.3486045}, {38.8737471,38.3495517}, {38.873939,38.3521777}, {38.8677398,38.3498035}, {38.8713126,38.3523954}, {38.8714598,38.3543382}, {38.8654112,38.3516511}, {38.8622495,38.3476606}, {38.8600548,38.3469085}, {38.861697,38.3491493}, {38.8595713,38.3483436}, {38.8580993,38.3516861}, {38.8584351,38.3553552}, {38.8605454,38.3587486}, {38.858543,38.359528}, {38.8568883,38.364624}, {38.8542503,38.3663387}, {38.8693606,38.3686361}, {38.8654159,38.3695742}, {38.8638448,38.3720044}, {38.8653368,38.373745}, {38.865122,38.3773394}, {38.862511,38.3809903}, {38.8615955,38.3854889}, {38.8596061,38.3863818}, {38.8602843,38.3879643}, {38.8590862,38.3917621}, {38.8565769,38.3949835}, {38.8542033,38.3951191}, {38.8514679,38.3974136}, {38.8477457,38.3980967}, {38.844761,38.3954829}, {38.8430126,38.3998805}, {38.8388092,38.4014523}, {38.8346942,38.4009931}, {38.8308625,38.4061961}, {38.8227243,38.4062865}, {38.8195708,38.410819}, {38.8203507,38.4169113}, {38.8218725,38.4194048}, {38.8202304,38.4204392}, {38.8191186,38.4255356}, {38.8207915,38.4265189}, {38.8187795,38.4278527}, {38.816632,38.4269597}, {38.8149139,38.424134}, {38.8126646,38.4244844}, {38.8113616,38.4228771}, {38.8063774,38.424852}, {38.8054008,38.4258213}, {38.8063702,38.4270728}, {38.8052344,38.4273549}, {38.798449,38.4236439}, {38.775416,38.4196521}, {38.768086,38.416677}, {38.75528,38.416677}, {38.7482087,38.4183155}, {38.7319965,38.4120203}, {38.7196217,38.4110286}, {38.7110413,38.4059164}, {38.695209,38.4028174}, {38.6807916,38.397495}, {38.6686687,38.3959995}, {38.6611352,38.3967446}, {38.6385346,38.3938471}, {38.6252889,38.3974068}, {38.6099735,38.3972965}, {38.6026464,38.3986619}, {38.5886045,38.4051788}, {38.5717043,38.4056556}, {38.5617082,38.4109186}, {38.550882,38.4135854}, {38.5357995,38.4161993}, {38.5267748,38.4163405}, {38.5091138,38.4203143}, {38.4868256,38.423087}, {38.4658796,38.4220627}, {38.4510621,38.4179477}, {38.4257715,38.4134265}, {38.4083048,38.4126317}, {38.4027239,38.4110422}, {38.3884715,38.4135148}, {38.3746451,38.4192305}},
    });
addReading(L"road-east-ca-euphrates-bank", L"", L"T. A. Sinclair · eastern Euphrates roads and traces near the pass, p. 42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=49");
addReading(L"road-east-ca-euphrates-bank", L"", L"Itiner-e · road sources, dating and precision", L"https://www.nature.com/articles/s41597-025-06140-z");
group(L"ca-tomisa", L"Across the Euphrates east of Melitene", 0, 0, L"Reconstructed corridor",
    L"Two partial approaches face each other across the flooded [[river-62:Euphrates]] valley. One starts near [[settlement-pleiades-629040:Melitene]]. The eastern fragment runs towards [[feature-tp-habib:Habıbuşağı]] from a proposed location of [[feature-tp-colchis:Colchis]]. The exact crossing near [[feature-tp-tomisa:Tomisa]] and its dates remain unresolved.",
    L"T. A. Sinclair · eastern crossings and alternative approaches, pp. 39–42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=46",
    {
        {{38.3645942,38.422023}, {38.3729,38.4312}, {38.4146,38.4312}, {38.4229,38.4396}, {38.46659,38.44395}},
        {{39.03744,38.45725}, {38.9937,38.4604}, {38.9813,38.4729}, {38.9104,38.4729}, {38.8896,38.4604}, {38.8521,38.4604}, {38.8312,38.4396}},
    });
addReading(L"road-east-ca-tomisa", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"road-east-ca-tomisa", L"", L"Barrington Atlas · Map 64, Eski Malatya, crossings and roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL064_.pdf#page=5");
addReading(L"road-east-ca-tomisa", L"", L"Pleiades · Habıbuşağı, site inundated by a modern reservoir (CC BY 3.0)", L"https://pleiades.stoa.org/places/887556001");
addReading(L"road-east-ca-tomisa", L"", L"GeoNames · Küllük (CC BY 4.0)", L"https://www.geonames.org/7470151/");
addReading(L"road-east-ca-tomisa", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-bagauna", L"From the upper Araxes into the Bagauna uplands", 0, 0, L"Modelled road",
    L"The Satala to Artaxata itinerary passes through Bagauna. East of the confluence, a turn into the hills could link the valley road with the upland approach. The distances between stations allow other readings of this ascent. The crossing point is unknown. Compare [[road-east-ca-bagauna:From the Araxes confluence towards Bagauna]].",
    L"Barrington Atlas, map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{42.135,40.041}, {42.14167,40.03722}, {42.18389,40.03722}, {42.18833,40.03833}, {42.19056,40.03722}, {42.20167,40.025}, {42.21167,40.00611}, {42.22278,39.995}, {42.22833,39.985}, {42.25278,39.97167}, {42.26056,39.97056}, {42.26833,39.96722}, {42.26944,39.96389}, {42.27389,39.96611}, {42.27722,39.965}, {42.27944,39.95944}, {42.28167,39.95833}, {42.28389,39.955}, {42.29722,39.94722}, {42.30167,39.945}, {42.30833,39.945}, {42.31278,39.94278}, {42.31833,39.93833}, {42.32056,39.93389}, {42.32833,39.92944}, {42.33278,39.92944}, {42.33833,39.92722}, {42.34167,39.925}, {42.34056,39.92389}, {42.34167,39.92278}, {42.34389,39.92389}, {42.345,39.92389}, {42.34389,39.92278}, {42.34611,39.92278}, {42.35056,39.92389}, {42.35278,39.91944}, {42.357,39.919}},
    });
addReading(L"road-east-geo-span-four-bagauna", L"", L"Roads of Armenia, Artaxata–Satala, pp. 67–84, route alternatives in the Peutinger Table", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=67");
addReading(L"road-east-geo-span-four-bagauna", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-bagauna", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-van-south", L"Inland detour along southern Lake Van", 0, 0, L"Modelled road",
    L"Between Dauduana and Artemita, spurs projecting into Lake Van interrupt the southern shore. The model compares a way through the hills behind the headlands. The order of the stations cannot establish which ridges travellers crossed. Compare [[road-east-ca-van-south:Southern shore of Lake Van towards Artemita]].",
    L"Barrington Atlas, map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{42.604,38.322}, {42.61167,38.31722}, {42.61056,38.31833}, {42.61278,38.31722}, {42.61167,38.31833}, {42.62056,38.315}, {42.62278,38.31944}, {42.615,38.32611}, {42.61056,38.33278}, {42.61389,38.33833}, {42.61944,38.34278}, {42.62167,38.34611}, {42.62611,38.34722}, {42.63389,38.35833}, {42.63833,38.35611}, {42.64389,38.35611}, {42.64833,38.35833}, {42.65278,38.35833}, {42.65722,38.36056}, {42.66278,38.36167}, {42.665,38.36056}, {42.66944,38.36056}, {42.67944,38.355}, {42.68722,38.35278}, {42.69167,38.35389}, {42.70944,38.35389}, {42.71278,38.35611}, {42.72056,38.36722}, {42.72833,38.37167}, {42.74278,38.37167}, {42.75944,38.36389}, {42.765,38.36389}, {42.76722,38.36278}, {42.77167,38.365}, {42.77611,38.36833}, {42.77611,38.36944}, {42.77722,38.36722}, {42.77944,38.37167}, {42.78278,38.37167}, {42.78833,38.37611}, {42.78944,38.375}, {42.79167,38.38056}, {42.79278,38.37944}, {42.79167,38.37722}, {42.795,38.37944}, {42.79389,38.37611}, {42.795,38.375}, {42.79611,38.37722}, {42.79944,38.37278}, {42.80611,38.36944}, {42.80833,38.36833}, {42.81389,38.36833}, {42.81833,38.36611}, {42.82167,38.36278}, {42.82389,38.35833}, {42.82833,38.355}, {42.84389,38.34833}, {42.84944,38.34278}, {42.86056,38.33722}, {42.87278,38.33389}, {42.89722,38.33389}, {42.90389,38.33056}, {42.90833,38.32389}, {42.90944,38.31722}, {42.91944,38.31056}, {42.92167,38.30389}, {42.91944,38.30056}, {42.92056,38.29833}, {42.925,38.29611}, {42.92833,38.28722}, {42.92611,38.28389}, {42.92167,38.28278}, {42.915,38.279}},
    });
addReading(L"road-east-geo-four-van-south", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-van-south", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-van-east", L"Over the divide north of Lake Van", 0, 0, L"Modelled road",
    L"North of Lake Van the route towards Bagauna crosses high ground between two basins. The sketch depends on one proposed location of Isumbo. A different identification could shift both the climb and the descent. Compare [[road-east-ca-van-east:From Artemita past Isumbo towards Bagauna]].",
    L"Barrington Atlas, map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15",
    {
        {{43.086,39.438}, {43.08944,39.43611}, {43.09278,39.43167}, {43.10167,39.42944}, {43.10167,39.43056}, {43.10278,39.42833}, {43.11389,39.42167}, {43.115,39.42389}, {43.11722,39.425}, {43.12722,39.42056}, {43.13056,39.41722}, {43.13722,39.42278}, {43.14167,39.42167}, {43.14389,39.42278}, {43.145,39.42611}, {43.15278,39.43167}, {43.16167,39.44944}, {43.16722,39.44833}, {43.16944,39.445}, {43.17833,39.44056}, {43.18056,39.43722}, {43.185,39.43833}, {43.18722,39.43722}, {43.18944,39.43833}, {43.18833,39.44167}, {43.18944,39.44389}, {43.18944,39.44278}, {43.19056,39.445}, {43.19278,39.44611}, {43.19722,39.44278}, {43.19944,39.44389}, {43.20278,39.44278}, {43.20167,39.445}, {43.20611,39.44722}, {43.205,39.45167}, {43.20722,39.45278}, {43.21278,39.44833}, {43.21389,39.44611}, {43.21722,39.44944}, {43.225,39.43944}, {43.22833,39.43944}, {43.235,39.44278}, {43.23944,39.455}, {43.23278,39.46278}, {43.24278,39.47833}, {43.245,39.485}, {43.24278,39.48944}, {43.24389,39.49167}, {43.24833,39.49389}, {43.25056,39.49722}, {43.25944,39.50167}, {43.26611,39.51056}, {43.26833,39.51167}, {43.27,39.51}},
    });
addReading(L"road-east-geo-four-van-east", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-van-east", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-dvin", L"High ground on the way to the Debed valley", 0, 0, L"Modelled road",
    L"On the northern approach from the Araxes plain the sketch tests a passage towards the Debed drainage. Snow could close passes between Armenia and Iberia in winter. The ancient itinerary cannot be assigned to this particular saddle. Compare [[road-east-ca-dvin:Artaxata and Dvin towards Mtskheta]].",
    L"D. Braund, Barrington Atlas, map 88 Caucasia, passes and limits of the evidence, p. 1257", L"https://assets.press.princeton.edu/B_ATLAS/BATL088_.pdf#page=3",
    {
        {{44.362,40.513}, {44.35889,40.51889}, {44.36778,40.53667}, {44.36556,40.54778}, {44.35889,40.55667}, {44.34778,40.58111}, {44.34111,40.58778}, {44.33889,40.59667}, {44.31,40.65222}, {44.28111,40.69667}, {44.28111,40.70556}, {44.28556,40.71444}, {44.28111,40.72556}, {44.28333,40.73444}, {44.27889,40.73667}, {44.27667,40.74333}, {44.27,40.74778}, {44.27222,40.75222}, {44.28556,40.76111}, {44.29444,40.76333}, {44.29667,40.75889}, {44.30111,40.75667}, {44.29889,40.75889}, {44.30778,40.76333}, {44.30556,40.76778}, {44.31,40.76556}, {44.31444,40.77667}, {44.32333,40.78333}, {44.33444,40.78556}, {44.34111,40.79}, {44.34556,40.78778}, {44.36333,40.79667}, {44.36778,40.80111}, {44.37444,40.79667}, {44.37889,40.79889}, {44.38111,40.80333}, {44.39444,40.80778}, {44.40111,40.81667}, {44.41,40.81667}, {44.41889,40.82111}, {44.42556,40.81889}, {44.43222,40.82111}, {44.44111,40.81667}, {44.443,40.811}},
    });
addReading(L"road-east-geo-four-dvin", L"", L"Iberia and Rome, Kartli in Hellenistic and Roman Times, pp. 24–25", L"https://iverieli.nplg.gov.ge/bitstream/1234/31283/1/Iberia_And_Rome.pdf#page=35");
addReading(L"road-east-geo-four-dvin", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-dvin", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-phasis", L"Wetlands on the lower Phasis", 0, 0, L"Modelled road",
    L"Plutarch places the meeting of Pompey and the fleet on the Phasis. The model tests access across the lowlands between two approaches. Shifting channels and marshes obscure the ancient route and the place of the meeting. Compare [[road-east-ca-phasis:Colchian approaches to the Phasis]].",
    L"Plutarch, Pompey 34.5, meeting at the Phasis", L"https://scriptura.si/works/plutarch-pompey/3/",
    {
        {{42.095,42.177}, {42.09722,42.17389}, {42.08722,42.16833}, {42.06944,42.16833}, {42.05944,42.17278}, {41.875,42.17167}, {41.87278,42.17056}, {41.856,42.17}},
    });
addReading(L"road-east-geo-span-four-phasis", L"", L"Plutarch, Life of Pompey 34, expedition to the Phasis", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Plutarch/Lives/Pompey%2A.html#34");
addReading(L"road-east-geo-span-four-phasis", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-phasis", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-alazani", L"The marsh passage towards Chabala", 0, 0, L"Modelled road",
    L"Strabo describes a rocky passage and a marsh formed by the Alazani between Caucasian Albania and Iberia. One possible approach towards Chabala crosses this low ground. The extent of the marsh and the place of any crossing remain uncertain. Compare [[road-east-ca-chabala:Mtskheta towards Chabala]].",
    L"Strabo, Geography 11.3.5, trans. H. L. Jones", L"https://beta.perseus.tufts.edu/urn%3Acts%3AgreekLit%3Atlg0099.tlg001.perseus-eng3/section%3A11.3.5/",
    {
        {{46.027,41.57}, {46.06167,41.56944}, {46.06389,41.56833}, {46.07278,41.56833}, {46.08389,41.56389}, {46.08833,41.56389}, {46.09056,41.56278}, {46.13056,41.56278}, {46.13278,41.56167}, {46.145,41.56056}, {46.15167,41.55722}, {46.275,41.55611}, {46.27944,41.55389}, {46.28722,41.55389}, {46.295,41.55167}, {46.29944,41.55167}, {46.305,41.54944}, {46.306,41.552}},
    });
addReading(L"road-east-geo-span-four-alazani", L"", L"Iberia and Rome, Kartli in Hellenistic and Roman Times, pp. 24–25", L"https://iverieli.nplg.gov.ge/bitstream/1234/31283/1/Iberia_And_Rome.pdf#page=35");
addReading(L"road-east-geo-span-four-alazani", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-alazani", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-artaz", L"From the Araxes towards the plain of Artaz", 0, 0, L"Modelled road",
    L"The plain of Avarayr lies southeast of Maku. The sketch tests a way from the Araxes lowlands to the valley leading into the plain. The account of the assembly leaves the river crossing and the location of the battle unresolved. Compare [[road-east-cas-artaz:From Artaxata towards the plain of Artaz]].",
    L"Encyclopaedia Iranica, Avarayr, the plain southeast of Maku", L"https://www.iranicaonline.org/articles/avarayr-a-village-in-armenia-in-the-principality-of-artaz-southeast-of-the-iranian-town-of-maku/",
    {
        {{44.861,39.681}, {44.87222,39.65444}, {44.87444,39.64111}, {44.87444,39.63444}, {44.85889,39.60333}, {44.86111,39.59667}, {44.86111,39.49889}, {44.86333,39.49444}, {44.86111,39.49}, {44.83889,39.48111}, {44.82333,39.47222}, {44.81667,39.45}, {44.80333,39.44333}, {44.79889,39.42778}, {44.79,39.41667}, {44.77222,39.39667}, {44.75222,39.38556}, {44.74556,39.37222}, {44.73667,39.36778}, {44.73,39.36778}, {44.70778,39.35444}, {44.70333,39.35444}, {44.66778,39.33667}, {44.65,39.31889}, {44.63,39.30556}, {44.626,39.299}},
    });
addReading(L"road-east-geo-span-four-artaz", L"", L"Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 150–152", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=157");
addReading(L"road-east-geo-span-four-artaz", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-artaz", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-korzut", L"From Körzüt towards the Erciş plain", 0, 0, L"Modelled road",
    L"The northern route reached Körzüt and continued west towards the Erciş plain. The sketch compares a turn near the head of the bay with the later route through the eastern Lake Van basin. The two itineraries may have used different tracks. Compare [[road-east-cas-korzut:From Tushpa through Kalecik to Körzüt]] and [[road-east-ca-van-east:From Artemita past Isumbo towards Bagauna]].",
    L"Gökce, Kuvanç and Genç, Lake Van Basin Urartian Period Road Routes Survey, pp. 141–147", L"https://dergipark.org.tr/en/download/article-file/1892450#page=5",
    {
        {{43.745,38.913}, {43.74583,38.91306}, {43.74528,38.91417}, {43.74417,38.91361}, {43.74472,38.91528}, {43.7425,38.91972}, {43.71972,38.9425}, {43.71083,38.95028}, {43.703,38.959}},
    });
addReading(L"road-east-geo-four-korzut", L"", L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, northern routes and conclusions, pp. 142–147", L"https://dergipark.org.tr/en/download/article-file/1892450");
addReading(L"road-east-geo-four-korzut", L"", L"Barrington Atlas, Map 89 Armenia, road directory, p. 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=15");
addReading(L"road-east-geo-four-korzut", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-korzut", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-iori", L"From the Iori approach towards the Kura", 0, 0, L"Modelled road",
    L"The dry country of Cambysene lay along a route between Iberia and Caucasian Albania. The Iori flows towards the Kura. The line tests a short approach to the river plain, without identifying a ford at Khalkhal or joining the two historical accounts into a single journey. Compare [[road-east-cas-cambysene:The dry approach through Cambysene]] and [[road-east-cas-kura:The Kura approach opposite Khalkhal]].",
    L"M. L. Chaumont, Encyclopaedia Iranica, Cambysene, on Strabo 11.3.5 and 11.4.5", L"https://www.iranicaonline.org/articles/cambysene/",
    {
        {{46.54,41.137}, {46.53694,41.13639}, {46.53139,41.13361}, {46.52917,41.13306}, {46.52806,41.12694}, {46.52583,41.12583}, {46.52417,41.1225}, {46.52472,41.12139}, {46.52306,41.11917}, {46.52139,41.11528}, {46.51694,41.11417}, {46.5175,41.11306}, {46.51583,41.10917}, {46.51639,41.10806}, {46.51861,41.10639}, {46.52194,41.10083}, {46.5225,41.10083}, {46.52139,41.10028}, {46.52306,41.10028}, {46.52139,41.09917}, {46.52139,41.09861}, {46.52417,41.09639}, {46.52694,41.09139}, {46.52861,41.08694}, {46.52861,41.08361}, {46.534,41.072}},
    });
addReading(L"road-east-geo-span-four-iori", L"", L"Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 127–131", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=133");
addReading(L"road-east-geo-span-four-iori", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-iori", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-zekari", L"Between Goderdzi and the Colchian interior via Zekari", 0, 0, L"Modelled road",
    L"Goderdzi offered access to southwestern Iberia from the Black Sea. Farther east, Zekari led towards the interior of Colchis. The sketch tests a link between these approaches using the mapped pass. The ancient descriptions give no continuous road or itinerary between them. Compare [[road-east-ca-goderdzi:From Apsaros towards the Goderdzi Pass]] and [[road-east-ca-phasis:Colchian approaches to the Phasis]].",
    L"David Braund, Zekari, Pleiades 864480 (CC BY 3.0)", L"https://pleiades.stoa.org/places/864480",
    {
        {{42.519,41.647}, {42.51667,41.65222}, {42.50778,41.65889}, {42.50333,41.66778}, {42.50333,41.67222}, {42.51,41.68333}, {42.50778,41.69889}, {42.51222,41.70111}, {42.51667,41.71222}, {42.53444,41.71667}, {42.53222,41.72333}, {42.53444,41.72556}, {42.54556,41.72778}, {42.55,41.73}, {42.55,41.73222}, {42.55444,41.73222}, {42.55444,41.73444}, {42.56556,41.73889}, {42.56333,41.74333}, {42.56778,41.74111}, {42.56556,41.74333}, {42.57222,41.74556}, {42.57667,41.74333}, {42.60778,41.75889}, {42.61889,41.76778}, {42.64556,41.77889}, {42.66111,41.79}, {42.66556,41.79667}, {42.66556,41.79444}, {42.67444,41.79889}, {42.67667,41.80333}, {42.68111,41.80111}, {42.69,41.80111}, {42.69,41.80333}, {42.69222,41.80333}, {42.69889,41.79889}, {42.71667,41.80556}, {42.71889,41.81}, {42.72778,41.81667}, {42.74778,41.80556}, {42.75222,41.80778}, {42.75889,41.81667}, {42.76333,41.81889}, {42.76556,41.81667}, {42.78333,41.82556}, {42.80111,41.83889}, {42.81444,41.83667}, {42.81889,41.83889}, {42.81889,41.84111}, {42.85,41.82556}, {42.8618381,41.8276309}, {42.86333,41.83}, {42.85889,41.83444}, {42.85,41.83667}, {42.84778,41.84111}, {42.85,41.83889}, {42.86778,41.84778}, {42.86111,41.85667}, {42.86556,41.86333}, {42.87,41.85667}, {42.87222,41.85667}, {42.87,41.85889}, {42.87889,41.85444}, {42.87444,41.86111}, {42.87889,41.85889}, {42.87667,41.86333}, {42.88556,41.86778}, {42.88556,41.87}, {42.88111,41.86778}, {42.87889,41.87222}, {42.88556,41.88778}, {42.88556,41.89}, {42.88333,41.88778}, {42.88111,41.90778}, {42.88556,41.91667}, {42.89889,41.92778}, {42.90556,41.93889}, {42.91,41.94111}, {42.91667,41.95444}, {42.91667,41.96333}, {42.92111,41.97444}, {42.91667,41.98111}, {42.90778,41.98556}, {42.87889,41.99222}, {42.83667,42.01444}, {42.82778,42.03}, {42.82556,42.05444}, {42.83667,42.07444}, {42.83889,42.09444}, {42.84778,42.10778}, {42.88333,42.13444}, {42.897,42.148}},
    });
addReading(L"road-east-geo-four-zekari", L"", L"Barrington Atlas, Map 88 Caucasia, discussion of passes, p. 1257", L"https://assets.press.princeton.edu/B_ATLAS/BATL088_.pdf#page=3");
addReading(L"road-east-geo-four-zekari", L"", L"Plutarch, Life of Pompey 34, expedition to the Phasis", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Plutarch/Lives/Pompey%2A.html#34");
addReading(L"road-east-geo-four-zekari", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-zekari", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
}();

[&]() {
easternSection(L"-levant", L"Anatolia to Egypt and Mesopotamia",
    L"Follow the march of Alexander through passes, along the Levantine coast and back towards the Tigris. Separate lines show alternatives where the ancient itinerary does not fix the road.",
    L"Example · Arrian, Anabasis of Alexander 1.11–12, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_36");
group(L"lv-troad", L"From Ilium to the army at Arisbe", -334, -334, L"Recorded journey",
    L"After visiting Ilium, Alexander rejoined the army at Arisbe. The next step to Percote lay on the Asian side of the Hellespont. The two separate sea crossings are omitted.",
    L"Arrian, Anabasis of Alexander 1.11–12, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_36",
    {
        {{26.239,39.958}, {26.286,39.974}, {26.324,40.002}, {26.36,40.034}, {26.408,40.062}, {26.45,40.096}, {26.474,40.128}, {26.495,40.159}, {26.536,40.194}, {26.561,40.227}, {26.589,40.274}},
    });
group(L"lv-granicus", L"Percote to the Granicus valley", -334, -334, L"Recorded journey",
    L"The army passed Lampsacus and reached Hermotus before approaching the Granicus. Lampsacus serves as a landmark. The end of the line marks a possible battlefield area, with the actual river crossing unresolved.",
    L"Arrian, Anabasis of Alexander 1.12–13, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_38",
    {
        {{26.589,40.274}, {26.605,40.274}, {26.63,40.292}, {26.684,40.311}, {26.75,40.32}, {26.811,40.329}, {26.878,40.326}, {26.949,40.316}, {27.005,40.322}, {27.057,40.326}, {27.108,40.315}, {27.17,40.304}, {27.237,40.293}},
    });
group(L"lv-dascylium", L"Parmenion’s detachment to Dascylium", -334, -334, L"Reconstructed corridor",
    L"After the Granicus, Parmenion received the order to occupy Dascylium. The approach across the lowlands ends near the lake. Alexander himself headed towards Sardis.",
    L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.237,40.293}, {27.304,40.269}, {27.396,40.239}, {27.48,40.222}, {27.574,40.206}, {27.639,40.174}, {27.74,40.164}, {27.838,40.148}, {27.912,40.132}, {27.991,40.124}, {28.051,40.132}},
    });
group(L"lv-hermus", L"From the Granicus sector towards Sardis", -334, -334, L"Reconstructed corridor",
    L"Arrian describes a march from the [[feature-tp-granicus:Granicus]] and a camp by the [[feature-lydian-hermus:Hermus]] near [[feature-journey-550867:Sardis]]. The southern sketch goes west of [[hydro-14677:Lake Marmara]]. The account leaves the intervening hill crossing and the exact route past the lake unknown.",
    L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.237,40.293}, {27.242,40.228}, {27.273,40.154}, {27.33,40.09}, {27.423,40.043}, {27.506,39.988}, {27.577,39.912}, {27.648,39.825}, {27.746,39.739}, {27.856,39.654}},
        {{27.847,39.122}, {27.8562,39.1063}, {27.8562,38.8896}, {27.8687,38.8771}, {27.8687,38.7479}, {27.9104,38.6938}, {27.9187,38.6729}, {27.9187,38.6354}, {28.0354,38.5187}, {28.04,38.488}},
    });
addReading(L"road-east-lv-hermus", L"", L"Barrington Atlas · Map 56, Gygaia and Hermos", L"https://assets.press.princeton.edu/B_ATLAS/BATL056_.pdf#page=6");
addReading(L"road-east-lv-hermus", L"", L"General setting and regulation of Lake Marmara · study area, §2.1", L"https://www.mdpi.com/3042-5743/44/1/22");
addReading(L"road-east-lv-hermus", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-lv-hermus", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
group(L"lv-ephesus", L"From Sardis across the valleys to Ephesus", -334, -334, L"Recorded journey",
    L"Arrian counts four days to Ephesus. A possible western approach follows the Hermus plain before turning south into the Cayster valley. The daily camps and the saddle used are unknown.",
    L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{28.04,38.488}, {27.955,38.499}, {27.876,38.502}, {27.776,38.502}, {27.682,38.478}, {27.61,38.449}, {27.549,38.411}},
        {{27.514,38.361}, {27.48,38.308}, {27.444,38.241}, {27.396,38.19}, {27.353,38.132}, {27.338,38.073}, {27.346,38.014}, {27.342,37.94}},
    });
group(L"lv-miletus", L"Ephesus towards the old Gulf of Miletus", -334, -334, L"Reconstructed corridor",
    L"Alexander left Ephesus for Miletus. The present lower Maeander plain includes former sea. Only the inland approach and the final stretch on the Milesian side are shown. The gulf crossing or detour remains open.",
    L"Arrian, Anabasis of Alexander 1.17–18, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.342,37.94}, {27.372,37.929}, {27.415,37.91}, {27.461,37.885}, {27.506,37.86}, {27.556,37.841}, {27.625,37.843}},
        {{27.373,37.481}, {27.336,37.487}, {27.302,37.502}, {27.279,37.53}},
    });
group(L"lv-carian", L"Miletus towards Halicarnassus", -334, -334, L"Reconstructed corridor",
    L"Arrian refers to towns taken between Miletus and Halicarnassus without naming the whole chain. The guide avoids the ancient Latmian Gulf. A break leaves the Carian peninsula approaches unresolved.",
    L"Arrian, Anabasis of Alexander 1.20, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_58",
    {
        {{27.279,37.53}, {27.302,37.502}, {27.336,37.487}, {27.373,37.481}, {27.426,37.457}, {27.493,37.437}},
        {{27.563,37.422}, {27.62,37.382}, {27.675,37.354}, {27.718,37.316}, {27.761,37.286}},
        {{27.55,37.121}, {27.53,37.098}, {27.504,37.08}, {27.465,37.066}, {27.422,37.04}},
    });
group(L"lv-myndus", L"The night expedition to Myndus", -334, -334, L"Recorded journey",
    L"During the siege of Halicarnassus, Alexander tried to enter Myndus by night. The expedition returned to camp after the attempt failed. The coastal hills leave several possible routes.",
    L"Arrian, Anabasis of Alexander 1.20, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_58",
    {
        {{27.422,37.04}, {27.392,37.049}, {27.356,37.052}, {27.328,37.053}, {27.301,37.051}, {27.266,37.047}, {27.234,37.056}},
    });
group(L"lv-lycia", L"Telmessus and the Xanthus valley", -334, -333, L"Reconstructed corridor",
    L"Arrian names Telmessus, Pinara, Xanthus and Patara among the places that submitted in winter. The branches illustrate their relation to the valley. His list cannot establish a personal visit to every town.",
    L"Arrian, Anabasis of Alexander 1.24, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_66",
    {
        {{29.106,36.621}, {29.134,36.621}, {29.164,36.635}, {29.23,36.654}, {29.293,36.661}, {29.35,36.64}, {29.39,36.604}, {29.395,36.561}, {29.366,36.519}, {29.335,36.49}, {29.335,36.445}, {29.336,36.393}, {29.32,36.357}},
        {{29.335,36.49}, {29.303,36.494}, {29.274,36.493}, {29.252,36.494}},
        {{29.325,36.329}, {29.337,36.303}, {29.328,36.279}, {29.315,36.262}},
    });
group(L"lv-phaselis", L"The shore north of Phaselis towards Perge", -334, -333, L"Recorded journey",
    L"Arrian distinguishes a beach passage used by Alexander from a mountain road prepared for another party. The narrowest shoreline and the inland alternative are left untraced. The far stretch shows the approach to Perge.",
    L"Arrian, Anabasis of Alexander 1.26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{30.553,36.53}, {30.553,36.551}, {30.554,36.586}},
        {{30.687,36.901}, {30.731,36.918}, {30.783,36.945}, {30.853,36.964}},
    });
group(L"lv-side", L"Perge to the coast at Side", -334, -333, L"Recorded journey",
    L"The delegation from Aspendus met Alexander after he left Perge. He pressed on to Side. The route through the coastal plain leaves the Eurymedon crossing open.",
    L"Arrian, Anabasis of Alexander 1.26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{30.853,36.964}, {30.899,36.953}, {30.948,36.945}, {31.005,36.925}, {31.068,36.913}, {31.119,36.891}},
        {{31.191,36.87}, {31.251,36.851}, {31.294,36.841}, {31.336,36.818}, {31.375,36.798}, {31.392,36.768}},
    });
group(L"lv-aspendus", L"Sillyon, Aspendus and the return to Perge", -334, -333, L"Recorded journey",
    L"After leaving Side, Alexander turned from his unsuccessful attack at Sillyon towards Aspendus and then returned to Perge. These inland approaches explain the turn back east. The intervening camps are unknown.",
    L"Arrian, Anabasis of Alexander 1.26–27, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{31.392,36.768}, {31.398,36.815}, {31.365,36.844}, {31.32,36.874}, {31.251,36.905}, {31.207,36.918}},
        {{31.136,36.929}, {31.076,36.96}, {31.029,36.978}, {30.988,36.992}, {31.044,36.991}, {31.099,36.981}, {31.145,36.962}, {31.17,36.94}},
        {{31.136,36.929}, {31.067,36.941}, {31.007,36.953}, {30.937,36.959}, {30.853,36.964}},
    });
group(L"lv-termessus", L"The pass below Termessus", -333, -333, L"Recorded journey",
    L"The army moved inland from Perge. Alexander secured the passage near Termessus but left the city untaken. The guide follows the lower approach to the upland road rather than climbing to the citadel.",
    L"Arrian, Anabasis of Alexander 1.27–28, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_72",
    {
        {{30.853,36.964}, {30.794,36.982}, {30.738,36.99}, {30.681,37.001}, {30.62,37.012}, {30.56,37.014}, {30.51,37.02}, {30.483,37.03}, {30.446,37.047}, {30.408,37.069}, {30.364,37.085}},
    });
group(L"lv-sagalassus", L"Into Pisidia towards Sagalassus", -333, -333, L"Reconstructed corridor",
    L"Arrian next names Sagalassus, where the defenders took a hill before the city. The upland valley approach is indicative. Neither the hill nor the route between high passes has been identified here.",
    L"Arrian, Anabasis of Alexander 1.27–28, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_72",
    {
        {{30.364,37.085}, {30.333,37.119}, {30.309,37.154}, {30.289,37.209}, {30.286,37.254}, {30.3,37.303}, {30.326,37.365}, {30.338,37.423}, {30.332,37.469}},
        {{30.405,37.574}, {30.447,37.594}, {30.489,37.626}, {30.514,37.673}},
    });
group(L"lv-ascania", L"From Sagalassus past Lake Ascania", -333, -333, L"Recorded journey",
    L"The march from [[settlement-pleiades-639087:Sagalassus]] into Phrygia passed a saline lake and reached [[feature-journey-638751:Celaenae]] on the fifth day. The sketch takes one possible approach east of [[hydro-1342:Lake Burdur]], a candidate for Ascania. The ancient shoreline is uncertain.",
    L"Arrian, Anabasis of Alexander 1.28–29, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_74",
    {
        {{30.514,37.673}, {30.482,37.651}, {30.434,37.647}, {30.38,37.65}, {30.3771,37.6896}, {30.3687,37.6979}, {30.3687,37.7563}, {30.3813,37.7687}, {30.3813,37.8146}, {30.3938,37.8271}, {30.3938,37.8438}, {30.3396,37.8896}, {30.3188,37.8896}, {30.1854,38.0229}, {30.1854,38.0521}, {30.172,38.07}},
    });
addReading(L"road-east-lv-ascania", L"", L"Barrington Atlas · Map 65, Ascanius in Pisidia", L"https://assets.press.princeton.edu/B_ATLAS/BATL065_.pdf#page=3");
addReading(L"road-east-lv-ascania", L"", L"Pleiades · Ascanius in Pisidia (CC BY 3.0)", L"https://pleiades.stoa.org/places/638774");
addReading(L"road-east-lv-ascania", L"", L"Sentinel-2 · changing area of Lake Burdur, table 2", L"https://isprs-archives.copernicus.org/articles/L-M-2-2026/65/2026/isprs-archives-L-M-2-2026-65-2026.pdf#page=4");
addReading(L"road-east-lv-ascania", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-lv-ascania", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
group(L"lv-gordion", L"Celaenae and the approach to Gordion", -333, -333, L"Reconstructed corridor",
    L"The march led from Celaenae to Gordion on the Sangarius, where Parmenion joined the army. The plains at either end suggest possible approaches. The intervening upland route is missing from the narrative.",
    L"Arrian, Anabasis of Alexander 1.29, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_76",
    {
        {{30.172,38.07}, {30.203,38.126}, {30.253,38.192}, {30.293,38.26}, {30.29,38.341}, {30.297,38.427}, {30.3,38.519}, {30.365,38.599}, {30.451,38.673}, {30.551,38.734}, {30.636,38.8}},
        {{31.316,39.292}, {31.388,39.354}, {31.456,39.396}, {31.564,39.434}, {31.681,39.453}, {31.756,39.491}, {31.831,39.544}, {31.909,39.602}, {31.978,39.65}},
    });
group(L"lv-ancyra", L"Gordion to Ancyra", -333, -333, L"Recorded journey",
    L"After the episode of the knot at Gordion, Alexander went to Ancyra. A Paphlagonian embassy met him there. The line uses the rolling plain between the two sites.",
    L"Arrian, Anabasis of Alexander 2.3–4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{31.978,39.65}, {32.048,39.634}, {32.137,39.613}, {32.222,39.631}, {32.299,39.673}, {32.392,39.71}, {32.452,39.761}, {32.527,39.799}, {32.606,39.846}, {32.671,39.89}, {32.754,39.914}, {32.817,39.934}, {32.858,39.944}},
    });
group(L"lv-halys", L"Ancyra and the Halys approaches", -333, -333, L"Reconstructed corridor",
    L"Arrian places operations on both sides of the Halys. He supplies neither the ford nor a station list across Cappadocia. The line breaks at the river and resumes in the uplands east of the salt basin.",
    L"Arrian, Anabasis of Alexander 2.4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{32.858,39.944}, {32.944,39.908}, {33.025,39.854}, {33.127,39.811}, {33.201,39.753}, {33.277,39.69}, {33.325,39.605}, {33.407,39.539}},
        {{33.664,39.29}, {33.725,39.181}, {33.775,39.101}, {33.831,39.018}, {33.911,38.916}, {33.991,38.814}, {34.074,38.665}, {34.117,38.494}, {34.218,38.34}, {34.331,38.266}, {34.44,38.178}},
        {{34.583,38.059}, {34.613,37.903}, {34.601,37.772}},
    });
group(L"lv-gates", L"Cappadocia to Tarsus through the Cilician Gates", -333, -333, L"Recorded journey",
    L"Alexander advanced with lightly equipped troops by night at the Cilician Gates. The pass connects the plateau to the southern plain. The exact path of the advance party is unknown.",
    L"Arrian, Anabasis of Alexander 2.4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{34.601,37.772}, {34.586,37.703}, {34.589,37.648}, {34.62,37.598}, {34.679,37.555}, {34.737,37.518}, {34.804,37.468}},
        {{34.872,37.433}, {34.891,37.426}, {34.863,37.392}, {34.817,37.358}, {34.802,37.323}, {34.786,37.285}, {34.798,37.249}, {34.797,37.213}, {34.797,37.164}, {34.79,37.116}, {34.794,37.061}, {34.829,37.008}, {34.864,36.96}, {34.896,36.914}},
    });
group(L"lv-soli", L"Tarsus to Soli by way of Anchialus", -333, -333, L"Recorded journey",
    L"Alexander visited Anchialus on the first day out of Tarsus and held competitions at Soli before returning to Tarsus. The guide ends inland of Soli. The monument he saw has no assigned pin.",
    L"Arrian, Anabasis of Alexander 2.5, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_87",
    {
        {{34.896,36.914}, {34.841,36.892}, {34.776,36.866}, {34.715,36.848}, {34.666,36.823}, {34.603,36.808}, {34.559,36.786}, {34.539,36.775}},
    });
group(L"lv-mallus", L"Tarsus via Magarsus to Mallus", -333, -333, L"Recorded journey",
    L"Alexander visited the sanctuary at Magarsus and then went to Mallus. Philotas led cavalry separately towards the Pyramus. The changing delta makes a precise route across its channels uncertain.",
    L"Arrian, Anabasis of Alexander 2.5, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_87",
    {
        {{34.896,36.914}, {34.979,36.92}, {35.058,36.908}, {35.151,36.892}, {35.23,36.866}, {35.283,36.827}, {35.288,36.778}, {35.295,36.73}, {35.3,36.679}, {35.326,36.613}, {35.346,36.545}, {35.382,36.585}, {35.415,36.622}},
        {{35.439,36.672}, {35.469,36.715}, {35.485,36.756}},
    });
group(L"lv-issus", L"The gulf road from Mallus to Myriandrus", -333, -333, L"Recorded journey",
    L"The army rounded the gulf and camped near Myriandrus. When Darius appeared at Issus behind it, Alexander reversed direction through the coastal narrows. The two movements share one line. The disputed Pinarus is left unmarked.",
    L"Arrian, Anabasis of Alexander 2.5–7, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_87",
    {
        {{35.485,36.756}, {35.521,36.812}, {35.581,36.866}, {35.655,36.913}, {35.737,36.966}, {35.818,36.998}, {35.887,37.016}, {35.973,37.035}, {36.044,37.028}, {36.113,37.013}, {36.157,36.969}, {36.18,36.917}, {36.157,36.854}, {36.185,36.827}, {36.21,36.796}, {36.228,36.749}, {36.23,36.707}, {36.229,36.658}},
        {{36.205,36.615}, {36.173,36.584}, {36.11,36.566}},
    });
group(L"lv-marathus", L"South from the Gulf of Issus to Marathus", -333, -332, L"Reconstructed corridor",
    L"After Issus, Alexander headed towards Phoenicia and met the son of the ruler of Aradus, who offered to surrender. The guide shows approaches on the mainland. The mountain crossing and the offshore island remain separate.",
    L"Arrian, Anabasis of Alexander 2.13–15, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_106",
    {
        {{36.11,36.566}, {36.152,36.543}, {36.19,36.504}, {36.209,36.47}, {36.237,36.433}, {36.254,36.39}, {36.261,36.329}, {36.226,36.262}, {36.16,36.202}, {36.106,36.166}, {36.043,36.137}, {36.007,36.092}},
        {{35.843,35.602}, {35.846,35.53}, {35.873,35.48}, {35.918,35.451}, {35.943,35.41}, {35.944,35.378}, {35.967,35.331}, {35.984,35.271}, {35.978,35.212}, {35.97,35.148}, {35.971,35.089}, {35.953,35.031}, {35.934,34.963}, {35.915,34.91}, {35.907,34.839}},
    });
group(L"lv-sidon", L"Marathus by way of Byblus and Sidon to Tyre", -333, -332, L"Recorded journey",
    L"Arrian places Byblus and Sidon in sequence on the march to Tyre. The coastal guide leaves the headland passage and the final approach to island Tyre open. No siege causeway is inferred from the line.",
    L"Arrian, Anabasis of Alexander 2.15, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_114",
    {
        {{35.907,34.839}, {35.934,34.819}, {35.932,34.786}, {35.949,34.75}, {36.011,34.657}, {36.035,34.584}, {36.023,34.55}, {35.99,34.517}, {35.953,34.487}, {35.921,34.465}, {35.858,34.429}, {35.823,34.396}, {35.777,34.358}, {35.75,34.318}},
        {{35.676,34.251}, {35.684,34.195}, {35.666,34.149}, {35.646,34.119}, {35.662,34.068}, {35.663,33.994}, {35.618,33.935}, {35.57,33.888}, {35.512,33.886}, {35.507,33.838}, {35.501,33.782}, {35.466,33.728}, {35.463,33.689}, {35.446,33.641}, {35.41,33.604}, {35.392,33.563}, {35.371,33.518}, {35.337,33.477}, {35.302,33.429}, {35.281,33.393}, {35.265,33.349}, {35.243,33.311}, {35.229,33.274}},
    });
group(L"lv-gaza", L"The coastal plains between Tyre and Gaza", -332, -332, L"Reconstructed corridor",
    L"After the fall of Tyre the advance towards Egypt met resistance at Gaza. The guide shows the mainland plains on either side of Carmel. The passage around or through the ridge is uncertain.",
    L"Arrian, Anabasis of Alexander 2.25–26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_134",
    {
        {{35.229,33.274}, {35.218,33.227}, {35.197,33.167}, {35.154,33.104}, {35.131,33.042}, {35.113,32.984}, {35.102,32.923}, {35.098,32.865}, {35.082,32.813}, {35.082,32.767}},
        {{34.993,32.621}, {34.958,32.551}, {34.94,32.491}, {34.919,32.415}, {34.893,32.346}, {34.865,32.274}, {34.854,32.188}, {34.836,32.106}, {34.813,32.041}, {34.771,31.963}, {34.74,31.898}, {34.694,31.823}, {34.648,31.746}, {34.598,31.674}, {34.544,31.602}, {34.503,31.551}, {34.458,31.511}},
    });
group(L"lv-pelusium", L"Gaza and the approaches to Pelusium", -332, -332, L"Recorded journey",
    L"Arrian places the arrival at Pelusium on the seventh day after leaving Gaza. The two strokes stop short of uncertain passages beside the lagoon and across the delta channels. The [[road-east-eg-gaza:continuous alternative]] uses a later road to interpret this same account.",
    L"Arrian, Anabasis of Alexander 3.1, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_140",
    {
        {{34.458,31.511}, {34.41,31.464}, {34.363,31.413}, {34.314,31.36}, {34.269,31.315}, {34.218,31.272}, {34.138,31.23}, {34.059,31.188}, {33.968,31.152}, {33.875,31.118}, {33.808,31.098}, {33.736,31.09}, {33.661,31.08}, {33.579,31.071}, {33.503,31.05}},
        {{32.854,30.999}, {32.787,30.994}, {32.718,31.001}, {32.65,31.025}, {32.591,31.039}, {32.547,31.043}},
    });
group(L"lv-return", L"Spring return from Egypt towards Tyre", -331, -331, L"Reconstructed corridor",
    L"Arrian records the crossing of Nile channels near Memphis and a reunion with the fleet at Tyre. The northern plains are a possible return corridor. The start of the march, intermediate stops and exact shore track remain unresolved.",
    L"Arrian, Anabasis of Alexander 3.6, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_150",
    {
        {{34.458,31.511}, {34.503,31.551}, {34.544,31.602}, {34.598,31.674}, {34.648,31.746}, {34.694,31.823}, {34.74,31.898}, {34.771,31.963}, {34.813,32.041}, {34.836,32.106}, {34.854,32.188}, {34.865,32.274}, {34.893,32.346}, {34.919,32.415}, {34.94,32.491}, {34.958,32.551}, {34.993,32.621}},
        {{35.082,32.767}, {35.082,32.813}, {35.098,32.865}, {35.102,32.923}, {35.113,32.984}, {35.131,33.042}, {35.154,33.104}, {35.197,33.167}, {35.218,33.227}, {35.229,33.274}},
    });
group(L"lv-thapsacus", L"Towards Thapsacus via inland Syria, one proposal", -331, -331, L"Reconstructed corridor",
    L"Arrian names Tyre and Thapsacus. Parpas discusses an inland option via Damascus, Homs, Hama and Aleppo but favours a coastal alternative. Only the inland option beyond Damascus is compared here. The Euphrates bridge site is open.",
    L"Parpas, The Road to Gaugamela and Arbela, ch. V §5.1, pp. 95–96, alternative reconstructions", L"https://www.academia.edu/35498220/The_Road_to_Gaugamela_and_Arbela",
    {
        {{36.306,33.51}, {36.374,33.598}, {36.462,33.679}, {36.55,33.777}, {36.644,33.855}, {36.696,33.94}, {36.737,34.023}, {36.749,34.118}, {36.771,34.227}, {36.771,34.341}, {36.76,34.459}, {36.747,34.574}, {36.733,34.652}, {36.719,34.738}, {36.726,34.824}, {36.74,34.929}, {36.747,35.037}, {36.749,35.133}, {36.742,35.234}, {36.687,35.334}, {36.657,35.445}, {36.681,35.534}, {36.711,35.643}, {36.778,35.74}, {36.871,35.823}, {36.954,35.938}, {37.055,36.04}, {37.101,36.121}, {37.163,36.199}, {37.278,36.233}, {37.368,36.281}, {37.452,36.325}, {37.538,36.384}, {37.661,36.413}, {37.78,36.452}, {37.881,36.49}, {37.956,36.526}, {38.01,36.567}, {38.006,36.641}, {38.004,36.722}},
    });
group(L"lv-nisibis", L"Across northern Mesopotamia by Nisibis", -331, -331, L"Reconstructed corridor",
    L"One modern reconstruction takes the army past Nisibis and towards a Tigris ford near Cizre or Basorin. Both river crossings are left open. The Nisibis corridor is a topographic proposal, with competing southern alternatives.",
    L"M. Marciak, M. Sobiech & T. Pirowski, Alexander the Great in Mesopotamia in 331 BCE, Antichthon 56, 77–104", L"https://www.cambridge.org/core/journals/antichthon/article/abs/alexander-the-great-in-mesopotamia-in-331-bce/8BCEBE84B2450518744CF340ED21AFC7",
    {
        {{38.229,36.711}, {38.335,36.732}, {38.454,36.755}, {38.571,36.789}, {38.68,36.818}, {38.792,36.837}, {38.9,36.853}, {39.031,36.864}, {39.154,36.888}, {39.272,36.903}, {39.406,36.927}, {39.543,36.946}, {39.687,36.96}, {39.821,36.975}, {39.955,36.989}, {40.088,37.001}, {40.225,37.01}, {40.372,37.025}, {40.505,37.037}, {40.631,37.051}, {40.754,37.058}, {40.877,37.065}, {41.004,37.067}, {41.119,37.071}, {41.22,37.07}, {41.336,37.095}, {41.452,37.113}, {41.551,37.116}, {41.628,37.132}, {41.755,37.157}, {41.835,37.189}, {41.909,37.225}, {41.982,37.264}, {42.069,37.288}, {42.136,37.302}},
    });
group(L"lv-navkur", L"Gaugamela, the northern plain hypothesis", -331, -331, L"Reconstructed corridor",
    L"The northern interpretation places the encounter on the Navkur Plain. The approach from the Tigris is a terrain sketch. A competing location near Karamleis would alter it. The line locates neither a camp nor a battle front.",
    L"B. Szypuła, P. Głogowski & M. Marciak, In Search of the Plains of Gaugamela, Iranica Antiqua 59 (2024), 63–82", L"https://poj.peeters-leuven.be/content.php?id=3293982&url=article",
    {
        {{42.313,37.227}, {42.384,37.175}, {42.462,37.141}, {42.532,37.106}},
        {{42.864,36.891}, {42.943,36.838}, {43.021,36.794}, {43.102,36.746}, {43.178,36.693}, {43.251,36.659}, {43.353,36.627}, {43.437,36.599}, {43.494,36.573}},
    });
group(L"geo-four-hermus", L"Through the hills towards the Hermus", 0, 0, L"Modelled road",
    L"After the Granicus, Alexander reached a camp by the Hermus on his way to Sardis. The upland route between the two river plains is inferred. The account names no intervening pass. Compare [[road-east-lv-hermus:From the Granicus sector towards Sardis]].",
    L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.856,39.654}, {27.86556,39.65444}, {27.87444,39.65}, {27.91444,39.57667}, {27.92111,39.57}, {27.92556,39.56111}, {27.93,39.55889}, {27.93667,39.54556}, {27.94111,39.54333}, {27.95,39.51889}, {27.96556,39.49}, {27.96556,39.48333}, {27.98111,39.45222}, {27.99667,39.42778}, {27.99222,39.41889}, {27.99222,39.40778}, {27.97222,39.37}, {27.96333,39.35889}, {27.92556,39.33444}, {27.89444,39.27889}, {27.89444,39.26778}, {27.88111,39.24111}, {27.87,39.22556}, {27.86111,39.20111}, {27.86111,39.19}, {27.84333,39.15889}, {27.85,39.14556}, {27.85,39.12778}, {27.847,39.122}},
    });
addReading(L"road-east-geo-four-hermus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-hermus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-cayster", L"Into the Cayster drainage", 0, 0, L"Modelled road",
    L"The fourth day gives a time for reaching Ephesus from Sardis. It cannot locate the divide crossing. This trial follows a short ascent and descent above the valley. Compare [[road-east-lv-ephesus:From Sardis across the valleys to Ephesus]].",
    L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.549,38.411}, {27.54639,38.40917}, {27.53306,38.4025}, {27.52972,38.3975}, {27.52861,38.39694}, {27.52639,38.39306}, {27.52361,38.39139}, {27.52139,38.3875}, {27.5225,38.38694}, {27.52083,38.38583}, {27.52361,38.38361}, {27.52139,38.38306}, {27.5225,38.3825}, {27.52083,38.3825}, {27.52306,38.38139}, {27.52472,38.38194}, {27.52417,38.38083}, {27.52528,38.38139}, {27.52472,38.38028}, {27.52639,38.37972}, {27.52583,38.37972}, {27.52639,38.37861}, {27.52583,38.37917}, {27.52583,38.37806}, {27.52472,38.37861}, {27.52528,38.3775}, {27.52417,38.37806}, {27.52472,38.37694}, {27.52361,38.3775}, {27.52417,38.37639}, {27.5225,38.37694}, {27.52306,38.37639}, {27.52139,38.37639}, {27.51917,38.37528}, {27.52139,38.37417}, {27.52028,38.37417}, {27.52139,38.37361}, {27.52083,38.37361}, {27.52139,38.3725}, {27.52028,38.37306}, {27.52083,38.37194}, {27.51972,38.3725}, {27.51694,38.37083}, {27.51528,38.37083}, {27.51361,38.36972}, {27.51472,38.37028}, {27.51361,38.36917}, {27.51528,38.36972}, {27.51694,38.36861}, {27.51583,38.36861}, {27.51694,38.36806}, {27.51583,38.36806}, {27.51694,38.3675}, {27.51583,38.3675}, {27.51694,38.36694}, {27.51583,38.36694}, {27.51694,38.36639}, {27.51583,38.36639}, {27.51694,38.36583}, {27.5175,38.36472}, {27.51639,38.36528}, {27.51361,38.36306}, {27.51306,38.36139}, {27.514,38.361}},
    });
addReading(L"road-east-geo-four-cayster", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-cayster", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-latmian", L"An inland detour to Miletus", 0, 0, L"Modelled road",
    L"The lower Maeander plain extends across a former gulf. This longer trial passes east and south of Lake Bafa to avoid assuming that the plain was dry. The river crossing and the ancient coast are uncertain. Compare [[road-east-lv-miletus:Ephesus towards the old Gulf of Miletus]].",
    L"Arrian, Anabasis of Alexander 1.17–18, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50",
    {
        {{27.625,37.843}, {27.62556,37.83444}, {27.61222,37.80778}, {27.61,37.79667}, {27.61444,37.77}, {27.61222,37.76778}, {27.62111,37.74778}, {27.61667,37.73667}, {27.61889,37.72778}, {27.61667,37.72333}, {27.62333,37.71222}, {27.62778,37.69667}, {27.63222,37.69444}, {27.63444,37.69}, {27.63222,37.68333}, {27.63444,37.67889}, {27.64333,37.67444}, {27.64556,37.67}, {27.64111,37.66778}, {27.63889,37.66333}, {27.64111,37.65222}, {27.63667,37.64111}, {27.64556,37.62333}, {27.65889,37.61444}, {27.66111,37.61}, {27.67222,37.60556}, {27.68111,37.59889}, {27.685,37.593}, {27.68167,37.58722}, {27.67278,37.57722}, {27.665,37.56167}, {27.665,37.55833}, {27.65833,37.54389}, {27.64944,37.53167}, {27.645,37.52278}, {27.64722,37.51611}, {27.64611,37.51389}, {27.64833,37.51056}, {27.64722,37.50722}, {27.645,37.50611}, {27.64389,37.50278}, {27.63833,37.49833}, {27.62722,37.49611}, {27.62389,37.49389}, {27.62056,37.495}, {27.61611,37.49278}, {27.61389,37.48833}, {27.61722,37.48611}, {27.61833,37.48278}, {27.62056,37.48167}, {27.62167,37.47944}, {27.62056,37.47722}, {27.625,37.47167}, {27.61944,37.46278}, {27.62167,37.45833}, {27.62056,37.45611}, {27.61833,37.455}, {27.61611,37.45167}, {27.615,37.45278}, {27.61167,37.44611}, {27.61056,37.44722}, {27.61167,37.44944}, {27.60833,37.44722}, {27.60722,37.445}, {27.60056,37.44278}, {27.595,37.44278}, {27.59278,37.44167}, {27.59056,37.44278}, {27.58,37.442}, {27.58056,37.44278}, {27.57944,37.44278}, {27.57833,37.445}, {27.57611,37.44389}, {27.57611,37.44278}, {27.57167,37.445}, {27.56389,37.44278}, {27.55944,37.44278}, {27.55722,37.44389}, {27.555,37.44833}, {27.55056,37.44944}, {27.52944,37.46056}, {27.52278,37.46056}, {27.51944,37.46167}, {27.51722,37.46056}, {27.51167,37.46056}, {27.505,37.46389}, {27.50167,37.46167}, {27.48389,37.47056}, {27.48278,37.475}, {27.48056,37.47611}, {27.47167,37.47611}, {27.46944,37.47722}, {27.46278,37.47389}, {27.45722,37.47389}, {27.45056,37.47056}, {27.44722,37.47056}, {27.44167,37.475}, {27.43278,37.475}, {27.42611,37.47167}, {27.42167,37.47167}, {27.39833,37.48389}, {27.37944,37.48389}, {27.373,37.481}},
    });
addReading(L"road-east-geo-span-four-latmian", L"", L"University of Hamburg · Miletus and its landscape", L"https://www.miletgrabung.uni-hamburg.de/en/milet/milet-landschaft.html");
addReading(L"road-east-geo-span-four-latmian", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-latmian", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-carian-foot", L"South of the Latmian Gulf", 0, 0, L"Modelled road",
    L"Between Miletus and Halicarnassus the account leaves the sequence of towns incomplete. This short stretch skirts the hills south of the former gulf. Its position is especially sensitive to the shoreline. Compare [[road-east-lv-carian:Miletus towards Halicarnassus]].",
    L"Arrian, Anabasis of Alexander 1.20, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_58",
    {
        {{27.493,37.437}, {27.49361,37.43694}, {27.4925,37.4375}, {27.49361,37.4375}, {27.49972,37.43417}, {27.49972,37.43472}, {27.50417,37.43194}, {27.50583,37.4325}, {27.50694,37.43194}, {27.5075,37.43306}, {27.50583,37.43639}, {27.50639,37.43861}, {27.51194,37.44139}, {27.51194,37.44194}, {27.51306,37.4425}, {27.51417,37.44194}, {27.51639,37.44306}, {27.51917,37.44139}, {27.52028,37.44194}, {27.52306,37.44139}, {27.52528,37.44028}, {27.5275,37.44083}, {27.52806,37.43972}, {27.53306,37.4375}, {27.53528,37.43361}, {27.54028,37.43139}, {27.5425,37.42972}, {27.54472,37.42917}, {27.5475,37.4275}, {27.54972,37.4275}, {27.55083,37.42806}, {27.55306,37.4275}, {27.55361,37.42639}, {27.55472,37.42583}, {27.5575,37.42583}, {27.55861,37.42528}, {27.55972,37.42306}, {27.563,37.422}},
    });
addReading(L"road-east-geo-four-carian-foot", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-carian-foot", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-carian-ridge", L"Hills above Halicarnassus", 0, 0, L"Modelled road",
    L"The western descent towards the peninsula is one possible way through broken hills. No camp in the account fixes which ridge was crossed. Compare [[road-east-lv-carian:Miletus towards Halicarnassus]].",
    L"Arrian, Anabasis of Alexander 1.20, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_58",
    {
        {{27.761,37.286}, {27.76167,37.27944}, {27.76056,37.27389}, {27.75833,37.26944}, {27.75056,37.26611}, {27.74833,37.26056}, {27.68611,37.22944}, {27.68278,37.22944}, {27.67833,37.22722}, {27.67389,37.22833}, {27.67167,37.22722}, {27.66944,37.22389}, {27.66278,37.22056}, {27.65278,37.21056}, {27.63278,37.19944}, {27.62167,37.195}, {27.61833,37.18944}, {27.59722,37.16722}, {27.59167,37.16389}, {27.585,37.15056}, {27.58611,37.14833}, {27.585,37.14389}, {27.58611,37.14167}, {27.585,37.13944}, {27.58722,37.135}, {27.58167,37.13167}, {27.57944,37.12722}, {27.575,37.125}, {27.56167,37.12389}, {27.55611,37.12056}, {27.55278,37.12167}, {27.55,37.121}},
    });
addReading(L"road-east-geo-four-carian-ridge", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-carian-ridge", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-xanthus", L"Xanthus plain towards Patara", 0, 0, L"Modelled road",
    L"Xanthus and Patara are named among the towns that submitted. The line follows their valley approaches. It places neither an ancient ford nor Alexander in each town. The Pinara branch stays separate. Compare [[road-east-lv-lycia:Telmessus and the Xanthus valley]].",
    L"Arrian, Anabasis of Alexander 1.24, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_66",
    {
        {{29.32,36.357}, {29.32069,36.35625}, {29.32069,36.35514}, {29.32319,36.35375}, {29.32292,36.35347}, {29.32319,36.35292}, {29.32319,36.34792}, {29.32347,36.34736}, {29.32347,36.33653}, {29.32375,36.33597}, {29.32375,36.33264}, {29.32514,36.32931}, {29.325,36.329}},
    });
addReading(L"road-east-geo-span-four-xanthus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-xanthus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-milyas", L"Lycian valley to Phaselis via the uplands", 0, 0, L"Modelled road",
    L"Arrian reports a winter advance into Milyas and a subsequent move to Phaselis. The inland bend tests the relief of a broad upland alternative. No intermediate camp, precise line of march or winter passability can be inferred from it. Compare [[road-east-lv-lycia:Telmessus and the Xanthus valley]] and [[road-east-lv-phaselis:The shore north of Phaselis towards Perge]].",
    L"Arrian, Anabasis of Alexander 1.24, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_66",
    {
        {{29.335,36.49}, {29.35222,36.49}, {29.36556,36.48333}, {29.39444,36.48333}, {29.40556,36.47889}, {29.40778,36.48111}, {29.41,36.47222}, {29.41889,36.47222}, {29.43222,36.48111}, {29.45,36.48111}, {29.46778,36.47}, {29.46556,36.46556}, {29.46778,36.46111}, {29.47667,36.45889}, {29.48333,36.45222}, {29.49444,36.44778}, {29.49889,36.44778}, {29.50778,36.45222}, {29.51222,36.45}, {29.51444,36.43889}, {29.51889,36.43667}, {29.53222,36.44556}, {29.54111,36.44111}, {29.55667,36.45}, {29.56778,36.44111}, {29.58111,36.43444}, {29.58556,36.43444}, {29.59444,36.43889}, {29.60333,36.45222}, {29.61667,36.46111}, {29.63222,36.48778}, {29.64111,36.49667}, {29.65222,36.51444}, {29.66111,36.52111}, {29.66556,36.53}, {29.67444,36.53444}, {29.70111,36.55889}, {29.73222,36.57444}, {29.76778,36.60778}, {29.85222,36.65222}, {29.91,36.71}, {29.92111,36.71444}, {29.93222,36.71222}, {29.94333,36.71444}, {29.95222,36.71889}, {29.96333,36.71889}, {29.96778,36.71667}, {30.05222,36.71667}, {30.05667,36.71889}, {30.06556,36.71667}, {30.07444,36.72111}, {30.07889,36.72778}, {30.08778,36.73222}, {30.10333,36.73444}, {30.11667,36.72778}, {30.13889,36.72778}, {30.15222,36.73444}, {30.15667,36.73222}, {30.16111,36.73667}, {30.16333,36.73444}, {30.16778,36.74111}, {30.17222,36.74333}, {30.19222,36.73889}, {30.19667,36.73667}, {30.20111,36.73}, {30.22111,36.72111}, {30.23667,36.72111}, {30.24556,36.71667}, {30.25889,36.72333}, {30.26333,36.72333}, {30.26333,36.72556}, {30.27667,36.71444}, {30.28333,36.71889}, {30.28333,36.71667}, {30.28778,36.72556}, {30.29667,36.73444}, {30.31444,36.74556}, {30.32111,36.74778}, {30.32111,36.74556}, {30.32778,36.76333}, {30.33,36.76111}, {30.33444,36.76333}, {30.34111,36.75444}, {30.34556,36.75222}, {30.35,36.74111}, {30.35,36.73222}, {30.35667,36.71889}, {30.36333,36.71222}, {30.37222,36.70778}, {30.38111,36.71222}, {30.38556,36.71}, {30.40111,36.68333}, {30.41667,36.67889}, {30.44111,36.66333}, {30.44778,36.66333}, {30.45,36.65889}, {30.44556,36.65}, {30.45889,36.64111}, {30.46333,36.63}, {30.47,36.62333}, {30.48333,36.61667}, {30.48778,36.60333}, {30.50333,36.59444}, {30.51222,36.58556}, {30.52333,36.56333}, {30.53,36.55889}, {30.53444,36.55222}, {30.54333,36.54778}, {30.553,36.53}},
    });
addReading(L"road-east-geo-four-milyas", L"", L"Arrian, Anabasis of Alexander 1.26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70");
addReading(L"road-east-geo-four-milyas", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-milyas", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-phaselis", L"Above the narrows at Phaselis", 0, 0, L"Modelled road",
    L"Arrian separates the party sent through the mountains from Alexander on the beach. Two inland bends keep this trial on the mountain side. Neither bend represents a recorded stop. The beach passage is left open. Compare [[road-east-lv-phaselis:The shore north of Phaselis towards Perge]].",
    L"Arrian, Anabasis of Alexander 1.26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{30.554,36.586}, {30.54611,36.58389}, {30.54056,36.58833}, {30.525,36.58833}, {30.52278,36.58944}, {30.51611,36.58944}, {30.495,36.59944}, {30.49056,36.60278}, {30.48722,36.60278}, {30.48611,36.60944}, {30.485,36.61278}, {30.48389,36.61167}, {30.48278,36.61722}, {30.46611,36.62722}, {30.46056,36.63389}, {30.46167,36.63833}, {30.45944,36.63944}, {30.45611,36.64389}, {30.44722,36.64944}, {30.45167,36.65833}, {30.44944,36.66278}, {30.44722,36.66389}, {30.44167,36.66389}, {30.43722,36.66611}, {30.435,36.66944}, {30.43056,36.67167}, {30.425,36.67278}, {30.42278,36.67722}, {30.41611,36.68056}, {30.40722,36.68056}, {30.39944,36.68389}, {30.39611,36.69056}, {30.39278,36.69278}, {30.39167,36.69944}, {30.38278,36.71278}, {30.37278,36.70722}, {30.37056,36.70833}, {30.36833,36.71611}, {30.37167,36.72611}, {30.37167,36.73278}, {30.37389,36.73722}, {30.376,36.738}, {30.37833,36.74056}, {30.37722,36.74278}, {30.38056,36.74056}, {30.38167,36.74389}, {30.38056,36.745}, {30.38167,36.745}, {30.38056,36.74611}, {30.38167,36.74611}, {30.38167,36.74722}, {30.38389,36.74611}, {30.385,36.74833}, {30.385,36.74722}, {30.38833,36.74833}, {30.39167,36.74722}, {30.395,36.74944}, {30.39611,36.75167}, {30.40056,36.74944}, {30.405,36.74944}, {30.40722,36.75056}, {30.40611,36.75389}, {30.40944,36.76056}, {30.41611,36.76278}, {30.41944,36.76722}, {30.42278,36.76944}, {30.42722,36.77833}, {30.42722,36.78611}, {30.42944,36.78722}, {30.43056,36.78944}, {30.435,36.79056}, {30.445,36.79611}, {30.44611,36.79833}, {30.45278,36.80056}, {30.44944,36.80722}, {30.45833,36.81167}, {30.46389,36.81611}, {30.47056,36.82611}, {30.49278,36.83722}, {30.49833,36.83722}, {30.50389,36.83944}, {30.515,36.85833}, {30.51611,36.86833}, {30.52278,36.88167}, {30.52167,36.88722}, {30.518,36.892}, {30.53056,36.89833}, {30.53389,36.89833}, {30.53833,36.90056}, {30.687,36.901}},
    });
addReading(L"road-east-geo-four-phaselis", L"", L"Strabo, Geography 14.3.9 · coastal narrows", L"https://beta.perseus.tufts.edu/urn%3Acts%3AgreekLit%3Atlg0099.tlg001.perseus-eng4/section%3A14.3.9/");
addReading(L"road-east-geo-four-phaselis", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-phaselis", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-side", L"Plain before Side", 0, 0, L"Modelled road",
    L"The approach from Perge crosses the river plain west of Side. The trial compares two stretches on either side of the drainage. Changes in the channel prevent a secure crossing location. Compare [[road-east-lv-side:Perge to the coast at Side]].",
    L"Arrian, Anabasis of Alexander 1.26, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{31.119,36.891}, {31.1225,36.8925}, {31.12361,36.89194}, {31.12639,36.89194}, {31.13083,36.88806}, {31.1325,36.88806}, {31.15194,36.87917}, {31.15583,36.87861}, {31.1625,36.87528}, {31.17028,36.87306}, {31.17639,36.87028}, {31.191,36.87}},
    });
addReading(L"road-east-geo-span-four-side", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-side", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-aspendus", L"Turning back towards Aspendus", 0, 0, L"Modelled road",
    L"The movement from Side towards Sillyon was followed by a turn towards Aspendus. This short connection compares the approaches in reverse order along one arm. It cannot place the attack or the turn itself. Compare [[road-east-lv-aspendus:Sillyon, Aspendus and the return to Perge]].",
    L"Arrian, Anabasis of Alexander 1.26–27, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_70",
    {
        {{31.207,36.918}, {31.20639,36.9175}, {31.20528,36.91806}, {31.2025,36.92306}, {31.19972,36.92417}, {31.1975,36.92806}, {31.19528,36.92917}, {31.19306,36.92917}, {31.19028,36.93028}, {31.17972,36.93639}, {31.17861,36.93639}, {31.17306,36.93917}, {31.1725,36.93861}, {31.17194,36.93972}, {31.17083,36.94028}, {31.17,36.94}},
    });
addReading(L"road-east-geo-four-aspendus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-aspendus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-sagalassus", L"High ground south of Sagalassus", 0, 0, L"Modelled road",
    L"The way north from Termessus led into steep country. This trial follows the relief towards Sagalassus. It leaves the contested height in the narrative unidentified. Compare [[road-east-lv-sagalassus:Into Pisidia towards Sagalassus]].",
    L"Arrian, Anabasis of Alexander 1.27–28, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_72",
    {
        {{30.332,37.469}, {30.33944,37.47389}, {30.33833,37.47722}, {30.33944,37.47833}, {30.33722,37.47722}, {30.33833,37.47944}, {30.33944,37.47944}, {30.33722,37.48056}, {30.33833,37.48278}, {30.33722,37.48278}, {30.33944,37.48389}, {30.34056,37.48278}, {30.33944,37.485}, {30.34389,37.48278}, {30.34611,37.485}, {30.335,37.49056}, {30.33056,37.49944}, {30.33167,37.505}, {30.32833,37.51278}, {30.33389,37.51944}, {30.34389,37.54278}, {30.355,37.54944}, {30.35944,37.55722}, {30.36278,37.56056}, {30.36722,37.57167}, {30.37167,37.57722}, {30.37944,37.58167}, {30.38167,37.58278}, {30.38611,37.58056}, {30.39722,37.58056}, {30.39944,37.57944}, {30.40167,37.575}, {30.405,37.574}},
    });
addReading(L"road-east-geo-four-sagalassus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-sagalassus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-gordion", L"Plateau approach to Gordium", 0, 0, L"Modelled road",
    L"The route from Celaenae to Gordium crosses the Anatolian plateau. The long middle stretch follows gentle slopes where possible. Neither the halts nor a particular ancient track can be located from the text. Compare [[road-east-lv-gordion:Celaenae and the approach to Gordion]].",
    L"Arrian, Anabasis of Alexander 1.29, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_76",
    {
        {{30.636,38.8}, {30.64667,38.80667}, {30.66444,38.80667}, {30.67333,38.81111}, {30.69111,38.81111}, {30.76222,38.84667}, {30.77111,38.84667}, {30.82889,38.87778}, {30.85111,38.9}, {30.87778,38.91333}, {30.88222,38.91778}, {30.88667,38.92667}, {30.88222,38.93556}, {30.89111,38.94889}, {30.91333,38.96667}, {30.94889,38.98444}, {30.95778,38.99333}, {30.99333,39.01556}, {31.07333,39.05556}, {31.08667,39.06889}, {31.16222,39.10889}, {31.17111,39.11778}, {31.18,39.13556}, {31.22889,39.18889}, {31.23778,39.20667}, {31.316,39.292}},
    });
addReading(L"road-east-geo-four-gordion", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-gordion", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-halys", L"Approaches across the Halys valley", 0, 0, L"Modelled road",
    L"The march after Ancyra reached the country beyond the Halys. These slopes allow a comparison between the two approaches. The text gives no precise crossing place. Compare [[road-east-lv-halys:Ancyra and the Halys approaches]].",
    L"Arrian, Anabasis of Alexander 2.4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{33.407,39.539}, {33.42333,39.53}, {33.45,39.52778}, {33.48333,39.51444}, {33.50556,39.51444}, {33.51444,39.51222}, {33.55,39.49444}, {33.55889,39.48333}, {33.57667,39.44778}, {33.58778,39.43222}, {33.59444,39.41889}, {33.59667,39.40111}, {33.63,39.33889}, {33.63889,39.33667}, {33.64778,39.31889}, {33.65667,39.29}, {33.664,39.29}},
    });
addReading(L"road-east-geo-span-four-halys", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-halys", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-salt-basin", L"East of the salt basin", 0, 0, L"Modelled road",
    L"On the journey towards Cilicia a gap lies east of the salt basin. Small changes to the choice of slope can shift this approach between neighbouring valleys. No stopping place fixes it. Compare [[road-east-lv-halys:Ancyra and the Halys approaches]].",
    L"Arrian, Anabasis of Alexander 2.4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{34.44,38.178}, {34.44611,38.17611}, {34.48833,38.155}, {34.49278,38.15389}, {34.50611,38.14722}, {34.50944,38.14722}, {34.515,38.14389}, {34.51722,38.14389}, {34.52944,38.13722}, {34.53278,38.13944}, {34.54056,38.13278}, {34.545,38.13167}, {34.54722,38.13278}, {34.55278,38.13056}, {34.55722,38.12722}, {34.56389,38.125}, {34.565,38.12278}, {34.575,38.11833}, {34.57722,38.11389}, {34.57944,38.11278}, {34.585,38.11278}, {34.58833,38.11389}, {34.59056,38.105}, {34.58944,38.10278}, {34.58722,38.10167}, {34.58833,38.09944}, {34.58722,38.09833}, {34.58833,38.09833}, {34.59278,38.09056}, {34.58944,38.08389}, {34.59278,38.08167}, {34.585,38.07167}, {34.58722,38.06722}, {34.58611,38.065}, {34.58056,38.06167}, {34.583,38.059}},
    });
addReading(L"road-east-geo-four-salt-basin", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-salt-basin", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-gates", L"Ascent to the Cilician Gates", 0, 0, L"Modelled road",
    L"Arrian describes a night advance towards the pass. The short trial climbs steep ground between the two approaches. It cannot specify the trail taken in darkness or its suitability for wheeled traffic. Compare [[road-east-lv-gates:Cappadocia to Tarsus through the Cilician Gates]].",
    L"Arrian, Anabasis of Alexander 2.4, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_84",
    {
        {{34.804,37.468}, {34.80472,37.46917}, {34.80528,37.46806}, {34.80694,37.46917}, {34.80583,37.4675}, {34.80694,37.46806}, {34.80843,37.46954}, {34.80861,37.46917}, {34.80972,37.46972}, {34.80861,37.46861}, {34.81028,37.46917}, {34.80917,37.4675}, {34.81083,37.46861}, {34.80972,37.46694}, {34.81528,37.46972}, {34.81361,37.4675}, {34.81639,37.46861}, {34.81528,37.46694}, {34.81694,37.4675}, {34.8175,37.46639}, {34.81806,37.46639}, {34.81861,37.4675}, {34.81917,37.46639}, {34.82306,37.46361}, {34.85028,37.46361}, {34.85361,37.46194}, {34.85417,37.46028}, {34.85306,37.45806}, {34.85417,37.45917}, {34.85361,37.45806}, {34.85472,37.45917}, {34.85417,37.45806}, {34.85472,37.45861}, {34.85028,37.44972}, {34.85083,37.45028}, {34.85028,37.44917}, {34.85083,37.44972}, {34.84972,37.44806}, {34.85083,37.44861}, {34.84861,37.44472}, {34.85139,37.44139}, {34.85194,37.44139}, {34.85139,37.44028}, {34.8525,37.43806}, {34.8625,37.43306}, {34.86528,37.43083}, {34.86583,37.42972}, {34.86694,37.42972}, {34.8675,37.43083}, {34.86861,37.43028}, {34.8675,37.4325}, {34.86972,37.43139}, {34.87028,37.43306}, {34.872,37.433}},
    });
addReading(L"road-east-geo-four-gates", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-gates", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-mallus", L"Across the delta towards Mallus", 0, 0, L"Modelled road",
    L"The account distinguishes the cavalry mission from Alexander’s approach after Magarsus. The river and the shore moved across this low plain. The line does not locate a crossing or a cavalry track. Compare [[road-east-lv-mallus:Tarsus via Magarsus to Mallus]].",
    L"Arrian, Anabasis of Alexander 2.5, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_87",
    {
        {{35.415,36.622}, {35.43306,36.65639}, {35.43472,36.6625}, {35.439,36.672}},
    });
addReading(L"road-east-geo-span-four-mallus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-mallus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-issus", L"Coastal approach near Issus", 0, 0, L"Modelled road",
    L"The march towards Myriandrus and the return towards Issus both used the narrow coastal corridor. A single trial represents the passage in either direction. It cannot locate the battlefield river. Compare [[road-east-lv-issus:The gulf road from Mallus to Myriandrus]].",
    L"Arrian, Anabasis of Alexander 2.5–7, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_87",
    {
        {{36.229,36.658}, {36.22694,36.6575}, {36.22639,36.65417}, {36.22694,36.65306}, {36.22583,36.65083}, {36.22917,36.64083}, {36.22861,36.63917}, {36.2225,36.63528}, {36.22139,36.63306}, {36.21417,36.62972}, {36.21028,36.62639}, {36.20639,36.62028}, {36.20583,36.61639}, {36.205,36.615}},
    });
addReading(L"road-east-geo-four-issus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-issus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-span-four-he-sipylus", L"Plain below Sipylus", 0, 0, L"Modelled road",
    L"Livy records a crossing on the withdrawal towards Magnesia. This line compares the approaches on the plain. The position of the ancient channel and the crossing remain uncertain. Compare [[road-hellenistic-sipylus:Thyateira to Magnesia by Sipylus]].",
    L"Livy, History of Rome 37.37–38", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#a37",
    {
        {{27.586,38.673}, {27.57528,38.66806}, {27.57361,38.66806}, {27.5675,38.66528}, {27.56361,38.66528}, {27.5525,38.65972}, {27.54972,38.65972}, {27.53917,38.65472}, {27.53417,38.65306}, {27.51861,38.64528}, {27.5175,38.64528}, {27.51417,38.64361}, {27.51139,38.64306}, {27.50361,38.63972}, {27.5025,38.63972}, {27.494,38.636}},
    });
addReading(L"road-east-geo-span-four-he-sipylus", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-span-four-he-sipylus", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-he-tabai", L"Climb towards Tabai", 0, 0, L"Modelled road",
    L"Between the Maeander valley and Tabai, Livy names Gordiutichos. The ascent tests one way across the hills without assigning the intermediate settlement a position. Compare [[road-hellenistic-tabai:Antioch to Tabai]].",
    L"Livy, History of Rome 38.13", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b13",
    {
        {{28.65,37.675}, {28.65611,37.66722}, {28.66278,37.66389}, {28.66611,37.65944}, {28.67389,37.655}, {28.67611,37.65056}, {28.675,37.64833}, {28.67722,37.64167}, {28.67944,37.64056}, {28.67833,37.63722}, {28.67944,37.635}, {28.68278,37.63389}, {28.685,37.63167}, {28.69056,37.62278}, {28.69167,37.61611}, {28.69833,37.605}, {28.70833,37.59944}, {28.71056,37.59611}, {28.71833,37.59278}, {28.72056,37.58944}, {28.71944,37.58722}, {28.72056,37.585}, {28.72389,37.58278}, {28.73056,37.57944}, {28.73611,37.57944}, {28.759,37.568}},
    });
addReading(L"road-east-geo-four-he-tabai", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-he-tabai", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-he-kibyra", L"Uplands towards Kibyra", 0, 0, L"Modelled road",
    L"Livy distinguishes a detachment sent ahead from the main body. The link tests the main approach through the highlands. It leaves the fort and the detachment’s path unlocated. Compare [[road-hellenistic-kibyra:Tabai towards Kibyra]].",
    L"Livy, History of Rome 38.13–14", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b13",
    {
        {{29.092,37.368}, {29.10278,37.36389}, {29.13833,37.36389}, {29.15278,37.36944}, {29.155,37.37389}, {29.175,37.38389}, {29.17944,37.38167}, {29.18278,37.38167}, {29.185,37.38278}, {29.18389,37.38722}, {29.185,37.385}, {29.18611,37.38722}, {29.18611,37.385}, {29.18722,37.38611}, {29.18722,37.385}, {29.18944,37.38944}, {29.18944,37.38833}, {29.19389,37.39056}, {29.19611,37.38944}, {29.19722,37.38722}, {29.20167,37.38833}, {29.20833,37.385}, {29.21167,37.385}, {29.21611,37.38278}, {29.22056,37.38389}, {29.22056,37.38278}, {29.22389,37.38056}, {29.22944,37.37833}, {29.23167,37.37944}, {29.24056,37.37389}, {29.24278,37.37056}, {29.25167,37.36722}, {29.255,37.36278}, {29.25944,37.36056}, {29.26611,37.35056}, {29.27056,37.34833}, {29.27167,37.34389}, {29.28056,37.33722}, {29.28722,37.335}, {29.295,37.32833}, {29.29611,37.32611}, {29.29389,37.31833}, {29.29722,37.30833}, {29.31056,37.28278}, {29.30944,37.28056}, {29.311,37.277}},
    });
addReading(L"road-east-geo-four-he-kibyra", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-he-kibyra", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
group(L"geo-four-he-didyma", L"Hills on the way to Didyma", 0, 0, L"Modelled road",
    L"The processional way from Miletos changed over time. This hill crossing is a terrain comparison. It cannot identify a paved section or assign the walk to a particular festival. Compare [[road-hellenistic-didyma:Processional approaches to Didyma]].",
    L"A. Slawisch and T. C. Wilkinson, AJA 122.1 (2018), 101 ff.", L"https://doi.org/10.3764/aja.122.1.0101",
    {
        {{27.284,37.477}, {27.28306,37.47528}, {27.2825,37.47139}, {27.28028,37.46694}, {27.27528,37.46194}, {27.27361,37.4575}, {27.27194,37.45528}, {27.26972,37.45361}, {27.26861,37.45139}, {27.26639,37.45028}, {27.26361,37.44639}, {27.25528,37.43861}, {27.25472,37.4375}, {27.25472,37.43306}, {27.2525,37.42861}, {27.25306,37.4275}, {27.25028,37.42361}, {27.2475,37.42194}, {27.247,37.419}},
    });
addReading(L"road-east-geo-four-he-didyma", L"", L"Mapzen Terrain Tiles · Skadi, 1 arc second, modern relief comparison", L"https://registry.opendata.aws/terrain-tiles/");
addReading(L"road-east-geo-four-he-didyma", L"", L"EC JRC Global Surface Water 1.4 · modern water occurrence, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
}();

[&]() {
easternSection(L"-upper", L"From Media to the Indus",
    L"Compare the routes east across the Iranian plateau with the passes towards Bactria and the descent towards the Indus. The narratives do not establish a continuous engineered road.",
    L"Example · A. D. H. Bivar, Gorgān v · Arrian 3.23–25", L"https://www.iranicaonline.org/articles/gorgan-v/");
group(L"up-neka", L"The Alborz towards Hyrcania", -330, -330, L"Reconstructed corridor",
    L"Bivar places the riverside halt in the Neka catchment. Beyond the first ridge this sketch follows the upper valley and the separate approach to the Gorgan plain. Neither the camp nor the crossing of the northern ridge is fixed.",
    L"A. D. H. Bivar, Gorgān v · Arrian 3.23–25", L"https://www.iranicaonline.org/articles/gorgan-v/",
    {
        {{54.218,36.412}, {54.196,36.455}, {54.157,36.478}},
        {{54.094,36.543}, {54.15,36.555}, {54.217,36.563}, {54.29,36.59}},
        {{54.368,36.724}, {54.394,36.764}, {54.43,36.81}},
    });
group(L"up-kashaf", L"Northern alternative through the Kashaf Rud valley", -330, -330, L"Reconstructed corridor",
    L"Tarn takes the army east along the Gorgan and into this valley from the northwest. The Tus vicinity marks one proposed location of Susia. The line ends in the Mashhad basin before the disputed turn toward Aria.",
    L"W. W. Tarn, Alexander the Great I · Arrian 3.25", L"https://avys.omu.edu.tr/storage/app/public/seden.dogan/129950/1948%20Alexander%20the%20Great.pdf#page=69",
    {
        {{58.45,37.08}, {58.55,37.0}, {58.68,36.9}, {58.85,36.82}, {59.0,36.72}, {59.17,36.62}, {59.36,36.55}, {59.51,36.48}, {59.57,36.388}, {59.67,36.322}},
    });
group(L"up-sabzevar", L"Southern alternative to the Sabzevar plain", -330, -330, L"Reconstructed corridor",
    L"The southern reconstruction follows the desert margin east of Shahrud. Matthew compares this corridor with the distance preserved by Strabo. The named plains orient a possible march and do not establish a sequence of camps.",
    L"C. A. Matthew, Eratosthenes (2022), §5.1.2, fig. 68 · Strabo", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=301",
    {
        {{55.0,36.47}, {55.18,36.395}, {55.4,36.385}, {55.66,36.397}, {55.7125,36.4091}, {55.7646,36.4111}, {55.8165,36.406}, {55.8681,36.3947}, {55.92,36.39}, {56.18,36.349}, {56.46,36.34}, {56.75,36.3}, {56.98,36.27}, {57.14,36.27}, {57.38,36.25}, {57.68,36.21}},
    });
group(L"up-neyshabur", L"Southern alternative along the foot of Binalud", -330, -330, L"Reconstructed corridor",
    L"In the southern reconstruction the route continues east below the mountains to the Neyshabur basin. The approach to Fariman resumes beyond a gap at the upland divide. The competing northern reconstruction runs by Tus.",
    L"C. A. Matthew, Eratosthenes (2022), §5.1.2, fig. 68 · Strabo", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=301",
    {
        {{57.68,36.21}, {57.9,36.2}, {58.12,36.19}, {58.28,36.16}, {58.48,36.185}, {58.65,36.195}, {58.8,36.19}, {58.94,36.13}, {59.08,36.075}, {59.24,35.986}},
        {{59.6,35.902}, {59.74,35.811}, {59.85,35.71}},
    });
group(L"up-jam", L"Southern alternative from Jam towards Aria", -330, -330, L"Reconstructed corridor",
    L"The Jam and lower Hari plains offer a southeastern approach to the Herat oasis. The line follows Matthew’s comparison through Taybad and Ghurian. Arrian records a forced march to Artacoana but gives no local track or certain site for the palace.",
    L"C. A. Matthew, Eratosthenes (2022), §5.1.2, fig. 68 · Strabo", L"https://researchers-admin.westernsydney.edu.au/ws/portalfiles/portal/94906355/uws_71622.pdf#page=301",
    {
        {{59.85,35.71}, {60.04,35.58}, {60.23,35.47}, {60.43,35.36}, {60.62,35.26}, {60.72,35.17}, {60.78,34.984}, {60.81,34.77}, {60.92,34.674}, {61.09,34.533}, {61.205,34.381}, {61.39,34.341}, {61.55,34.342}, {61.77,34.32}, {61.98,34.325}, {62.188384,34.345833}},
    });
group(L"up-panjshir", L"From Kapisa up the Panjshir valley", -329, -329, L"Reconstructed corridor",
    L"The lower and middle Panjshir form the southern approach in Tarn’s reconstruction of the snowy crossing. The sketch stops well below the watershed. Arrian gives no pass name and the army need not have followed the same course in 327 BCE.",
    L"W. W. Tarn, Alexander the Great I · Arrian 3.28–29", L"https://avys.omu.edu.tr/storage/app/public/seden.dogan/129950/1948%20Alexander%20the%20Great.pdf#page=74",
    {
        {{69.310488,34.992542}, {69.31,35.07}, {69.308,35.147}, {69.407,35.217}, {69.44,35.236}, {69.513,35.307}, {69.592,35.356}, {69.661,35.388}, {69.738,35.439}, {69.81,35.487}, {69.89,35.54}, {69.96,35.59}},
    });
group(L"up-andarab", L"Andarab and the northern mountain exit", -329, -329, L"Reconstructed corridor",
    L"On a northern approach through Andarab the valley bends west towards the Kunduz drainage. This is the far side of a proposed crossing. No line spans the snowbound crest and no camp is located in the pass.",
    L"W. W. Tarn, Alexander the Great I · Arrian 3.28–29", L"https://avys.omu.edu.tr/storage/app/public/seden.dogan/129950/1948%20Alexander%20the%20Great.pdf#page=74",
    {
        {{69.45,35.64}, {69.35,35.657}, {69.254,35.63}, {69.14,35.612}, {69.03,35.608}, {68.927,35.594}, {68.826,35.595}, {68.734,35.62}, {68.702,35.704}, {68.763,35.792}, {68.745,35.844}, {68.79,35.9}},
    });
group(L"up-kunduz", L"The Kunduz valley towards Drapsaca", -329, -329, L"Reconstructed corridor",
    L"Arrian records a rest at Drapsaca before the advance on Bactra. The sketch uses the valley towards Kunduz. Grenet also considers upstream sites around Aliabad and Ghowri, so the northern end indicates the basin rather than a fixed halt.",
    L"F. Grenet, Drápsaka · Arrian 3.29.1", L"https://www.iranicaonline.org/articles/drpsaka/",
    {
        {{68.79,35.9}, {68.733,35.957}, {68.701,36.034}, {68.738,36.13}, {68.714,36.245}, {68.748,36.35}, {68.793,36.454}, {68.834,36.56}, {68.794,36.615}, {68.68,36.64}},
    });
group(L"up-sherabad", L"North of the Oxus towards the Sherabad oasis", -329, -329, L"Reconstructed corridor",
    L"After crossing the Oxus the army headed into Sogdiana. One reconstruction runs north through the Sherabad oasis towards the narrow approaches to Darband. The river landing and the exact gorge passage are left open.",
    L"J. Velázquez Muñoz, The Achaemenid Royal Road in Central Asia · Arrian 3.29–30", L"https://iranologia.es/en/2021/02/03/the-aquemenid-royal-road-in-central-asia/",
    {
        {{66.985,37.352}, {67.013,37.432}, {67.016,37.53}, {67.008,37.601}, {67.05,37.688}, {67.106,37.744}, {67.116,37.83}, {67.089,37.923}, {67.053,37.982}},
    });
group(L"up-qarshi", L"The southern Sogdian approach via Qarshi", -329, -329, L"Reconstructed corridor",
    L"A proposed western route emerges from the foothills towards the Kashka Darya plain near Qarshi. Occupied sites make this a plausible passage. They cannot fix the capture of Bessus or prove which way Alexander came.",
    L"J. Velázquez Muñoz, The Achaemenid Royal Road in Central Asia · Arrian 3.29–30", L"https://iranologia.es/en/2021/02/03/the-aquemenid-royal-road-in-central-asia/",
    {
        {{66.683,38.428}, {66.52,38.53}, {66.386,38.616}, {66.249,38.664}, {66.15,38.74}, {66.03,38.802}, {65.937,38.838}, {65.8,38.87}},
    });
group(L"up-maracanda", L"The western approach to Maracanda", -329, -329, L"Reconstructed corridor",
    L"The route by Qarshi would reach the Zeravshan valley from the southwest. A gap marks the uncertain divide between the two river systems. Maracanda itself is securely identified at Samarkand.",
    L"J. Velázquez Muñoz, The Achaemenid Royal Road in Central Asia · Arrian 3.29–30", L"https://iranologia.es/en/2021/02/03/the-aquemenid-royal-road-in-central-asia/",
    {
        {{65.8,38.87}, {65.864,38.966}, {65.99,39.049}, {66.115,39.166}, {66.214,39.275}},
        {{66.41,39.486}, {66.54,39.548}, {66.673,39.615}, {66.799,39.637}, {66.947223,39.656498}},
    });
group(L"up-jaxartes", L"Maracanda towards the Jaxartes", -329, -329, L"Recorded journey",
    L"After Maracanda the army approached the river Arrian calls the Tanais, here the Syr Darya. The northern foothills near Jizzakh offer a possible passage. The approach to the Khujand plain resumes separately beyond the uncertain mountain fighting.",
    L"Arrian, Anabasis 3.30–4.1", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_202",
    {
        {{66.947223,39.656498}, {67.081,39.722}, {67.238,39.789}, {67.399,39.846}, {67.578,39.92}, {67.698,39.99}, {67.858,40.113}, {68.015,40.147}, {68.205,40.149}, {68.378,40.175}, {68.556,40.172}},
        {{69.013,40.169}, {69.156,40.173}, {69.324,40.173}, {69.471,40.193}, {69.568,40.228}, {69.640562,40.264798}},
    });
group(L"up-polytimetus", L"Westward along the Polytimetus", -329, -329, L"Recorded journey",
    L"After the relief of Maracanda, Arrian describes a pursuit through the irrigated country along the Polytimetus, now the Zeravshan. The line follows the valley floor towards the desert. Its end locates neither the ancient river terminus nor the ambush.",
    L"Arrian, Anabasis 4.5–6", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_215",
    {
        {{66.947223,39.656498}, {66.839,39.716}, {66.668,39.779}, {66.491,39.837}, {66.321,39.89}, {66.127,39.936}, {65.941,39.975}, {65.786,40.006}, {65.603,40.056}, {65.427,40.092}, {65.22,40.133}, {65.065,40.14}, {64.949,40.106}},
    });
group(L"up-cophen", L"The Kabul basin towards the lower Cophen", -327, -327, L"Reconstructed corridor",
    L"After crossing the Hindu Kush the army approached the Cophen and divided. A possible descent along the Kabul river system is sketched at the two broad valley entrances. The intervening gorges, Nicaea and the point of division remain uncertain.",
    L"Arrian, Anabasis 4.22–23", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_247",
    {
        {{69.17,34.534}, {69.278,34.537}, {69.352,34.539}},
        {{70.085,34.505}, {70.19,34.507}, {70.276,34.513}, {70.338,34.456}, {70.45,34.43}},
    });
group(L"up-kunar", L"The lower Kunar and Bajaur approaches", -327, -327, L"Reconstructed corridor",
    L"The Choes in the account of Alexander’s mountain column is usually identified with the Kunar. The valley floor and the entrance to Bajaur are shown separately. Several passes could connect them and the first besieged settlement is uncertain.",
    L"O. Coloru, E. Iori and L. M. Olivieri, ch. 8, fig. 2 · Arrian 4.22–27", L"https://edizionicafoscari.it/media/pdf/books/978-88-6969-816-3/978-88-6969-816-3-ch-08_iEFq8yF.pdf#page=4",
    {
        {{70.45,34.43}, {70.551,34.437}, {70.645,34.473}, {70.6897,34.4966}, {70.719,34.533}, {70.764,34.606}, {70.815,34.625}, {70.883,34.659}, {70.964,34.71}, {71.04,34.754}},
        {{71.321,34.793}, {71.387,34.795}, {71.469,34.805}, {71.55,34.811}},
    });
group(L"up-swat", L"Through the Panjkora and Swat valleys", -327, -327, L"Reconstructed corridor",
    L"The army crossed a difficult river identified as the Panjkora before the fighting in Swat. Short sections show the open valley approaches and a possible advance towards Bazira at Barikot. The ford and the order of the sieges are uncertain.",
    L"O. Coloru, E. Iori and L. M. Olivieri, ch. 8, fig. 2 · Arrian 4.22–27", L"https://edizionicafoscari.it/media/pdf/books/978-88-6969-816-3/978-88-6969-816-3-ch-08_iEFq8yF.pdf#page=4",
    {
        {{71.65,34.824}, {71.736,34.809}, {71.801,34.785}, {71.862,34.755}},
        {{71.969,34.663}, {72.033,34.668}, {72.102,34.679}, {72.171,34.67}, {72.217,34.684}},
    });
group(L"up-peucelaotis", L"The detached column towards the Indus", -327, -326, L"Recorded journey",
    L"Hephaestion and Perdiccas were sent towards the Indus through Peucelaotis to prepare the crossing. The sketch follows the Peshawar plain via the Charsadda area. Neither the disputed hill passage into the plain nor the bridge is drawn.",
    L"Arrian, Anabasis 4.22, 4.28", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_248",
    {
        {{71.387,34.028}, {71.5,34.052}, {71.606,34.093}, {71.735,34.15}, {71.869,34.136}, {72.012,34.129}, {72.175,34.119}, {72.32,34.086}, {72.407,34.063}},
    });
group(L"up-taxila", L"The Indus plain to Taxila", -326, -326, L"Recorded journey",
    L"Arrian places sacrifices after the crossing and the reception at Taxila farther east. This approach skirts the foothills by Hasan Abdal and ends at the ancient settlement. It stops short of the river on the west because the bridge site is debated.",
    L"Arrian, Anabasis 5.7–8", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_279",
    {
        {{72.464,33.962}, {72.527,33.906}, {72.609,33.85}, {72.692,33.813}, {72.757,33.796}, {72.815207,33.745685}},
    });
group(L"up-hab", L"The Hab river and Las Bela", -325, -325, L"Reconstructed corridor",
    L"After leaving the Indus delta Alexander crossed the Arabis. Stein identifies it with the Hab. The sketch turns north from the coast into the cultivated Porali plain. The precise crossing, water stop and site of Rambacia are unresolved.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=151",
    {
        {{66.845,25.052}, {66.777,25.14}, {66.741,25.234}, {66.709,25.334}, {66.674,25.45}, {66.635,25.575}, {66.56,25.705}, {66.47,25.88}, {66.388,26.026}, {66.326,26.166}},
    });
group(L"up-kolwa", L"The inland alternative through Kolwa", -325, -325, L"Reconstructed corridor",
    L"Stein reconstructs the early march across Gedrosia through the inland tracts around Jhau, Awaran and Kolwa. Short strokes indicate the valleys where supplies may have been available. The defile from Las Bela remains open.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=159",
    {
        {{65.61,26.203}, {65.554,26.229}, {65.488,26.303}},
        {{65.278,26.412}, {65.194,26.429}, {65.045,26.365}, {64.857,26.298}, {64.664,26.215}, {64.49,26.118}, {64.31,26.04}},
    });
group(L"up-kech", L"The Kech valley towards the Turbat oasis", -325, -325, L"Reconstructed corridor",
    L"One reading of the inland march leads down the Kech to the oasis near Turbat. The army’s turn towards the sea is recorded but its position is disputed. This inland section ends before the coastal ranges.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=160",
    {
        {{64.31,26.04}, {64.17,26.032}, {64.019,26.028}, {63.844,26.001}, {63.68,25.988}, {63.528,26.025}, {63.404,26.034}, {63.251,26.008}, {63.078,26.002}},
    });
group(L"up-makran", L"The seven coastal marches in Gedrosia", -325, -325, L"Reconstructed corridor",
    L"Arrian reports seven days near the sea before the army returned inland. Stein places the passage on the coastal plain west of Pasni. The map shows only part of that hypothesis and leaves the descent to the shore and the subsequent inland turn open.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=162",
    {
        {{63.43,25.283}, {63.325,25.302}, {63.18,25.335}, {63.06,25.342}, {62.954,25.329}, {62.831,25.328}, {62.713,25.339}, {62.6,25.334}, {62.481,25.332}, {62.389,25.292}},
    });
group(L"up-bampur", L"The Bampur basin towards Carmania", -325, -325, L"Reconstructed corridor",
    L"The Bampur valley is one candidate for the district of Pura, where the army rested. Stein suggests a westward passage through the basin shared with the Halil Rud. Unknown desert stages and the location of the ancient capital remain open.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=165",
    {
        {{60.681,27.198}, {60.499,27.192}, {60.345,27.169}, {60.178,27.138}, {59.978,27.129}, {59.798,27.192}, {59.612,27.245}, {59.473,27.267}},
    });
group(L"up-halil", L"The Halil Rud and the Jiroft plain", -325, -324, L"Reconstructed corridor",
    L"Stein suggests that supplies improved as the army reached cultivated land on the lower Halil Rud. This approach follows the irrigated lowlands north towards Jiroft. The meeting with Nearchus and the high road to Pasargadae cannot be located from it.",
    L"A. Stein, On Alexander’s Route into Gedrosia · Arrian 6.21–29", L"https://library-sindhi-sp-2020.s3.us-east-2.amazonaws.com/files/Sindhological_Studies_%282009_Vol_25%29-Muhammad_Qasim_Maka-2009-cs.pdf#page=165",
    {
        {{58.571,27.556}, {58.412,27.602}, {58.241,27.715}, {58.088,27.809}, {57.977,27.91}, {57.888,28.064}, {57.837,28.195}, {57.833,28.341}, {57.784,28.499}, {57.75,28.65}},
    });
}();

[&]() {
easternSection(L"-caspian", L"Caspian coast and highland approaches",
    L"A narrow strip of coast leads south from Darband. Other routes approach the Kura, the central passes and the uplands around Van and Urmia. These comparisons span widely separated periods.",
    L"Example · Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 127–131", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=133");
group(L"cas-lowland", L"From the Darband corridor towards Barmak", 450, 450, L"Reconstructed corridor",
    L"Ełišē relates movement from the district of Chor towards the Kura. This sketch continues the Darband reading south across the coastal lowland. It stops below the mountain front. The turn inland and the river crossing cannot be fixed.",
    L"Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 127–131", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=133",
    {
        {{48.796,41.562}, {48.839,41.51}, {48.877,41.454}, {48.923,41.399}, {48.968,41.348}, {49.018,41.289}, {49.058,41.238}, {49.112,41.188}, {49.155,41.132}},
    });
group(L"cas-kura", L"The Kura approach opposite Khalkhal", 450, 450, L"Reconstructed corridor",
    L"The account puts a crossing near the Iberian frontier opposite the winter residence of Khalkhal. The guide picks up the plain beside the Kura well away from the Caspian. The city, ford and battlefield are left unlocated.",
    L"Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 127–131", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=133",
    {
        {{46.534,41.072}, {46.458,41.092}, {46.369,41.112}, {46.288,41.125}, {46.201,41.143}, {46.111,41.17}, {46.019,41.192}, {45.934,41.205}, {45.85,41.223}, {45.767,41.237}, {45.683,41.247}, {45.602,41.267}},
    });
group(L"cas-cambysene", L"The dry approach through Cambysene", -30, 23, L"Reconstructed corridor",
    L"Strabo also describes difficult dry ground on the connection between Iberia and Caucasian Albania. This reading explores the land between the Kura and Alazani by the Iori. Its relation to the marsh passage remains open.",
    L"M. L. Chaumont, Cambysene, on Strabo 11.3.5 and 11.4.5", L"https://www.iranicaonline.org/articles/cambysene/",
    {
        {{44.882,41.687}, {44.949,41.63}, {45.027,41.59}, {45.107,41.551}, {45.195,41.523}, {45.285,41.506}, {45.378,41.48}, {45.476,41.449}, {45.585,41.412}, {45.674,41.385}, {45.766,41.361}, {45.868,41.353}, {45.96,41.332}, {46.071,41.301}, {46.171,41.27}, {46.26,41.236}, {46.356,41.201}, {46.456,41.163}, {46.54,41.137}},
    });
group(L"cas-terek", L"The northern outlet of the Darial gorge", 77, 77, L"Reconstructed corridor",
    L"Pliny describes the Caucasian Gates beside a stream. The Terek gorge opens northwards below Darial. The year marks the literary witness. The fort identification and the bank used by travellers remain uncertain.",
    L"Pliny, Natural History 6.30, Gates of the Caucasus, trans. Bostock and Riley", L"https://plinys.org/book-6/chapter-12/",
    {
        {{44.633,42.905}, {44.634,42.915}, {44.633,42.925}, {44.632,42.938}, {44.63,42.953}, {44.638,42.969}, {44.643,42.984}, {44.65,42.999}, {44.657,43.017}, {44.665,43.034}},
    });
group(L"cas-artaz", L"From Artaxata towards the plain of Artaz", 451, 451, L"Recorded journey",
    L"Ełišē describes orders to assemble at Artashat and a concentration on the Artaz plain. Only the approaches to the Araxes and the valley southeast of Maku are shown. The crossing and a precise battle site are unresolved.",
    L"Ełišē, History of Vardan and the Armenian War, trans. R. W. Thomson, pp. 150–152", L"https://www.cristoraul.org/BYZANTIUM/History-of-Vardan-and-the-Armenian-War.pdf#page=157",
    {
        {{44.58,39.88}, {44.634,39.848}, {44.691,39.801}, {44.744,39.763}, {44.802,39.718}, {44.861,39.681}},
        {{44.626,39.299}, {44.676,39.282}, {44.733,39.267}, {44.79,39.255}, {44.853,39.24}, {44.913,39.226}},
    });
group(L"cas-urmia", L"From the Tabriz lowlands around eastern Urmia", -36, -36, L"Reconstructed corridor",
    L"One reconstruction of Antony’s advance follows the eastern margin of Lake Urmia towards the Maragha area. The edge of the salt flats and the besieged city are uncertain. The guide ends before a choice of siege site is required.",
    L"Encyclopaedia Iranica, Antony, Mark, reconstruction of the 36 BCE campaign", L"https://www.iranicaonline.org/articles/antony-mark-roman-gencral-ca/",
    {
        {{46.29,38.08}, {46.211,38.056}, {46.148,38.03}, {46.082,37.996}, {46.037,37.958}, {45.998,37.919}, {45.973,37.867}, {45.974,37.819}, {45.984,37.77}, {45.989,37.719}, {45.984,37.66}, {45.997,37.61}, {46.025,37.554}, {46.068,37.494}, {46.097,37.448}, {46.145,37.404}},
    });
group(L"cas-anzaf", L"Tushpa and the eastern road by Anzaf", -800, -601, L"Reconstructed corridor",
    L"The Van survey places the two fortresses at Anzaf on the eastern route. Travellers skirted Lake Erçek on its southern side towards the Özalp plain. The forts guide the direction of travel without fixing a gate or a roadbed.",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{43.339,38.501}, {43.374,38.511}, {43.407,38.524}, {43.442,38.545}, {43.464,38.568}, {43.47,38.56}, {43.507,38.558}, {43.545,38.567}, {43.59,38.563}, {43.643,38.556}, {43.698,38.562}, {43.743,38.577}, {43.801,38.595}, {43.863,38.618}, {43.926,38.642}, {43.991,38.656}},
    });
group(L"cas-kotur", L"From Özalp down the Qotur valley towards Khoy", -800, -601, L"Reconstructed corridor",
    L"The survey proposes two approaches to Qotur from the Özalp plain. The branches are left open across the high ground. The valley offers an eastern exit towards the Khoy plain.",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{43.991,38.656}, {44.054,38.658}, {44.118,38.651}, {44.179,38.633}, {44.229,38.607}},
        {{44.415,38.464}, {44.465,38.481}, {44.508,38.489}, {44.561,38.497}},
        {{44.614,38.501}, {44.662,38.511}, {44.711,38.511}, {44.756,38.506}, {44.8,38.533}, {44.851,38.556}, {44.905,38.582}, {44.955,38.603}, {44.991,38.635}, {45.027,38.665}},
    });
group(L"cas-pagan", L"The Yeşilalıç approach to Qotur", -820, -810, L"Reconstructed corridor",
    L"Dan associates the eastern campaign with a route via Yeşilalıç and Qotur. A gap beyond the rock inscription preserves the absence of a known intermediate station. The years indicate the proposed period of joint rule.",
    L"R. Dan, The archaeological and geographical landscape of Urartu, p. 333 n. 15, CTU A 3-8", L"https://www.researchgate.net/publication/359932263_The_archaeological_and_geographical_landscape_of_Urartu",
    {
        {{43.339,38.501}, {43.387,38.495}, {43.443,38.496}, {43.507,38.501}, {43.563,38.516}, {43.61,38.511}, {43.661,38.506}, {43.721,38.496}, {43.784,38.478}, {43.849,38.463}, {43.91,38.456}, {43.966,38.443}, {44.02,38.439}},
        {{44.415,38.464}, {44.465,38.481}},
    });
group(L"cas-salmas", L"The Salmas exit towards Lake Urmia", -800, -601, L"Reconstructed corridor",
    L"Salmas forms the southern plain accessible from the eastern route. The guide separates its valley approach from the Khoy branch. The passage over the intervening spur is unresolved.",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, Eastern Road Route, pp. 146–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{44.8,38.533}, {44.823,38.501}, {44.838,38.459}, {44.841,38.396}},
        {{44.804,38.307}, {44.791,38.269}, {44.782,38.232}, {44.767,38.2}},
    });
group(L"cas-bastam", L"Khoy towards the staging post at Bastam", -685, -645, L"Reconstructed corridor",
    L"Bastam occupies the mouth of the Aq Chay valley above the irrigated plain. The guide tests the lower approach from Khoy. The interval follows the major fortress phase under Rusa II, later than the first use of the staging post.",
    L"W. Kleiss, Besṭām, Encyclopaedia Iranica, road and staging post", L"https://www.iranicaonline.org/articles/bestam-2/",
    {
        {{45.027,38.665}, {45.089,38.7}, {45.157,38.726}, {45.212,38.758}, {45.229,38.795}, {45.203,38.834}, {45.155,38.866}, {45.102,38.889}, {45.055,38.897}, {45.009,38.899}, {44.946,38.886}},
    });
group(L"cas-aqchay", L"Two possible exits from the Bastam plain", -685, -645, L"Reconstructed corridor",
    L"Fortress locations suggest a track upstream along the Aq Chay. A separate approach may have run north towards the Araxes. The sketch stops before the river and makes no choice of bridge or ford.",
    L"P. Zimansky, Ecology and Empire, pp. 22–24, Qareh Zia od Din and the upper Aq Chay", L"https://oi.uchicago.edu/sites/default/files/uploads/shared/docs/saoc41.pdf#page=39",
    {
        {{44.946,38.886}, {44.895,38.89}, {44.837,38.9}, {44.781,38.907}, {44.716,38.92}, {44.663,38.938}, {44.609,38.959}, {44.554,38.991}, {44.509,39.03}},
        {{45.009,38.899}, {45.048,38.93}, {45.069,38.971}, {45.087,39.021}, {45.104,39.076}, {45.114,39.122}},
    });
group(L"cas-korzut", L"From Tushpa through Kalecik to Körzüt", -800, -601, L"Reconstructed corridor",
    L"The northern road survey identifies Kalecik and Aliler as possible control points on the approach to Körzüt. The corridor links plains on the eastern side of Lake Van. The exact control points on the road remain unknown.",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, northern routes and conclusions, pp. 142–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{43.339,38.501}, {43.34,38.522}, {43.338,38.546}, {43.337,38.586}, {43.355,38.626}, {43.381,38.661}, {43.416,38.685}, {43.432,38.725}, {43.451,38.765}, {43.469,38.805}, {43.487,38.855}, {43.532,38.873}, {43.589,38.884}, {43.646,38.901}, {43.692,38.911}, {43.745,38.913}},
    });
group(L"cas-ayanis", L"The branch to Ayanis on Lake Van", -685, -645, L"Reconstructed corridor",
    L"The survey favours a connection through the Alaköy area for access to Ayanis. The branch turns towards the shore from the inland corridor. The steep shore farther north is excluded.",
    L"B. Gökce, R. Kuvanç and B. Genç, Tuşpa road survey, northern routes and conclusions, pp. 142–147", L"https://dergipark.org.tr/en/download/article-file/1892450",
    {
        {{43.355,38.626}, {43.328,38.642}, {43.299,38.652}, {43.269,38.667}, {43.248,38.684}, {43.229,38.698}, {43.211,38.708}},
    });
}();

[&]() {
easternSection(L"-gates", L"Approaches to the Persian Gates",
    L"Compare two proposed locations for the pass on the approach to Persepolis. A separate route took the baggage train. The open ends mark uncertain crossings.",
    L"Example · J. Lendering, Persian Gate · Arrian 3.17–18", L"https://www.livius.org/articles/battle/persian-gate-330-bce");
group(L"gt-haftgel", L"The foothills from Haftgel to Ram Hormoz", -331, -330, L"Reconstructed corridor",
    L"After the Uxian encounter, one reconstruction places the division of the army near Haftgel. A southbound column could regain the lowland road in the Ram Hormoz plain. The point of separation is disputed.",
    L"J. Lendering, Persian Gate · Arrian 3.17–18", L"https://www.livius.org/articles/battle/persian-gate-330-bce",
    {
        {{49.64,31.69}, {49.574,31.657}, {49.527,31.617}, {49.512,31.545}, {49.522,31.465}, {49.557,31.415}, {49.574,31.35}, {49.604,31.272}},
    });
group(L"gt-meyran", L"Persian Gates alternative near Yasuj", -330, -330, L"Reconstructed corridor",
    L"Lendering places the Persian Gates in the Meyran valley northeast of Yasuj. From the plain below the Dena massif the line turns into its western entrance. The approach from the Marun, the defensive wall and the night detour remain unlocated.",
    L"J. Lendering, Persian Gate · Arrian 3.17–18", L"https://www.livius.org/articles/battle/persian-gate-330-bce",
    {
        {{51.36,30.83}, {51.408,30.792}, {51.456,30.762}, {51.488,30.737}, {51.527,30.702}, {51.551,30.698}, {51.583,30.71}, {51.609,30.709}, {51.637,30.719}},
    });
group(L"gt-layleh", L"Persian Gates alternative above Fahlian", -330, -330, L"Reconstructed corridor",
    L"In another reconstruction the army remained together to Fahlian. The lighter column then followed the river and its eastern valley towards Molla Susan. Competing identifications of the gorge leave the ridge and the night march open.",
    L"Yu Taishan, Sino-Platonic Papers 381, note 11 after Bosworth", L"https://sino-platonic.org/complete/spp381_greece_central_asia.pdf#page=41",
    {
        {{51.508,30.17}, {51.558,30.181}, {51.614,30.176}, {51.672,30.164}, {51.733,30.18}, {51.774,30.176}, {51.809,30.202}, {51.834,30.216}},
    });
group(L"gt-beyza", L"Across the Beyza plain from the west", -330, -330, L"Reconstructed corridor",
    L"In the southern identification of the Persian Gates, the mountain track descended from the Ardakan uplands into the Beyza plain. The sketch resumes below the hills and converges with the carriage route near the Kor.",
    L"A. Sh. Shahbazi, Ariobarzanes · Arrian 3.18", L"https://www.iranicaonline.org/articles/ariobarzanes/",
    {
        {{52.266,30.016}, {52.316,30.012}, {52.352,30.002}, {52.394,29.981}, {52.46,29.966}, {52.528,29.948}, {52.595,29.937}, {52.65,29.909}, {52.713,29.879}, {52.766,29.844}},
    });
group(L"gt-shapur", L"The baggage column towards Kazerun", -330, -330, L"Reconstructed corridor",
    L"Arrian puts Parmenion and the baggage on a road suitable for vehicles. One reconstruction leads south from Fahlian into the Shapur valley and the Kazerun plain. The army may have separated earlier, farther west.",
    L"Yu Taishan, Sino-Platonic Papers 381, note 11 after Bosworth", L"https://sino-platonic.org/complete/spp381_greece_central_asia.pdf#page=41",
    {
        {{51.508,30.17}, {51.522,30.113}, {51.538,30.058}, {51.553,29.996}, {51.578,29.9697}, {51.584,29.936}, {51.592,29.878}, {51.56,29.81}, {51.566,29.743}, {51.586,29.686}, {51.645,29.608}},
    });
group(L"gt-arzan", L"The mountain basins west of Shiraz", -330, -330, L"Reconstructed corridor",
    L"One proposed carriage road climbed from the Shapur valley towards Shiraz. The Arzan basin offers an intermediate approach. Gaps leave the steeper passes open. A longer southern detour by Firuzabad has also been proposed.",
    L"A. Sh. Shahbazi, Ariobarzanes · Arrian 3.18", L"https://www.iranicaonline.org/articles/ariobarzanes/",
    {
        {{51.645,29.608}, {51.689,29.6}, {51.734,29.582}, {51.781,29.571}},
        {{51.952,29.653}, {52.003,29.679}, {52.074,29.684}, {52.143,29.657}},
        {{52.317,29.628}, {52.383,29.61}, {52.45,29.616}, {52.494,29.613}, {52.54,29.615}},
    });
group(L"gt-zarqan", L"Shiraz to the Kor by Zarqan", -330, -330, L"Reconstructed corridor",
    L"The longer branch turns northeast from the Shiraz basin and approaches the Kor by Zarqan. Travel records and a Greek milestone inform this reconstruction. The proposed station at Zarqan and the exact line used by the army are uncertain.",
    L"G. G. Aperghis, Managing an Empire, pp. 138–140 · Arrian 3.18", L"https://helios-eie.ekt.gr/EIE/bitstream/10442/16840/2/DARBANDI%20%26%20ZOURNATZI_Ancient%20Greece%20%26%20Ancient%20Iran_2008.pdf#page=172",
    {
        {{52.54,29.615}, {52.558,29.646}, {52.556,29.696}, {52.58,29.743}, {52.634,29.76}, {52.704,29.784}, {52.748,29.821}, {52.766,29.844}},
    });
group(L"gt-marvdasht", L"The plain approach to Persepolis", -330, -330, L"Recorded journey",
    L"Arrian says that troops sent ahead had a bridge ready for the advance to Persepolis. One proposal places the crossing near the Kor and Pulvar junction. The line resumes on the Marvdasht plain beyond the uncertain bridge site.",
    L"Arrian, Anabasis 3.18", L"https://www.gutenberg.org/files/46976/46976-h/46976-h.htm#Page_177",
    {
        {{52.803,29.872}, {52.821,29.891}, {52.843,29.904}, {52.864,29.923}, {52.88841,29.935945}},
    });
}();

// Common route anchors are navigational links, not claims of simultaneous use.
[&]() {
    static constexpr pair<const wchar_t*, const wchar_t*> junctions[] = {
        {L"road-east-arabia-adraha",L"road-east-arabia-dumat"},
        {L"road-east-arabia-adraha",L"road-east-arabia-gerasa"},
        {L"road-east-arabia-adraha",L"road-east-arabia-hauran-east"},
        {L"road-east-arabia-adraha",L"road-east-arabia-hauran-west"},
        {L"road-east-arabia-adraha",L"road-east-arabia-thantia"},
        {L"road-east-arabia-aila",L"road-east-arabia-auara"},
        {L"road-east-arabia-aila",L"road-east-eg-aila"},
        {L"road-east-arabia-aila",L"road-east-geo-four-eg-yotvata"},
        {L"road-east-arabia-araba",L"road-east-arabia-auara"},
        {L"road-east-arabia-araba",L"road-east-arabia-hasa"},
        {L"road-east-arabia-araba",L"road-east-arabia-ramon"},
        {L"road-east-arabia-araba",L"road-east-geo-four-eg-moa"},
        {L"road-east-arabia-auara",L"road-east-arabia-hasa"},
        {L"road-east-arabia-auara",L"road-east-arabia-udruh"},
        {L"road-east-arabia-auara",L"road-east-geo-four-maan-ayl"},
        {L"road-east-arabia-bayir",L"road-east-geo-four-bayir-dumata"},
        {L"road-east-arabia-bayir",L"road-east-geo-four-bayir-maan"},
        {L"road-east-arabia-bayir",L"road-east-geo-four-bayir-sirhan"},
        {L"road-east-arabia-bostra-gerasa",L"road-east-arabia-gerasa"},
        {L"road-east-arabia-bostra-gerasa",L"road-east-arabia-thantia"},
        {L"road-east-arabia-dedan",L"road-east-arabia-hijaz"},
        {L"road-east-arabia-dedan",L"road-east-arabia-tayma-dedan"},
        {L"road-east-arabia-dedan",L"road-east-arabia-yathrib"},
        {L"road-east-arabia-dedan",L"road-east-geo-four-hegra-tayma"},
        {L"road-east-arabia-dumat",L"road-east-arabia-hauran-east"},
        {L"road-east-arabia-dumat",L"road-east-arabia-tayma-north"},
        {L"road-east-arabia-dumat",L"road-east-arabia-thantia"},
        {L"road-east-arabia-dumat",L"road-east-geo-four-bayir-dumata"},
        {L"road-east-arabia-dumat",L"road-east-geo-four-bayir-sirhan"},
        {L"road-east-arabia-dumat",L"road-east-geo-four-sirhan"},
        {L"road-east-arabia-faw",L"road-east-arabia-hima"},
        {L"road-east-arabia-faw",L"road-east-arabia-layla"},
        {L"road-east-arabia-gaza",L"road-east-arabia-ramon"},
        {L"road-east-arabia-gaza",L"road-east-eg-gaza"},
        {L"road-east-arabia-gaza",L"road-east-geo-four-eg-quseima-gaza"},
        {L"road-east-arabia-gaza",L"road-east-lv-gaza"},
        {L"road-east-arabia-gaza",L"road-east-lv-pelusium"},
        {L"road-east-arabia-gaza",L"road-east-lv-return"},
        {L"road-east-arabia-gerasa",L"road-east-arabia-hauran-west"},
        {L"road-east-arabia-gerasa",L"road-east-arabia-madaba"},
        {L"road-east-arabia-gerasa",L"road-east-arabia-thantia"},
        {L"road-east-arabia-hasa",L"road-east-arabia-mujib"},
        {L"road-east-arabia-hauran-east",L"road-east-arabia-hauran-west"},
        {L"road-east-arabia-hauran-east",L"road-east-arabia-phaena"},
        {L"road-east-arabia-hauran-east",L"road-east-arabia-thantia"},
        {L"road-east-arabia-hauran-east",L"road-east-lv-thapsacus"},
        {L"road-east-arabia-hauran-east",L"road-east-mes-dumeir"},
        {L"road-east-arabia-hauran-west",L"road-east-arabia-phaena"},
        {L"road-east-arabia-hauran-west",L"road-east-lv-thapsacus"},
        {L"road-east-arabia-hauran-west",L"road-east-mes-dumeir"},
        {L"road-east-arabia-hijaz",L"road-east-arabia-mudawwara"},
        {L"road-east-arabia-hijaz",L"road-east-geo-four-hegra-tabuk"},
        {L"road-east-arabia-hijaz",L"road-east-geo-four-hegra-tayma"},
        {L"road-east-arabia-hima",L"road-east-arabia-najran"},
        {L"road-east-arabia-hofuf",L"road-east-arabia-layla"},
        {L"road-east-arabia-hofuf",L"road-east-arabia-thaj"},
        {L"road-east-arabia-hofuf",L"road-east-geo-four-kharj-hofuf"},
        {L"road-east-arabia-madaba",L"road-east-arabia-mujib"},
        {L"road-east-arabia-madaba",L"road-east-arabia-thantia"},
        {L"road-east-arabia-marib",L"road-east-arabia-najran"},
        {L"road-east-arabia-marib",L"road-east-arabia-timna"},
        {L"road-east-arabia-mudawwara",L"road-east-arabia-udruh"},
        {L"road-east-arabia-mudawwara",L"road-east-geo-four-bayir-maan"},
        {L"road-east-arabia-mudawwara",L"road-east-geo-four-maan-ayl"},
        {L"road-east-arabia-najran",L"road-east-geo-four-jawf-najran"},
        {L"road-east-arabia-qana",L"road-east-arabia-timna"},
        {L"road-east-arabia-qana",L"road-east-geo-four-hajar-shabwa"},
        {L"road-east-arabia-shisr",L"road-east-geo-four-dhofar-ridge"},
        {L"road-east-arabia-tayma-dedan",L"road-east-arabia-tayma-north"},
        {L"road-east-arabia-tayma-dedan",L"road-east-arabia-yathrib"},
        {L"road-east-arabia-tayma-dedan",L"road-east-geo-four-hegra-tayma"},
        {L"road-east-arabia-tayma-north",L"road-east-geo-four-bayir-dumata"},
        {L"road-east-arabia-tayma-north",L"road-east-geo-four-dumata-tayma"},
        {L"road-east-arabia-yathrib",L"road-east-geo-four-yathrib-dedan"},
        {L"road-east-ca-ad-tigrim",L"road-east-ca-kentrites"},
        {L"road-east-ca-ad-tigrim",L"road-east-ca-mespila"},
        {L"road-east-ca-ad-tigrim",L"road-east-ca-sardebar"},
        {L"road-east-ca-ad-tigrim",L"road-east-lv-nisibis"},
        {L"road-east-ca-ad-tigrim",L"road-east-mes-edessa"},
        {L"road-east-ca-ad-tigrim",L"road-east-mes-karsi"},
        {L"road-east-ca-apsaros",L"road-east-ca-goderdzi"},
        {L"road-east-ca-apsaros",L"road-east-ca-trapezus"},
        {L"road-east-ca-apsaros",L"road-east-ca-zigana"},
        {L"road-east-ca-arat",L"road-east-ca-bagauna"},
        {L"road-east-ca-arat",L"road-east-ca-dvin"},
        {L"road-east-ca-arat",L"road-east-ca-naxouana"},
        {L"road-east-ca-arat",L"road-east-ca-van-east"},
        {L"road-east-ca-arat",L"road-east-cas-artaz"},
        {L"road-east-ca-bagauna",L"road-east-ca-karin"},
        {L"road-east-ca-bagauna",L"road-east-ca-van-east"},
        {L"road-east-ca-bagauna",L"road-east-geo-span-four-bagauna"},
        {L"road-east-ca-basaro",L"road-east-ca-eriza"},
        {L"road-east-ca-basaro",L"road-east-ca-karin"},
        {L"road-east-ca-basaro",L"road-east-ca-zigana"},
        {L"road-east-ca-bitlis",L"road-east-ca-charcha"},
        {L"road-east-ca-bitlis",L"road-east-ca-van-south"},
        {L"road-east-ca-chabala",L"road-east-ca-darial"},
        {L"road-east-ca-chabala",L"road-east-ca-dvin"},
        {L"road-east-ca-chabala",L"road-east-ca-sarapana"},
        {L"road-east-ca-chabala",L"road-east-cas-cambysene"},
        {L"road-east-ca-chabala",L"road-east-geo-span-four-alazani"},
        {L"road-east-ca-charcha",L"road-east-ca-sardebar"},
        {L"road-east-ca-charcha",L"road-east-ca-upper-tigris"},
        {L"road-east-ca-darial",L"road-east-ca-dvin"},
        {L"road-east-ca-darial",L"road-east-ca-sarapana"},
        {L"road-east-ca-darial",L"road-east-cas-terek"},
        {L"road-east-ca-dascusa",L"road-east-ca-melitene"},
        {L"road-east-ca-dascusa",L"road-east-ca-tomisa"},
        {L"road-east-ca-derbent",L"road-east-cas-lowland"},
        {L"road-east-ca-dvin",L"road-east-ca-naxouana"},
        {L"road-east-ca-dvin",L"road-east-ca-sarapana"},
        {L"road-east-ca-dvin",L"road-east-cas-artaz"},
        {L"road-east-ca-dvin",L"road-east-geo-four-dvin"},
        {L"road-east-ca-edessa",L"road-east-ca-zeugma"},
        {L"road-east-ca-edessa",L"road-east-mes-edessa"},
        {L"road-east-ca-edessa",L"road-east-mes-harran"},
        {L"road-east-ca-eriza",L"road-east-ca-zigana"},
        {L"road-east-ca-euphrates-bank",L"road-east-ca-melitene"},
        {L"road-east-ca-goderdzi",L"road-east-geo-four-zekari"},
        {L"road-east-ca-kentrites",L"road-east-ca-mespila"},
        {L"road-east-ca-kentrites",L"road-east-geo-mid-kentrites"},
        {L"road-east-ca-marand",L"road-east-ca-naxouana"},
        {L"road-east-ca-marand",L"road-east-ca-tabriz"},
        {L"road-east-ca-marand",L"road-east-geo-mid-marand"},
        {L"road-east-ca-media",L"road-east-ca-tabriz"},
        {L"road-east-ca-media",L"road-east-cas-urmia"},
        {L"road-east-ca-media",L"road-east-geo-mid-media"},
        {L"road-east-ca-media",L"road-east-ir-alvand"},
        {L"road-east-ca-media",L"road-east-ir-asadabad"},
        {L"road-east-ca-media",L"road-east-ir-ganjnameh"},
        {L"road-east-ca-media",L"road-east-ir-media"},
        {L"road-east-ca-media",L"road-east-ir-median-north"},
        {L"road-east-ca-media",L"road-east-ir-stations-media"},
        {L"road-east-ca-media",L"road-east-ir-zagros"},
        {L"road-east-ca-melitene",L"road-east-ca-tomisa"},
        {L"road-east-ca-mespila",L"road-east-geo-mid-mespila"},
        {L"road-east-ca-mespila",L"road-east-lv-navkur"},
        {L"road-east-ca-mespila",L"road-east-mes-khorsabad"},
        {L"road-east-ca-mespila",L"road-east-mes-larissa"},
        {L"road-east-ca-naxouana",L"road-east-cas-artaz"},
        {L"road-east-ca-phasis",L"road-east-ca-sarapana"},
        {L"road-east-ca-phasis",L"road-east-geo-four-zekari"},
        {L"road-east-ca-phasis",L"road-east-geo-span-four-phasis"},
        {L"road-east-ca-sardebar",L"road-east-ca-upper-tigris"},
        {L"road-east-ca-sardebar",L"road-east-lv-nisibis"},
        {L"road-east-ca-sardebar",L"road-east-mes-edessa"},
        {L"road-east-ca-sardebar",L"road-east-mes-karsi"},
        {L"road-east-ca-tabriz",L"road-east-cas-urmia"},
        {L"road-east-ca-tomisa",L"road-east-ca-upper-tigris"},
        {L"road-east-ca-trapezus",L"road-east-ca-zigana"},
        {L"road-east-ca-van-east",L"road-east-ca-van-south"},
        {L"road-east-ca-van-east",L"road-east-geo-four-korzut"},
        {L"road-east-ca-van-east",L"road-east-geo-four-van-east"},
        {L"road-east-ca-van-south",L"road-east-geo-four-van-south"},
        {L"road-east-ca-zeugma",L"road-east-mes-ant-zeugma"},
        {L"road-east-ca-zeugma",L"road-east-mes-balikh"},
        {L"road-east-cas-anzaf",L"road-east-cas-korzut"},
        {L"road-east-cas-anzaf",L"road-east-cas-kotur"},
        {L"road-east-cas-anzaf",L"road-east-cas-pagan"},
        {L"road-east-cas-aqchay",L"road-east-cas-bastam"},
        {L"road-east-cas-artaz",L"road-east-geo-span-four-artaz"},
        {L"road-east-cas-ayanis",L"road-east-cas-korzut"},
        {L"road-east-cas-bastam",L"road-east-cas-kotur"},
        {L"road-east-cas-cambysene",L"road-east-geo-span-four-iori"},
        {L"road-east-cas-korzut",L"road-east-cas-pagan"},
        {L"road-east-cas-korzut",L"road-east-geo-four-korzut"},
        {L"road-east-cas-kotur",L"road-east-cas-pagan"},
        {L"road-east-cas-kotur",L"road-east-cas-salmas"},
        {L"road-east-cas-kotur",L"road-east-geo-mid-kotur"},
        {L"road-east-cas-kotur",L"road-east-geo-mid-kotur-east"},
        {L"road-east-cas-kotur",L"road-east-geo-mid-pagan"},
        {L"road-east-cas-kura",L"road-east-geo-span-four-iori"},
        {L"road-east-cas-pagan",L"road-east-geo-mid-kotur"},
        {L"road-east-cas-pagan",L"road-east-geo-mid-pagan"},
        {L"road-east-cas-salmas",L"road-east-geo-mid-salmas"},
        {L"road-east-eg-abydos",L"road-east-eg-ghubari"},
        {L"road-east-eg-abydos",L"road-east-eg-kharga"},
        {L"road-east-eg-abydos",L"road-east-eg-lycopolis"},
        {L"road-east-eg-abydos",L"road-east-eg-tentira"},
        {L"road-east-eg-abydos",L"road-east-wd-amur"},
        {L"road-east-eg-abydos",L"road-east-wd-panopolis"},
        {L"road-east-eg-aila",L"road-east-eg-clysma"},
        {L"road-east-eg-aila",L"road-east-eg-gypsaria"},
        {L"road-east-eg-aila",L"road-east-geo-four-eg-horeb"},
        {L"road-east-eg-aila",L"road-east-geo-four-eg-yotvata"},
        {L"road-east-eg-ammon",L"road-east-eg-jaghbub"},
        {L"road-east-eg-ammon",L"road-east-eg-paraetonium"},
        {L"road-east-eg-ammon",L"road-east-eg-qara"},
        {L"road-east-eg-ammon",L"road-east-eg-return"},
        {L"road-east-eg-ammon",L"road-east-eg-sollum"},
        {L"road-east-eg-amur",L"road-east-eg-ghubari"},
        {L"road-east-eg-amur",L"road-east-eg-kellis"},
        {L"road-east-eg-amur",L"road-east-eg-lycopolis"},
        {L"road-east-eg-amur",L"road-east-geo-four-eg-kharga-labakha"},
        {L"road-east-eg-amur",L"road-east-wd-amur"},
        {L"road-east-eg-antinoopolis",L"road-east-eg-coptos"},
        {L"road-east-eg-antinoopolis",L"road-east-eg-hadriana"},
        {L"road-east-eg-antinoopolis",L"road-east-eg-nilebank"},
        {L"road-east-eg-bahariya",L"road-east-eg-farafra"},
        {L"road-east-eg-bahariya",L"road-east-eg-fayum"},
        {L"road-east-eg-bahariya",L"road-east-eg-qara"},
        {L"road-east-eg-bahariya",L"road-east-wd-oxy"},
        {L"road-east-eg-clysma",L"road-east-eg-hero"},
        {L"road-east-eg-clysma",L"road-east-geo-four-eg-nasb"},
        {L"road-east-eg-coptos",L"road-east-eg-thebes"},
        {L"road-east-eg-coptos",L"road-east-geo-span-four-eg-thebes-banks"},
        {L"road-east-eg-delta",L"road-east-eg-gaza"},
        {L"road-east-eg-delta",L"road-east-eg-letopolis"},
        {L"road-east-eg-delta",L"road-east-eg-on"},
        {L"road-east-eg-delta",L"road-east-eg-paraetonium"},
        {L"road-east-eg-delta",L"road-east-eg-sile"},
        {L"road-east-eg-dunqul",L"road-east-eg-kurkur"},
        {L"road-east-eg-escarpment",L"road-east-eg-jaghbub"},
        {L"road-east-eg-escarpment",L"road-east-eg-sollum"},
        {L"road-east-eg-escarpment",L"road-east-eg-tobruk"},
        {L"road-east-eg-farafra",L"road-east-eg-fayum"},
        {L"road-east-eg-farafra",L"road-east-eg-qasr"},
        {L"road-east-eg-farafra",L"road-east-wd-oxy"},
        {L"road-east-eg-farshut",L"road-east-eg-hermonthis"},
        {L"road-east-eg-farshut",L"road-east-eg-tentira"},
        {L"road-east-eg-farshut",L"road-east-geo-span-four-eg-thebes-banks"},
        {L"road-east-eg-fayum",L"road-east-wd-oxy"},
        {L"road-east-eg-gallaba",L"road-east-eg-kurkur"},
        {L"road-east-eg-gallaba",L"road-east-eg-syene"},
        {L"road-east-eg-gallaba",L"road-east-wd-edfu"},
        {L"road-east-eg-gaza",L"road-east-eg-on"},
        {L"road-east-eg-gaza",L"road-east-eg-sile"},
        {L"road-east-eg-gaza",L"road-east-geo-four-eg-quseima-gaza"},
        {L"road-east-eg-gaza",L"road-east-lv-gaza"},
        {L"road-east-eg-gaza",L"road-east-lv-pelusium"},
        {L"road-east-eg-gaza",L"road-east-lv-return"},
        {L"road-east-eg-ghubari",L"road-east-eg-kellis"},
        {L"road-east-eg-ghubari",L"road-east-eg-kharga"},
        {L"road-east-eg-ghubari",L"road-east-eg-lycopolis"},
        {L"road-east-eg-ghubari",L"road-east-wd-amur"},
        {L"road-east-eg-gypsaria",L"road-east-geo-four-eg-ajrud"},
        {L"road-east-eg-gypsaria",L"road-east-geo-four-eg-uvda"},
        {L"road-east-eg-hadriana",L"road-east-eg-nilebank"},
        {L"road-east-eg-hermonthis",L"road-east-eg-syene"},
        {L"road-east-eg-hermonthis",L"road-east-eg-tentira"},
        {L"road-east-eg-hermonthis",L"road-east-geo-span-four-eg-thebes-banks"},
        {L"road-east-eg-hermonthis",L"road-east-wd-esna"},
        {L"road-east-eg-hero",L"road-east-eg-memphis"},
        {L"road-east-eg-hero",L"road-east-eg-on"},
        {L"road-east-eg-hero",L"road-east-eg-sile"},
        {L"road-east-eg-kellis",L"road-east-eg-qasr"},
        {L"road-east-eg-kellis",L"road-east-eg-tawil"},
        {L"road-east-eg-kharga",L"road-east-eg-lycopolis"},
        {L"road-east-eg-kharga",L"road-east-wd-amur"},
        {L"road-east-eg-kharga",L"road-east-wd-kysis"},
        {L"road-east-eg-kurkur",L"road-east-eg-nubia"},
        {L"road-east-eg-kurkur",L"road-east-eg-syene"},
        {L"road-east-eg-kurkur",L"road-east-geo-span-four-eg-syene-banks"},
        {L"road-east-eg-letopolis",L"road-east-eg-oxy"},
        {L"road-east-eg-letopolis",L"road-east-eg-return"},
        {L"road-east-eg-letopolis",L"road-east-geo-span-four-eg-memphis-bank"},
        {L"road-east-eg-lycopolis",L"road-east-eg-lycus"},
        {L"road-east-eg-lycopolis",L"road-east-geo-four-eg-kharga-labakha"},
        {L"road-east-eg-lycopolis",L"road-east-geo-four-eg-kharga-scarp"},
        {L"road-east-eg-lycopolis",L"road-east-geo-four-eg-kharga-teir"},
        {L"road-east-eg-lycopolis",L"road-east-wd-amur"},
        {L"road-east-eg-lycus",L"road-east-eg-oxy"},
        {L"road-east-eg-lycus",L"road-east-eg-tawil"},
        {L"road-east-eg-lycus",L"road-east-eg-tentira"},
        {L"road-east-eg-lycus",L"road-east-wd-oxy"},
        {L"road-east-eg-memphis",L"road-east-eg-nilebank"},
        {L"road-east-eg-memphis",L"road-east-eg-on"},
        {L"road-east-eg-memphis",L"road-east-geo-span-four-eg-memphis-bank"},
        {L"road-east-eg-nilebank",L"road-east-geo-span-four-eg-memphis-bank"},
        {L"road-east-eg-nubia",L"road-east-eg-pselchis"},
        {L"road-east-eg-nubia",L"road-east-eg-syene"},
        {L"road-east-eg-nubia",L"road-east-geo-span-four-eg-syene-banks"},
        {L"road-east-eg-on",L"road-east-eg-sile"},
        {L"road-east-eg-oxy",L"road-east-eg-return"},
        {L"road-east-eg-oxy",L"road-east-geo-span-four-eg-memphis-bank"},
        {L"road-east-eg-oxy",L"road-east-wd-oxy"},
        {L"road-east-eg-paraetonium",L"road-east-eg-qara"},
        {L"road-east-eg-paraetonium",L"road-east-eg-sollum"},
        {L"road-east-eg-qara",L"road-east-eg-return"},
        {L"road-east-eg-qasr",L"road-east-eg-tawil"},
        {L"road-east-eg-return",L"road-east-geo-span-four-eg-memphis-bank"},
        {L"road-east-eg-syene",L"road-east-geo-span-four-eg-syene-banks"},
        {L"road-east-eg-syene",L"road-east-wd-edfu"},
        {L"road-east-eg-syene",L"road-east-wd-esna"},
        {L"road-east-eg-tentira",L"road-east-wd-panopolis"},
        {L"road-east-eg-thebes",L"road-east-geo-span-four-eg-syene-banks"},
        {L"road-east-eg-thebes",L"road-east-geo-span-four-eg-thebes-banks"},
        {L"road-east-geo-four-aspendus",L"road-east-lv-aspendus"},
        {L"road-east-geo-four-bayir-maan",L"road-east-geo-four-bayir-sirhan"},
        {L"road-east-geo-four-bayir-maan",L"road-east-geo-four-maan-ayl"},
        {L"road-east-geo-four-carian-foot",L"road-east-lv-carian"},
        {L"road-east-geo-four-carian-ridge",L"road-east-lv-carian"},
        {L"road-east-geo-four-cayster",L"road-east-lv-ephesus"},
        {L"road-east-geo-four-eg-ajrud",L"road-east-geo-four-eg-qudeirat"},
        {L"road-east-geo-four-eg-ajrud",L"road-east-geo-four-eg-uvda"},
        {L"road-east-geo-four-eg-ajrud",L"road-east-sinai-ajrud"},
        {L"road-east-geo-four-eg-bardawil",L"road-east-lv-pelusium"},
        {L"road-east-geo-four-eg-horeb",L"road-east-sinai-horeb"},
        {L"road-east-geo-four-eg-kharga-labakha",L"road-east-wd-labakha"},
        {L"road-east-geo-four-eg-kharga-scarp",L"road-east-wd-corridor"},
        {L"road-east-geo-four-eg-kharga-teir",L"road-east-wd-sumayra"},
        {L"road-east-geo-four-eg-moa",L"road-east-geo-four-eg-yotvata"},
        {L"road-east-geo-four-eg-moa",L"road-east-sinai-shaharut"},
        {L"road-east-geo-four-eg-nasb",L"road-east-sinai-nasb"},
        {L"road-east-geo-four-eg-qudeirat",L"road-east-geo-four-eg-quseima-gaza"},
        {L"road-east-geo-four-eg-qudeirat",L"road-east-sinai-ajrud"},
        {L"road-east-geo-four-eg-qudeirat",L"road-east-sinai-qudeirat"},
        {L"road-east-geo-four-eg-quseima-gaza",L"road-east-lv-gaza"},
        {L"road-east-geo-four-eg-quseima-gaza",L"road-east-lv-pelusium"},
        {L"road-east-geo-four-eg-quseima-gaza",L"road-east-lv-return"},
        {L"road-east-geo-four-eg-quseima-gaza",L"road-east-sinai-qudeirat"},
        {L"road-east-geo-four-eg-uvda",L"road-east-sinai-uvda"},
        {L"road-east-geo-four-eg-yotvata",L"road-east-sinai-shaharut"},
        {L"road-east-geo-four-gates",L"road-east-lv-gates"},
        {L"road-east-geo-four-gordion",L"road-east-lv-gordion"},
        {L"road-east-geo-four-hermus",L"road-east-lv-hermus"},
        {L"road-east-geo-four-issus",L"road-east-lv-issus"},
        {L"road-east-geo-four-milyas",L"road-east-lv-lycia"},
        {L"road-east-geo-four-milyas",L"road-east-lv-phaselis"},
        {L"road-east-geo-four-phaselis",L"road-east-lv-phaselis"},
        {L"road-east-geo-four-sagalassus",L"road-east-lv-sagalassus"},
        {L"road-east-geo-four-salt-basin",L"road-east-lv-halys"},
        {L"road-east-geo-irn-fariman",L"road-east-up-neyshabur"},
        {L"road-east-geo-irn-gangush-first",L"road-east-ir-gangush-east"},
        {L"road-east-geo-irn-gangush-rim",L"road-east-ir-gangush-west"},
        {L"road-east-geo-irn-gangush-second",L"road-east-geo-irn-gangush-second-rim"},
        {L"road-east-geo-irn-gangush-second",L"road-east-ir-gangush-northwest"},
        {L"road-east-geo-irn-gangush-second-rim",L"road-east-geo-irn-gangush-second-west"},
        {L"road-east-geo-irn-gangush-second-rim",L"road-east-ir-gangush-northwest"},
        {L"road-east-geo-irn-gangush-second-west",L"road-east-ir-gangush-northwest"},
        {L"road-east-geo-irn-gangush-third",L"road-east-ir-gangush-southwest"},
        {L"road-east-geo-irn-gorgan",L"road-east-up-neka"},
        {L"road-east-geo-irn-neka",L"road-east-up-neka"},
        {L"road-east-geo-irn-nisa",L"road-east-ir-nisa"},
        {L"road-east-geo-irn-nisa",L"road-east-up-kashaf"},
        {L"road-east-geo-irn-northern-media",L"road-east-ir-median-north"},
        {L"road-east-geo-irn-salt",L"road-east-ir-gachin-qom"},
        {L"road-east-geo-irn-shahrud",L"road-east-ir-astauene"},
        {L"road-east-geo-irn-shahrud",L"road-east-ir-hyrkania"},
        {L"road-east-geo-irn-shahrud",L"road-east-ir-taq-shahrud"},
        {L"road-east-geo-irn-shahrud",L"road-east-up-neka"},
        {L"road-east-geo-irn-shahrud",L"road-east-up-sabzevar"},
        {L"road-east-geo-irs-arzan",L"road-east-gt-arzan"},
        {L"road-east-geo-irs-arzan",L"road-east-ir-tamukkan-mian"},
        {L"road-east-geo-irs-arzan",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-geo-irs-arzan2",L"road-east-gt-arzan"},
        {L"road-east-geo-irs-arzan2",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-geo-irs-beyza",L"road-east-gt-beyza"},
        {L"road-east-geo-irs-beyza",L"road-east-gt-layleh"},
        {L"road-east-geo-irs-fars-dalaki",L"road-east-ir-fars-dalaki"},
        {L"road-east-geo-irs-fars-moshir",L"road-east-geo-span-iri-tamukkan-dalaki"},
        {L"road-east-geo-irs-fars-moshir",L"road-east-ir-fars-moshir"},
        {L"road-east-geo-irs-gabiene",L"road-east-ir-gabiene"},
        {L"road-east-geo-irs-kabas",L"road-east-ir-kabas"},
        {L"road-east-geo-irs-kur",L"road-east-ir-kur"},
        {L"road-east-geo-irs-marvdasht",L"road-east-gt-beyza"},
        {L"road-east-geo-irs-marvdasht",L"road-east-gt-marvdasht"},
        {L"road-east-geo-irs-marvdasht",L"road-east-gt-zarqan"},
        {L"road-east-geo-irs-northern",L"road-east-gt-meyran"},
        {L"road-east-geo-irs-northern",L"road-east-ir-kur"},
        {L"road-east-geo-irs-paraetacene",L"road-east-ir-paraetacene"},
        {L"road-east-geo-irs-verge",L"road-east-ir-delijan"},
        {L"road-east-geo-irs-verge",L"road-east-ir-gabiene"},
        {L"road-east-geo-irs-verge",L"road-east-ir-gamarga"},
        {L"road-east-geo-irs-verge",L"road-east-ir-median-uplands"},
        {L"road-east-geo-irs-verge",L"road-east-ir-paraetacene"},
        {L"road-east-geo-mes-afar-east",L"road-east-geo-mes-afar-spring"},
        {L"road-east-geo-mes-afar-east",L"road-east-mes-afar-abu-marya"},
        {L"road-east-geo-mes-afar-east",L"road-east-mes-afar-foothills"},
        {L"road-east-geo-mes-afar-east",L"road-east-mes-gaulat-afar"},
        {L"road-east-geo-mes-afar-east",L"road-east-mes-sinu-vicat"},
        {L"road-east-geo-mes-afar-spring",L"road-east-mes-afar-abu-marya"},
        {L"road-east-geo-mes-afar-spring",L"road-east-mes-afar-foothills"},
        {L"road-east-geo-mes-afar-spring",L"road-east-mes-gaulat-afar"},
        {L"road-east-geo-mes-afar-spring",L"road-east-mes-sinu-vicat"},
        {L"road-east-geo-mes-afar-west",L"road-east-mes-afar-foothills"},
        {L"road-east-geo-mes-apamea",L"road-east-mes-apamea"},
        {L"road-east-geo-mes-apamea",L"road-east-mes-seriane"},
        {L"road-east-geo-mes-ashur-east",L"road-east-mes-hatra-ashur"},
        {L"road-east-geo-mes-ashur-west",L"road-east-mes-hatra-ashur"},
        {L"road-east-geo-mes-ashur-westbank",L"road-east-mes-ashur-tabira"},
        {L"road-east-geo-mes-ashur-westbank",L"road-east-mes-hatra-ashur-foietta"},
        {L"road-east-geo-mes-dera",L"road-east-geo-mes-dera-steppe"},
        {L"road-east-geo-mes-dera",L"road-east-mes-hatra-dera"},
        {L"road-east-geo-mes-dera-steppe",L"road-east-mes-hatra-dera"},
        {L"road-east-geo-mes-dera-steppe",L"road-east-mes-hatra-northwest-forks"},
        {L"road-east-geo-mes-desert-dura",L"road-east-mes-desert-dura"},
        {L"road-east-geo-mes-hanu",L"road-east-geo-mes-narinjuk"},
        {L"road-east-geo-mes-hanu",L"road-east-mes-gaulat-singara"},
        {L"road-east-geo-mes-hanu",L"road-east-mes-hanu-sinjar"},
        {L"road-east-geo-mes-hanu",L"road-east-mes-karsi"},
        {L"road-east-geo-mes-hanu",L"road-east-mes-karsi-gorge"},
        {L"road-east-geo-mes-hanu",L"road-east-mes-singara"},
        {L"road-east-geo-mes-kalhu-east",L"road-east-mes-kalhu-gates"},
        {L"road-east-geo-mes-kalhu-east",L"road-east-mes-kalhu-quwair"},
        {L"road-east-geo-mes-makhul",L"road-east-mes-hatra-makhul"},
        {L"road-east-geo-mes-narinjuk",L"road-east-mes-gaulat-singara"},
        {L"road-east-geo-mes-narinjuk",L"road-east-mes-hanu-sinjar"},
        {L"road-east-geo-mes-narinjuk",L"road-east-mes-karsi"},
        {L"road-east-geo-mes-narinjuk",L"road-east-mes-karsi-gorge"},
        {L"road-east-geo-mes-narinjuk",L"road-east-mes-singara"},
        {L"road-east-geo-mes-qaara",L"road-east-mes-qaara"},
        {L"road-east-geo-mes-qaara-south",L"road-east-mes-hit"},
        {L"road-east-geo-mes-qaara-south",L"road-east-mes-narmalcha"},
        {L"road-east-geo-mes-qaara-south",L"road-east-mes-qaara"},
        {L"road-east-geo-mid-abrat",L"road-east-mes-abrat-forks"},
        {L"road-east-geo-mid-abrat",L"road-east-mes-gaulat-afar"},
        {L"road-east-geo-mid-balawat",L"road-east-mes-balawat-kilizu"},
        {L"road-east-geo-mid-balawat",L"road-east-mes-kalhu-gates"},
        {L"road-east-geo-mid-balawat",L"road-east-mes-nineveh-balawat"},
        {L"road-east-geo-mid-huwaish",L"road-east-mes-hatra-saadya"},
        {L"road-east-geo-mid-huwaish",L"road-east-mes-huwaish"},
        {L"road-east-geo-mid-huwaish",L"road-east-mes-huwaish-high"},
        {L"road-east-geo-mid-huwaish-high",L"road-east-mes-huwaish-high"},
        {L"road-east-geo-mid-iri-badghis",L"road-east-ir-badghis"},
        {L"road-east-geo-mid-iri-median-uplands",L"road-east-geo-mid-khorheh"},
        {L"road-east-geo-mid-iri-median-uplands",L"road-east-ir-median-uplands"},
        {L"road-east-geo-mid-iri-seymareh",L"road-east-ir-seymareh"},
        {L"road-east-geo-mid-iri-zagros",L"road-east-ir-zagros"},
        {L"road-east-geo-mid-iri-zagros",L"road-east-ir-zal-bridges"},
        {L"road-east-geo-mid-isdere",L"road-east-mes-arbela-babylon"},
        {L"road-east-geo-mid-isdere",L"road-east-mes-ashur-isdere"},
        {L"road-east-geo-mid-karsi",L"road-east-mes-karsi"},
        {L"road-east-geo-mid-karsi",L"road-east-mes-karsi-gorge"},
        {L"road-east-geo-mid-khorheh",L"road-east-ir-median-uplands"},
        {L"road-east-geo-mid-khorheh",L"road-east-ir-qom-khorheh"},
        {L"road-east-geo-mid-kotur",L"road-east-geo-mid-pagan"},
        {L"road-east-geo-mid-mespila",L"road-east-lv-navkur"},
        {L"road-east-geo-mid-yanisar",L"road-east-ir-hyrkania"},
        {L"road-east-geo-mid-yanisar",L"road-east-ir-tagae"},
        {L"road-east-geo-span-arbela-babylon",L"road-east-mes-arbela-babylon"},
        {L"road-east-geo-span-arbela-babylon",L"road-east-mes-sippar"},
        {L"road-east-geo-span-babylon-susa",L"road-east-mes-babylon-susa"},
        {L"road-east-geo-span-balawat-kilizu",L"road-east-mes-balawat-kilizu"},
        {L"road-east-geo-span-diyala",L"road-east-mes-diyala"},
        {L"road-east-geo-span-dura",L"road-east-mes-dura"},
        {L"road-east-geo-span-four-eg-ghaba",L"road-east-sinai-horus"},
        {L"road-east-geo-span-four-eg-lagoon",L"road-east-sinai-horus"},
        {L"road-east-geo-span-four-halys",L"road-east-lv-halys"},
        {L"road-east-geo-span-four-latmian",L"road-east-lv-carian"},
        {L"road-east-geo-span-four-latmian",L"road-east-lv-miletus"},
        {L"road-east-geo-span-four-mallus",L"road-east-lv-mallus"},
        {L"road-east-geo-span-four-side",L"road-east-lv-side"},
        {L"road-east-geo-span-four-xanthus",L"road-east-lv-lycia"},
        {L"road-east-geo-span-hierapolis",L"road-east-lv-nisibis"},
        {L"road-east-geo-span-hierapolis",L"road-east-mes-hierapolis"},
        {L"road-east-geo-span-iri-ardal-farsan",L"road-east-ir-ardal-farsan"},
        {L"road-east-geo-span-iri-gabiene-desert",L"road-east-ir-gabiene-desert"},
        {L"road-east-geo-span-iri-karun-uplands",L"road-east-ir-karun-uplands"},
        {L"road-east-geo-span-iri-kur",L"road-east-ir-kur"},
        {L"road-east-geo-span-iri-sarakhs",L"road-east-ir-hari"},
        {L"road-east-geo-span-iri-sarakhs",L"road-east-ir-sarakhs"},
        {L"road-east-geo-span-iri-tamukkan-dalaki",L"road-east-ir-fars-dalaki"},
        {L"road-east-geo-span-iri-tamukkan-dalaki",L"road-east-ir-fars-komaraj"},
        {L"road-east-geo-span-iri-tamukkan-dalaki",L"road-east-ir-fars-moshir"},
        {L"road-east-geo-span-iri-tamukkan-dalaki",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-geo-span-kalhu-quwair",L"road-east-mes-arbela-plain"},
        {L"road-east-geo-span-kalhu-quwair",L"road-east-mes-kalhu-quwair"},
        {L"road-east-geo-span-larissa",L"road-east-mes-larissa"},
        {L"road-east-geo-span-narmalcha",L"road-east-mes-narmalcha"},
        {L"road-east-geo-span-royal-zab",L"road-east-mes-royal-zab"},
        {L"road-east-geo-span-sippar",L"road-east-mes-sippar"},
        {L"road-east-gt-arzan",L"road-east-gt-shapur"},
        {L"road-east-gt-arzan",L"road-east-gt-zarqan"},
        {L"road-east-gt-arzan",L"road-east-ir-fars-kavar"},
        {L"road-east-gt-arzan",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-gt-arzan",L"road-east-ir-tamukkan-mian"},
        {L"road-east-gt-arzan",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-gt-beyza",L"road-east-gt-zarqan"},
        {L"road-east-gt-haftgel",L"road-east-ir-hidali"},
        {L"road-east-gt-haftgel",L"road-east-ir-malamir"},
        {L"road-east-gt-haftgel",L"road-east-ir-susiana"},
        {L"road-east-gt-haftgel",L"road-east-ir-uxian"},
        {L"road-east-gt-layleh",L"road-east-gt-shapur"},
        {L"road-east-gt-layleh",L"road-east-ir-fars-nurabad"},
        {L"road-east-gt-layleh",L"road-east-ir-kur"},
        {L"road-east-gt-layleh",L"road-east-ir-mamasani"},
        {L"road-east-gt-marvdasht",L"road-east-ir-borida"},
        {L"road-east-gt-marvdasht",L"road-east-ir-cyrus"},
        {L"road-east-gt-marvdasht",L"road-east-ir-kur"},
        {L"road-east-gt-marvdasht",L"road-east-ir-paraetacene"},
        {L"road-east-gt-shapur",L"road-east-ir-fars-nurabad"},
        {L"road-east-gt-shapur",L"road-east-ir-kur"},
        {L"road-east-gt-shapur",L"road-east-ir-mamasani"},
        {L"road-east-gt-shapur",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-gt-shapur",L"road-east-ir-tamukkan-mian"},
        {L"road-east-gt-zarqan",L"road-east-ir-fars-kavar"},
        {L"road-east-gt-zarqan",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-ir-abhar-zanjan",L"road-east-ir-median-north"},
        {L"road-east-ir-abhar-zanjan",L"road-east-ir-qazvin-ray"},
        {L"road-east-ir-abivard",L"road-east-ir-margiana"},
        {L"road-east-ir-abivard",L"road-east-ir-nisa"},
        {L"road-east-ir-ahuan",L"road-east-ir-aradan"},
        {L"road-east-ir-ahuan",L"road-east-ir-astauene"},
        {L"road-east-ir-ahuan",L"road-east-ir-comisena"},
        {L"road-east-ir-ahuan",L"road-east-ir-firuzkuh"},
        {L"road-east-ir-ahuan",L"road-east-ir-shamshir"},
        {L"road-east-ir-ahuan",L"road-east-ir-tagae"},
        {L"road-east-ir-alvand",L"road-east-ir-asadabad"},
        {L"road-east-ir-alvand",L"road-east-ir-bisotun"},
        {L"road-east-ir-alvand",L"road-east-ir-ganjnameh"},
        {L"road-east-ir-alvand",L"road-east-ir-media"},
        {L"road-east-ir-alvand",L"road-east-ir-median-north"},
        {L"road-east-ir-alvand",L"road-east-ir-median-uplands"},
        {L"road-east-ir-alvand",L"road-east-ir-stations-media"},
        {L"road-east-ir-alvand",L"road-east-ir-zagros"},
        {L"road-east-ir-arachotus",L"road-east-ir-ghazni"},
        {L"road-east-ir-arachotus",L"road-east-ir-helmand"},
        {L"road-east-ir-aradan",L"road-east-ir-charax"},
        {L"road-east-ir-aradan",L"road-east-ir-comisena"},
        {L"road-east-ir-aradan",L"road-east-ir-firuzkuh"},
        {L"road-east-ir-aradan",L"road-east-ir-stations-gates"},
        {L"road-east-ir-ardal-farsan",L"road-east-ir-borujen"},
        {L"road-east-ir-ardal-farsan",L"road-east-ir-chaharmahal"},
        {L"road-east-ir-ardal-farsan",L"road-east-ir-karun-uplands"},
        {L"road-east-ir-ardalan",L"road-east-ir-asadabad"},
        {L"road-east-ir-ariana",L"road-east-ir-badghis"},
        {L"road-east-ir-ariana",L"road-east-ir-hari"},
        {L"road-east-ir-ariana",L"road-east-ir-zarang"},
        {L"road-east-ir-ariana",L"road-east-up-jam"},
        {L"road-east-ir-asadabad",L"road-east-ir-bisotun"},
        {L"road-east-ir-asadabad",L"road-east-ir-ganjnameh"},
        {L"road-east-ir-asadabad",L"road-east-ir-media"},
        {L"road-east-ir-asadabad",L"road-east-ir-median-north"},
        {L"road-east-ir-asadabad",L"road-east-ir-stations-media"},
        {L"road-east-ir-asadabad",L"road-east-ir-zagros"},
        {L"road-east-ir-astauene",L"road-east-ir-comisena"},
        {L"road-east-ir-astauene",L"road-east-ir-hyrkania"},
        {L"road-east-ir-astauene",L"road-east-ir-nisa"},
        {L"road-east-ir-astauene",L"road-east-ir-taq-shahrud"},
        {L"road-east-ir-astauene",L"road-east-up-neka"},
        {L"road-east-ir-astauene",L"road-east-up-sabzevar"},
        {L"road-east-ir-bactra",L"road-east-ir-badghis"},
        {L"road-east-ir-bactra",L"road-east-ir-drapsaca"},
        {L"road-east-ir-bactra",L"road-east-ir-oxus"},
        {L"road-east-ir-badghis",L"road-east-ir-hari"},
        {L"road-east-ir-badghis",L"road-east-up-jam"},
        {L"road-east-ir-bisotun",L"road-east-ir-stations-media"},
        {L"road-east-ir-bisotun",L"road-east-mes-zagros"},
        {L"road-east-ir-boluran",L"road-east-ir-paipol"},
        {L"road-east-ir-boluran",L"road-east-ir-seymareh"},
        {L"road-east-ir-boluran",L"road-east-ir-somaq"},
        {L"road-east-ir-boluran",L"road-east-ir-tarhan"},
        {L"road-east-ir-borida",L"road-east-ir-cyrus"},
        {L"road-east-ir-borida",L"road-east-ir-kur"},
        {L"road-east-ir-borida",L"road-east-ir-paraetacene"},
        {L"road-east-ir-borujen",L"road-east-ir-izadkhast"},
        {L"road-east-ir-borujen",L"road-east-ir-karun-uplands"},
        {L"road-east-ir-charax",L"road-east-ir-comisena"},
        {L"road-east-ir-charax",L"road-east-ir-firuzkuh"},
        {L"road-east-ir-charax",L"road-east-ir-media"},
        {L"road-east-ir-charax",L"road-east-ir-qazvin-ray"},
        {L"road-east-ir-charax",L"road-east-ir-ray-gachin"},
        {L"road-east-ir-charax",L"road-east-ir-stations-gates"},
        {L"road-east-ir-choga-kal",L"road-east-ir-karun-uplands"},
        {L"road-east-ir-choga-kal",L"road-east-ir-malamir"},
        {L"road-east-ir-choga-kal",L"road-east-ir-shami"},
        {L"road-east-ir-comisena",L"road-east-ir-stations-gates"},
        {L"road-east-ir-cyrus",L"road-east-ir-kabas"},
        {L"road-east-ir-cyrus",L"road-east-ir-kur"},
        {L"road-east-ir-cyrus",L"road-east-ir-paraetacene"},
        {L"road-east-ir-dalgan",L"road-east-ir-jaz-north"},
        {L"road-east-ir-dalgan",L"road-east-up-bampur"},
        {L"road-east-ir-delijan",L"road-east-ir-gamarga"},
        {L"road-east-ir-delijan",L"road-east-ir-median-uplands"},
        {L"road-east-ir-delijan",L"road-east-ir-paraetacene"},
        {L"road-east-ir-delijan",L"road-east-ir-qom-khorheh"},
        {L"road-east-ir-drapsaca",L"road-east-ir-oxus"},
        {L"road-east-ir-drapsaca",L"road-east-up-kunduz"},
        {L"road-east-ir-fars-dalaki",L"road-east-ir-fars-mashhad"},
        {L"road-east-ir-fars-dalaki",L"road-east-ir-fars-moshir"},
        {L"road-east-ir-fars-dalaki",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-ir-fars-joreh",L"road-east-ir-fars-khani-yek"},
        {L"road-east-ir-fars-joreh",L"road-east-ir-fars-komaraj"},
        {L"road-east-ir-fars-joreh",L"road-east-ir-fars-mashhad"},
        {L"road-east-ir-fars-joreh",L"road-east-ir-fars-nurabad"},
        {L"road-east-ir-fars-kavar",L"road-east-ir-fars-zanjiran"},
        {L"road-east-ir-fars-kavar",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-ir-fars-khani-yek",L"road-east-ir-fars-mashhad"},
        {L"road-east-ir-fars-khani-yek",L"road-east-ir-gur-west"},
        {L"road-east-ir-fars-komaraj",L"road-east-ir-fars-moshir"},
        {L"road-east-ir-fars-komaraj",L"road-east-ir-fars-nurabad"},
        {L"road-east-ir-fars-komaraj",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-ir-fars-moshir",L"road-east-ir-tamukkan-dalaki"},
        {L"road-east-ir-fars-nurabad",L"road-east-ir-kur"},
        {L"road-east-ir-fars-nurabad",L"road-east-ir-mamasani"},
        {L"road-east-ir-fars-zanjiran",L"road-east-ir-gur-north"},
        {L"road-east-ir-firuzkuh",L"road-east-ir-media"},
        {L"road-east-ir-firuzkuh",L"road-east-ir-qazvin-ray"},
        {L"road-east-ir-firuzkuh",L"road-east-ir-ray-gachin"},
        {L"road-east-ir-firuzkuh",L"road-east-ir-stations-gates"},
        {L"road-east-ir-gabiene-desert",L"road-east-ir-gamarga"},
        {L"road-east-ir-gabiene-desert",L"road-east-ir-paraetacene"},
        {L"road-east-ir-gachin-qom",L"road-east-ir-qom-kashan"},
        {L"road-east-ir-gachin-qom",L"road-east-ir-qom-khorheh"},
        {L"road-east-ir-gachin-qom",L"road-east-ir-ray-gachin"},
        {L"road-east-ir-gamarga",L"road-east-ir-median-uplands"},
        {L"road-east-ir-gamarga",L"road-east-ir-paraetacene"},
        {L"road-east-ir-gangush-south",L"road-east-ir-gangush-west"},
        {L"road-east-ir-ganjnameh",L"road-east-ir-media"},
        {L"road-east-ir-ganjnameh",L"road-east-ir-median-north"},
        {L"road-east-ir-ganjnameh",L"road-east-ir-stations-media"},
        {L"road-east-ir-ganjnameh",L"road-east-ir-zagros"},
        {L"road-east-ir-gashomar",L"road-east-ir-shapuri"},
        {L"road-east-ir-gashomar",L"road-east-ir-somaq"},
        {L"road-east-ir-ghazni",L"road-east-ir-kapisa"},
        {L"road-east-ir-gorgan-axis",L"road-east-ir-gorgan-lane"},
        {L"road-east-ir-gur-north",L"road-east-ir-gur-west"},
        {L"road-east-ir-hari",L"road-east-ir-margiana"},
        {L"road-east-ir-hari",L"road-east-ir-sarakhs"},
        {L"road-east-ir-hari",L"road-east-up-jam"},
        {L"road-east-ir-helmand",L"road-east-ir-zarang"},
        {L"road-east-ir-hidali",L"road-east-ir-malamir"},
        {L"road-east-ir-hidali",L"road-east-ir-mamasani"},
        {L"road-east-ir-hidali",L"road-east-ir-susiana"},
        {L"road-east-ir-hyrkania",L"road-east-up-neka"},
        {L"road-east-ir-iveh",L"road-east-ir-shami"},
        {L"road-east-ir-izadkhast",L"road-east-ir-kabas"},
        {L"road-east-ir-jaz-north",L"road-east-up-halil"},
        {L"road-east-ir-kapisa",L"road-east-up-panjshir"},
        {L"road-east-ir-karun",L"road-east-ir-susiana"},
        {L"road-east-ir-karun",L"road-east-ir-uxian"},
        {L"road-east-ir-karun-uplands",L"road-east-ir-malamir"},
        {L"road-east-ir-kashaf-east",L"road-east-ir-sarakhs"},
        {L"road-east-ir-kashaf-east",L"road-east-up-kashaf"},
        {L"road-east-ir-kur",L"road-east-ir-mamasani"},
        {L"road-east-ir-kur",L"road-east-ir-paraetacene"},
        {L"road-east-ir-malamir",L"road-east-ir-susiana"},
        {L"road-east-ir-margiana",L"road-east-ir-sarakhs"},
        {L"road-east-ir-media",L"road-east-ir-median-north"},
        {L"road-east-ir-media",L"road-east-ir-qazvin-ray"},
        {L"road-east-ir-media",L"road-east-ir-ray-gachin"},
        {L"road-east-ir-media",L"road-east-ir-stations-gates"},
        {L"road-east-ir-media",L"road-east-ir-stations-media"},
        {L"road-east-ir-media",L"road-east-ir-zagros"},
        {L"road-east-ir-median-north",L"road-east-ir-qazvin-ray"},
        {L"road-east-ir-median-north",L"road-east-ir-stations-media"},
        {L"road-east-ir-median-north",L"road-east-ir-zagros"},
        {L"road-east-ir-median-uplands",L"road-east-ir-paraetacene"},
        {L"road-east-ir-median-uplands",L"road-east-ir-zagros"},
        {L"road-east-ir-neka-sari",L"road-east-ir-shamshir"},
        {L"road-east-ir-neka-sari",L"road-east-up-neka"},
        {L"road-east-ir-nisa",L"road-east-up-kashaf"},
        {L"road-east-ir-paipol",L"road-east-ir-rumeshkan"},
        {L"road-east-ir-paipol",L"road-east-ir-somaq"},
        {L"road-east-ir-paipol",L"road-east-ir-tarhan"},
        {L"road-east-ir-qazvin-ray",L"road-east-ir-ray-gachin"},
        {L"road-east-ir-qazvin-ray",L"road-east-ir-stations-gates"},
        {L"road-east-ir-qom-kashan",L"road-east-ir-qom-khorheh"},
        {L"road-east-ir-ray-gachin",L"road-east-ir-stations-gates"},
        {L"road-east-ir-rumeshkan",L"road-east-ir-tarhan"},
        {L"road-east-ir-rumeshkan",L"road-east-ir-zal-bridges"},
        {L"road-east-ir-seymareh",L"road-east-ir-shirin-ivan"},
        {L"road-east-ir-seymareh",L"road-east-ir-tarhan"},
        {L"road-east-ir-shami",L"road-east-ir-tisiyun"},
        {L"road-east-ir-shamshir",L"road-east-ir-tagae"},
        {L"road-east-ir-shamshir",L"road-east-ir-tapuria"},
        {L"road-east-ir-shamshir",L"road-east-ir-taq-shahrud"},
        {L"road-east-ir-shamshir",L"road-east-ir-taq-west"},
        {L"road-east-ir-shamshir",L"road-east-up-neka"},
        {L"road-east-ir-shapuri",L"road-east-ir-somaq"},
        {L"road-east-ir-shapuri",L"road-east-ir-zagros"},
        {L"road-east-ir-shirin-ivan",L"road-east-mes-diyala"},
        {L"road-east-ir-shirin-ivan",L"road-east-mes-zagros"},
        {L"road-east-ir-stations-media",L"road-east-ir-zagros"},
        {L"road-east-ir-susa-zal",L"road-east-ir-susiana"},
        {L"road-east-ir-susa-zal",L"road-east-ir-zagros"},
        {L"road-east-ir-susa-zal",L"road-east-ir-zal-bridges"},
        {L"road-east-ir-susa-zal",L"road-east-mes-babylon-susa"},
        {L"road-east-ir-susa-zal",L"road-east-mes-susa-opis"},
        {L"road-east-ir-susa-zal",L"road-east-mes-susa-royal"},
        {L"road-east-ir-susiana",L"road-east-ir-uxian"},
        {L"road-east-ir-susiana",L"road-east-ir-zagros"},
        {L"road-east-ir-susiana",L"road-east-mes-babylon-susa"},
        {L"road-east-ir-susiana",L"road-east-mes-susa-opis"},
        {L"road-east-ir-susiana",L"road-east-mes-susa-royal"},
        {L"road-east-ir-tagae",L"road-east-ir-tapuria"},
        {L"road-east-ir-tagae",L"road-east-up-neka"},
        {L"road-east-ir-tamukkan-dalaki",L"road-east-ir-tamukkan-mian"},
        {L"road-east-ir-tamukkan-mian",L"road-east-ir-tamukkan-zenian"},
        {L"road-east-ir-taq-shahrud",L"road-east-ir-taq-west"},
        {L"road-east-ir-taq-shahrud",L"road-east-up-sabzevar"},
        {L"road-east-ir-zagros",L"road-east-ir-zal-bridges"},
        {L"road-east-ir-zagros",L"road-east-mes-babylon-susa"},
        {L"road-east-ir-zagros",L"road-east-mes-susa-opis"},
        {L"road-east-ir-zagros",L"road-east-mes-susa-royal"},
        {L"road-east-lv-ancyra",L"road-east-lv-gordion"},
        {L"road-east-lv-ancyra",L"road-east-lv-halys"},
        {L"road-east-lv-ascania",L"road-east-lv-gordion"},
        {L"road-east-lv-ascania",L"road-east-lv-sagalassus"},
        {L"road-east-lv-aspendus",L"road-east-lv-phaselis"},
        {L"road-east-lv-aspendus",L"road-east-lv-side"},
        {L"road-east-lv-aspendus",L"road-east-lv-termessus"},
        {L"road-east-lv-carian",L"road-east-lv-miletus"},
        {L"road-east-lv-carian",L"road-east-lv-myndus"},
        {L"road-east-lv-dascylium",L"road-east-lv-granicus"},
        {L"road-east-lv-dascylium",L"road-east-lv-hermus"},
        {L"road-east-lv-ephesus",L"road-east-lv-hermus"},
        {L"road-east-lv-ephesus",L"road-east-lv-miletus"},
        {L"road-east-lv-gates",L"road-east-lv-halys"},
        {L"road-east-lv-gates",L"road-east-lv-mallus"},
        {L"road-east-lv-gates",L"road-east-lv-soli"},
        {L"road-east-lv-gaza",L"road-east-lv-pelusium"},
        {L"road-east-lv-gaza",L"road-east-lv-return"},
        {L"road-east-lv-gaza",L"road-east-lv-sidon"},
        {L"road-east-lv-granicus",L"road-east-lv-hermus"},
        {L"road-east-lv-granicus",L"road-east-lv-troad"},
        {L"road-east-lv-issus",L"road-east-lv-mallus"},
        {L"road-east-lv-issus",L"road-east-lv-marathus"},
        {L"road-east-lv-mallus",L"road-east-lv-soli"},
        {L"road-east-lv-marathus",L"road-east-lv-sidon"},
        {L"road-east-lv-marathus",L"road-east-mes-ant-zeugma"},
        {L"road-east-lv-marathus",L"road-east-mes-antioch-beroea"},
        {L"road-east-lv-navkur",L"road-east-mes-arbela-plain"},
        {L"road-east-lv-navkur",L"road-east-mes-royal-zab"},
        {L"road-east-lv-nisibis",L"road-east-mes-balikh"},
        {L"road-east-lv-nisibis",L"road-east-mes-edessa"},
        {L"road-east-lv-nisibis",L"road-east-mes-harran"},
        {L"road-east-lv-nisibis",L"road-east-mes-hierapolis"},
        {L"road-east-lv-nisibis",L"road-east-mes-karsi"},
        {L"road-east-lv-nisibis",L"road-east-mes-singara"},
        {L"road-east-lv-pelusium",L"road-east-lv-return"},
        {L"road-east-lv-phaselis",L"road-east-lv-side"},
        {L"road-east-lv-phaselis",L"road-east-lv-termessus"},
        {L"road-east-lv-return",L"road-east-lv-sidon"},
        {L"road-east-lv-sagalassus",L"road-east-lv-termessus"},
        {L"road-east-lv-side",L"road-east-lv-termessus"},
        {L"road-east-lv-thapsacus",L"road-east-mes-antioch-beroea"},
        {L"road-east-lv-thapsacus",L"road-east-mes-apamea"},
        {L"road-east-lv-thapsacus",L"road-east-mes-dumeir"},
        {L"road-east-lv-thapsacus",L"road-east-mes-emesa"},
        {L"road-east-lv-thapsacus",L"road-east-mes-hierapolis"},
        {L"road-east-lv-thapsacus",L"road-east-mes-seriane"},
        {L"road-east-mes-abrat-forks",L"road-east-mes-afar-foothills"},
        {L"road-east-mes-abrat-forks",L"road-east-mes-sinu-vicat"},
        {L"road-east-mes-afar-abu-marya",L"road-east-mes-gaulat-afar"},
        {L"road-east-mes-afar-abu-marya",L"road-east-mes-nineveh-west"},
        {L"road-east-mes-afar-abu-marya",L"road-east-mes-sinu-vicat"},
        {L"road-east-mes-afar-foothills",L"road-east-mes-sinu-vicat"},
        {L"road-east-mes-anatho",L"road-east-mes-desert-dura"},
        {L"road-east-mes-anatho",L"road-east-mes-dura"},
        {L"road-east-mes-anatho",L"road-east-mes-hit"},
        {L"road-east-mes-ant-zeugma",L"road-east-mes-antioch-beroea"},
        {L"road-east-mes-ant-zeugma",L"road-east-mes-balikh"},
        {L"road-east-mes-antioch-beroea",L"road-east-mes-hierapolis"},
        {L"road-east-mes-antioch-beroea",L"road-east-mes-seriane"},
        {L"road-east-mes-apamea",L"road-east-mes-desert-dura"},
        {L"road-east-mes-apamea",L"road-east-mes-dumeir"},
        {L"road-east-mes-apamea",L"road-east-mes-emesa"},
        {L"road-east-mes-apamea",L"road-east-mes-qaara"},
        {L"road-east-mes-apamea",L"road-east-mes-seriane"},
        {L"road-east-mes-apamea",L"road-east-mes-sura"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-arbela-hiptunu"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-arbela-plain"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-arbela-trpa"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-babylon-susa"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-royal-zab"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-sippar"},
        {L"road-east-mes-arbela-babylon",L"road-east-mes-tigris-royal"},
        {L"road-east-mes-arbela-hiptunu",L"road-east-mes-arbela-plain"},
        {L"road-east-mes-arbela-hiptunu",L"road-east-mes-arbela-trpa"},
        {L"road-east-mes-arbela-hiptunu",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-arbela-hiptunu",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-arbela-hiptunu",L"road-east-mes-royal-zab"},
        {L"road-east-mes-arbela-plain",L"road-east-mes-arbela-trpa"},
        {L"road-east-mes-arbela-plain",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-arbela-plain",L"road-east-mes-nineveh-karmallis"},
        {L"road-east-mes-arbela-plain",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-arbela-plain",L"road-east-mes-royal-zab"},
        {L"road-east-mes-arbela-trpa",L"road-east-mes-balawat-kilizu"},
        {L"road-east-mes-arbela-trpa",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-arbela-trpa",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-arbela-trpa",L"road-east-mes-royal-zab"},
        {L"road-east-mes-ashur-tabira",L"road-east-mes-hatra-ashur"},
        {L"road-east-mes-babylon-bridge",L"road-east-mes-babylon-procession"},
        {L"road-east-mes-babylon-crossing",L"road-east-mes-babylon-procession"},
        {L"road-east-mes-babylon-east",L"road-east-mes-babylon-procession"},
        {L"road-east-mes-babylon-procession",L"road-east-mes-merkes-temple"},
        {L"road-east-mes-babylon-susa",L"road-east-mes-sippar"},
        {L"road-east-mes-babylon-susa",L"road-east-mes-susa-opis"},
        {L"road-east-mes-babylon-susa",L"road-east-mes-susa-royal"},
        {L"road-east-mes-balawat-kilizu",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-balawat-kilizu",L"road-east-mes-nineveh-balawat"},
        {L"road-east-mes-balikh",L"road-east-mes-callinicum"},
        {L"road-east-mes-balikh",L"road-east-mes-edessa"},
        {L"road-east-mes-balikh",L"road-east-mes-harran"},
        {L"road-east-mes-balikh",L"road-east-mes-hierapolis"},
        {L"road-east-mes-balikh",L"road-east-mes-singara"},
        {L"road-east-mes-callinicum",L"road-east-mes-dura"},
        {L"road-east-mes-desert-dura",L"road-east-mes-dumeir"},
        {L"road-east-mes-desert-dura",L"road-east-mes-dura"},
        {L"road-east-mes-desert-dura",L"road-east-mes-emesa"},
        {L"road-east-mes-desert-dura",L"road-east-mes-qaara"},
        {L"road-east-mes-desert-dura",L"road-east-mes-seriane"},
        {L"road-east-mes-desert-dura",L"road-east-mes-sura"},
        {L"road-east-mes-diyala",L"road-east-mes-narmalcha"},
        {L"road-east-mes-diyala",L"road-east-mes-opis"},
        {L"road-east-mes-diyala",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-diyala",L"road-east-mes-susa-royal"},
        {L"road-east-mes-diyala",L"road-east-mes-tigris-royal"},
        {L"road-east-mes-diyala",L"road-east-mes-zagros"},
        {L"road-east-mes-dumeir",L"road-east-mes-emesa"},
        {L"road-east-mes-dumeir",L"road-east-mes-qaara"},
        {L"road-east-mes-dumeir",L"road-east-mes-seriane"},
        {L"road-east-mes-dumeir",L"road-east-mes-sura"},
        {L"road-east-mes-edessa",L"road-east-mes-harran"},
        {L"road-east-mes-edessa",L"road-east-mes-hierapolis"},
        {L"road-east-mes-edessa",L"road-east-mes-karsi"},
        {L"road-east-mes-edessa",L"road-east-mes-singara"},
        {L"road-east-mes-emesa",L"road-east-mes-qaara"},
        {L"road-east-mes-emesa",L"road-east-mes-seriane"},
        {L"road-east-mes-emesa",L"road-east-mes-sura"},
        {L"road-east-mes-gaulat-afar",L"road-east-mes-gaulat-singara"},
        {L"road-east-mes-gaulat-afar",L"road-east-mes-sinu-vicat"},
        {L"road-east-mes-gaulat-singara",L"road-east-mes-karsi"},
        {L"road-east-mes-gaulat-singara",L"road-east-mes-karsi-gorge"},
        {L"road-east-mes-gaulat-singara",L"road-east-mes-singara"},
        {L"road-east-mes-hanu-sinjar",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-harran",L"road-east-mes-singara"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-ashur-foietta"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-dera"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-makhul"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-northwest-forks"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-ashur",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-dera"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-makhul"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-northwest-forks"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-saadya"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-ashur-foietta",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-dera",L"road-east-mes-hatra-makhul"},
        {L"road-east-mes-hatra-dera",L"road-east-mes-hatra-northwest-forks"},
        {L"road-east-mes-hatra-dera",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-hatra-dera",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-dera",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-makhul",L"road-east-mes-hatra-northwest-forks"},
        {L"road-east-mes-hatra-makhul",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-hatra-makhul",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-makhul",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-northwest-forks",L"road-east-mes-hatra-nw"},
        {L"road-east-mes-hatra-northwest-forks",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-northwest-forks",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-nw",L"road-east-mes-hatra-salt"},
        {L"road-east-mes-hatra-nw",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hatra-salt",L"road-east-mes-hatra-tharthar"},
        {L"road-east-mes-hierapolis",L"road-east-mes-seriane"},
        {L"road-east-mes-hierapolis",L"road-east-mes-singara"},
        {L"road-east-mes-hit",L"road-east-mes-narmalcha"},
        {L"road-east-mes-hit",L"road-east-mes-qaara"},
        {L"road-east-mes-huwaish",L"road-east-mes-huwaish-high"},
        {L"road-east-mes-kalhu-gates",L"road-east-mes-kalhu-quwair"},
        {L"road-east-mes-kalhu-gates",L"road-east-mes-nineveh-south"},
        {L"road-east-mes-kalhu-quwair",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-kalhu-quwair",L"road-east-mes-royal-zab"},
        {L"road-east-mes-karsi",L"road-east-mes-karsi-gorge"},
        {L"road-east-mes-karsi",L"road-east-mes-singara"},
        {L"road-east-mes-karsi-gorge",L"road-east-mes-singara"},
        {L"road-east-mes-khorsabad",L"road-east-mes-larissa"},
        {L"road-east-mes-khorsabad",L"road-east-mes-nineveh-halahhi"},
        {L"road-east-mes-larissa",L"road-east-mes-tigris-royal"},
        {L"road-east-mes-merkes-east",L"road-east-mes-merkes-east-block"},
        {L"road-east-mes-merkes-east",L"road-east-mes-merkes-south"},
        {L"road-east-mes-merkes-east",L"road-east-mes-merkes-temple"},
        {L"road-east-mes-merkes-east",L"road-east-mes-merkes-upper"},
        {L"road-east-mes-merkes-east-block",L"road-east-mes-merkes-south"},
        {L"road-east-mes-merkes-east-block",L"road-east-mes-merkes-temple"},
        {L"road-east-mes-merkes-flanks",L"road-east-mes-merkes-temple"},
        {L"road-east-mes-merkes-flanks",L"road-east-mes-merkes-upper"},
        {L"road-east-mes-merkes-south",L"road-east-mes-merkes-temple"},
        {L"road-east-mes-narmalcha",L"road-east-mes-qaara"},
        {L"road-east-mes-nineveh-billa",L"road-east-mes-nineveh-halahhi"},
        {L"road-east-mes-nineveh-nergal",L"road-east-mes-nineveh-tarbisu"},
        {L"road-east-mes-nineveh-west",L"road-east-mes-singara"},
        {L"road-east-mes-opis",L"road-east-mes-royal-arbela"},
        {L"road-east-mes-opis",L"road-east-mes-sippar"},
        {L"road-east-mes-opis",L"road-east-mes-susa-opis"},
        {L"road-east-mes-opis",L"road-east-mes-susa-royal"},
        {L"road-east-mes-opis",L"road-east-mes-tigris-royal"},
        {L"road-east-mes-qaara",L"road-east-mes-seriane"},
        {L"road-east-mes-qaara",L"road-east-mes-sura"},
        {L"road-east-mes-royal-arbela",L"road-east-mes-royal-zab"},
        {L"road-east-mes-royal-arbela",L"road-east-mes-susa-royal"},
        {L"road-east-mes-seriane",L"road-east-mes-sura"},
        {L"road-east-mes-sippar",L"road-east-mes-susa-opis"},
        {L"road-east-mes-susa-opis",L"road-east-mes-susa-royal"},
        {L"road-east-sinai-shaharut",L"road-east-sinai-uvda"},
        {L"road-east-up-andarab",L"road-east-up-kunduz"},
        {L"road-east-up-cophen",L"road-east-up-kunar"},
        {L"road-east-up-jam",L"road-east-up-neyshabur"},
        {L"road-east-up-jaxartes",L"road-east-up-maracanda"},
        {L"road-east-up-jaxartes",L"road-east-up-polytimetus"},
        {L"road-east-up-kech",L"road-east-up-kolwa"},
        {L"road-east-up-maracanda",L"road-east-up-polytimetus"},
        {L"road-east-up-maracanda",L"road-east-up-qarshi"},
        {L"road-east-up-neyshabur",L"road-east-up-sabzevar"},
        {L"road-east-wd-corridor",L"road-east-wd-gib"},
        {L"road-east-wd-corridor",L"road-east-wd-sumayra"},
        {L"road-east-wd-edfu",L"road-east-wd-esna"},
        {L"road-east-wd-edfu",L"road-east-wd-kysis"},
        {L"road-east-wd-esna",L"road-east-wd-kysis"},
        {L"road-east-wd-gib",L"road-east-wd-sumayra"},
        {L"road-east-wd-labakha",L"road-east-wd-sumayra"},
        {L"road-east-geo-span-four-he-pelusium",L"road-hellenistic-pelusium"},
        {L"road-east-geo-span-four-he-sipylus",L"road-hellenistic-sipylus"},
        {L"road-east-geo-four-he-tabai",L"road-hellenistic-tabai"},
        {L"road-east-geo-four-he-kibyra",L"road-hellenistic-kibyra"},
        {L"road-east-geo-four-he-didyma",L"road-hellenistic-didyma"},
    };
    for (auto [a,b] : junctions) connect(find(a),find(b));
}();
[&]() {
    static constexpr pair<const wchar_t*, const wchar_t*> terms[] = {
        {L"road-east-arabia-adraha",L"Adraha|Bostra"},
        {L"road-east-arabia-aila",L"Aila|Auara"},
        {L"road-east-arabia-araba",L"Moa|Petra"},
        {L"road-east-arabia-auara",L"Auara|Petra"},
        {L"road-east-arabia-bayir",L"Bayir"},
        {L"road-east-arabia-bostra-gerasa",L"Gerasa junction"},
        {L"road-east-arabia-dedan",L"Dedan|Hegra"},
        {L"road-east-arabia-dumat",L"Azraq|Bostra|Dumata"},
        {L"road-east-arabia-faw",L"Hima|Qaryat al-Faw"},
        {L"road-east-arabia-gaza",L"Gaza|Oboda"},
        {L"road-east-arabia-gerasa",L"Adraha|Philadelphia"},
        {L"road-east-arabia-hasa",L"Characmoba approach|Petra"},
        {L"road-east-arabia-hauran-east",L"Bostra|Damascus"},
        {L"road-east-arabia-hauran-west",L"Adraha|Damascus"},
        {L"road-east-arabia-hijaz",L"Hegra|Tabuk"},
        {L"road-east-arabia-hima",L"Hima|Najran"},
        {L"road-east-arabia-hofuf",L"Al-Kharj|Hofuf"},
        {L"road-east-arabia-layla",L"Al-Kharj|Layla|Qaryat al-Faw"},
        {L"road-east-arabia-madaba",L"Dibon|Philadelphia"},
        {L"road-east-arabia-marib",L"Marib|Timna"},
        {L"road-east-arabia-mudawwara",L"Tabuk|Udruh"},
        {L"road-east-arabia-mujib",L"Characmoba approach|Dibon"},
        {L"road-east-arabia-najran",L"Marib|Najran"},
        {L"road-east-arabia-phaena",L"Dionysias|Kisweh"},
        {L"road-east-arabia-qana",L"Qana|Shabwa"},
        {L"road-east-arabia-ramon",L"Moa|Oboda"},
        {L"road-east-arabia-shisr",L"Shisr|Sumhuram"},
        {L"road-east-arabia-tayma-dedan",L"Dedan|Tayma"},
        {L"road-east-arabia-tayma-north",L"Dumata|Tayma"},
        {L"road-east-arabia-thaj",L"Hofuf|Thaj"},
        {L"road-east-arabia-thantia",L"Bostra|Philadelphia"},
        {L"road-east-arabia-timna",L"Shabwa|Timna"},
        {L"road-east-arabia-udruh",L"Udruh"},
        {L"road-east-arabia-yathrib",L"Dedan|Yathrib"},
        {L"road-east-ca-ad-tigrim",L"Cizre area|Nisibis"},
        {L"road-east-ca-apsaros",L"Apsaros|Trapezus"},
        {L"road-east-ca-arat",L"Artaxata"},
        {L"road-east-ca-basaro",L"Satala"},
        {L"road-east-ca-chabala",L"Chabala|Mtskheta area"},
        {L"road-east-ca-charcha",L"Amida"},
        {L"road-east-ca-darial",L"Darial gorge|Mtskheta area"},
        {L"road-east-ca-dascusa",L"Melitene"},
        {L"road-east-ca-derbent",L"Darband"},
        {L"road-east-ca-dvin",L"Artaxata|Dvin|Mtskheta area"},
        {L"road-east-ca-edessa",L"Edessa"},
        {L"road-east-ca-eriza",L"Satala"},
        {L"road-east-ca-euphrates-bank",L"Euphrates|Melitene|Perre|Samosata"},
        {L"road-east-ca-goderdzi",L"Apsaros"},
        {L"road-east-ca-karin",L"Karin plain"},
        {L"road-east-ca-kentrites",L"Cizre area"},
        {L"road-east-ca-marand",L"Marand"},
        {L"road-east-ca-media",L"Ecbatana|Tabriz basin"},
        {L"road-east-ca-melitene",L"Melitene|Perre|Samosata"},
        {L"road-east-ca-mespila",L"Cizre area|Nineveh"},
        {L"road-east-ca-naxouana",L"Artaxata|Naxouana"},
        {L"road-east-ca-phasis",L"Sarapana"},
        {L"road-east-ca-sarapana",L"Mtskheta area|Sarapana|Surami Pass|Urbnisi"},
        {L"road-east-ca-sardebar",L"Amida|Nisibis"},
        {L"road-east-ca-tabriz",L"Marand|Tabriz basin"},
        {L"road-east-ca-tomisa",L"Colchis|Habibusagi|Kulluk|Masara|Mazara|Melitene|Tomisa"},
        {L"road-east-ca-trapezus",L"Trapezus"},
        {L"road-east-ca-upper-tigris",L"Amida|Arsinia|Coissa|Colchis|Corvilu|Hazar|Kulluk|Kurk|Maden|Melitene|Via Ergani|Via Gezin"},
        {L"road-east-ca-zeugma",L"Zeugma"},
        {L"road-east-ca-zigana",L"Satala|Trapezus|Zigana"},
        {L"road-east-cas-anzaf",L"Lower Anzaf|Tushpa|Upper Anzaf"},
        {L"road-east-cas-aqchay",L"Bastam|Qara Zia Eddin plain"},
        {L"road-east-cas-artaz",L"Artaxata"},
        {L"road-east-cas-ayanis",L"Ayanis"},
        {L"road-east-cas-bastam",L"Bastam|Khoy plain|Qara Zia Eddin plain"},
        {L"road-east-cas-korzut",L"Aliler|Kalecik|Körzüt|Tushpa"},
        {L"road-east-cas-kotur",L"Khoy plain|Qotur"},
        {L"road-east-cas-lowland",L"Caspian lowland"},
        {L"road-east-cas-pagan",L"Qotur|Tushpa|Yeşilalıç"},
        {L"road-east-cas-salmas",L"Salmas plain"},
        {L"road-east-cas-terek",L"Terek gorge"},
        {L"road-east-cas-urmia",L"Tabriz basin"},
        {L"road-east-eg-sikait",L"Nugrus|Sikait"},
        {L"road-east-geo-four-aspendus",L"Sillyon, Aspendus and the return to Perge|gap|modelled link"},
        {L"road-east-geo-four-bayir-dumata",L"Bostra and the Wadi Sirhan corridor|The three camps east of Bayir|gap|modelled link"},
        {L"road-east-geo-four-bayir-maan",L"Tabuk through Mudawwara to Udruh|The three camps east of Bayir|gap|modelled link"},
        {L"road-east-geo-four-bayir-sirhan",L"Bostra and the Wadi Sirhan corridor|The three camps east of Bayir|gap|modelled link"},
        {L"road-east-geo-four-carian-foot",L"Miletus towards Halicarnassus|gap|modelled link"},
        {L"road-east-geo-four-carian-ridge",L"Miletus towards Halicarnassus|gap|modelled link"},
        {L"road-east-geo-four-cayster",L"From Sardis across the valleys to Ephesus|gap|modelled link"},
        {L"road-east-geo-four-dhofar-ridge",L"Shisr and the Dhofar hinterland|gap|modelled link"},
        {L"road-east-geo-four-dumata-tayma",L"Dumata to Tayma|gap|modelled link"},
        {L"road-east-geo-four-dvin",L"Artaxata and Dvin towards Mtskheta|gap|modelled link"},
        {L"road-east-geo-four-eg-ajrud",L"Northwest from Aila towards Gypsaria|gap|modelled link"},
        {L"road-east-geo-four-eg-bardawil",L"Gaza and the approaches to Pelusium|gap|modelled link"},
        {L"road-east-geo-four-eg-horeb",L"A late antique descent from Jebel Musa|Aila to the Feiran oasis|gap|modelled link"},
        {L"road-east-geo-four-eg-kharga-labakha",L"Ayn al-Labakha and the plain junction|The high route between Dakhla and Kharga|gap|modelled link"},
        {L"road-east-geo-four-eg-kharga-scarp",L"The Asyut approach to Hibis|The northern descent into Kharga|gap|modelled link"},
        {L"road-east-geo-four-eg-kharga-teir",L"Gib and Sumayra to the plain|The Asyut approach to Hibis|gap|modelled link"},
        {L"road-east-geo-four-eg-moa",L"From Yotvata up the Shaharut ascent|Petra to Moa across the Arabah|gap|modelled link"},
        {L"road-east-geo-four-eg-nasb",L"Feiran to Clysma by the Gulf of Suez|The Wadi Nasb copper approach|gap|modelled link"},
        {L"road-east-geo-four-eg-qudeirat",L"The Kadesh Barnea oasis and the Gaza road|gap|modelled link"},
        {L"road-east-geo-four-eg-quseima-gaza",L"Gaza to Pelusium across northern Sinai|The Kadesh Barnea oasis and the Gaza road|gap|modelled link"},
        {L"road-east-geo-four-eg-uvda",L"Northwest from Aila towards Gypsaria|The Uvda trails towards the Gaza road|gap|modelled link"},
        {L"road-east-geo-four-eg-yotvata",L"Aila to the Feiran oasis|From Yotvata up the Shaharut ascent|gap|modelled link"},
        {L"road-east-geo-four-gates",L"Cappadocia to Tarsus through the Cilician Gates|gap|modelled link"},
        {L"road-east-geo-four-gordion",L"Celaenae and the approach to Gordion|gap|modelled link"},
        {L"road-east-geo-four-hajar-shabwa",L"Qana and the Hajar valley|gap|modelled link"},
        {L"road-east-geo-four-he-didyma",L"Processional approaches to Didyma|gap|modelled link"},
        {L"road-east-geo-four-he-kibyra",L"Tabai towards Kibyra|gap|modelled link"},
        {L"road-east-geo-four-he-tabai",L"Antioch to Tabai|gap|modelled link"},
        {L"road-east-geo-four-hegra-tabuk",L"Hegra towards Tabuk|gap|modelled link"},
        {L"road-east-geo-four-hegra-tayma",L"Dedan and Hegra|Tayma and Dedan in the Harran stele|gap|modelled link"},
        {L"road-east-geo-four-hermus",L"From the Granicus sector towards Sardis|gap|modelled link"},
        {L"road-east-geo-four-issus",L"The gulf road from Mallus to Myriandrus|gap|modelled link"},
        {L"road-east-geo-four-jawf-najran",L"Marib to the oasis of Najran|gap|modelled link"},
        {L"road-east-geo-four-kharj-hofuf",L"Al-Kharj and the Hofuf oasis|gap|modelled link"},
        {L"road-east-geo-four-korzut",L"From Artemita past Isumbo towards Bagauna|gap|modelled link"},
        {L"road-east-geo-four-maan-ayl",L"Petra to the wells at Auara|Tabuk through Mudawwara to Udruh|gap|modelled link"},
        {L"road-east-geo-four-milyas",L"Telmessus and the Xanthus valley|The shore north of Phaselis towards Perge|gap|modelled link"},
        {L"road-east-geo-four-phaselis",L"The shore north of Phaselis towards Perge|gap|modelled link"},
        {L"road-east-geo-four-sagalassus",L"Into Pisidia towards Sagalassus|gap|modelled link"},
        {L"road-east-geo-four-salt-basin",L"Ancyra and the Halys approaches|gap|modelled link"},
        {L"road-east-geo-four-sirhan",L"Bostra and the Wadi Sirhan corridor|gap|modelled link"},
        {L"road-east-geo-four-van-east",L"From Artemita past Isumbo towards Bagauna|gap|modelled link"},
        {L"road-east-geo-four-van-south",L"Southern shore of Lake Van towards Artemita|gap|modelled link"},
        {L"road-east-geo-four-yathrib-dedan",L"Yathrib towards Dedan|gap|modelled link"},
        {L"road-east-geo-four-zekari",L"Colchian approaches to the Phasis|From Apsaros towards the Goderdzi Pass|gap|modelled link"},
        {L"road-east-geo-irn-fariman",L"Fariman|Herat|Khorasan|Neyshabur|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gangush-first",L"Gangush|Gorgan Plain|Hollow ways|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gangush-rim",L"gap|modelled link"},
        {L"road-east-geo-irn-gangush-second",L"Gangush|Gorgan Plain|Hollow ways|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gangush-second-rim",L"Gangush|Gorgan Plain|Hollow ways|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gangush-second-west",L"Gangush|Gorgan Plain|Hollow ways|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gangush-third",L"Gangush|Gorgan Plain|Hollow ways|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-gorgan",L"Gorgan|Hyrcania|Neka|Zadracarta|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-neka",L"Gorgan|Hyrcania|Neka|Tagae|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-nisa",L"Astauene|Kopet Dagh|Nisa|Parthaunisa|Quchan|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-northern-media",L"Ecbatana|Hamadan|Media|Qazvin|Rhagae|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-salt",L"Dayr-e Gachin|Kaj|Qom|Ray|gap|modelled link|terrain model"},
        {L"road-east-geo-irn-shahrud",L"Alborz|Astarabad|Gorgan|Hyrcania|Qozloq|Shahrud|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-arzan",L"Arzan|Kazerun|Mian Kotal|Parmenion|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-arzan2",L"Arzan|Parmenion|Shiraz|Tamukkan|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-beyza",L"Ardakan|Beyza|Fahlian|Persian Gates|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-fars-dalaki",L"Borazjan|Bozpar|Dalaki|Tang-e Eram|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-fars-moshir",L"Borazjan|Dalaki|Khesht|Moshir|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-gabiene",L"Faridan|Gabiene|Isfahan|Paraetacene|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-kabas",L"Dehbid|Kabas|Pasargadae|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-kur",L"Kor|Kur|Mamasani|Persepolis|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-marvdasht",L"Kor|Marvdasht|Persepolis|Pulvar|Zarqan|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-northern",L"Ardakan|Komehr|Kor|Meyran|Yasuj|Zard Khun|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-paraetacene",L"Dehbid|Ecbatana|Fars|Paraetacene|gap|modelled link|terrain model"},
        {L"road-east-geo-irs-verge",L"Gabae|Gabiene|Isfahan|Zayandeh|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-afar-east",L"Ad Pontem|Khirbet Sheikh Ibrahim|Tell Afar|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-afar-spring",L"Ad Pontem|Ober Mella Yasim|Tell Afar|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-afar-west",L"Ober Mella Yasim|Tell Abrat al-Saghira|Tell Afar|Vicat|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-apamea",L"Apamea|Orontes|Palmyra|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-ashur-east",L"Ashur|Assur|Hatra|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-ashur-west",L"Ashur|Assur|Hatra|Sherqat|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-ashur-westbank",L"Ashur|Assur|Hatra|Tabira|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-dera",L"Hatra|Tell Dera|Tell Deradj|Tell Turkmaniah|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-dera-steppe",L"Hatra|Tell Dera|Tell Turkmaniah|Wadi Tharthar|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-desert-dura",L"Dura|Dura-Europos|Palmyra|Syrian steppe|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-hanu",L"Singara|Sinjar|Tell Hanu|Tell al-Hadhail|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-kalhu-east",L"Fort Shalmaneser|Gwer|Kalhu|Nimrud|Quwair|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-makhul",L"Hatra|Mak ul|Makhul|Tell Jedaydah|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-narinjuk",L"Narinjuk|Singara|Sinjar|Tell al-Hadhail|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-qaara",L"Hauran|Hit|Palmyra|Qaara|gap|modelled link|terrain model"},
        {L"road-east-geo-mes-qaara-south",L"Amij|Hit|Khabbaz|Kubaisah|Mheywer|Oumm as-Selabih|Palmyra|Qaara|Swab|gap|modelled link|terrain model"},
        {L"road-east-geo-mid-abrat",L"Short tracks around Tell Abrat al-Saghira|The caravan track north of Ain Sinu|gap|modelled link"},
        {L"road-east-geo-mid-balawat",L"Balawat and Kilizu on opposite sides of the Greater Zab|gap|modelled link"},
        {L"road-east-geo-mid-huwaish",L"A branch towards Tell Saadya al Gharbi|gap|modelled link"},
        {L"road-east-geo-mid-huwaish-high",L"gap|modelled link"},
        {L"road-east-geo-mid-iri-badghis",L"From the Herat oasis through Badghis|gap|modelled link"},
        {L"road-east-geo-mid-iri-median-uplands",L"The central plateau towards Ecbatana|gap|modelled link"},
        {L"road-east-geo-mid-iri-seymareh",L"Eyvan to the Seymareh gorge|gap|modelled link"},
        {L"road-east-geo-mid-iri-zagros",L"Susa and the Luristan shortcut|gap|modelled link"},
        {L"road-east-geo-mid-isdere",L"From Arbela south to Babylon|gap|modelled link"},
        {L"road-east-geo-mid-karsi",L"Nisibis towards Singara by Karsi|gap|modelled link"},
        {L"road-east-geo-mid-kentrites",L"Gordyene towards the Kentrites|gap|modelled link"},
        {L"road-east-geo-mid-khorheh",L"From Qom towards the Parthian estate at Khorheh|The central plateau towards Ecbatana|gap|modelled link"},
        {L"road-east-geo-mid-kotur",L"gap|modelled link"},
        {L"road-east-geo-mid-kotur-east",L"gap|modelled link"},
        {L"road-east-geo-mid-marand",L"Across the Araxes towards Marand and Lake Urmia|gap|modelled link"},
        {L"road-east-geo-mid-media",L"The Tabriz basin towards Ecbatana|gap|modelled link"},
        {L"road-east-geo-mid-mespila",L"From Mespila towards the northern foothills|Gaugamela, the northern plain hypothesis|gap|modelled link"},
        {L"road-east-geo-mid-pagan",L"gap|modelled link"},
        {L"road-east-geo-mid-salmas",L"The Salmas exit towards Lake Urmia|gap|modelled link"},
        {L"road-east-geo-mid-yanisar",L"From the Qumis plain towards Yaneh Sar|Hyrcania and the approaches to Sirynx|gap|modelled link"},
        {L"road-east-geo-span-arbela-babylon",L"From Arbela south to Babylon|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-babylon-susa",L"The twenty-day march to Susa|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-balawat-kilizu",L"Balawat and Kilizu on opposite sides of the Greater Zab|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-diyala",L"The Tigris cities to the Diyala valley|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-dura",L"Khabur junction to Dura-Europos|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-four-alazani",L"Mtskheta towards Chabala|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-artaz",L"From Artaxata towards the plain of Artaz|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-bagauna",L"From the Araxes confluence towards Bagauna|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-eg-ghaba",L"Ways of Horus, the Saite approach to Tell Qedua|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-eg-lagoon",L"Ways of Horus, the Saite approach to Tell Qedua|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-eg-memphis-bank",L"From the western Delta to Memphis|Heliopolis and the Memphis crossing|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-eg-syene-banks",L"Esna to the western bank opposite Syene|Syene to Thebes on the eastern side|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-eg-thebes-banks",L"Syene to Thebes on the eastern side|The plateau shortcut west of Thebes|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-halys",L"Ancyra and the Halys approaches|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-he-pelusium",L"Pelusium towards Raphia|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-he-sipylus",L"Thyateira to Magnesia by Sipylus|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-iori",L"The Kura approach opposite Khalkhal|The dry approach through Cambysene|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-latmian",L"Ephesus towards the old Gulf of Miletus|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-mallus",L"Tarsus via Magarsus to Mallus|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-phasis",L"Colchian approaches to the Phasis|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-side",L"Perge to the coast at Side|gap|modelled link|water margin"},
        {L"road-east-geo-span-four-xanthus",L"Telmessus and the Xanthus valley|gap|modelled link|water margin"},
        {L"road-east-geo-span-hierapolis",L"From Beroia to the Euphrates crossing|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-ardal-farsan",L"The northern route by Ardal to the Farsan plain|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-gabiene-desert",L"The winter march towards Gabiene across the salt plain|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-karun-uplands",L"From Izeh towards the Lordegan plain|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-kur",L"Mamasani and the upper Kor basin|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-sarakhs",L"From the Kashaf Rud to the Sarakhs and Merv oases|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-iri-tamukkan-dalaki",L"The Borazjan plain and the ascent towards Kazerun|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-kalhu-quwair",L"Kalhu and Arbela by the Quwair crossing|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-larissa",L"From the Greater Zab to Larissa and Mespila|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-narmalcha",L"Hit to Seleucia by the Royal Canal|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-royal-zab",L"The Royal Road towards Arbela|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-geo-span-sippar",L"Opis via Sippar to Babylon|gap|modelled link|possible river crossing|river approaches"},
        {L"road-east-gt-marvdasht",L"Persepolis"},
        {L"road-east-ir-abivard",L"Nisa"},
        {L"road-east-ir-ahuan",L"Ahuan|Bessus|Hecatompylos|Qusheh|Semnan|Shahr-i Qumis"},
        {L"road-east-ir-alvand",L"Ecbatana|Kangavar"},
        {L"road-east-ir-arachotus",L"Old Kandahar"},
        {L"road-east-ir-aradan",L"Aradan|Choarene|Deh Namak|Lasjerd|Semnan"},
        {L"road-east-ir-ariana",L"Farah|Herat"},
        {L"road-east-ir-asadabad",L"Ecbatana|Kangavar"},
        {L"road-east-ir-bactra",L"Bactra"},
        {L"road-east-ir-badghis",L"Herat"},
        {L"road-east-ir-bisotun",L"Behistun|Kangavar"},
        {L"road-east-ir-boluran",L"Diyala|Madian Rud|Seymareh|Siah Peleh|Susa"},
        {L"road-east-ir-borida",L"Persepolis"},
        {L"road-east-ir-charax",L"Rhagae"},
        {L"road-east-ir-cyrus",L"Pasargadae|Persepolis"},
        {L"road-east-ir-dalgan",L"Bampur|Dalgan|Halil Rud|Jaz Murian|Rudbar|Stein"},
        {L"road-east-ir-dasht-avenues",L"Dasht Qale|Dasht Qaleh|Dasht Qal‘eh|Dasht Qualeh|Gorgan|Sasanian|Trench S"},
        {L"road-east-ir-drapsaca",L"Bactra"},
        {L"road-east-ir-fars-dalaki",L"Bishapur|Bozpar|Daleki|Dashtestan|Eram|Fars|Sar Mashhad"},
        {L"road-east-ir-fars-joreh",L"Bid Zard|Bishapur|Borazjan|Famur|Fars|Jereh|Kazerun|Parishan"},
        {L"road-east-ir-fars-komaraj",L"Bishapur|Borazjan|Fars|Kazerun|Komaraj|Konar-Takhteh|Tang-e Torkan"},
        {L"road-east-ir-fars-mashhad",L"Bishapur|Borazjan|Buzpar|Fars|Jereh|Sar Mashad|Sarmashhad"},
        {L"road-east-ir-fars-moshir",L"Bishapur|Borazjan|Fars|Khesht|Moshir Bridge"},
        {L"road-east-ir-firuzkuh",L"Caspian Gates|Damavand|Firuzkuh|Pardis|Ray|Rhagae|Semnan"},
        {L"road-east-ir-gabiene",L"Eumenes|Faridan|Gabae|Gabene|Gabiene|Isfahan|Paraetacene|Paraitakene"},
        {L"road-east-ir-gachin-qom",L"Dayr-e Gachin|Dayr-e Gacin|Qom|Ray|Rhagae"},
        {L"road-east-ir-gangush-east",L"GWS-25|Gangush Tappeh|Gangūsh Tappeh 1|Gorgan Plain|Hollow ways"},
        {L"road-east-ir-gangush-northwest",L"GWS-26|Gangush Tappeh|Gangūsh Tappeh 2|Gorgan Plain|Hollow ways"},
        {L"road-east-ir-gangush-south",L"GWS-25|Gangush Tappeh|Gangūsh Tappeh 1|Gorgan Plain|Gorgan Wall|Hollow ways"},
        {L"road-east-ir-gangush-southwest",L"GWS-27|Gangush Tappeh|Gangūsh Tappeh 3|Gorgan Plain|Hollow ways"},
        {L"road-east-ir-gangush-west",L"GWS-25|GWS-26|GWS-27|Gangush Tappeh|Gangūsh Tappeh 2|Gangūsh Tappeh 3|Gorgan Plain|Hollow ways"},
        {L"road-east-ir-ganjnameh",L"Alvand|Ecbatana|Ganj Nameh|Ganj-Nama|Hamedan|Tuyserkan"},
        {L"road-east-ir-gashomar",L"Kuh-e Sefid|Luristan|Tang-e Gashomar"},
        {L"road-east-ir-ghazni",L"Old Kandahar"},
        {L"road-east-ir-gorgan-axis",L"Fort 4|Gorgan|Gurgan|Red Snake|Sasanian"},
        {L"road-east-ir-gorgan-hollows",L"Fort 4|Gorgan|Gorgan Plain|Gurgan|Hollow ways"},
        {L"road-east-ir-gorgan-lane",L"Fort 4|Gorgan|Gorgan Wall|Narrow Lane|Sasanian"},
        {L"road-east-ir-gur-north",L"Gor"},
        {L"road-east-ir-gur-west",L"Gor"},
        {L"road-east-ir-hari",L"Herat|Merv"},
        {L"road-east-ir-jaz-north",L"Bampur|Dalgan|Halil Rud|Jaz Murian|Rudbar|Stein"},
        {L"road-east-ir-kabas",L"Abadeh|Kabas|Pasargadae"},
        {L"road-east-ir-karun",L"Shushtar"},
        {L"road-east-ir-kashaf-east",L"Aria|Kashaf Rud|Mashhad|Susia|Tus"},
        {L"road-east-ir-kharabeh-causeways",L"Gorgan|Qaleh Kharabeh|Qal‘eh Kharabeh|Qal‘eh Kharābeh|Sasanian|Trench R"},
        {L"road-east-ir-kur",L"Anshan|Kor|Kur River|Malyan|Mamasani|North pass|Persepolis|Susa|Tal-e Malyan|Via Malyan"},
        {L"road-east-ir-margiana",L"Merv"},
        {L"road-east-ir-media",L"Ecbatana|Rhagae"},
        {L"road-east-ir-neka-sari",L"Asb Neyzeh|Hyrcania|Neka|Sari|Zadracarta"},
        {L"road-east-ir-nisa",L"Nisa"},
        {L"road-east-ir-oxus",L"Bactra"},
        {L"road-east-ir-paipol",L"Kani Joni|Kuhdasht|Luristan|Madian Rud|Qela Joq|Sarkan|Zaruni"},
        {L"road-east-ir-paraetacene",L"Persepolis"},
        {L"road-east-ir-ray-gachin",L"Dayr-e Gachin|Dayr-e Gacin|Qom|Ray|Rhagae"},
        {L"road-east-ir-rumeshkan",L"Kashgan|Paran Parviz|Pol-e Dokhtar|Rumeshkan|Zagros"},
        {L"road-east-ir-sarakhs",L"Antiochia Margiana|Kashaf Rud|Maes Titianus|Merv|Sarakhs|Serakhs|Tejen"},
        {L"road-east-ir-seymareh",L"Ivan|Seymareh|Siah Peleh|Tarhan"},
        {L"road-east-ir-shamshir",L"Cheshmeh Ali|Damghan|Dibaj|Hyrcania|Neka|Shahr-i Qumis|Shamshir Bor"},
        {L"road-east-ir-shapuri",L"Kashgan|Khorram Abad|Luristan|Shahpourkhast"},
        {L"road-east-ir-shirin-ivan",L"Gilan-e Gharb|Ivan|Khorasan Road|Luristan"},
        {L"road-east-ir-somaq",L"Kashgan|Kashkan bridge|Kuhdasht|Luristan"},
        {L"road-east-ir-stations-gates",L"Caspiae Portae|Charax in Rhagiana|Choarena|Choarene|Ray|Rhaga|Rhagae|Tang-e Sar-e Darra"},
        {L"road-east-ir-stations-media",L"Adrapana|Alvand|Asadabad|Bazigraban|Concobar|Ecbatana|Hagmatana|Hamadan|Kangavar"},
        {L"road-east-ir-susiana",L"Shushtar|Susa"},
        {L"road-east-ir-tagae",L"Antiochus III|Chahardeh|Gerdkuh|Hecatompylos|Hyrcania|Tagae|Tuyeh Rudbar|Yaneh Sar"},
        {L"road-east-ir-tapuria",L"Astaneh|Craterus|Fulad Mahalleh|Hyrcania|Parvar|Tapuria"},
        {L"road-east-ir-taq-shahrud",L"Alexander|Damghan|Erigyius|Hyrcania|Shahroud|Shahrud|Tak|Taq|Zadracarta"},
        {L"road-east-ir-taq-west",L"Alexander|Cheshmeh Ali|Damghan|Hyrcania|Tagae|Tak|Taq"},
        {L"road-east-ir-tarhan",L"Diyala|Paiasen|Sartarhan|Seymareh|Siah Peleh"},
        {L"road-east-ir-uxian",L"Shushtar"},
        {L"road-east-ir-zagros",L"Ecbatana|Susa"},
        {L"road-east-ir-zal-bridges",L"Jaider|Kashkan|Mazhin|Pol Dokhtar|Pol-e Tang|Susa"},
        {L"road-east-ir-zarang",L"Farah"},
        {L"road-east-lv-ancyra",L"Ancyra|Gordion"},
        {L"road-east-lv-ascania",L"Celaenae|Sagalassus"},
        {L"road-east-lv-aspendus",L"Aspendus|Perge|Side|Sillyon"},
        {L"road-east-lv-carian",L"Halicarnassus|Miletus"},
        {L"road-east-lv-dascylium",L"Dascylium|Granicus area"},
        {L"road-east-lv-ephesus",L"Ephesus|Sardis"},
        {L"road-east-lv-gates",L"Cilician Gates|Tarsus"},
        {L"road-east-lv-gaza",L"Gaza|Mainland opposite Tyre"},
        {L"road-east-lv-gordion",L"Celaenae|Gordion"},
        {L"road-east-lv-granicus",L"Granicus area|Hermotus|Percote"},
        {L"road-east-lv-halys",L"Ancyra"},
        {L"road-east-lv-hermus",L"Granicus area|Sardis"},
        {L"road-east-lv-issus",L"Issus|Mallus|Myriandrus"},
        {L"road-east-lv-lycia",L"Patara|Pinara|Telmessus|Xanthus"},
        {L"road-east-lv-mallus",L"Magarsus|Mallus|Tarsus"},
        {L"road-east-lv-marathus",L"Lower Orontes|Marathus|Myriandrus"},
        {L"road-east-lv-miletus",L"Ephesus|Miletus"},
        {L"road-east-lv-myndus",L"Halicarnassus|Myndus"},
        {L"road-east-lv-navkur",L"Gaugamela candidate"},
        {L"road-east-lv-nisibis",L"Harran plain|Nisibis"},
        {L"road-east-lv-pelusium",L"Gaza|Pelusium"},
        {L"road-east-lv-phaselis",L"Perge"},
        {L"road-east-lv-return",L"Gaza|Mainland opposite Tyre"},
        {L"road-east-lv-sagalassus",L"Sagalassus"},
        {L"road-east-lv-side",L"Perge|Side"},
        {L"road-east-lv-sidon",L"Byblus|Mainland opposite Tyre|Marathus|Sidon hinterland"},
        {L"road-east-lv-soli",L"Tarsus"},
        {L"road-east-lv-termessus",L"Perge"},
        {L"road-east-lv-thapsacus",L"Aleppo area|Damascus|Hama area|Homs area"},
        {L"road-east-lv-troad",L"Arisbe|Ilium|Percote"},
        {L"road-east-mes-abrat-forks",L"Ain Sinu|Hatra|Ibrahim 209|Tell Abrat al-Saghira"},
        {L"road-east-mes-afar-abu-marya",L"Ad Pontem|Apqu|Eski Mosul|Tell Abu Marya|Tell Afar|Tigris"},
        {L"road-east-mes-afar-foothills",L"Jebel Sheikh Ibrahim|Khirbet Sheikh Ibrahim|Ober Mella Yasim|Tell Abrat al-Saghira|Tell Afar"},
        {L"road-east-mes-arbela-babylon",L"Hawr al Malih"},
        {L"road-east-mes-arbela-hiptunu",L"Anate|Arbail|Arbela|Dere|Erbil|Greater Zab|Harir|Hiptunu|Issete|Kore|Musi|Urzana|Ḫiptūnu"},
        {L"road-east-mes-arbela-plain",L"Al Kuwayr|Alexander|Arbela|Chammah|Dahlare|Eski Kelek|Gaetli|Gaugamela|Greater Zab|Karamleis|Manquba|Navkur|Tell Gomel|Wardak"},
        {L"road-east-mes-arbela-trpa",L"Aliawa|Arbela|Erbil|Kilizu|Qach Rresh|Qasr Shemamok|Trpa Spiyan|Trpespyan"},
        {L"road-east-mes-ashur-isdere",L"Ashur|Assur|Isdere|Makhmur|Qalat Sherqat|Tall Ibrahim Bayis|Tell Akrah"},
        {L"road-east-mes-ashur-tabira",L"Assur|Aššur|Qalat Sherqat|Tabira Gate|Tell Alibat|Tulul al Baj|Tulul al-Bag"},
        {L"road-east-mes-babylon-bridge",L"Babylon|Esagila|Etemenanki|Nabopolassar|Old Euphrates|Processional Way"},
        {L"road-east-mes-babylon-crossing",L"Babylon|Libil-hegalla|Lībil-ḫegalla|Nebuchadnezzar II|South Palace"},
        {L"road-east-mes-babylon-east",L"Babylon|Marduk Gate|Wide Street"},
        {L"road-east-mes-babylon-procession",L"Babylon|Ishtar gate|Ištar|Marduk|Nebuchadnezzar|Processional Way"},
        {L"road-east-mes-balawat-kilizu",L"Abu Shitah|Balawat|Greater Zab|Imgur-Enlil|Kakzu|Kilizi|Kilizu|Qasr Shemamok|Tell Abu Sheetha"},
        {L"road-east-mes-gaulat-afar",L"Ain Sinu|Gaulat|Jebel Sinjar|Kawlat|Tell Afar|Zagurae"},
        {L"road-east-mes-gaulat-singara",L"Ain Sinu|Beled Sinjar|Gaulat|Jebel Ishkaft|Kawlat|Singara"},
        {L"road-east-mes-hanu-sinjar",L"Narinjuk|Singara|Sinjar|Tell Hadhail|Tell Hanu|Tell Hatimiya"},
        {L"road-east-mes-harran",L"Carrhae|Charra|Egeria|Haran|Harran|Karrhai"},
        {L"road-east-mes-hatra-ashur",L"Ashur|Assur|Hatra|Hatra–Assur|Parthian"},
        {L"road-east-mes-hatra-ashur-foietta",L"Ashur|Assur|Hatra|Hatra–Assur"},
        {L"road-east-mes-hatra-dera",L"Hatra|Tell Aziz|Tell Dara|Tell Faris|Turkmaniah"},
        {L"road-east-mes-hatra-makhul",L"Ctesiphon|Jedaydah|Makhul|Makhul Ridge|Tekrit|Tigris|Tikrit"},
        {L"road-east-mes-hatra-northwest-forks",L"Hatra|Tell Dera|Tell Turkmaniah|Wadi Tharthar"},
        {L"road-east-mes-hatra-nw",L"Balad Sinjar|Hadhail|Hadhayl|Singara|Tell al-Sin|al-Shukkariah"},
        {L"road-east-mes-hatra-saadya",L"Ashur|Hatra|Tell Saadiya Gharbi|Tell Saadya al Gharbi"},
        {L"road-east-mes-hatra-salt",L"Al-Milh al-Ashqar|Ashkar|Dibshiya|Euphrates|Hatra"},
        {L"road-east-mes-hatra-tharthar",L"Ajri|Ariji|Hatra|Tekrit|Tharthar|Tikrit"},
        {L"road-east-mes-huwaish",L"Ashur|Ekallatum|Khuweish|Tall Huwaish|Tell Khuwaish|Tell Ḥuwaish|Tigris"},
        {L"road-east-mes-huwaish-high",L"Aššur|Ekallatum|Tall Huwaish|Tell Khuwaish|Tell Ḥuwaish|Tigris"},
        {L"road-east-mes-kalhu-gates",L"Calah|Fort Shalmaneser|Kalhu|Nimrud|Nimrūd"},
        {L"road-east-mes-kalhu-quwair",L"Al Kuwayr|Arbela|Erbil|Greater Zab|Gwer|Kalhu|Kilizu|Nimrud|Qasr Shemamok|Quwair"},
        {L"road-east-mes-karsi",L"Jebel Sinjar|Karsi|Nisibis|Nusaybin|Singara|Sinjar"},
        {L"road-east-mes-karsi-gorge",L"Beled Sinjar|Jebel Sinjar|Karsi|Kursi|Nisibis|Singara"},
        {L"road-east-mes-merkes-east",L"Babylon|Merkes|Ostweg"},
        {L"road-east-mes-merkes-east-block",L"Babylon|Merkes"},
        {L"road-east-mes-merkes-flanks",L"Babylon|Merkes"},
        {L"road-east-mes-merkes-south",L"Babylon|Merkes"},
        {L"road-east-mes-merkes-temple",L"Babylon|Ishtar temple|Merkes|Untere Tempelstrasse"},
        {L"road-east-mes-merkes-upper",L"Babylon|Merkes|Obere Tempelstrasse|Upper Temple Street"},
        {L"road-east-mes-nineveh-balawat",L"Balawat|Gagal|Halzi|Imgur-Enlil|Nineveh"},
        {L"road-east-mes-nineveh-billa",L"Mosul|Nineveh|Shibaniba|Tell Billa|Šibaniba"},
        {L"road-east-mes-nineveh-halahhi",L"Halahhi|Halahhu|Khorsabad|Khosr|Nineveh|North opening|Shibaniba|South opening"},
        {L"road-east-mes-nineveh-karmallis",L"Kar-Mullissi|Kar-Mullissu|Karamlays|Karmales|Karmallis|Kār-Mullissi|Nineveh"},
        {L"road-east-mes-nineveh-nergal",L"Kuyunjik|Nergal Gate|Nineveh|Royal Road|Sennacherib"},
        {L"road-east-mes-nineveh-south",L"Ashur Gate|Aššur Gate|Calah|Kalhu|Larissa|Mespila|Nimrud|Nineveh"},
        {L"road-east-mes-nineveh-tarbisu",L"Nergal Gate|Nineveh|Sharif Khan|Sherifkhan|Tarbisu|Tarbiṣu"},
        {L"road-east-mes-nineveh-west",L"Eski Mosul|Khirbet Khan|Mosul|Nineveh|Tigris"},
        {L"road-east-mes-sinu-vicat",L"Ad Pontem|Ain Sinu|Tell Abrat al-Saghira|Tell Afar|Tell Ibra|Vicat|Zagurae"},
        {L"road-east-mes-sippar",L"Hawr al Malih"},
        {L"road-east-sinai-ajrud",L"Kuntillet ʿAjrud"},
        {L"road-east-sinai-horeb",L"Jebel Musa"},
        {L"road-east-sinai-horus",L"Hebua area|Tell Qedua"},
        {L"road-east-sinai-nasb",L"Wadi Nasb"},
        {L"road-east-sinai-qudeirat",L"Tell el-Qudeirat"},
        {L"road-east-sinai-shaharut",L"Yotvata area"},
        {L"road-east-up-jam",L"Herat"},
        {L"road-east-up-jaxartes",L"Alexandria Eschate|Maracanda"},
        {L"road-east-up-maracanda",L"Maracanda"},
        {L"road-east-up-polytimetus",L"Maracanda"},
        {L"road-east-up-taxila",L"Taxila"},
    };
    for (auto [id,words] : terms) all.at(find(id)).words += fold(words) + L"|";
}();

// The shared date is for the text. These links add no new map strokes.
itinerary(L"parthian", L"Parthian Stations",
    L"Isidore of Charax lists stops east from the [[river-62:Euphrates]] to [[feature-journey-630721027:Arachosia]]. The western approach from [[feature-journey-658381:Antioch]] is inferred. The dates follow the Cambridge chapter summary. An earlier date has also been proposed.",
    L"Cambridge University Press (2024) · Chapter 23 summary and date",
    L"https://www.cambridge.org/core/books/abs/geographers-of-the-ancient-greek-world/isidoros-of-charax/1A22927A050223E571158E7322927399", {
        {L"mes-ant-zeugma", L"1"},
        {L"mes-balikh", L"1"},
        {L"mes-callinicum", L"1"},
        {L"mes-dura", L"1"},
        {L"mes-anatho", L"1"},
        {L"mes-hit", L"1"},
        {L"mes-narmalcha", L"1"},
        {L"mes-diyala", L"1–3"},
        {L"mes-zagros", L"2–5"},
        {L"ir-bisotun", L"5–6"},
        {L"ir-stations-media", L"6"},
        {L"ir-media", L"6–7"},
        {L"ir-stations-gates", L"7–8"},
        {L"ir-comisena", L"8–9"},
        {L"ir-astauene", L"9–11"},
        {L"ir-nisa", L"11–12"},
        {L"ir-abivard", L"12–13"},
        {L"ir-margiana", L"13–14"},
        {L"ir-hari", L"14–15"},
        {L"ir-ariana", L"15–16"},
        {L"ir-zarang", L"16–18"},
        {L"ir-helmand", L"18–19"},
        {L"ir-arachotus", L"19"},
    });
addReading(L"road-east-parthian", L"", L"Isidore of Charax, Parthian Stations §§1–19, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm");
addReading(L"road-east-parthian", L"", L"Encyclopaedia Iranica · Isidorus of Charax, dating debate", L"https://www.iranicaonline.org/articles/isidorus-of-charax/");
addReading(L"road-east-mes-narmalcha", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"road-east-mes-narmalcha", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
hellenicGroups.at(find(L"road-east-ca-upper-tigris")).comparisonNote = L"Both sketches read the station list towards Amida in reverse. The lake helps test each approach. Neither drawing locates the road to the precision of a field survey.";
placeNote(L"feature-habbaniyah", ReferenceType::Lakes, L"Lake Habbaniyah", L"Habbaniya Lake|Habbaniyah reservoir|Haur al Habbaniya", 43.51478, 33.2794);
placeNote(L"feature-ramadi", ReferenceType::Localities, L"Ramadi", L"Ar Ramadi", 43.30778, 33.42056);
placeNote(L"feature-besechana", ReferenceType::Localities, L"Besechana", L"Besechana on the Euphrates", 0, 0);
placeNote(L"feature-neapolis-euphrates", ReferenceType::Localities, L"Neapolis · Euphrates", L"Neapolis|Neapolis on the Euphrates", 0, 0);
placeNote(L"feature-royal-canal", ReferenceType::Waterworks, L"Royal Canal · Babylonia", L"Narmalcha|Narmalchan|Nahr Malka|Royal Canal", 0, 0);
placeNote(L"feature-misiche", ReferenceType::Localities, L"Misiche", L"Misichē|Peroz-Shapur|Misiche on the Euphrates", 43.71583, 33.37861);
placeNote(L"feature-hidali", ReferenceType::Localities, L"Hidali", L"Ḫidali|Ḫidalu|Ḫidala|Hidalu|Idali|PF 1400|PF 1542", 0, 0);
placeNote(L"feature-behbahan", ReferenceType::Plains, L"Behbahan plain", L"Behbahān|Arrajān plain", 50.2417, 30.5959);
placeNote(L"feature-mamasani", ReferenceType::Plains, L"Mamasani plains", L"Mamassani|Mamasani|Mamāsanī|Mamaseni", 51.52, 30.16);
placeNote(L"feature-jenjan", ReferenceType::Localities, L"Qaleh Kali", L"Jinjun|Jenjan|Jenjān|Jenjun|Tappeh Servan|Tepe Suruvan|Qaleh-ye Kali|Qaleh-ye Kahl", 51.44653, 30.22553);
placeNote(L"feature-fahlian", ReferenceType::Rivers, L"Fahlian River", L"Fahliān|Fahliyan|Rudkhaneh-ye Fahlian", 51.25286, 30.27317);
placeNote(L"feature-tal-malyan", ReferenceType::Localities, L"Tal-e Malyan", L"Tal-i Malyan|Tall-i Malyan|Anshan|Anšan|Maliān|Anzan|Anzan (Iran)", 52.41036, 30.00322);
placeNote(L"feature-fars-kor", ReferenceType::Rivers, L"Kor River", L"Kur River|Rud-e Kor|Korr|Kor (Fars)|Kur (Fars)", 52.8706, 29.85487);
placeNote(L"feature-ramhormoz", ReferenceType::Plains, L"Ram Hormuz plain", L"Rām Hormuz|Ram Hormoz|Ramhormoz", 49.60351, 31.27997);
placeNote(L"feature-sippar", ReferenceType::Localities, L"Sippar", L"Tell Abu Habbah|Tell Abu Habba|Sippar-Yahrurum|Abu Habbah|Sippar (Babylonia)|锡帕尔", 44.25424, 33.05974);
placeNote(L"feature-kazerun", ReferenceType::Plains, L"Kazerun plain", L"Kazeroun|Kāzerun|Kazerun", 51.6535, 29.61919);
placeNote(L"feature-joreh", ReferenceType::Localities, L"Joreh", L"Jereh|Jareh|Jere|Joreh (Fars)", 51.97839, 29.24615);
placeNote(L"feature-bid-zard", ReferenceType::Localities, L"Bid Zard", L"Bidzard|Bīd Zard", 51.87705, 29.352);
placeNote(L"feature-tp-arsinia", ReferenceType::Localities, L"Arsinia", L"Arsinia|Ergani|Gezin", 0, 0);
placeNote(L"feature-tp-corvilu", ReferenceType::Localities, L"Corvilu", L"Korra|Gorbilon|Kürkköy", 0, 0);
placeNote(L"feature-tp-colchis", ReferenceType::Localities, L"Colchis · upper Tigris station", L"Colchis|Küllük|Yukarı Huh", 0, 0);
placeNote(L"feature-tp-coissa", ReferenceType::Localities, L"Coissa", L"Şerbetin|Maden", 0, 0);
placeNote(L"feature-tp-habib", ReferenceType::Localities, L"Habıbuşağı (İzoli)", L"Habibuşağı|İzoli|Izoli|Habibusagi", 38.79374, 38.43342);
placeNote(L"feature-tp-granicus", ReferenceType::Rivers, L"Granicus", L"Granikos|Biga Çayı|Kocabaş Çayı", 27.12703, 40.10705);
placeNote(L"feature-lydian-hermus", ReferenceType::Rivers, L"Hermus", L"Hermos|Gediz|Gediz Nehri", 28.57991, 38.63097);
placeNote(L"feature-tp-samosata", ReferenceType::Localities, L"Samosata", L"Samsat|Old Samsat|Samosate", 38.53036, 37.52576);
placeNote(L"feature-tp-dascusa", ReferenceType::Localities, L"Dascusa", L"Dascusa|Daskousa|Daskoussa", 38.7333, 38.93785);
placeNote(L"feature-tp-tomisa", ReferenceType::Localities, L"Tomisa", L"Tomisa|Tomissa|Kömürhan", 0, 0);
placeNote(L"feature-tp-edessa", ReferenceType::Localities, L"Edessa in Mesopotamia", L"Edessa|Antiochia ad Callirhoem|Urhai|Orhai|Urfa|Şanlıurfa|Sanliurfa|埃德萨", 38.7867, 37.14863);
placeNote(L"feature-merkes", ReferenceType::Localities, L"Merkes in Babylon", L"Merkes|Merkes quarter|Babylon Merkes", 44.425165, 32.54002);
placeNote(L"feature-osr-carrhae", ReferenceType::Localities, L"Carrhae in the Harran plain", L"Karrhai|Carrhae|Harran|Haran|Charra|Ḫarrānu|Ḥarrān", 39.031, 36.864);
addReading(L"feature-habbaniyah", L"Lake Habbaniyah occupies a depression south of the [[river-62:Euphrates]], east of [[feature-ramadi:Ramadi]]. Floods reached this basin before modern regulators diverted water into it. The north inlet varies in extent. Today's shore cannot locate the road in [[road-east-mes-narmalcha:Isidore’s account]].", L"M. Abdullah and N. Al-Ansari (2021) · Irrigation projects in Iraq, pp. 64–70", L"https://www.diva-portal.org/smash/get/diva2%3A1500370/FULLTEXT01.pdf#page=31");
addReading(L"feature-habbaniyah", L"", L"Key Biodiversity Areas · Habbaniya Lake", L"https://www.keybiodiversityareas.org/en/site/factsheet/8036/site");
addReading(L"feature-habbaniyah", L"", L"Qatar Digital Library · Habbanīyah, pre-regulation flood escape", L"https://www.qdl.qa/archive/81055/vdc_100023662425.0x000049");
addReading(L"feature-habbaniyah", L"", L"GeoNames · Lake Habbaniyah, modern locator (CC BY 4.0)", L"https://www.geonames.org/96352/");
addReading(L"feature-habbaniyah", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"feature-habbaniyah", L"", L"ESA WorldCover 2021 v200 · land cover", L"https://esa-worldcover.org/en/release-worldcover-map-2021");
addReading(L"feature-habbaniyah", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
addReading(L"feature-ramadi", L"Ramadi lies on the [[river-62:Euphrates]] northwest of [[feature-habbaniyah:Lake Habbaniyah]]. Today a canal carries floodwater from the river to the lake. The city provides a modern reference for a proposed location of [[feature-besechana:Besechana]].", L"M. Abdullah and N. Al-Ansari (2021) · Irrigation projects in Iraq, pp. 64–70", L"https://www.diva-portal.org/smash/get/diva2%3A1500370/FULLTEXT01.pdf#page=31");
addReading(L"feature-ramadi", L"", L"GeoNames · Ramadi, modern locator (CC BY 4.0)", L"https://www.geonames.org/98717/");
addReading(L"feature-ramadi", L"", L"M. Gawlikowski · La route de l’Euphrate, Besechana and Neapolis", L"https://archiv.ub.uni-heidelberg.de/propylaeumdok/4946/1/Gawlikowski_route_l_euphrate_d_isidore_julien.pdf#page=11");
addReading(L"feature-besechana", L"Besechana is a stopping place between the bitumen springs near [[settlement-pleiades-894008:Hit]] and [[feature-neapolis-euphrates:Neapolis]]. Gawlikowski used the travel distance to suggest the vicinity of [[feature-ramadi:Ramadi]]. A different proposal puts the stop farther downstream at [[feature-misiche:Misiche]]. Its location remains open.", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
addReading(L"feature-besechana", L"", L"M. Gawlikowski · La route de l’Euphrate, Besechana and Neapolis", L"https://archiv.ub.uni-heidelberg.de/propylaeumdok/4946/1/Gawlikowski_route_l_euphrate_d_isidore_julien.pdf#page=11");
addReading(L"feature-besechana", L"", L"R. J. A. Talbert (2024) · Isidoros, pp. 653–654", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=41");
addReading(L"feature-neapolis-euphrates", L"Neapolis is the last stop on the [[river-62:Euphrates]] in this itinerary. Schoff describes leaving the river. Talbert reads a crossing of the river and the [[feature-royal-canal:Royal Canal]] before [[settlement-pleiades-894084:Seleucia]]. Neither translation fixes the crossing.", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
addReading(L"feature-neapolis-euphrates", L"", L"Isidore of Charax, §1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm");
addReading(L"feature-neapolis-euphrates", L"", L"M. Gawlikowski · La route de l’Euphrate, Besechana and Neapolis", L"https://archiv.ub.uni-heidelberg.de/propylaeumdok/4946/1/Gawlikowski_route_l_euphrate_d_isidore_julien.pdf#page=11");
addReading(L"feature-royal-canal", L"The Royal Canal led from the [[river-62:Euphrates]] towards the [[river-120:Tigris]]. Isidore names it on the way from [[feature-neapolis-euphrates:Neapolis]] to [[settlement-pleiades-894084:Seleucia]]. A mention in the itinerary cannot identify the canal’s course or establish that travellers sailed along it.", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
addReading(L"feature-royal-canal", L"", L"Isidore of Charax, §1, trans. W. H. Schoff", L"https://www.parthia.com/doc/parthian_stations.htm");
addReading(L"feature-royal-canal", L"", L"Encyclopaedia Iranica · Isidorus of Charax (route and units)", L"https://www.iranicaonline.org/articles/isidorus-of-charax/");
addReading(L"feature-royal-canal", L"", L"Barrington Atlas · Map 91, ancient channels and wetlands", L"https://assets.press.princeton.edu/B_ATLAS/BATL091_.pdf#page=3");
addReading(L"feature-misiche", L"Misiche is an archaeological site on the lower [[river-62:Euphrates]]. One interpretation identifies it with [[feature-besechana:Besechana]], but the distance from [[settlement-pleiades-894008:Hit]] and the river bank are disputed. The locator shows the archaeological reference only.", L"Pleiades · The sites associated with Misiche and Anbar (CC BY 3.0)", L"https://pleiades.stoa.org/places/894043");
addReading(L"feature-misiche", L"", L"M. Gawlikowski · La route de l’Euphrate, Besechana and Neapolis", L"https://archiv.ub.uni-heidelberg.de/propylaeumdok/4946/1/Gawlikowski_route_l_euphrate_d_isidore_julien.pdf#page=11");
addReading(L"feature-misiche", L"", L"R. J. A. Talbert (2024) · Isidoros, §1, p. 658", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=46");
addReading(L"feature-hidali", L"Hidali supplied travellers between [[settlement-pleiades-922695:Persepolis]] and [[feature-journey-912936:Susa]]. Tablet PF 1400 records flour on the eastbound journey. PF 1542 records beer for travellers heading west. Both belong to the same regnal year. Among the 21 known stops ordered from Persepolis, Hidali is usually placed twelfth. Several sites have been proposed, including the [[feature-behbahan:Behbahan plain]].", L"Encyclopaedia Iranica · Hidali, the Q tablets and proposed locations", L"https://www.iranicaonline.org/articles/hidali/");
addReading(L"feature-hidali", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1400, 1402 (p. 395)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=405");
addReading(L"feature-hidali", L"", L"R. T. Hallock, Persepolis Fortification Tablets · PF 1542 (p. 431)", L"https://isac-assets.s3.amazonaws.com/isac-publications/oip92.pdf?VersionId=HIV2PmEg6wUdJiezNm14oYKRp4wjAUJ0#page=441");
addReading(L"feature-hidali", L"", L"University of Chicago · Persepolis Fortification Tablets, OIP 92", L"https://isac.uchicago.edu/publications/persepolis-fortification-tablets");
addReading(L"feature-behbahan", L"The Behbahan plain lies northwest of the [[feature-mamasani:Mamasani plains]] at the foot of the [[region-664:Zagros]]. A route between the lowlands and the mountain valleys passes this way. The modern town marks the plain on the map. Identifying the area with [[feature-hidali:Hidali]] remains a proposal.", L"Encyclopaedia Iranica · Arrajān and Behbahan", L"https://www.iranicaonline.org/articles/arrajan-medieval-city-and-province-in-southwestern-iran-between-kuzestan-and-fars/");
addReading(L"feature-behbahan", L"", L"C. Petrie · Routes and plains, figs. 29–41", L"https://www.archatlas.org/journal/cpetrie/routesandplains/");
addReading(L"feature-behbahan", L"", L"Encyclopaedia Iranica · Hidali, the Q tablets and proposed locations", L"https://www.iranicaonline.org/articles/hidali/");
addReading(L"feature-behbahan", L"", L"GeoNames · Behbahan, modern locator (CC BY 4.0)", L"https://www.geonames.org/140951/");
addReading(L"feature-mamasani", L"The Mamasani plains occupy a succession of valleys in the southern [[region-664:Zagros]]. Passes connect their farmland and water sources. On the way from [[feature-journey-912936:Susa]] to the [[feature-fars-kor:Kor]] basin, travellers could take [[road-east-ir-kur:different approaches]] through the high ground. [[feature-jenjan:Qaleh Kali]] lies near the western approach.", L"C. Petrie · The Mamasani plains, figs. 30–33", L"https://www.archatlas.org/journal/cpetrie/routesandplains/mamasani/");
addReading(L"feature-mamasani", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"feature-mamasani", L"", L"C. Petrie · Routes and plains, figs. 29–41", L"https://www.archatlas.org/journal/cpetrie/routesandplains/");
addReading(L"feature-jenjan", L"Qaleh Kali is an Achaemenid site on the south bank of the [[feature-fahlian:Fahlian River]]. Column bases, flagstones and storage jars suggest a possible reception and supply point in the [[feature-mamasani:Mamasani plains]]. Its sheltered position may have been set back from the road. The locator follows the excavator’s coordinates for Jenjan.", L"D. T. Potts · Jenjān, position, finds and interpretation", L"https://www.iranicaonline.org/articles/jenjan/");
addReading(L"feature-jenjan", L"", L"Mamasani Archaeological Project · excavations at Qaleh Kali (2007)", L"https://www.jstor.org/stable/25651424");
addReading(L"feature-jenjan", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"feature-fahlian", L"The Fahlian River drains a broad cultivated valley in the [[feature-mamasani:Mamasani area]]. The site of [[feature-jenjan:Qaleh Kali]] on its southern side overlooked the valley. The map locates the river without assigning an ancient ford.", L"D. T. Potts · Jenjān, position, finds and interpretation", L"https://www.iranicaonline.org/articles/jenjan/");
addReading(L"feature-fahlian", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"feature-fahlian", L"", L"GeoNames · Fahlian River, modern locator (CC BY 4.0)", L"https://www.geonames.org/46449/");
addReading(L"feature-tal-malyan", L"Tal-e Malyan is the site of ancient Anshan in the [[feature-fars-kor:Kor]] basin. Inscriptions helped identify the city. Its extensive early settlement predates the tablets from [[settlement-pleiades-922695:Persepolis]]. The mound anchors a [[road-east-ir-kur:possible approach]] across the plain. A stop by the court here is unconfirmed.", L"Encyclopaedia Iranica · Maliān, chronology and position", L"https://www.iranicaonline.org/articles/malian/");
addReading(L"feature-tal-malyan", L"", L"C. Petrie · The Kur basin, figs. 35–40", L"https://www.archatlas.org/journal/cpetrie/routesandplains/kur/");
addReading(L"feature-tal-malyan", L"", L"D. Salaris, Antiquity 100 (2026), e8 · movement corridors, figs. 4–6", L"https://doi.org/10.15184/aqy.2025.10227");
addReading(L"feature-tal-malyan", L"", L"Pleiades · Tal-i Malyan, location (CC BY 3.0)", L"https://pleiades.stoa.org/places/922729");
addReading(L"feature-fars-kor", L"The Kor crosses the agricultural plain west of [[settlement-pleiades-922695:Persepolis]]. The upper basin contains the [[road-east-ir-borida:Bard-e Borida causeway]]. Farther south, approaches across the plain near [[feature-tal-malyan:Tal-e Malyan]] would also encounter the river. The channel and the crossing in the period of the ration tablets remain uncertain.", L"C. Petrie · The Kur basin, figs. 35–40", L"https://www.archatlas.org/journal/cpetrie/routesandplains/kur/");
addReading(L"feature-fars-kor", L"", L"Encyclopaedia Iranica · Bridges, Bard-e Borīda II", L"https://www.iranicaonline.org/articles/bridges/");
addReading(L"feature-fars-kor", L"", L"Encyclopaedia Iranica · Band-e Amīr on the Kor", L"https://www.iranicaonline.org/articles/band-e-amir-the-amirs-dike-or-band-e-azodi-a-dam-or-weir-constructed-across-the-kor-river-at-the-southeast-end-of-the-m/");
addReading(L"feature-fars-kor", L"", L"Pleiades · Kur, location (CC BY 3.0)", L"https://pleiades.stoa.org/places/922672");
addReading(L"feature-ramhormoz", L"The Ram Hormuz plain lies between the lowlands around [[feature-journey-912936:Susa]] and the [[feature-behbahan:Behbahan plain]]. The map locates it by the modern town. The position of the provisioning station of [[feature-hidali:Hidali]] along this route remains uncertain.", L"C. Petrie · Routes and plains, figs. 29–41", L"https://www.archatlas.org/journal/cpetrie/routesandplains/");
addReading(L"feature-ramhormoz", L"", L"Encyclopaedia Iranica · Hidali, the Q tablets and proposed locations", L"https://www.iranicaonline.org/articles/hidali/");
addReading(L"feature-ramhormoz", L"", L"GeoNames · Ramhormoz, modern locator (CC BY 4.0)", L"https://www.geonames.org/118826/");
addReading(L"feature-sippar", L"Sippar stood beside a former channel of the [[river-62:Euphrates]], north of [[feature-journey-893951:Babylon]]. The Nabonidus Chronicle puts its capture two days before the entry of the army into Babylon. Its account leaves the exact route across the floodplain open.", L"Nabonidus Chronicle · column III, lines 12–18", L"https://www.livius.org/sources/content/mesopotamian-chronicles-content/abc-7-nabonidus-chronicle");
addReading(L"feature-sippar", L"", L"Encyclopaedia Iranica · Babylonian Chronicles, 539 BCE", L"https://www.iranicaonline.org/articles/babylonian-chronicles/");
addReading(L"feature-sippar", L"", L"Avulsions of the Euphrates near Sippar · Quaternary Science Reviews", L"https://www.sciencedirect.com/science/article/pii/S0277379108002163");
addReading(L"feature-sippar", L"", L"Pleiades · Sippar, location (CC BY 3.0)", L"https://pleiades.stoa.org/places/894089");
addReading(L"feature-kazerun", L"The Kazerun plain lies south of [[settlement-pleiades-922740:Bishapur]]. One possible route to [[feature-joreh:Joreh]] skirts the southwest side of [[hydro-15360:Lake Parishan]]. The western route leaves the plain through a different pass.", L"Encyclopaedia Iranica · Kazerun and Lake Parishan", L"https://www.iranicaonline.org/articles/kazerun-i-geography/");
addReading(L"feature-kazerun", L"", L"P. Ghasemi · the two approaches to Borazjan, figs. 1–2", L"https://www.antiquity.ac.uk/projgall/ghasemi321/");
addReading(L"feature-kazerun", L"", L"GeoNames · Kazerun, modern locator (CC BY 4.0)", L"https://www.geonames.org/128321/");
addReading(L"feature-joreh", L"Joreh lies southeast of the [[feature-kazerun:Kazerun plain]]. A survey places it on the inland route from [[settlement-pleiades-922740:Bishapur]] through [[feature-bid-zard:Bid Zard]] toward [[road-east-ir-fars-mashhad:Sar Mashhad]]. The modern village provides the reference point.", L"P. Ghasemi · the two approaches to Borazjan, figs. 1–2", L"https://www.antiquity.ac.uk/projgall/ghasemi321/");
addReading(L"feature-joreh", L"", L"GeoNames · Jereh, modern locator (CC BY 4.0)", L"https://www.geonames.org/130165/");
addReading(L"feature-bid-zard", L"Bid Zard lies along the proposed approach to [[feature-joreh:Joreh]] from the [[feature-kazerun:Kazerun plain]]. Its village name helps locate the corridor on a modern map. The ancient name and the position of the road at the village are uncertain.", L"P. Ghasemi · the two approaches to Borazjan, figs. 1–2", L"https://www.antiquity.ac.uk/projgall/ghasemi321/");
addReading(L"feature-bid-zard", L"", L"GeoNames · Bid Zard, modern locator (CC BY 4.0)", L"https://www.geonames.org/140538/");
addReading(L"feature-tp-arsinia", L"Arsinia is a station between [[feature-tp-corvilu:Corvilu]] and [[feature-tp-coissa:Coissa]] in the Peutinger itinerary. One interpretation places it near Ergani, south of [[hydro-14682:Lake Hazar]]. Hakobyan proposes Gezin at the eastern end of the lake. The [[road-east-ca-upper-tigris:two models]] use different locations for this same stop.", L"Barrington Atlas · Map 89, Arsinia and Colchis, pp. 1271, 1273 and 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=4");
addReading(L"feature-tp-arsinia", L"", L"Pleiades · Arsinia (CC BY 3.0)", L"https://pleiades.stoa.org/places/874357");
addReading(L"feature-tp-arsinia", L"", L"R. Hakobyan · table of proposed equivalents, p. 91", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=91");
addReading(L"feature-tp-arsinia", L"", L"GeoNames · Gezin (CC BY 4.0)", L"https://www.geonames.org/314511/");
addReading(L"feature-tp-corvilu", L"Corvilu follows [[feature-tp-colchis:Colchis]] on the approach to [[feature-tp-arsinia:Arsinia]]. The Barrington Atlas associates Korra or Corvilu with the southeastern corner of [[hydro-14682:Lake Hazar]]. Hakobyan suggests Kürkköy, west of the lake. The shorter road list on map 89 omits the intermediate station.", L"Tabula Peutingeriana · Corvilu, transcription and earlier scholarship", L"https://www1.ku.de/ggf/ag/tabula_peutingeriana/trefferanzeige_en.php?id=1663");
addReading(L"feature-tp-corvilu", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"feature-tp-corvilu", L"", L"Pleiades · Korra/Corvilu (CC BY 3.0)", L"https://pleiades.stoa.org/places/874559");
addReading(L"feature-tp-corvilu", L"", L"GeoNames · Kürkköy (CC BY 4.0)", L"https://www.geonames.org/305571/");
addReading(L"feature-tp-colchis", L"Colchis is a station west of [[hydro-14682:Lake Hazar]] in the itinerary from [[settlement-pleiades-629040:Melitene]] to [[settlement-pleiades-874298:Amida]]. The gazetteer proposes Yukarı Huh. An alternative reconstruction starts farther west at Küllük. These suggestions refer to one station in the highlands.", L"Barrington Atlas · Map 89, Arsinia and Colchis, pp. 1271, 1273 and 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=4");
addReading(L"feature-tp-colchis", L"", L"Pleiades · Colchis (CC BY 3.0)", L"https://pleiades.stoa.org/places/874432");
addReading(L"feature-tp-colchis", L"", L"R. Hakobyan · table of proposed equivalents, p. 91", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=91");
addReading(L"feature-tp-colchis", L"", L"GeoNames · Küllük (CC BY 4.0)", L"https://www.geonames.org/7470151/");
addReading(L"feature-tp-coissa", L"The itinerary puts Coissa after [[feature-tp-arsinia:Arsinia]] on the way to [[settlement-pleiades-874298:Amida]]. A gazetteer entry uses Şerbetin. The reconstruction via Gezin instead places Coissa at Maden in the upper [[river-120:Tigris]] valley. Its proposed place names help compare the models.", L"Barrington Atlas · Map 89, Arsinia and Colchis, pp. 1271, 1273 and 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=4");
addReading(L"feature-tp-coissa", L"", L"Pleiades · Coissa (CC BY 3.0)", L"https://pleiades.stoa.org/places/874429");
addReading(L"feature-tp-coissa", L"", L"R. Hakobyan · table of proposed equivalents, p. 91", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=91");
addReading(L"feature-tp-coissa", L"", L"GeoNames · Maden (CC BY 4.0)", L"https://www.geonames.org/305041/");
addReading(L"feature-tp-habib", L"The fortified site of Habıbuşağı on the left bank of the [[river-62:Euphrates]] is now submerged. One study compares the place with Masara in a later itinerary. The fortified site by itself cannot locate a Roman station or a ford.", L"Pleiades · Habıbuşağı, site inundated by a modern reservoir (CC BY 3.0)", L"https://pleiades.stoa.org/places/887556001");
addReading(L"feature-tp-habib", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"feature-tp-habib", L"", L"T. A. Sinclair · eastern crossings and alternative approaches, pp. 39–42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=46");
addReading(L"feature-tp-granicus", L"The Granicus drains the uplands south of the [[marine-211:Sea of Marmara]]. The [[road-east-lv-granicus:approach to the battle area]] and the [[road-east-lv-hermus:march towards Sardis]] belong to different stages of the campaign. The point marks the river, away from the disputed crossing.", L"Pleiades · Granicus (CC BY 3.0)", L"https://pleiades.stoa.org/places/511260");
addReading(L"feature-tp-granicus", L"", L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50");
addReading(L"feature-lydian-hermus", L"The Hermus flows west across the plain north of [[feature-journey-550867:Sardis]]. Arrian places a camp by the river about twenty stades from the city. The marker locates the river, well upstream of the area in that passage.", L"Pleiades · Hermus (CC BY 3.0)", L"https://pleiades.stoa.org/places/550575");
addReading(L"feature-lydian-hermus", L"", L"Arrian, Anabasis of Alexander 1.17, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_50");
addReading(L"feature-lydian-hermus", L"", L"Barrington Atlas · Map 56, Gygaia and Hermos", L"https://assets.press.princeton.edu/B_ATLAS/BATL056_.pdf#page=6");
addReading(L"feature-tp-samosata", L"Samosata stood on the west bank of the [[river-62:Euphrates]]. The ancient town is now beneath a reservoir. The [[road-east-ca-edessa:approach from Edessa]] stops short of the river. On the west side one route went by [[settlement-pleiades-658568:Perre]] and another followed the [[road-east-ca-euphrates-bank:river valley]].", L"Pleiades · Samosata (CC BY 3.0)", L"https://pleiades.stoa.org/places/658587");
addReading(L"feature-tp-samosata", L"", L"Itiner-e · A. Pažout, selected station and approach geometry (CC BY 4.0)", L"https://doi.org/10.5281/zenodo.17122148");
addReading(L"feature-tp-samosata", L"", L"T. A. Sinclair · eastern Euphrates roads and traces near the pass, p. 42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=49");
addReading(L"feature-tp-dascusa", L"Dascusa was a fort on the [[river-62:Euphrates]] north of [[settlement-pleiades-629040:Melitene]]. The position is approximate. The study of the [[road-east-ca-dascusa:river road]] separates evidence along the bank from the approach to the fort.", L"Pleiades · Dascusa (CC BY 3.0)", L"https://pleiades.stoa.org/places/628963");
addReading(L"feature-tp-dascusa", L"", L"T. B. Mitford · Inscriptions from the Cappadocian Limes, JRS 64", L"https://www.cambridge.org/core/journals/journal-of-roman-studies/article/abs/some-inscriptions-from-the-cappadocian-limes/7C5A6D7FEABCAAA55E1391B2598F0B23");
addReading(L"feature-tp-tomisa", L"Tomisa was associated with a crossing east of [[settlement-pleiades-629040:Melitene]]. Different reconstructions place the approach at different points along the [[river-62:Euphrates]]. The [[road-east-ca-tomisa:two approaches]] stop on opposite sides of the submerged valley.", L"T. A. Sinclair · eastern crossings and alternative approaches, pp. 39–42", L"https://api.pageplace.de/preview/DT0400.9781904597766_A24185414/preview-9781904597766_A24185414.pdf#page=46");
addReading(L"feature-tp-tomisa", L"", L"Barrington Atlas · Map 64, Eski Malatya, crossings and roads", L"https://assets.press.princeton.edu/B_ATLAS/BATL064_.pdf#page=5");
addReading(L"feature-tp-tomisa", L"", L"Pleiades · Tomisa (CC BY 3.0)", L"https://pleiades.stoa.org/places/629098");
addReading(L"feature-tp-tomisa", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"feature-tp-edessa", L"Edessa lay east of the [[river-62:Euphrates]], at modern Urfa. From here a road led northwest towards [[feature-tp-samosata:Samosata]]. An eastbound route crossed the northern plains towards Nisibis. The local name Urhai remained in use alongside the Greek name.", L"Encyclopaedia Iranica · Edessa, vol. VIII, pp. 174–175", L"https://www.iranicaonline.org/articles/edessa/");
addReading(L"feature-tp-edessa", L"", L"Pleiades · Edessa/Antiochia ad Callirhoem (CC BY 3.0)", L"https://pleiades.stoa.org/places/658457");
addReading(L"feature-merkes", L"Merkes is a residential quarter east of the [[road-east-mes-babylon-procession:Processional Way]] in [[feature-journey-893951:Babylon]]. Excavated walls show streets around the Ishtar temple. The locator marks the junction of [[road-east-mes-merkes-temple:Lower Temple Street]] and [[road-east-mes-merkes-east:Ostweg]]. Both labels come from modern excavation plans.", L"O. Pedersén · Babylon (2021), fig. 6.9, Merkes", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=246");
addReading(L"feature-merkes", L"", L"O. Pedersén · Babylon (2021), §6.3, houses and streets", L"https://www.zaphon.de/WebRoot/Store28/Shops/83179382/MediaGallery/Pedersen-Babylon-Zaphon-2021-100dpi.pdf#page=247");
addReading(L"feature-osr-carrhae", L"Carrhae lies on the plain southeast of [[feature-tp-edessa:Edessa]]. The road from [[settlement-pleiades-658405:Batnae]] reached a fork here. Ammianus distinguishes a route towards the [[river-120:Tigris]] and another towards the [[river-62:Euphrates]]. The locator identifies the town, without fixing a particular junction.", L"Ammianus 23.3.1–7 · two highways and Callinicum", L"https://beta.perseus.tufts.edu/urn%3Acts%3AlatinLit%3Astoa0023.stoa001.perseus-eng2%3A23.3/");
addReading(L"feature-osr-carrhae", L"", L"Encyclopaedia Iranica · Ḥarrān", L"https://www.iranicaonline.org/articles/harran/");
addReading(L"feature-osr-carrhae", L"", L"Egeria · Itinerarium 20.1–2, Carrhae", L"https://sophiascriptura.com/fathers/egeria-itinerarium/20-1/");
detailView(L"mes-narmalcha", {43.237, 33.309, 43.582, 33.478}, L"Inspect the north inlet", L"The globe excludes the regulated lake. The dashed line passes over the modern north inlet, where water cover varies. The ancient shoreline is unknown.");
detailView(L"ir-stations-media", {48.021, 34.663, 48.309, 34.906}, L"Inspect the pass", L"This possible route passes near Asadabad. Without the intermediate controls, a terrain model diverges by up to 18 km. The location of the station remains uncertain.");
detailView(L"ir-stations-gates", {52.02, 35.19, 52.339, 35.405}, L"Inspect the pass", L"The sketch favours one proposed pass. A second calculation without that constraint differs by up to 6 km. Both rely on modern relief.");
detailView(L"mes-sippar", {44.26, 32.758, 44.41, 32.874}, L"Inspect the wetland", L"The map shows the same modern water body for two campaigns, 208 years apart. The chronicle dates the action, but the crossing is unknown.");
detailView(L"mes-arbela-babylon", {44.26, 32.758, 44.41, 32.874}, L"Inspect the wetland", L"The same approach appears in the 539 BCE sketch. Reusing a line adds no evidence for a shared crossing in antiquity.");
detailView(L"ir-fars-joreh", {51.652, 29.422, 51.913, 29.6}, L"Inspect the lakeshore", L"The field survey places the path southwest of the lake. This sketch uses modern relief and water observations to compare the approaches. Its exact position is uncertain.");
detailView(L"ca-upper-tigris", {39.134, 38.295, 39.645, 38.585}, L"Compare the shores of Lake Hazar", L"The Ergani model turns around the west end of the lake. The alternative approaches from Gezin and then skirts the south shore. Lake levels have varied. The images below show recent conditions.");
detailView(L"lv-hermus", {27.781, 38.48, 28.16, 38.72}, L"Inspect Lake Marmara", L"The model goes west of the lake. Regulation changed the basin in the twentieth century. The image tests how the sketch fits the modern landscape.");
detailView(L"lv-ascania", {30.05, 37.615, 30.45, 37.875}, L"Inspect Lake Burdur", L"A path east of the saline lake fits one possible identification of Ascania. Arrian gives no shore or measured alignment.");
addReading(L"hydro-15360", L"Lake Parishan lies southeast of [[feature-kazerun:Kazerun]]. Sediment cores record changes in water balance as land use and climate varied. A [[road-east-ir-fars-joreh:proposed route]] skirts the southwest side of the basin. Recent observations show how the lake fluctuated but cannot recover a specific Sasanian shoreline.", L"Encyclopaedia Iranica · Kazerun and Lake Parishan", L"https://www.iranicaonline.org/articles/kazerun-i-geography/");
addReading(L"hydro-15360", L"", L"Human impact on the hydroenvironment of Lake Parishan · lake core, late Holocene", L"https://doi.org/10.1177/0959683615594242");
addReading(L"hydro-15360", L"", L"HydroLAKES · present reference polygons", L"https://www.hydrosheds.org/products/hydrolakes");
addReading(L"hydro-15360", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"hydro-15360", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
addReading(L"hydro-175140", L"This modern water body lies near Hawr al Malih, between [[feature-sippar:Sippar]] and [[feature-journey-893951:Babylon]]. The name identifies the nearby marsh. How far the marsh extended during either campaign is unknown. The [[road-east-mes-sippar:539 BCE]] and [[road-east-mes-arbela-babylon:331 BCE]] sketches share an approach here.", L"GeoNames · Hawr al Malih, modern locator (CC BY 4.0)", L"https://www.geonames.org/6817805/");
addReading(L"hydro-175140", L"", L"HydroLAKES · present reference polygons", L"https://www.hydrosheds.org/products/hydrolakes");
addReading(L"hydro-175140", L"", L"Avulsions of the Euphrates near Sippar · Quaternary Science Reviews", L"https://www.sciencedirect.com/science/article/pii/S0277379108002163");
addReading(L"hydro-175140", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"hydro-175140", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
addReading(L"hydro-14682", L"Lake Hazar lies among the headwaters of the [[river-120:Tigris]]. Sediment cores record earlier changes in water level. Proposed locations for [[feature-tp-corvilu:Corvilu]] and [[feature-tp-arsinia:Arsinia]] place the [[road-east-ca-upper-tigris:approach from Amida]] on different sides of the lake.", L"Late Pleistocene–Holocene sedimentary records of climate and lake-level changes in Lake Hazar", L"https://www.sciencedirect.com/science/article/pii/S1040618212033915");
addReading(L"hydro-14682", L"", L"Barrington Atlas · Map 89, Arsinia and Colchis, pp. 1271, 1273 and 1282", L"https://assets.press.princeton.edu/B_ATLAS/BATL089_.pdf#page=4");
addReading(L"hydro-14682", L"", L"R. Hakobyan, Roads of Armenia (2024), pp. 85–91 · competing station locations", L"https://zoraweb.com/files/zw/content/Roads_of_Armenia.pdf#page=85");
addReading(L"hydro-14682", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"hydro-14682", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
addReading(L"hydro-14677", L"Lake Marmara occupies a basin north of the [[feature-lydian-hermus:Hermus]] near [[feature-journey-550867:Sardis]]. In antiquity the lake was known as Gygaia or Koloe. Later regulation altered its extent. Its shoreline in 334 BCE remains uncertain.", L"Pleiades · Gygaia / Koloe (CC BY 3.0)", L"https://pleiades.stoa.org/places/550556");
addReading(L"hydro-14677", L"", L"Barrington Atlas · Map 56, Gygaia and Hermos", L"https://assets.press.princeton.edu/B_ATLAS/BATL056_.pdf#page=6");
addReading(L"hydro-14677", L"", L"General setting and regulation of Lake Marmara · study area, §2.1", L"https://www.mdpi.com/3042-5743/44/1/22");
addReading(L"hydro-14677", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"hydro-14677", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
addReading(L"hydro-1342", L"Lake Burdur is a saline lake in southwestern Anatolia. The Barrington Atlas associates it with Ascanius in Pisidia. Arrian describes a journey past a saline lake from [[settlement-pleiades-639087:Sagalassus]] towards [[feature-journey-638751:Celaenae]]. Satellite measurements show recent shrinkage. Its ancient extent is uncertain.", L"Pleiades · Ascanius in Pisidia (CC BY 3.0)", L"https://pleiades.stoa.org/places/638774");
addReading(L"hydro-1342", L"", L"Barrington Atlas · Map 65, Ascanius in Pisidia", L"https://assets.press.princeton.edu/B_ATLAS/BATL065_.pdf#page=3");
addReading(L"hydro-1342", L"", L"Arrian, Anabasis of Alexander 1.29, trans. E. J. Chinnock", L"https://www.gutenberg.org/cache/epub/46976/pg46976-images.html#Page_74");
addReading(L"hydro-1342", L"", L"Sentinel-2 · changing area of Lake Burdur, table 2", L"https://isprs-archives.copernicus.org/articles/L-M-2-2026/65/2026/isprs-archives-L-M-2-2026-65-2026.pdf#page=4");
addReading(L"hydro-1342", L"", L"EC JRC/Google · Global Surface Water 1.4, 1984–2021", L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
addReading(L"hydro-1342", L"", L"J.-F. Pekel, A. Cottam, N. Gorelick and A. S. Belward (2016) · High-resolution mapping of global surface water and its long-term changes, Nature 540, 418–422", L"https://doi.org/10.1038/nature20584");
hellenicGroups.at(find(L"road-east-ir-kur")).comparisonNote = L"The north line breaks at an uncertain saddle. The southern sketch uses modern relief and leaves the Kor crossing open. A hilltop or mound is only a geographical reference.";
addReading(L"road-east-parthian", L"", L"R. J. A. Talbert (2024) · Isidoros, pp. 653–654", L"https://api.pageplace.de/preview/DT0400.9781009207188_A49238883/preview-9781009207188_A49238883.pdf#page=41");
connect(find(L"settlement-pleiades-814739"), find(L"road-east-arabia-tayma-north"));
connect(find(L"settlement-pleiades-814739"), find(L"road-east-arabia-tayma-dedan"));
connect(find(L"settlement-pleiades-687917"), find(L"person-paula"));
connect(find(L"settlement-pleiades-687917"), find(L"settlement-pleiades-687981"));
connect(find(L"settlement-pleiades-629040"), find(L"settlement-pleiades-25078867"));
connect(find(L"settlement-pleiades-629040"), find(L"road-east-ca-melitene"));
connect(find(L"settlement-pleiades-629040"), find(L"road-east-ca-dascusa"));
connect(find(L"settlement-pleiades-629040"), find(L"road-east-ca-tomisa"));
connect(find(L"settlement-pleiades-629040"), find(L"road-east-ca-euphrates-bank"));
connect(find(L"settlement-pleiades-25078867"), find(L"settlement-pleiades-629040"));
connect(find(L"settlement-pleiades-25078867"), find(L"road-east-ca-melitene"));
