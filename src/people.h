// Included by Gazetteer after the settlement and road indexes. The sequence is
// literary evidence. It supplies neither dated occupation phases nor a track.
struct PersonStop {
    int row;
    double x, y;
    Str name, lines, note;
    int kind; // 0 named, 1 nearby or approximate, 2 inferred, 3 unplaced
    Str url, activity;
    int trip = 0;
    Str passageUrl;
    pair<Str, Str> parallel; // Optional second account of the same stop.
    // Contact and geographic precision are independent. A known island
    // seen from the ship need not be a location the traveller visited.
    enum class Contact { NoneRecorded, Ashore, Departure, Moored, Harbour, Passing, Sighted, Approach,
                         Bearing, ApproachLand, Reference };
    Contact contact = Contact::NoneRecorded;
    bool offshoreLandmark() const {
        return contact == Contact::Sighted || contact == Contact::Passing ||
               contact == Contact::Approach || contact == Contact::Bearing;
    }
};
struct Trip {
    Str label, date, summary, citation;
    int sample, first, last;
    int start, end;
    unsigned colour;
    // All-zero date fields mean a collection of undated observations.
    bool dated() const { return sample != 0; }
};
struct PersonRecord {
    int row;
    vector<PersonStop> stops;
    enum Account { Satire, Acts, Pliny, Geography, Correspondence, ReturnPoem,
                   Inspection, Pilgrimage, Confessions, Companion,
                   NileVisit, Procession, Tristia, YoungerLetters, MoralLetters,
                   Anabasis, Themistocles, Pausanias, Herald, Alexander, Herodotus } account = Satire;
    vector<Trip> trips;
    int primary = 0;
    // Keep persisted selectors and source IDs stable when earlier stages are added.
    int orderedTrip(int slot) const {
        static constexpr int march[] = {0,3,4,1,2,5,6};
        static constexpr int expedition[] = {0,3,1,2,4,8,5,6,7};
        if (account == Anabasis && trips.size() == size(march)) return march[slot];
        if (account == Alexander && trips.size() == size(expedition)) return expedition[slot];
        return slot;
    }
    bool usesRoads() const {
        return account == Satire || account == Acts || account == Correspondence ||
               account == Pilgrimage || account == Confessions || account == Companion || account == Procession ||
               account == YoungerLetters || account == MoralLetters || account == Anabasis ||
               account == Pausanias || account == Herald || account == Alexander;
    }
    bool horace() const { return account == Satire; }
    int number(int k) const { return k - trips[stops[k].trip].start + 1; }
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
    PersonRecord journey{add(std::move(person))};
    auto trip = [&](Str name, Str date, Str summary, Str cite, int sample, int first, int last, unsigned colour) {
        int i = int(journey.stops.size());
        journey.trips.push_back({name, date, summary, cite, sample, first, last, i, i, colour});
    };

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
        auto& entry = all[row];
        // A voyage-only locality may have a position on its call but none on its reading.
        if (kind < 3 && entry.category == GeographicReference && entry.x == 0 && entry.y == 0) {
            entry.x = x;
            entry.y = y;
        }
        if (auto alias = translatedKey(name); !alias.empty())
            entry.words += fold(alias) + L"|";
        ensure(kind >= 0 && kind <= 3 && ((entry.x == 0 && entry.y == 0) == (kind == 3)),
               "Invalid literary location");
        connect(journey.row, row);
        // A passage may describe a shore by an island, not the island centroid.
        bool anchor = entry.category == Settlement || entry.category == GeographicReference;
        journey.stops.push_back({row, anchor ? entry.x : x, anchor ? entry.y : y, std::move(name), std::move(lines),
                                 std::move(note), kind, std::move(url), {}, int(journey.trips.size()) - 1});
        journey.trips.back().end++;
        if (!journey.stops.back().name.empty())
            entry.words += fold(journey.stops.back().name) + L"|";
    };
    auto visit = [&](const Str& key, const Str& title, Str ref, int kind, int id, double lon, double lat,
                     const Str& activity, const Str& precision) {
        Str target = key;
        if (target.empty()) {
            target = L"settlement-pleiades-" + to_wstring(id);
            if (find(target) < 0)
                target = L"feature-journey-" + to_wstring(id);
        }
        const bool create = find(target) < 0;
        stop(target, title, std::move(ref), kind, id, lon, lat, precision.empty() ? activity : precision);
        auto& p = journey.stops.back();
        p.activity = activity;
        if (precision.empty())
            p.note.clear();
        if (create)
            readings[p.row].prose = activity;
        // A place record for an unlocated passage still needs a source.
        // A geography index can locate a town, but cannot document a visit.
        if (create || target.starts_with(L"place-")) {
            Str link, title = p.lines;
            if (journey.account == PersonRecord::Acts) {
                if (p.lines.starts_with(L"Gal."))
                    link = L"https://bible.usccb.org/bible/galatians/1";
                else {
                    title = L"Acts " + p.lines;
                    link = L"https://bible.usccb.org/bible/acts/" + p.lines.substr(0, p.lines.find(L':'));
                }
            } else if (journey.account == PersonRecord::Pliny)
                link = L"https://dcc.dickinson.edu/pliny-letters/6-16";
            else if (p.lines.starts_with(L"Epistles"))
                link = L"https://www.poetryintranslation.com/PITBR/Latin/Horace" +
                       Str(p.lines.starts_with(L"Epistles 1.") ? L"EpistlesBkIEpXIV.php" : L"EpistlesBkIIEpII.php");
            else
                link = L"https://www.poetryintranslation.com/PITBR/Latin/HoraceSatiresBkIISatI.php";
            addReading(target, L"", title, link);
        }
    };
    #include "horace_travels.inc"
    journey.primary = int(journey.trips.size());
    trip(L"To Brundisium", L"c. 37 BCE", L"", L"Satires 1.5", -37, -38, -37, 0x64efff);
    stop(L"settlement-rome", L"Roma", L"1–3", 0, 423025, 12.486, 41.891,
         L"The narrator leaves Rome. He gives no starting address or gate.");
    stop(L"settlement-pleiades-422844", L"Aricia", L"1–6", 0, 422844, 12.674053, 41.721691,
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
    stop(L"settlement-pleiades-432773", L"Caudium", L"50–70", 1, 432773, 14.641281, 41.064121,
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
    citeLatin(L"person-horace", L"Horace recalls his education and travels in several poems. In Satires 1.5 he recounts the journey from [[settlement-rome:Rome]] to [[settlement-pleiades-442509:Brundisium]] along the [[road-appia:Via Appia]] and by boat near [[settlement-tarracina:Anxur]].");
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
    int activityStart = journey.trips.back().start;
    auto activities = [&](initializer_list<const wchar_t*> notes) {
        ensure(notes.size() == journey.stops.size() - activityStart, "A passage requires one activity");
        int i = activityStart;
        for (auto text : notes)
            journey.stops[i++].activity = text;
    };
    activities({
        L"The narrator sets out from Rome for Aricia with Heliodorus as his travelling companion.",
        L"The narrator lodges in Aricia on the way to Forum Appii, a journey the party divides into two stages.",
        L"The narrator skips supper because of the bad water, then describes a night aboard a mule-towed boat.",
        L"The travellers in the poem wash their faces and hands in water sacred to Feronia after going ashore.",
        L"The narrator treats his sore eyes as Maecenas and his companions arrive at the hilltop town.",
        L"The narrator recalls leaving Fundi with his companions, laughing at the local magistrate’s finery.",
        L"The poem describes a tired party finding lodging and a meal in a town thought to be Formiae.",
        L"The narrator recalls embracing Virgil, Varius and Plotius when they meet at Sinuessa.",
        L"The party in the poem finds shelter by the bridge and receives firewood and salt.",
        L"The narrator and Virgil go to sleep at Capua while Maecenas goes off to play ball.",
        L"The narrator recalls lingering over supper at a villa overlooking the inns of Caudium.",
        L"The poem describes diners scrambling to save their supper as flames spread through the inn kitchen.",
        L"The speaker recalls taking shelter in the hills near Trivicum, where damp branches filled a house with smoke.",
        L"The poem describes a carriage ride of 24 Roman miles to stay in an unnamed town where water is sold.",
        L"The narrator compares local bread and water with those at Canusium, where a stop is only inferred.",
        L"The narrator describes the party reaching Rubi exhausted after a long trek on a road damaged by rain.",
        L"The narrator recalls better weather but a worse road all the way to the walls of Barium.",
        L"The narrator laughs at a local claim that incense melts without a flame at a sacred threshold.",
        L"The speaker ends both the journey and the poem at Brundisium, with no account of sailing onward."
    });
    #include "sabine_travels.inc"
    people.push_back(std::move(journey));

    Entry paul;
    paul.key = L"person-paul";
    paul.category = Person;
    paul.en = L"Paul";
    paul.zh = translatedKey(paul.en);
    paul.aliases = L"Paul of Tarsus|Paulus|Saint Paul|St Paul";
    paul.sourceRow = int(people.size());
    journey = {add(std::move(paul)), {}, PersonRecord::Acts};
    journey.primary = 1;
    #include "paul_travels.inc"
    activityStart = int(journey.stops.size());
    // Acts 28 reports the calls, not harbour positions or the roads between them.
    stop(L"feature-syracuse", L"Syracuse", L"12", 0, 462503, 15.283336, 37.070079,
         L"The town anchors the stop. The harbour berth is uncertain.");
    stop(L"settlement-pleiades-452416", L"Rhegium", L"13", 0, 452416, 15.64393, 38.109279,
         L"The city marks the crossing. The text gives no track through the strait.");
    stop(L"settlement-pleiades-432815", L"Puteoli", L"13–14", 0, 432815, 14.121869, 40.827957,
         L"The account leaves the way from the port to the Appian Way unspecified.", L"Pozzuoli|Dikaiarcheia");
    stop(L"feature-forum-appii", L"Forum Appii", L"15", 1, 422927, 12.9975, 41.46639,
         L"The station is a reference point. No exact place or duration of the meeting is given.");
    stop(L"feature-tres-tabernae", L"Three Taverns", L"15", 1, 423106, 12.87428228, 41.56167513,
         L"Both meetings appear in one verse. Their order here follows the road towards Rome.",
         L"Tres Tabernae|Tres Tabernas|Three Taverns on the Via Appia");
    stop(L"settlement-rome", L"Rome", L"16–17", 0, 423025, 12.486, 41.891,
         L"The city marker gives no address for the meeting.");
    for (int i = activityStart; i < int(journey.stops.size()); ++i)
        journey.stops[i].lines = L"28:" + journey.stops[i].lines;
    const Str acts = L"https://bible.usccb.org/bible/acts/28?28=";
    addReading(L"person-paul", L"Acts and Galatians describe Paul's travels across the eastern Mediterranean. His final journey here follows his transfer to [[settlement-rome:Rome]], including [[voyage-syracuse:the crossing to Rhegium]], [[settlement-pleiades-432815:Puteoli]] and the [[road-appia:Appian Way]].",
               L"Acts 28:11–31", acts);
    addReading(L"person-paul", L"", L"Cambridge Companion to St Paul · chronology, p. xx",
               L"https://assets.cambridge.org/97805217/81558/frontmatter/9780521781558_frontmatter.pdf#page=19");
    addReading(L"feature-tres-tabernae",
               L"Three Taverns was a road station southeast of [[settlement-rome:Rome]] on the "
               L"[[road-appia:Via Appia]]. Acts 28:15 names it alongside [[feature-forum-appii:Forum Appii]] "
               L"when describing people coming to meet [[person-paul:Paul]]. The meeting spot is unknown.",
               L"Acts 28:11–16 · Place sequence", acts);
    activities({
        L"The narrative records a three-day stay at Syracuse before sailing on.",
        L"The ship reaches Rhegium. After a day a south wind helps the party sail north.",
        L"They reach Puteoli on the second day and receive an invitation to stay for seven days.",
        L"People from Rome come out to meet the party as far as Forum Appii.",
        L"The same passage also names Three Taverns as a meeting place. Paul takes heart on seeing the visitors.",
        L"According to Acts, Paul enters Rome and three days later invites local leaders to meet him."
    });
    people.push_back(std::move(journey));
    #include "pliny_travels.inc"
    #include "passage_travels.inc"
    #include "strabo_travels.inc"
    #include "cicero_travels.inc"
    #include "rutilius_travels.inc"
    #include "traveller_readings.inc"
    for (auto& record : people) {
        ensure(!record.trips.empty() && record.primary < int(record.trips.size()), "Missing trip");
        for (auto& t : record.trips)
            ensure(t.start < t.end && t.end <= int(record.stops.size()) &&
                   (t.dated() ? t.first && t.last && t.first <= t.sample && t.sample <= t.last
                              : !t.first && !t.last), "Invalid trip interval");
        for (auto& p : record.stops)
            ensure(!p.activity.empty() && !p.lines.empty(), "Missing stop evidence");
    }
    for (const auto& record : people)
        if (record.usesRoads())
            addReading(all[record.row].key, L"", L"Itiner-e · de Soto et al. · CC BY 4.0",
                   L"https://doi.org/10.5281/zenodo.17122148");
    addReading(L"person-horace", L"", L"Strabo · Geography 6.3.7 · Alternative roads",
               L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng4/section:6.3.7/");
}
