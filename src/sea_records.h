// Catalogue anchors and offshore drafting controls have different meanings.
// Dates bracket a narrative episode, never a regular sailing service.
struct SeaRecord {
    int first, last, year;
    Str cite;
    vector<Call> calls;
    vector<vector<pair<double, double>>> legs;
};
map<int, SeaRecord> seaRecords;
void loadSeaRecords() {
    if (!physical || voyage < 0 || !seaRecords.empty())
        return;
    // Some named places have no independent settlement phase or surveyed port.
    // Supply a linked reference without adding an occupation claim.
    auto locality = [&](Str key, Str title, Str aliases, int place, Str text) {
        Entry e;
        e.key = key;
        e.en = title;
        e.zh = translatedKey(title);
        e.aliases = aliases;
        e.category = GeographicReference;
        e.subject = ReferenceType::Localities;
        add(std::move(e));
        addReading(key, text, L"Pleiades · " + title, L"https://pleiades.stoa.org/places/" + to_wstring(place));
    };
    locality(L"feature-seleucia-pieria", L"Seleucia Pieria", L"Syrian Seleucia|Seleukeia Pieria", 658483,
             L"Seleucia Pieria was a harbour on the northeastern Mediterranean coast. Acts identifies it as the departure point for Salamis on Cyprus.");
    locality(L"feature-perga", L"Perga", L"Perge", 639048,
             L"Perga lay inland from the southern coast of Asia Minor. Its position locates the destination in Acts but cannot fix the landing place.");
    locality(L"feature-samothrace", L"Samothrace", L"Samothrake", 501597,
             L"Samothrace is an island in the northern Aegean between the Asian coast and the shore of Thrace. The voyage account names the island without identifying a particular anchorage.");
    locality(L"feature-neapolis-thrace", L"Neapolis · Thrace", L"Neapolis|Kavala|Kavalla", 501523,
             L"Neapolis was a port on the northern Aegean shore. It follows Samothrace in the crossing described in Acts.");
    locality(L"feature-sidon", L"Sidon", L"Saida", 678393,
             L"Sidon lies on the eastern Mediterranean coast north of Caesarea. Acts reports that a ship from Caesarea put in here the following day.");
    locality(L"feature-syracuse", L"Syracuse", L"Syracusae|Syrakousai|Siracusa", 462503,
             L"Syracuse lies on the east coast of Sicily. A voyage in Acts includes a three-day stay here before the crossing to Rhegium.");
    locality(L"feature-lilybaeum", L"Lilybaeum", L"Marsala", 462281,
             L"Lilybaeum occupied the western end of Sicily. The African War places the departure for the North African coast here.");
    locality(L"feature-neapolis-africa", L"Neapolis · Africa", L"Neapolis|Nabeul", 315093,
             L"This coastal settlement in North Africa lay along the approach to Hadrumetum. The African War describes the fleet passing it at sea.");
    locality(L"feature-hyssus", L"Hyssus", L"Hyssos|Psoron Limen", 857291,
             L"Hyssus was a harbour east of Trapezus on the southern shore of the Black Sea. Arrian describes reaching it on the first day.");
    locality(L"feature-athenae", L"Athenae · Black Sea", L"Athenae|Athenai", 857050,
             L"Athenae stood on the southern shore of the Black Sea. Arrian describes the shelter available here in a storm. This place is distinct from Athens in Greece.");
    locality(L"feature-apsarus", L"Apsarus · Black Sea", L"Apsaros|Apsarus|Gonio", 857032,
             L"Apsarus was a fort near the southeastern shore of the Black Sea. Arrian describes calling here and inspecting the fortifications.");
    locality(L"feature-palaeste", L"Palaeste", L"Palasë", 481942,
             L"The text of the Civil War places the landing near a rocky coast. The reference point locates Palaeste at a regional scale and leaves the precise beach uncertain.");
    locality(L"feature-didyma", L"Didyma", L"Branchidai|Didyma", 599593,
             L"Didyma was a sanctuary south of Miletus. A processional road across the coastal hills linked the two places.");
    locality(L"feature-porphyrites", L"Mons Porphyrites", L"Porphyrites", 766391,
             L"The porphyry quarries lie in the Eastern Desert west of the Red Sea. Stone transport linked the extraction area to the Nile valley.");
    locality(L"feature-claudianus", L"Mons Claudianus", L"Claudianus", 766348,
             L"Mons Claudianus is a quarry site in the Eastern Desert east of the Nile. Roads from the valley carried supplies towards the quarry.");
    auto addSea = [&](Str key, Str title, Str text, Str chapter, SeaRecord route,
                      vector<int> places) {
        Entry article;
        article.key = key;
        article.en = title;
        article.zh = translatedKey(title);
        article.category = Voyage;
        ensure(places.size() == route.calls.size() && route.legs.size() + 1 == places.size(),
               "Unexpected itinerary size");
        int row = add(std::move(article));
        all[row].words += fold(route.cite) + L"|" + fold(L"Sea voyages") + L"|";
        for (auto& point : route.calls)
            all[row].words += fold(point.name) + L"|" + fold(translatedKey(point.name)) + L"|";
        connect(row, voyage);
        if (chapter.starts_with(L"https://"))
            addReading(key, text, route.cite, chapter);
        else if (!chapter.empty()) {
            addReading(key, text, route.cite, L"https://bible.usccb.org/bible/acts/" + chapter);
            addReading(key, L"", L"Cambridge Companion to St Paul · chronology, p. xx",
                       L"https://assets.cambridge.org/97805217/81558/frontmatter/9780521781558_frontmatter.pdf#page=19");
        } else {
            addReading(key, text, route.cite, L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Rutilius_Namatianus/text%2A.html");
            addReading(key, L"", L"Sailing Along the Coast of North Etruria · chronology",
                       L"https://doi.org/10.1007/978-3-031-23133-9_8");
        }
        for (size_t i = 0; i < places.size(); ++i) {
            const auto& point = route.calls[i];
            if (*point.ref) {
                connect(row, find(point.ref));
                linkPhrase(key, point.name, point.ref);
                linkPhrase(key, translatedKey(point.name), point.ref);
            }
            addReading(key, L"", L"Pleiades · " + Str(point.name),
                       L"https://pleiades.stoa.org/places/" + to_wstring(places[i]));
        }
        seaRecords.emplace(row, std::move(route));
    };
    addSea(L"voyage-seleucia", L"Seleucia to Salamis",
           L"Acts places the departure at Seleucia on the Syrian coast and the arrival at Salamis on the east coast of Cyprus. The account continues overland across the island.",
           L"13?29=", {44, 49, 47, L"Acts 13:4–5", {
                {L"Seleucia Pieria", L"feature-seleucia-pieria", 35.9285965, 36.1212645},
                {L"Salamis", L"settlement-pleiades-707617", 33.902516, 35.1848}
           }, {
               {{35.88, 36.1}, {35.5, 35.88}, {34.92, 35.45}, {34.54, 35.21}, {34.21, 35.148}, {33.96, 35.18}}
           }}, {658483, 707617});
    addSea(L"voyage-paphos", L"Paphos to Perga",
           L"Acts names Paphos on Cyprus as the departure point and Perga in Pamphylia as the destination. Perga lies inland. The offshore line stops short of the coast because the account does not identify a landing site.",
           L"13?29=", {44, 49, 47, L"Acts 13:13", {
                {L"Paphos", L"settlement-pleiades-707586", 32.406593, 34.757212},
                {L"Perga", L"feature-perga", 30.853259, 36.964466}
           }, {
               {{32.32, 34.72}, {32.14, 34.84}, {32.045, 35.135}, {31.87, 35.62}, {31.39, 36.24}, {31.05, 36.67}, {30.91, 36.78}}
           }}, {707586, 639048});
    addSea(L"voyage-samothrace", L"Troas to Neapolis",
           L"The passage from Troas to Neapolis crosses the northern Aegean. Acts names Samothrace between them. The island marker leaves the anchorage unspecified.",
           L"16", {48, 51, 50, L"Acts 16:11", {
                {L"Troas", L"settlement-pleiades-550434", 26.156944, 39.751667},
                {L"Samothrace", L"feature-samothrace", 25.576238, 40.452314},
                {L"Neapolis", L"feature-neapolis-thrace", 24.414039, 40.934324}
           }, {
               {{26.11, 39.77}, {26.106, 39.876}, {25.92, 39.971}, {25.67, 40.024}, {25.518, 40.16}, {25.418, 40.381}, {25.37, 40.46}},
               {{25.37, 40.46}, {25.192, 40.56}, {24.95, 40.718}, {24.817, 40.817}, {24.744, 40.804}, {24.654, 40.804}, {24.55, 40.839}, {24.43, 40.892}}
           }}, {550434, 501597, 501523});
    addSea(L"voyage-assos", L"Troas to Mytilene",
           L"The ship rounded the coast from Troas to Assos before continuing to Mytilene. Acts distinguishes the ship’s course from Paul’s journey overland to join it at Assos.",
           L"20", {56, 57, 57, L"Acts 20:13–15", {
                {L"Troas", L"settlement-pleiades-550434", 26.156944, 39.751667},
                {L"Assos", L"settlement-pleiades-550463", 26.337061, 39.490601},
                {L"Mytilene", L"settlement-pleiades-550763", 26.547048, 39.110475}
           }, {
               {{26.097, 39.735}, {26.046, 39.58}, {26.015, 39.47}, {26.125, 39.415}, {26.328, 39.428}},
               {{26.328, 39.428}, {26.475, 39.395}, {26.532, 39.305}, {26.583, 39.213}, {26.609, 39.117}}
           }}, {550434, 550463, 550763});
    addSea(L"voyage-sidon", L"Caesarea to Sidon",
           L"The first leg of the voyage towards Rome runs north along the eastern Mediterranean coast. Acts places the departure at Caesarea and the call at Sidon on the following day.",
           L"27", {59, 60, 59, L"Acts 27:1–3", {
                {L"Caesarea Maritima", L"settlement-pleiades-678401", 34.892447, 32.501839},
                {L"Sidon", L"feature-sidon", 35.37279, 33.561947}
           }, {
               {{34.815, 32.505}, {34.82, 32.82}, {34.96, 33.171}, {35.183, 33.485}, {35.308, 33.553}}
           }}, {678401, 678393});
    addSea(L"voyage-syracuse", L"Syracuse to Rhegium",
           L"From Syracuse on the east coast of Sicily the voyage continued to Rhegium on the mainland side of the strait. Acts records a three-day stay at Syracuse before this crossing.",
           L"28?28=", {59, 60, 60, L"Acts 28:12–13", {
                {L"Syracuse", L"feature-syracuse", 15.283336, 37.070079},
                {L"Rhegium", L"settlement-pleiades-452416", 15.64393, 38.109279}
           }, {
               {{15.392, 37.043}, {15.531, 37.247}, {15.508, 37.612}, {15.512, 37.85}, {15.591, 38.062}}
           }}, {462503, 452416});
    addSea(L"voyage-centumcellae", L"Portus to Centumcellae",
           L"From Portus near the mouth of the Tiber, small boats followed the coast northwest to Centumcellae. Rutilius describes keeping within reach of beaches for shelter and entering the harbour in a strong southerly wind.",
           L"", {417, 417, 417, L"Rutilius Namatianus · De reditu suo I.179–248", {
                {L"Portus", L"port-portus", 12.256322, 41.777047},
                {L"Centumcellae", L"settlement-pleiades-413076", 11.79681, 42.091179}
           }, {
               {{12.166, 41.736}, {12.098, 41.814}, {11.956, 41.903}, {11.827, 41.976}, {11.759, 42.063}}
           }}, {423012, 413076});
    addSea(L"voyage-africa", L"Lilybaeum to Hadrumetum",
           L"The African War describes a crossing from western Sicily. The fleet passed Clupea and Neapolis before pausing offshore at Hadrumetum. The middle markers show coastal landmarks. The text does not place a landing at either one.",
           L"https://topostext.org/work/646#2", {-47, -47, -47, L"African War · 1–3", {
                {L"Lilybaeum", L"feature-lilybaeum", 12.42967, 37.80274},
                {L"Clupea", L"settlement-pleiades-314892", 11.11579, 36.83851, true},
                {L"Neapolis · Africa", L"feature-neapolis-africa", 10.71835, 36.44034, true},
                {L"Hadrumetum", L"settlement-pleiades-324716", 10.63878, 35.82587}
           }, {
               {{12.335, 37.76}, {12.05, 37.52}, {11.789, 37.31}, {11.432, 37.02}, {11.22, 36.83}},
               {{11.22, 36.83}, {11.09, 36.61}, {10.93, 36.467}, {10.763, 36.377}},
               {{10.763, 36.377}, {10.691, 36.241}, {10.674, 36.03}, {10.71, 35.852}}
           }}, {462281, 314892, 315093, 324716});
    addSea(L"voyage-utica", L"Utica to Caralis",
           L"The African War reports a voyage from Utica to Caralis in southern Sardinia, with arrival two days after departure. The line begins offshore. It leaves the ancient harbour approach at Utica unresolved.",
           L"https://topostext.org/work/646#98", {-46, -46, -46, L"African War · 98", {
                {L"Utica", L"settlement-pleiades-315248", 10.061482, 37.056255},
                {L"Caralis", L"settlement-pleiades-471899", 9.109522, 39.214886}
           }, {
               {{10.29, 37.079}, {10.422, 37.192}, {10.29, 37.381}, {10.03, 37.755}, {9.66, 38.237}, {9.333, 38.664}, {9.162, 38.974}, {9.125, 39.135}}
           }}, {315248, 471899});
    addSea(L"voyage-apsarus", L"Trapezus to Apsarus",
           L"Arrian describes sailing east along the Black Sea from Trapezus to Hyssus, taking shelter at Athenae and reaching Apsarus. This stretch ends at the fort. River mouths passed on the way are not treated as calls.",
           L"https://topostext.org/work/203#4", {131, 131, 131, L"Arrian · Periplus of the Euxine 4–9 · approximate year", {
                {L"Trapezus", L"settlement-pleiades-857359", 39.72845, 41.00588},
                {L"Hyssus", L"feature-hyssus", 40.03939, 40.94244},
                {L"Athenae", L"feature-athenae", 40.87422, 41.17231},
                {L"Apsarus", L"feature-apsarus", 41.57371, 41.57325}
           }, {
               {{39.753, 41.052}, {39.846, 41.043}, {40.025, 40.99}},
               {{40.025, 40.99}, {40.226, 41.014}, {40.47, 41.124}, {40.704, 41.215}, {40.864, 41.231}},
               {{40.864, 41.231}, {41.042, 41.306}, {41.24, 41.421}, {41.404, 41.528}, {41.508, 41.565}}
           }}, {857359, 857291, 857050, 857032});
    addSea(L"voyage-palaeste", L"Brundisium to Palaeste",
           L"Caesar describes leaving Brundisium and landing at Palaeste on a rocky coast the following day. The account names the place but gives no precise beach. The dashed course ends at sea.",
           L"https://topostext.org/work/135#3.6", {-48, -48, -48, L"Caesar · Civil War III.6", {
                {L"Brundisium", L"settlement-pleiades-442509", 17.94291, 40.63866},
                {L"Palaeste", L"feature-palaeste", 19.59981, 40.16103}
           }, {
               {{18.029, 40.715}, {18.253, 40.675}, {18.541, 40.555}, {18.794, 40.431}, {19.103, 40.293}, {19.336, 40.177}, {19.535, 40.109}}
           }}, {442509, 481942});
    // Additional place words occur only in these specific accounts.
    auto mention = [&](Str route, Str name, Str target) {
        linkPhrase(route, name, target);
        int place = find(target);
        if (place >= 0)
            linkPhrase(route, all[place].zh, target);
    };
    mention(L"voyage-seleucia", L"Cyprus", L"region-390");
    mention(L"voyage-paphos", L"Cyprus", L"region-390");
    mention(L"voyage-samothrace", L"Aegean", L"marine-100");
    mention(L"voyage-sidon", L"Mediterranean", L"marine-301");
    mention(L"voyage-sidon", L"Rome", L"settlement-rome");
    mention(L"voyage-sidon", L"Caesarea", L"settlement-pleiades-678401");
    mention(L"voyage-syracuse", L"Sicily", L"region-537");
    mention(L"voyage-centumcellae", L"Tiber", L"river-443");
    auto both = [&](Str key, Str name, Str target) {
        linkPhrase(key, name, target);
        Str term = translatedKey(L"Route mention | " + name);
        linkPhrase(key, term.empty() ? translatedKey(name) : term, target);
    };
    linkPhrase(L"voyage-africa", L"Neapolis", L"feature-neapolis-africa");
    both(L"voyage-africa", L"Sicily", L"region-537");
    both(L"voyage-utica", L"Sardinia", L"region-535");
    both(L"voyage-apsarus", L"Black Sea", L"marine-7");
    both(L"voyage-seleucia", L"Seleucia", L"feature-seleucia-pieria");
    both(L"feature-perga", L"Asia Minor", L"region-705");
    both(L"feature-seleucia-pieria", L"Mediterranean", L"marine-301");
    both(L"feature-seleucia-pieria", L"Salamis", L"settlement-pleiades-707617");
    both(L"feature-seleucia-pieria", L"Cyprus", L"region-390");
    both(L"feature-samothrace", L"Aegean", L"marine-100");
    both(L"feature-neapolis-thrace", L"Aegean", L"marine-100");
    both(L"feature-neapolis-thrace", L"Samothrace", L"feature-samothrace");
    both(L"feature-sidon", L"Mediterranean", L"marine-301");
    both(L"feature-sidon", L"Caesarea", L"settlement-pleiades-678401");
    both(L"feature-syracuse", L"Sicily", L"region-537");
    both(L"feature-syracuse", L"Rhegium", L"settlement-pleiades-452416");
    both(L"feature-lilybaeum", L"Sicily", L"region-537");
    linkPhrase(L"feature-neapolis-africa", L"Hadrumetum", L"settlement-pleiades-324716");
    linkPhrase(L"feature-hyssus", L"Trapezus", L"settlement-pleiades-857359");
    both(L"feature-hyssus", L"Black Sea", L"marine-7");
    both(L"feature-athenae", L"Black Sea", L"marine-7");
    both(L"feature-apsarus", L"Black Sea", L"marine-7");
    both(L"feature-didyma", L"Miletus", L"port-miletus");
    both(L"feature-porphyrites", L"Eastern Desert", L"region-325");
    both(L"feature-porphyrites", L"Red Sea", L"marine-22");
    both(L"feature-porphyrites", L"Nile", L"river-4");
    both(L"feature-claudianus", L"Eastern Desert", L"region-325");
    both(L"feature-claudianus", L"Nile", L"river-4");
    linkPhrase(L"road-didyma", L"Didyma", L"feature-didyma");
    both(L"road-porphyrites", L"porphyry quarries", L"feature-porphyrites");
    linkPhrase(L"road-claudianus", L"Mons Claudianus", L"feature-claudianus");
    linkPhrase(L"road-zoara", L"Areopolis", L"settlement-pleiades-697632");
}
