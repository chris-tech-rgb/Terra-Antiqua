// Evidence windows and separate guide strokes. See docs/hellenistic-roads.md.
hellenicIndex = page(L"", L"Hellenistic routes",
    L"These routes sample travel between the Aegean, the Nile and western Asia during the Hellenistic period. Select a route to read the evidence for its date. Each stroke shows one possible corridor. Gaps preserve uncertain crossings and missing stretches.",
    L"Example source · Polybius, Histories 4.68–70", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#68");
hellenicGroups.try_emplace(hellenicIndex);
connect(hellenicIndex, networkIndex);
group(L"stymphalos", L"Stymphalos to Kaphyai", -219, -218, L"Recorded journey",
    L"Polybius describes a winter crossing of Olygyrtus in heavy snow. Two approaches leave the ridge crossing open.",
    L"Polybius, Histories 4.68–70", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#68",
    {
        {{22.46,37.862}, {22.434,37.865}, {22.414,37.86}, {22.376,37.85}, {22.35,37.853}},
        {{22.322,37.789}, {22.3,37.787}, {22.281,37.775}, {22.258,37.764}},
    });
group(L"psophis", L"Kaphyai to Psophis", -219, -218, L"Recorded journey",
    L"A halt at Kaphyai preceded a march through the territory of Kleitor. The valley route near Kleitor does not locate a stop inside the town.",
    L"Polybius, Histories 4.70", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#70",
    {
        {{22.258,37.764}, {22.204,37.763}, {22.18,37.779}, {22.165,37.803}, {22.153,37.831}, {22.13,37.866}, {22.102,37.883}, {22.052,37.878}, {22.012,37.86}, {21.975,37.86}, {21.942,37.888}, {21.912,37.88}, {21.893,37.874}},
    });
group(L"lasion", L"Psophis to Olympia", -219, -218, L"Recorded journey",
    L"Lasion is the intermediate anchor. The account gives five days to Olympia after the local arrangements. No daily stages can be located.",
    L"Polybius, Histories 4.72–73", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#72",
    {
        {{21.893,37.874}, {21.871,37.851}, {21.833,37.837}, {21.79,37.823}, {21.743,37.798}},
        {{21.73,37.777}, {21.703,37.749}, {21.702,37.714}, {21.683,37.693}, {21.672,37.671}, {21.64,37.65}, {21.63,37.639}},
    });
group(L"alphaeus", L"The road above the Alpheios", -219, -218, L"Recorded journey",
    L"Philip took the road towards Pharaea, reached Thelpousa and then Heraia. He had a bridge repaired. The lines approach the river without fixing the bridge site.",
    L"Polybius, Histories 4.77", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#77",
    {
        {{21.63,37.639}, {21.663,37.653}, {21.685,37.68}, {21.727,37.69}, {21.759,37.695}, {21.794,37.697}, {21.845,37.709}, {21.879,37.71}, {21.877,37.671}, {21.858,37.649}, {21.864,37.613}},
    });
group(L"tegea", L"Megalopolis to Argos", -219, -218, L"Recorded journey",
    L"The account places Tegea between Megalopolis and the winter quarters at Argos. The way over the mountains east of Tegea is unresolved.",
    L"Polybius, Histories 4.82", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/4%2A.html#82",
    {
        {{22.126,37.414}, {22.17,37.412}, {22.214,37.422}, {22.258,37.448}, {22.283,37.474}, {22.336,37.474}, {22.368,37.456}, {22.421,37.455}, {22.449,37.457}, {22.477,37.467}},
        {{22.644,37.556}, {22.687,37.573}, {22.716,37.604}, {22.72,37.633}},
    });
group(L"argolis", L"Corinth to Argos", -218, -218, L"Recorded journey",
    L"Argos is the intermediate city in a rapid two-day movement. On the northern stretch the hills narrow passage into the Argive plain.",
    L"Polybius, Histories 5.18", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#18",
    {
        {{22.88,37.907}, {22.86,37.884}, {22.837,37.86}, {22.81,37.84}, {22.791,37.816}, {22.764,37.787}, {22.75,37.749}, {22.725,37.699}, {22.72,37.633}},
    });
group(L"sellasia", L"Sparta and the Sellasia pass", -218, -218, L"Recorded journey",
    L"The northbound return leads past the field at Sellasia towards Tegea. The surprise approach to Sparta had taken a different course.",
    L"Polybius, Histories 5.23–24", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#23",
    {
        {{22.429,37.089}, {22.444,37.111}, {22.446,37.142}, {22.441,37.169}, {22.422,37.2}, {22.398,37.232}, {22.391,37.257}, {22.398,37.286}, {22.388,37.318}, {22.381,37.349}, {22.393,37.386}, {22.42,37.42}, {22.421,37.455}},
    });
group(L"laconia", L"Sparta to Amyklai", -218, -218, L"Recorded journey",
    L"Polybius places the column outside Sparta near the Menelaion on the way to Amyklai. The marker line avoids an invented passage through central Sparta.",
    L"Polybius, Histories 5.18–19", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#18",
    {
        {{22.465,37.086}, {22.464,37.077}, {22.462,37.067}, {22.455,37.053}, {22.45,37.036}},
    });
group(L"trichonis", L"The approach to Thermon", -218, -218, L"Reconstructed corridor",
    L"Stratos and Agrinion lay to the left on the advance. The account describes a constricted lakeside path. Its exact course beside Lake Trichonis is disputed.",
    L"Polybius, Histories 5.7–8", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#7",
    {
        {{21.307,38.628}, {21.345,38.617}, {21.392,38.613}, {21.418,38.607}, {21.451,38.605}},
        {{21.646,38.57}, {21.663,38.58}, {21.675,38.59}},
    });
group(L"macedon", L"Edessa to Larisa", -217, -217, L"Reconstructed corridor",
    L"Polybius gives six days between Edessa and Larisa. The Pierian lowlands offer one possible corridor. River crossings and the choice of pass remain open.",
    L"Polybius, Histories 5.97", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#97",
    {
        {{22.054,40.8}, {22.114,40.789}, {22.155,40.74}, {22.19,40.682}, {22.23,40.623}, {22.25,40.543}},
        {{22.349,40.455}, {22.408,40.397}, {22.445,40.319}, {22.471,40.262}, {22.509,40.192}, {22.536,40.11}, {22.549,40.051}, {22.552,40.012}},
        {{22.535,39.855}, {22.517,39.81}, {22.485,39.768}, {22.459,39.696}, {22.42,39.64}},
    });
group(L"meliteia", L"Larisa to Meliteia", -217, -217, L"Reconstructed corridor",
    L"Philip set out at night and approached Meliteia by dawn. The plain provides an approach towards the Enipeus, but the account locates no ford.",
    L"Polybius, Histories 5.97–99", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#97",
    {
        {{22.42,39.64}, {22.431,39.578}, {22.424,39.506}, {22.421,39.46}, {22.41,39.394}, {22.391,39.326}},
        {{22.397,39.269}, {22.414,39.235}, {22.449,39.17}, {22.465,39.107}, {22.457,39.038}},
    });
group(L"maroneia", L"Maroneia towards Neapolis", -188, -188, L"Recorded journey",
    L"Livy mentions a halt in Maronitan territory, grain deliveries, and a march past the territory of Abdera to Neapolis. The guides avoid assigning the camp to Maroneia itself.",
    L"Livy, History of Rome 38.40–41", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b40",
    {
        {{25.549,40.903}, {25.488,40.921}, {25.38,40.961}, {25.302,41.006}, {25.22,41.031}, {25.172,41.103}, {25.094,41.114}},
        {{24.948,41.082}, {24.869,41.076}, {24.779,41.03}, {24.697,41.021}},
        {{24.579,40.997}, {24.506,40.975}, {24.448,40.954}, {24.444,40.952}},
    });
group(L"troad", L"Dardanos to Troy", -190, -190, L"Recorded journey",
    L"The consul moved along the Hellespont past Rhoiteion and camped in the plain below Troy. The shoreline and the camp have changed or remain uncertain.",
    L"Livy, History of Rome 37.37", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#a37",
    {
        {{26.382,40.078}, {26.367,40.059}, {26.348,40.045}, {26.337,40.029}, {26.318,40.015}, {26.305,40.009}, {26.298,39.994}, {26.282,39.981}, {26.263,39.966}},
    });
group(L"sipylus", L"Thyateira to Magnesia by Sipylus", -190, -190, L"Recorded journey",
    L"Antiochus withdrew towards Magnesia and crossed the river called Phrygius in Livy. A gap in the plain leaves the crossing unresolved.",
    L"Livy, History of Rome 37.37–38", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#a37",
    {
        {{27.83,38.918}, {27.806,38.872}, {27.754,38.816}, {27.701,38.75}, {27.658,38.696}, {27.586,38.673}},
        {{27.494,38.636}, {27.452,38.62}, {27.433,38.613}},
    });
group(L"ephesus", L"Ephesus to Magnesia on the Maeander", -189, -189, L"Recorded journey",
    L"The meeting at Magnesia preceded the need to collect boats at the Maeander. Only the approach to the city is shown.",
    L"Livy, History of Rome 38.12–13", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b12",
    {
        {{27.349,37.942}, {27.382,37.938}, {27.404,37.909}, {27.431,37.895}, {27.454,37.881}, {27.481,37.86}, {27.523,37.85}},
    });
group(L"harpasos", L"The Harpasos to Antioch on the Maeander", -189, -189, L"Recorded journey",
    L"Livy names the Harpasos and a camp at Antioch. The guide follows the valley towards the supply rendezvous, leaving the crossing and the camp open.",
    L"Livy, History of Rome 38.13", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b13",
    {
        {{28.337,37.828}, {28.382,37.834}, {28.416,37.85}, {28.481,37.856}, {28.536,37.865}},
    });
group(L"tabai", L"Antioch to Tabai", -189, -189, L"Recorded journey",
    L"Livy puts Gordiutichos between the Maeander valley and Tabai. The lines suggest approaches to the uplands without assigning the intermediate place a modern site.",
    L"Livy, History of Rome 38.13", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b13",
    {
        {{28.548,37.874}, {28.566,37.827}, {28.571,37.772}, {28.602,37.714}, {28.65,37.675}},
        {{28.759,37.568}, {28.816,37.521}, {28.822,37.472}, {28.857,37.443}},
    });
group(L"kibyra", L"Tabai towards Kibyra", -189, -189, L"Recorded journey",
    L"The route turned into the upper Indus drainage of southwestern Anatolia. The text distinguishes the main column from a detachment sent ahead. The guides leave the fort unplaced.",
    L"Livy, History of Rome 38.13–14", L"https://www.gutenberg.org/cache/epub/44318/pg44318-images.html#b13",
    {
        {{28.857,37.443}, {28.901,37.43}, {28.976,37.424}, {29.039,37.409}, {29.092,37.368}},
        {{29.311,37.277}, {29.345,37.24}, {29.412,37.197}, {29.46,37.187}, {29.49,37.162}},
    });
group(L"isinda", L"The approach to the Termessos pass", -189, -189, L"Reconstructed corridor",
    L"Isinda appealed for help and Manlius approached Termessos. The guide follows the upland corridor. No stop at Aspendos is inferred from a diplomatic meeting.",
    L"Polybius, Histories 21.35", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/21%2A.html#35",
    {
        {{30.167,37.081}, {30.209,37.076}, {30.249,37.051}, {30.304,37.028}, {30.367,37.02}, {30.407,37.027}, {30.458,37.013}},
    });
group(L"sagalassos", L"Towards the territory of Sagalassos", -189, -189, L"Reconstructed corridor",
    L"A meeting with envoys by a lake preceded entry into the territory of Sagalassos. This possible inland approach stops short of the mountain city.",
    L"Polybius, Histories 21.36", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/21%2A.html#36",
    {
        {{30.129,37.657}, {30.162,37.658}, {30.204,37.683}, {30.258,37.691}, {30.306,37.679}, {30.361,37.635}, {30.426,37.629}, {30.491,37.636}},
    });
group(L"labraunda", L"Sacred Way from Mylasa to Labraunda", -323, -30, L"Road evidence",
    L"A road with surviving paved sections, terraces and roadside springs linked the city to the mountain sanctuary. The dates select its Hellenistic context. The line generalises the ascent.",
    L"Christina Williamson, Urban Rituals in Sacred Landscapes, ch. 3, fig. 3.10", L"https://brill.com/downloadpdf/display/book/9789004461277/BP000013.pdf#page=38",
    {
        {{27.79,37.303}, {27.794,37.32}, {27.797,37.339}, {27.803,37.353}, {27.806,37.37}, {27.81,37.385}, {27.812,37.399}, {27.817,37.407}, {27.82,37.419}},
    });
group(L"didyma", L"Processional approaches to Didyma", -299, -100, L"Reconstructed corridor",
    L"Inscriptions and fieldwork suggest changes in the procession between Miletos and Didyma. These short approaches illustrate the Hellenistic problem. The intervening hill route is open.",
    L"A. Slawisch and T. C. Wilkinson, AJA 122.1 (2018), 101 ff.", L"https://doi.org/10.3764/aja.122.1.0101",
    {
        {{27.278,37.522}, {27.281,37.507}, {27.282,37.49}, {27.284,37.477}},
        {{27.247,37.419}, {27.245,37.403}, {27.251,37.395}, {27.256,37.385}},
    });
group(L"marsyas", L"The Marsyas corridor", -221, -221, L"Recorded journey",
    L"From Apamea and Laodicea Antiochus III entered the valley between Lebanon and Anti-Lebanon. Marshes narrowed the passage. Its southern defences cannot be placed securely. Polybius 5.61 describes a later return.",
    L"Polybius, Histories 5.45–46", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#45",
    {
        {{36.417,35.387}, {36.452,35.31}, {36.55,35.198}, {36.61,35.113}, {36.66,34.991}, {36.69,34.816}, {36.66,34.696}, {36.6,34.61}, {36.519,34.557}},
        {{36.469,34.456}, {36.432,34.352}, {36.381,34.214}, {36.282,34.092}, {36.188,34.002}, {36.104,33.922}, {36.056,33.84}},
    });
group(L"botrys", L"Marathus to Berytus", -218, -218, L"Recorded journey",
    L"Polybius places Botrys between the headland of Theoprosopon and Berytus. The trace follows the coastal strip, leaving the difficult headland passage open.",
    L"Polybius, Histories 5.68", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#68",
    {
        {{35.932,34.786}, {35.949,34.75}, {36.011,34.657}, {36.035,34.584}, {36.023,34.55}, {35.99,34.517}, {35.953,34.487}, {35.921,34.465}, {35.858,34.429}, {35.823,34.396}, {35.777,34.358}, {35.75,34.318}},
        {{35.676,34.251}, {35.684,34.195}, {35.67,34.127}, {35.662,34.068}, {35.663,33.994}, {35.618,33.935}, {35.57,33.888}, {35.512,33.886}},
    });
group(L"porphyrion", L"Berytus to Sidon", -218, -218, L"Recorded journey",
    L"The march reached the Damuras river and a narrow passage above the sea. Three detachments approached on different ground. The map shows the broader land corridor, leaving the fleet separate.",
    L"Polybius, Histories 5.68–70", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#68",
    {
        {{35.512,33.886}, {35.507,33.838}, {35.501,33.782}, {35.466,33.728}, {35.463,33.689}, {35.446,33.641}, {35.41,33.604}, {35.392,33.563}},
    });
group(L"philoteria", L"Philoteria and Scythopolis", -218, -218, L"Recorded journey",
    L"The two supply centres lay by the lake outlet and the Jordan plain. The ascent towards Atabyrium is separate because the intervening mountain route is uncertain. No link to Sidon is assumed.",
    L"Polybius, Histories 5.70", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#70",
    {
        {{35.549,32.609}, {35.546,32.597}, {35.543,32.586}, {35.539,32.57}, {35.527,32.534}, {35.503,32.504}},
        {{35.416,32.619}, {35.406,32.64}, {35.4,32.663}, {35.39,32.684}},
    });
group(L"gadara", L"Abila and Gadara towards Rabbatama", -218, -218, L"Recorded journey",
    L"Polybius records Abila and Gadara before a move to the hill of Rabbatama. The northern uplands and southern approach are shown separately. The crossing of the intervening valleys is unresolved.",
    L"Polybius, Histories 5.71", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#71",
    {
        {{35.869,32.682}, {35.843,32.651}, {35.804,32.637}, {35.753,32.642}, {35.71,32.644}, {35.677,32.656}},
        {{35.908,32.154}, {35.884,32.094}, {35.866,32.049}, {35.886,32.005}, {35.93,31.955}},
    });
group(L"pelusium", L"Pelusium towards Raphia", -217, -217, L"Recorded journey",
    L"Ptolemy IV skirted Mount Casius and marshes on the way across northern Sinai. The ancient shore is uncertain here. The eastern section stops short of Raphia because the source places camp before the town.",
    L"Polybius, Histories 5.80", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#80",
    {
        {{32.59,30.993}, {32.674,30.987}, {32.754,30.996}, {32.863,30.995}},
        {{33.73,31.03}, {33.84,31.064}, {33.93,31.096}, {34.01,31.14}, {34.1,31.198}, {34.163,31.237}},
    });
group(L"raphia", L"Gaza to Raphia", -217, -217, L"Recorded journey",
    L"From Gaza Antiochus III moved down the coastal plain and passed Raphia before camping. Compare the approach from Pelusium. The bivouacs cannot be pinned down from the reported distances alone.",
    L"Polybius, Histories 5.80", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/5%2A.html#80",
    {
        {{34.452,31.52}, {34.434,31.483}, {34.401,31.438}, {34.365,31.395}, {34.323,31.35}, {34.284,31.324}, {34.243,31.291}, {34.218,31.272}},
    });
group(L"ecbatana", L"From Ecbatana across Media", -209, -209, L"Reconstructed corridor",
    L"The campaign moved east from Ecbatana. The trace gives an approximate exit from the uplands and a separate approach to the Ray plain. Ray helps compare the longer trading corridor and is not a recorded halt here.",
    L"Polybius, Histories 10.27–28", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/10%2A.html#27",
    {
        {{48.516,34.806}, {48.61,34.839}, {48.736,34.879}, {48.873,34.912}, {49.064,35.016}, {49.231,35.089}, {49.46,35.114}},
        {{50.501,35.141}, {50.639,35.289}, {50.81,35.42}, {51.012,35.489}, {51.196,35.547}, {51.447,35.594}},
    });
group(L"hecatompylos", L"The desert margin to Hecatompylos", -209, -209, L"Reconstructed corridor",
    L"The account stresses underground water channels on the advance to Hecatompylos. The Ray approach and the northern desert margin are geographic hypotheses. No individual well or gate is fixed.",
    L"Polybius, Histories 10.28–29", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/10%2A.html#28",
    {
        {{51.447,35.594}, {51.596,35.53}, {51.737,35.497}, {51.916,35.443}, {52.1,35.358}},
        {{52.497,35.287}, {52.699,35.282}, {52.898,35.342}, {53.063,35.405}, {53.21,35.491}, {53.4,35.58}, {53.566,35.657}, {53.712,35.749}, {53.877,35.849}, {54.038,35.961}},
    });
group(L"hyrcania", L"From Hecatompylos towards Hyrcania", -209, -209, L"Reconstructed corridor",
    L"Polybius describes a difficult mountain passage after Tagae. This reconstruction takes one possible northern approach towards the Alborz and ends before the disputed pass.",
    L"Polybius, Histories 10.29–31", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/10%2A.html#29",
    {
        {{54.038,35.961}, {54.119,36.035}, {54.224,36.111}, {54.28,36.197}, {54.289,36.268}, {54.231,36.345}, {54.218,36.412}},
    });
group(L"bactra", L"The Arius valley and the approach to Bactra", -208, -206, L"Reconstructed corridor",
    L"The Arius crossing and the subsequent advance towards Bactra belong to the same campaign. The valley and northern foothills suggest broad approaches. The ford and the intervening route remain open.",
    L"Encyclopaedia Iranica, Euthydemus, and Polybius, Histories 10.49", L"https://www.iranicaonline.org/articles/euthydemus/",
    {
        {{62.189,34.351}, {62.29,34.355}, {62.43,34.367}, {62.571,34.398}, {62.739,34.413}},
        {{65.733,36.648}, {65.986,36.687}, {66.173,36.733}, {66.399,36.772}, {66.562,36.761}, {66.715,36.744}, {66.898,36.75}},
    });
group(L"hindukush", L"Bactria to the Kabul valley", -206, -206, L"Reconstructed corridor",
    L"After the Bactrian settlement Antiochus crossed the Hindu Kush. Two approaches indicate the geographical scale only. The break spans the mountains because neither the pass nor a day-by-day route is fixed.",
    L"Encyclopaedia Iranica, Antiochus III, and Polybius, Histories 11.34", L"https://www.iranicaonline.org/articles/antiochus-1-thirteen-kings-of-the-seleucid-dynasty/",
    {
        {{66.898,36.75}, {67.097,36.718}, {67.32,36.688}, {67.567,36.65}, {67.735,36.63}, {67.913,36.545}},
        {{69.21,35.075}, {69.221,34.971}, {69.193,34.85}, {69.155,34.754}, {69.13,34.646}, {69.17,34.534}},
    });
group(L"arachosia", L"The return across Arachosia", -206, -206, L"Reconstructed corridor",
    L"Polybius names Arachosia and the crossing of the Erymanthus, the Helmand. Short valley sections illustrate a possible southwestern approach. Kandahar serves as a geographic anchor and the ford remains unmarked.",
    L"Polybius, Histories 11.34", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/11%2A.html#34",
    {
        {{67.317,32.496}, {67.148,32.344}, {66.954,32.182}, {66.736,32.019}, {66.502,31.931}, {66.341,31.816}, {66.128,31.713}, {65.922,31.649}, {65.72,31.61}, {65.465,31.568}, {65.247,31.536}, {64.993,31.509}, {64.802,31.513}, {64.625,31.555}},
    });
group(L"drangiana", L"Towards Drangiana by the Helmand", -206, -205, L"Reconstructed corridor",
    L"The return continued through Drangiana towards winter quarters in Carmania. The lower Helmand is one possible guide to the eastern part. The desert crossing towards Carmania and the winter camp are unlocated.",
    L"Polybius, Histories 11.34", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Polybius/11%2A.html#34",
    {
        {{64.268,31.439}, {64.198,31.324}, {64.093,31.184}, {64.018,31.056}, {63.858,30.917}, {63.667,30.759}, {63.479,30.627}, {63.313,30.512}, {63.05,30.449}, {62.83,30.465}, {62.578,30.504}, {62.312,30.568}, {62.14,30.675}, {61.992,30.829}, {61.885,30.96}},
    });
