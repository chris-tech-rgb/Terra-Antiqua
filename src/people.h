// Included by Gazetteer after the settlement and road indexes. The sequence is
// literary evidence. It supplies neither dated occupation phases nor a track.
struct PersonStop {
    int row;
    double x, y;
    Str name, lines, note;
    int kind; // 0 named, 1 nearby or approximate, 2 inferred, 3 unplaced
    Str url;
};
struct PersonRecord {
    int row;
    vector<PersonStop> stops;
};
vector<PersonRecord> people;
void loadPeople() {
    if (!physical || !people.empty())
        return;
    Entry person;
    person.key = L"person-horace";
    person.category = Person;
    person.en = L"Horace";
    person.zh = translatedKey(person.en);
    person.aliases = L"Quintus Horatius Flaccus|Q. Horatius Flaccus|Horatius";
    person.sourceRow = int(people.size());
    PersonRecord journey{add(std::move(person)), {}};

    // Locations are representative points from Pleiades (CC BY 3.0, 2026-12-21)
    // or the established settlement anchors. Use the latter whenever installed.
    // The optional settlement index can be absent. A missing settlement becomes
    // a reading only, with no invented occupation interval or settlement marker.
    auto stop = [&](Str key, Str name, Str lines, int kind, int place, double x, double y,
                    Str note, Str aliases = {}) {
        Str url = place ? L"https://pleiades.stoa.org/places/" + to_wstring(place) : Str{};
        int row = find(key);
        if (row < 0) {
            Entry e;
            e.key = key;
            e.en = name;
            e.zh = translatedKey(name);
            e.aliases = std::move(aliases);
            e.category = GeographicReference;
            e.subject = ReferenceType::Localities;
            e.x = x;
            e.y = y;
            row = add(std::move(e));
            if (place)
                addReading(key, note, L"Pleiades contributors · CC BY 3.0", url);
        }
        const auto& entry = all[row];
        ensure(kind >= 0 && kind <= 3 && ((entry.x == 0 && entry.y == 0) == (kind == 3)),
               "Invalid literary location");
        connect(journey.row, row);
        journey.stops.push_back({row, entry.x, entry.y, std::move(name), std::move(lines),
                                 std::move(note), kind, std::move(url)});
    };
    stop(L"settlement-rome", L"Roma", L"1", 0, 423025, 12.486, 41.891,
         L"The narrator leaves Rome. He gives no starting address or gate.");
    stop(L"settlement-pleiades-422844", L"Aricia", L"1–3", 0, 422844, 12.674053, 41.721691,
         L"He finds modest lodgings here. The point locates the town, not the inn.");
    stop(L"feature-forum-appii", L"Forum Appii", L"3–23", 0, 422927, 12.9975, 41.46639,
         L"The narrative turns to a night on a boat towed by a mule. The boarding place near the "
         L"road station is uncertain.", L"Forum Appi");
    stop(L"feature-feronia-tarracina", L"Feronia", L"23–26", 1, 432918, 13.1939605, 41.3152865,
         L"After landing, the travellers wash in water sacred to Feronia. The marker locates the "
         L"sanctuary area. The landing is unknown.", L"Lucus Feroniae|Feronia spring");
    stop(L"settlement-tarracina", L"Anxur", L"25–33", 0, 433143, 13.2486, 41.292,
         L"After a meal and three Roman miles of slow travel, the party approaches the heights of "
         L"Anxur, also called Tarracina.");
    stop(L"settlement-pleiades-432855", L"Fundi", L"34–36", 0, 432855, 13.427922, 41.357429,
         L"The party leaves Fundi. The poem gives no lodging place here.");
    stop(L"feature-formiae", L"Formiae", L"37–38", 2, 432839, 13.6035325, 41.2560395,
         L"The poet refers to the town of the Mamurra family. An editorial note identifies it as "
         L"Formiae.", L"Formia");
    stop(L"feature-sinuessa", L"Sinuessa", L"39–44", 1, 433122, 13.84483, 41.15229,
         L"Friends join the party at Sinuessa. The marker gives the vicinity of the ancient town.", L"Sinuesa");
    stop(L"feature-pons-campanus", L"Pons Campanus", L"45–46", 1, 433036, 13.9688025, 41.1317445,
         L"A small house near the bridge provides shelter. The poem does not say how long the "
         L"party stays.", L"Campanian Bridge");
    stop(L"settlement-capua", L"Capua", L"47–49", 0, 432754, 14.25, 41.086,
         L"The mules shed their pack saddles at ancient Capua. The town now called Capua stands "
         L"elsewhere.");
    stop(L"settlement-pleiades-432773", L"Caudium", L"50–51", 1, 432773, 14.641281, 41.064121,
         L"Their host’s villa overlooks the inns at Caudium. The point locates the town. The "
         L"villa site is unknown.");
    stop(L"settlement-pleiades-432721", L"Beneventum", L"71–76", 0, 432721, 14.781161, 41.130437,
         L"The narrator reports a near disaster as the innkeeper prepares dinner at Beneventum. "
         L"The inn’s location is unknown.");
    stop(L"feature-trivicum", L"Trivicum", L"77–81", 3, 442832, 0, 0,
         L"The poem places a smoky lodging near Trivicum. Neither the town nor the house can be "
         L"located securely.", L"Trivici Villa");
    stop(L"feature-horace-unnamed-town", L"Unnamed town", L"86–90", 3, 0, 0, 0,
         L"The party travels twenty-four Roman miles by carriage to a town the poet leaves "
         L"unnamed. The distance alone cannot locate it.");
    stop(L"settlement-pleiades-442525", L"Canusium", L"91–93", 2, 442525, 16.0651528, 41.2203553,
         L"The poet mentions Canusium when comparing bread and water. A stop here is inferred.");
    stop(L"feature-rubi", L"Rubi", L"94–95", 1, 442751, 16.4845354, 41.1171985,
         L"The party reaches Rubi after a long, wet journey. The modern town provides only an "
         L"approximate location.", L"Rubos|Ruvo di Puglia");
    stop(L"settlement-pleiades-442500", L"Barium", L"96–97", 0, 442500, 16.870331, 41.129222,
         L"The poem mentions the walls of Barium as the road grows worse. No gate or length of "
         L"stay is recorded.");
    stop(L"feature-gnatia", L"Gnatia", L"97–103", 0, 442573, 17.3898455386919, 40.88698043987628,
         L"Gnatia is the last town described before the journey ends. The point locates the "
         L"ancient settlement.", L"Egnatia|Gnathia");
    stop(L"settlement-pleiades-442509", L"Brundisium", L"104", 0, 442509, 17.946867, 40.641136,
         L"The final line ends both the journey and the poem at Brundisium. No onward voyage is "
         L"described.");

    // Resolve forward references only after every place has a directory row.
    auto citeLatin = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"Horace · Satires 1.5 · Latin text",
                   L"https://beta.perseus.tufts.edu/urn:cts:latinLit:phi0893.phi004.perseus-lat2:1.5/");
    };
    auto citeKline = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"Horace · Satires 1.5 · A. S. Kline, English translation",
                   L"https://www.poetryintranslation.com/PITBR/Latin/HoraceSatiresBkISatV.php");
    };
    auto citeSmart = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"Horace · Satires 1.5 · Smart and Buckley, note 10",
                   L"https://beta.perseus.tufts.edu/urn:cts:latinLit:phi0893.phi004.perseus-eng2/line:1.5/");
    };
    auto citeStrabo = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"Strabo · Geography 5.3.6 · Canal and road",
                   L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng4/section:5.3.6/");
    };
    auto citeSCABEC = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"SCABEC · Archaeological area of Sinuessa",
                   L"https://www.scabec.it/en/luoghi/area-archeologica-di-sinuessa");
    };
    auto citeGetty = [&](const Str& key, const Str& prose = {}) {
        addReading(key, prose, L"Getty Thesaurus of Geographic Names · Rubi",
                   L"https://www.getty.edu/vow/TGNFullDisplay?english=Y&find=&nation=&place=&subjectid=7004107");
    };
    citeLatin(L"person-horace",
              L"In Satires 1.5 Horace narrates a journey from [[settlement-rome:Rome]] to "
              L"[[settlement-pleiades-442509:Brundisium]]. He names the [[road-appia:Via Appia]] "
              L"early in the poem and describes an overnight boat trip before reaching "
              L"[[settlement-tarracina:Anxur]]. The poem gives no year or continuous route.");
    citeKline(L"person-horace");
    citeSmart(L"person-horace");
    citeStrabo(L"person-horace");
    citeLatin(L"feature-forum-appii",
              L"Forum Appii was a stopping place on the [[road-appia:Via Appia]] between "
              L"[[settlement-pleiades-422844:Aricia]] and [[settlement-tarracina:Tarracina]]. In "
              L"lines 3–23 of his satire, [[person-horace:Horace]] moves from the bustle of the "
              L"station to a boat journey through the marshes. The text leaves the boarding point "
              L"uncertain.");
    citeStrabo(L"feature-forum-appii");
    citeLatin(L"feature-feronia-tarracina",
              L"The sanctuary of Feronia lay near [[settlement-tarracina:Tarracina]]. In lines 23–26, "
              L"[[person-horace:Horace]] describes washing in the sacred water after leaving the "
              L"boat. The point represents the sanctuary area. Neither the spring nor the landing can "
              L"be fixed precisely.");
    citeLatin(L"feature-formiae",
              L"Formiae was a coastal town southeast of [[settlement-pleiades-432855:Fundi]]. In "
              L"lines 37–38, [[person-horace:Horace]] refers to the home town of the Mamurra family. "
              L"A note in the Smart and Buckley edition identifies it with Formiae. The poem leaves "
              L"the house unnamed.");
    citeSmart(L"feature-formiae");
    citeLatin(L"feature-sinuessa",
              L"Sinuessa stood on the coast southeast of [[feature-formiae:Formiae]]. In lines 39–44, "
              L"[[person-horace:Horace]] describes meeting friends here. Archaeological finds help "
              L"locate the ancient town, but the precise meeting place is unknown.");
    citeSCABEC(L"feature-sinuessa");
    citeLatin(L"feature-pons-campanus",
              L"Pons Campanus was a bridge on the approach from [[feature-sinuessa:Sinuessa]] to "
              L"[[settlement-capua:Capua]]. In lines 45–46, [[person-horace:Horace]] locates a small "
              L"house nearby. The passage leaves both the site of the house and the length of the "
              L"stay uncertain.");
    citeLatin(L"feature-trivicum",
              L"Trivicum is a landmark in the account between "
              L"[[settlement-pleiades-432721:Beneventum]] and [[feature-rubi:Rubi]]. In lines 79–81, "
              L"[[person-horace:Horace]] describes a smoky house nearby. The proposed identification "
              L"in Pleiades is tentative, so this episode has no map point.");
    citeLatin(L"feature-horace-unnamed-town",
              L"The poem places an unnamed town twenty-four Roman miles by carriage from the lodging "
              L"near [[feature-trivicum:Trivicum]]. In lines 86–90, [[person-horace:Horace]] mentions "
              L"water for sale and bread that keeps well. The starting point is uncertain and these "
              L"clues do not identify a unique destination.");
    citeLatin(L"feature-rubi",
              L"Rubi was an inland town west of [[settlement-pleiades-442500:Barium]]. In lines "
              L"94–95, [[person-horace:Horace]] describes reaching it after a long journey in the "
              L"rain. The point uses the modern town as an approximate guide to the ancient locality.");
    citeGetty(L"feature-rubi");
    citeLatin(L"feature-gnatia",
              L"Gnatia was a coastal settlement between [[settlement-pleiades-442500:Barium]] and "
              L"[[settlement-pleiades-442509:Brundisium]]. In lines 97–103, [[person-horace:Horace]] "
              L"recounts a local story about incense. The site of the sanctuary in the story remains "
              L"uncertain.");
    people.push_back(std::move(journey));
}
