// Direct observations in Geography. Source order is not a continuous route.
// The former temple on Philae uses Harrell's original coordinates, not the moved complex.
Entry strabo;
strabo.key = L"person-strabo";
strabo.category = Person;
strabo.en = L"Strabo";
strabo.zh = translatedKey(strabo.en);
strabo.aliases = L"Strabon|Strabōn|Strabo of Amaseia|Στράβων";
strabo.sourceRow = int(people.size());
journey = {add(std::move(strabo)), {}, PersonRecord::Geography};
auto geography = [](const Str& section) {
    return L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng4/section:" + section + L"/";
};
auto observation = [&](Str key, const Str& place, Str section, int kind, int id, double x, double y,
                       const Str& activity, const Str& note) {
    if (key.empty()) {
        key = L"settlement-pleiades-" + to_wstring(id);
        if (find(key) < 0)
            key = L"feature-journey-" + to_wstring(id);
    }
    const bool fresh = find(key) < 0;
    stop(key, place, section, kind, id, x, y, note);
    auto& p = journey.stops.back();
    p.activity = activity;
    p.passageUrl = geography(section);
    if (fresh)
        addReading(key, activity, L"Strabo · Geography " + section, p.passageUrl);
};
addReading(L"person-strabo",
           L"Strabo describes travelling up the [[river-4:Nile]] and visiting places in [[region-705:Asia Minor]]. His first-person observations are grouped by region. The numbers identify entries within each group. The order of travel is uncertain.",
           L"Geography 17.1.24 · Sailing upstream", geography(L"17.1.24"));
trip(L"Nile Valley", L"27–24 BCE · disputed",
     L"Roller suggests late 27 or early 26 BCE for the expedition with Gallus. Herklotz suggests 25/24 BCE. These are alternatives for one journey. The map uses 26 BCE for comparison. Some observations in Egypt may belong to other visits. The dashes follow the valley upstream. The order of the excursions and the ancient channel remain uncertain.",
     L"Strabo · Geography 2, 16 and 17", -26, -27, -24, 0xbfadff);
observation(L"settlement-alexandria", L"Alexandria", L"16.2.25", 1, 727070, 29.897, 31.182,
            L"Strabo recalls asking glassworkers here about their materials. Elsewhere he places the departure of Gallus’s party in this city.",
            L"The conversation is undated. The city serves as a reference, with no quay identified.");
addReading(L"person-strabo", L"", L"Geography 17.1.29", geography(L"17.1.29"));
addReading(L"person-strabo", L"", L"Geography 2.3.5", geography(L"2.3.5"));
observation(L"", L"Heliopolis", L"17.1.29", 0, 727117, 31.3074812, 30.1294036,
            L"Guides showed the party the residences of priests and pointed out houses they associated with earlier scholars.",
            L"The visit is first-hand. The identities of past occupants come from the guides.");
observation(L"", L"Serapeum at Saqqara", L"17.1.32", 0, 737044, 31.21241, 29.874725,
            L"He describes wind-blown sand near the temple. Some sphinxes showed only their heads, others half their bodies.",
            L"The sanctuary locates the observation. The position and extent of the ancient drifts remain open.");
observation(L"", L"Giza pyramids", L"17.1.34", 0, 979282842, 31.12974756, 29.9730885,
            L"At the pyramids he examined lentil-shaped pieces in heaps of stone and doubted the story that food had turned to stone.",
            L"Saqqara comes first in the book. The order of the two excursions is uncertain.");
addReading(L"person-strabo", L"", L"Geography 17.1.33", geography(L"17.1.33"));
observation(L"", L"Arsinoë in the Fayyum", L"17.1.38", 1, 736948, 30.844081, 29.309049,
            L"A host led the party to the water. They saw priests feed a sacred crocodile with food the host had brought.",
            L"The city, also called Crocodilopolis, gives a general location. The pond is unlocated.");
observation(L"", L"Colossi of Memnon", L"17.1.46", 0, 786066, 32.61044079, 25.72049798,
            L"In the early morning Strabo heard a sound while with Gallus’s party. He could not tell whether it came from the colossus, its base or people nearby.",
            L"Use the west-bank monuments. The city anchor for Thebes lies across the river.");
observation(L"", L"Syene", L"2.5.12", 0, 786123, 32.89804, 24.081158,
            L"He says he accompanied Gallus to Syene and describes travelling on by wagon past stacks of rounded dark rocks.",
            L"His figures for shipping from Myos Hormos give no basis for placing him at that port.");
addReading(L"person-strabo", L"", L"Geography 17.1.50", geography(L"17.1.50"));
observation(L"feature-philae-original", L"Original island of Philae", L"17.1.50", 1, 0, 32. + 53.336 / 60., 24. + 1.300 / 60.,
            L"They crossed to the island in a small boat made of interwoven rods. They were shown a sick sacred bird.",
            L"Strabo puts the wagon ride before the crossing. The text gives about 100 stadia, with 50 proposed in an editorial note. Neither figure fixes the landing. The point locates the original island.");
addReading(L"person-strabo", L"", L"Geography 17.1.49", geography(L"17.1.49"));

// No calendar year is assigned to these dispersed observations.
trip(L"Asia Minor notes", L"Dates unknown",
     L"These passages may describe several journeys. A proposed date for study at Nysa cannot be extended to the other places. The gorge remains unlocated.",
     L"Strabo · Geography 12–14", 0, 0, 0, 0x9fbaff);
observation(L"", L"Amaseia", L"12.3.39", 0, 857018, 35.8280877, 40.6549427,
            L"Strabo calls this his home city and describes its deep river valley and the heights overlooking it.",
            L"This is a connection to his home city. The passage gives no year of residence.");
observation(L"", L"Comana in Cappadocia", L"12.2.3", 0, 628959, 36.32589251, 38.32952271,
            L"Strabo recalls the large community around the temple during his stay and describes the narrow valleys nearby.",
            L"Several places shared the name. The setting identifies the Cappadocian city.");
observation(L"place-strabo-pyramus", L"Pyramus gorge", L"12.2.4", 3, 0, 0, 0,
            L"He saw projections in the rock above the river facing recesses in the opposite wall, as if the two cliffs could fit together.",
            L"The observation point remains uncertain. A river centre point would be misleading.");
observation(L"", L"Ploutonion at Hierapolis", L"13.4.14", 0, 232079424, 29.1270484, 37.926248,
            L"Strabo describes the enclosure and opening near the hot springs and reports his party’s observations there.",
            L"The sanctuary locates the account. The exact vantage point is unknown.");
observation(L"", L"Nysa", L"14.1.48", 0, 599832, 28.144999, 37.903405,
            L"He recalls hearing Aristodemus lecture here in his youth. Elsewhere he describes two parts of the city separated by a torrent channel and linked by a bridge.",
            L"One study proposes travel to Nysa around or shortly after 50 BCE. Neither the year of the lecture nor its venue is secure.");
observation(L"feature-journey-599612", L"Ephesus", L"14.1.23", 1, 599612, 27.342403, 37.9401643,
            L"In his account of the temple he recalls being shown works by the sculptor Thraso.",
            L"The city provides a broad anchor. The place of display and date of the visit are uncertain.");

addReading(L"person-strabo", L"", L"Geography 14.1.43 · Nysa", geography(L"14.1.43"));
addReading(L"person-strabo", L"", L"Roller · Nile expedition, pp. 9–10", L"https://assets.cambridge.org/97811070/38257/excerpt/9781107038257_excerpt.pdf#page=10");
addReading(L"person-strabo", L"", L"Herklotz · Alternative date, p. 13", L"https://api.pageplace.de/preview/DT0400.9780191626326_A23589825/preview-9780191626326_A23589825.pdf#page=36");
addReading(L"person-strabo", L"", L"Pothecary · A Road Trip with Strabo, pp. 7, 25",
           L"https://www.sarahpothecary.com/road%20trip.pdf#page=7");
auto locality = [&](const Str& key, const Str& intro) {
    addReading(key, intro, L"", L"");
};
locality(L"feature-journey-727117", L"Heliopolis lay near the head of the [[river-4:Nile]] delta. [[person-strabo:Strabo]] describes the former residences of the priests.");
locality(L"feature-journey-737044", L"The Serapeum at Saqqara stood on the desert side of the [[river-4:Nile]] valley. [[person-strabo:Strabo]] saw drifting sand covering parts of the sphinxes.");
locality(L"feature-journey-979282842", L"The Giza pyramids stand on the plateau west of the [[river-4:Nile]]. [[person-strabo:Strabo]] describes the curious shapes of stones in the quarry debris.");
locality(L"feature-journey-786066", L"The Colossi of Memnon stand on the west bank of the [[river-4:Nile]]. [[person-strabo:Strabo]] recalls hearing a sound here in the morning.");
locality(L"place-strabo-pyramus", L"The ancient Pyramus, now the [[river-1056:Ceyhan]], cuts through the [[region-241:Taurus Mountains]]. The cliffs described by [[person-strabo:Strabo]] cannot yet be assigned to a specific bend.");
locality(L"feature-journey-232079424", L"The Ploutonion was an enclosed sanctuary near the hot springs of Hierapolis. [[person-strabo:Strabo]] describes the opening in the rock and the space around it.");
Entry island;
island.key = L"feature-agilkia";
island.en = L"Agilkia · relocated temple";
island.zh = translatedKey(island.en);
island.aliases = L"Agilkia|Agilika|Agilkya";
island.category = GeographicReference;
island.subject = ReferenceType::Localities;
island.x = 32. + 53.054 / 60.;
island.y = 24. + 1.519 / 60.;
add(std::move(island));
const Str positionStudy = L"https://web.ujaen.es/investiga/egiptologia/journalarchitecture/downloads/JAEA1_Harrell.pdf#page=18";
const Str relocation = L"https://egymonuments.gov.eg/archaeological-sites/philae/";
addReading(L"feature-philae-original",
    L"The original island of Philae lay above the first cataract of the [[river-4:Nile]]. [[person-strabo:Strabo]] arrived by wagon and then by boat. The point marks the former temple site, about 630 m from its [[feature-agilkia:modern location on Agilkia]].",
    L"Harrell · Original and relocated coordinates", positionStudy);
addReading(L"feature-philae-original", L"", L"Dijkstra · East-bank road, pp. 12–13", L"https://pure.rug.nl/ws/portalfiles/portal/2921172/thesis.pdf#page=19");
addReading(L"feature-agilkia",
    L"Agilkia now holds the temples moved from [[feature-philae-original:Philae]]. This modern reference point is provided solely to distinguish the two sites.",
    L"Egyptian Ministry of Tourism and Antiquities · Philae", relocation);
addReading(L"feature-agilkia", L"", L"Harrell · Original and relocated coordinates", positionStudy);
people.push_back(std::move(journey));
