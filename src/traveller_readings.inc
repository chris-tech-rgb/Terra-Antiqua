// Separate literary order, date bounds, contact and location confidence.
// These accounts reuse the same catalogue rows for shared places.
{
    auto traveller = [&](Str key, Str title, Str aliases, PersonRecord::Account account, int primary) {
        Entry e;
        e.key = std::move(key);
        e.category = Person;
        e.en = title;
        e.zh = translatedKey(title);
        e.aliases = std::move(aliases);
        e.sourceRow = int(people.size());
        journey = {add(std::move(e)), {}, account};
        journey.primary = primary;
    };
    auto scene = [&](Str key, const Str& label, int id, double x, double y, int kind, Contact contact,
                     const Str& ref, const Str& url, const Str& activity, const Str& note) {
        if (key.empty()) {
            key = L"settlement-pleiades-" + to_wstring(id);
            if (find(key) < 0) key = L"feature-journey-" + to_wstring(id);
        }
        const bool fresh = find(key) < 0;
        stop(key, label, ref, kind, id, x, y, note);
        auto& p = journey.stops.back();
        p.activity = activity;
        p.contact = contact;
        p.passageUrl = url;
        if (fresh)
            addReading(key, activity + L" " + note, ref, url);
    };

    traveller(L"person-arrian", L"Arrian", L"Lucius Flavius Arrianus|Flavius Arrianus|Arrian of Nicomedia|Arrian of Nikomedeia|Arrianus",
              PersonRecord::Inspection, 0);
    trip(L"Trapezus to Apsarus", L"c. 131–132 CE",
         L"The squadron sailed east. A storm forced the crews to shelter at Athenae. The port calls come from the narrative, while the two river landmarks come from the retrospective list in §8. The year is approximate.",
         L"Arrian, Periplus of the Euxine 1–8, 16", 131, 131, 132, 0x49e8da);
    scene(L"settlement-pleiades-857359", L"Trapezus", 857359, 39.728451, 41.005877, 0, Contact::Ashore,
          L"Arrian, Periplus 1, 3–4", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:1",
          L"Arrian looked out to sea from the city and examined two altars. He proposed replacing their hard-to-read inscriptions before sailing east.",
          L"The city locates the visit. The text gives no precise viewpoint.");
    scene(L"feature-hyssus", L"Hyssus", 857291, 40.03939, 40.94244, 0, Contact::Ashore,
          L"Arrian, Periplus 4, 8", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:4",
          L"The squadron reached port on the first day. Arrian drilled the infantry stationed there. Leaving port, the crews used both the breeze and their oars.",
          L"Section 4 records a visit. Section 8 names the river that gave the port its name.");
    scene(L"feature-arrian-ophis", L"Ophis mouth", 857258, 40.28333, 40.95, 1, Contact::Passing,
          L"Arrian, Periplus 8", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:8",
          L"Arrian lists the Ophis among rivers passed after leaving Trapezus. He reckons at most ninety stadia from Hyssus to this river.",
          L"The marker identifies the coastal reach. No landing is recorded.");
    scene(L"feature-athenae", L"Athenae · Black Sea", 857050, 40.87422, 41.17231, 0, Contact::Moored,
          L"Arrian, Periplus 4, 6", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:4",
          L"As the wind shifted the crews drew ships onto the beach. One trireme stayed afloat behind a rock. The storm delayed the squadron for two days.",
          L"The harbour is known. Some vessels went to other beaches nearby, whose positions Arrian leaves open.");
    scene(L"feature-arrian-archabis", L"Archabis mouth", 857039, 41.3046359, 41.3169106, 1, Contact::Passing,
          L"Arrian, Periplus 8", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:8",
          L"In his coastal reckoning Arrian places the Archabis between the Pyxites and Apsarus. He gives sixty stadia for the final stretch.",
          L"The mapped river outlet helps locate the passage. The account gives no port call here.");
    scene(L"feature-apsarus", L"Apsarus · Black Sea", 857032, 41.57371, 41.57325, 0, Contact::Ashore,
          L"Arrian, Periplus 7", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:7",
          L"The ships arrived before noon. Arrian reports paying the garrison and examining the defences, weapons, provisions and care of the sick.",
          L"The marker locates the fort. The landing place is unknown.");
    trip(L"North to Sebastopolis", L"c. 131–132 CE",
         L"After rounding the southeastern shore the ships headed north and entered the Phasis. Arrian later records putting into Chobus, but the harbour’s position remains disputed. The mapped sequence ends where his inspection account ends.",
         L"Arrian, Periplus of the Euxine 9–16", 131, 131, 132, 0x79c5ff);
    scene(L"feature-apsarus", L"Apsarus · Black Sea", 857032, 41.57371, 41.57325, 0, Contact::Departure,
          L"Arrian, Periplus 9, 16", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:9",
          L"Arrian left Apsarus by sea. Looking back on the voyage he places the turn from an easterly to a northerly course here.",
          L"The previous stage ends at this same fort. The two records describe one visit.");
    scene(L"feature-arrian-acampsis", L"Acampsis mouth", 857033, 41.5741807, 41.6052507, 1, Contact::Passing,
          L"Arrian, Periplus 9", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:9",
          L"The ships passed the Acampsis at night. Arrian describes a navigable river with a strong breeze blowing out from its mouth in the mornings.",
          L"The lower river gives an approximate location. The report of morning winds does not date the passage to daylight.");
    scene(L"feature-arrian-isis", L"Isis mouth", 857173, 41.7679336, 41.9121957, 1, Contact::Passing,
          L"Arrian, Periplus 9", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:9",
          L"Arrian takes the mouth of the Isis as the starting point for his next distance along the coast. He describes the river as navigable.",
          L"The record gives a coastal landmark. It does not say that the squadron entered the river.");
    scene(L"settlement-pleiades-857275", L"Phasis", 857275, 41.667432, 42.149957, 1, Contact::Harbour,
          L"Arrian, Periplus 10–12", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:10",
          L"The ships entered the river. Arrian contrasts fresh water at the surface with brackish water below. He proposed extending a ditch to protect the harbour and the buildings beyond the fort.",
          L"The map uses the settlement to locate the river port approximately. The proposal alone cannot establish that the ditch was dug.");
    scene(L"feature-arrian-chobus", L"Chobus harbour", 0, 0, 0, 3, Contact::Harbour,
          L"Arrian, Periplus 13", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:13",
          L"Arrian explicitly records entering the harbour. He refers the reader to his Latin correspondence for the reasons and the business conducted there.",
          L"Different identifications of the river would place the harbour on different stretches of coast. The entry remains unplotted.");
    scene(L"feature-arrian-astelephus", L"Astelephus mouth", 857049, 41.1093981, 42.839675, 2, Contact::Passing,
          L"Arrian, Periplus 13–14", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:13",
          L"Arrian reports sailing past the Astelephus on the approach to Sebastopolis. He gives the remaining distance as 120 stadia.",
          L"The point follows one identification of a delta channel. Both the ancient outlet and the ship’s position remain uncertain.");
    scene(L"feature-journey-857107", L"Sebastopolis", 857107, 41.011175, 42.998331, 0, Contact::Ashore,
          L"Arrian, Periplus 14, 16", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:14",
          L"The squadron arrived before noon. Arrian spent the rest of the day paying the troops, watching cavalry exercises and checking grain supplies and defences.",
          L"Arrian also calls the city Dioscurias. His account of this inspection voyage ends here.");
    addReading(L"person-arrian", L"Arrian’s account of a [[marine-7:Black Sea]] inspection follows his squadron from [[settlement-pleiades-857359:Trapezus]] to [[feature-journey-857107:Sebastopolis]]. At [[feature-hyssus:Hyssus]] he describes a drill on land. Elsewhere he lists river mouths as landmarks. The [[voyage-apsarus:first stage]] and the northern leg belong to one voyage.",
               L"Arrian, Periplus 1, 3–4", L"https://topostext.org/work/203#urn:cts:greekLit:tlg0074.tlg004:1");
    addReading(L"person-arrian", L"", L"The date of the inspection · Arrian’s Periplus",
               L"https://www.philipharland.com/Blog/?p=16020");
    addReading(L"person-arrian", L"", L"Chobus and the coast of Colchis · Coşkun",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Bosphorus-BlackSea/Colchis-Coskun2020.pdf#page=47");
    people.push_back(std::move(journey));

    traveller(L"person-paula", L"Paula of Rome", L"Paula|Paula Romana|Paula of Bethlehem|Saint Paula|S. Paula",
              PersonRecord::Pilgrimage, 0);
    trip(L"Rome to Antioch", L"c. 385–386 CE",
         L"Paula sailed from Portus with her daughter. The crossing from Cyprus ended at Seleucia Pieria. Antioch lay inland. The strait and Rhodes mark passages at sea, and the dates are approximate. The ship passed landmarks along the crossing. The gap in the strait leaves the precise channel open.",
         L"Jerome, Letter 108.6–7", 385, 385, 386, 0xfe99d9);
    scene(L"settlement-rome", L"Rome", 423025, 12.4916897, 41.8898697, 0, Contact::Ashore,
          L"Jerome, Letter 108.6", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-8",
          L"In Rome Paula received Epiphanius in her house. When she finally left for the port, her family went with her.",
          L"The letter separates the earlier meeting in Rome from her departure.");
    scene(L"port-portus", L"Portus", 423012, 12.2563223, 41.7770469, 1, Contact::Departure,
          L"Jerome, Letter 108.6", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-8",
          L"Jerome describes the ship leaving the shore under oars and sail while members of the family stayed behind.",
          L"The name identifies the port complex. The boarding quay is unknown.");
    scene(L"", L"Pontia", 433041, 12.9629906, 40.909282, 1, Contact::Ashore,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-9",
          L"The ship called at Pontia. Paula saw rooms associated with the exile of Domitilla.",
          L"The ancient settlement on the island supplies an approximate location for the visit.");
    scene(L"strait-messina", L"Strait of Messina", 0, 15.59, 38.19, 2, Contact::Passing,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-9",
          L"The account describes a passage between Scylla and Charybdis before the crossing to Methone.",
          L"The two names suggest this strait. They give no bearing or landing place.");
    scene(L"settlement-pleiades-570483", L"Methone", 570483, 21.704441, 36.81435, 1, Contact::Ashore,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-9",
          L"After a calm crossing Paula rested briefly on shore before continuing east.",
          L"The voyage past Cape Malea favours Methone in Messenia. The marker represents the settlement.");
    scene(L"region-160", L"Rhodes", 590031, 27.9720763, 36.1791104, 1, Contact::Passing,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-13",
          L"Jerome places Rhodes and the Lycian coast behind the travellers as Cyprus comes into view.",
          L"The island serves as a landmark. No port call is recorded.");
    scene(L"region-390", L"Cyprus", 707498, 33.2224668, 34.9954357, 1, Contact::Ashore,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-13",
          L"During ten days on Cyprus Paula met Epiphanius, visited monasteries and gave money to their communities.",
          L"Jerome names the island. He gives neither the harbour of departure nor a sequence of monasteries.");
    scene(L"feature-seleucia-pieria", L"Seleucia Pieria", 658483, 35.9285965, 36.1212645, 0, Contact::Ashore,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-13",
          L"Jerome explicitly places Paula’s landing here after the crossing from Cyprus. She went on to Antioch.",
          L"The ancient port lay north of the river mouth. The letter identifies no berth or road out of the harbour.");
    scene(L"feature-journey-658381", L"Antioch on the Orontes", 658381, 36.1768424, 36.2158868, 0, Contact::Ashore,
          L"Jerome, Letter 108.7", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-13",
          L"Paulinus persuaded Paula to stay briefly. Jerome describes her riding out on a donkey in midwinter.",
          L"The passage inland from Seleucia comes before the mention of riding. How she covered that first leg remains open.");
    trip(L"Sidon to Jericho", L"c. 385–386 CE",
         L"Jerome skips much of the road south from Antioch. These selected visits follow his account along the coast, into the hills and down to Jericho. Several intervening excursions are omitted here.",
         L"Jerome, Letter 108.8–12", 386, 385, 386, 0xc8b3ff);
    scene(L"feature-sidon", L"Sidon", 678393, 35.3727895, 33.5619472, 0, Contact::Ashore,
          L"Jerome, Letter 108.8", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-14",
          L"The account resumes on the coast. Paula left Sidon for Zarephath after travelling through Berytus.",
          L"No length of stay is given.");
    scene(L"settlement-pleiades-678374", L"Zarephath", 678374, 35.295048, 33.46431, 0, Contact::Ashore,
          L"Jerome, Letter 108.8", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-14",
          L"Paula entered the coastal town associated with Elijah and stopped to pray.",
          L"This stop uses the site also known as Sarepta.");
    scene(L"port-tyre", L"Tyre", 678437, 35.201829, 33.2693355, 1, Contact::Ashore,
          L"Jerome, Letter 108.8", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-14",
          L"Jerome describes Paula crossing the sands of Tyre on her way south.",
          L"The marker identifies the coastal town. There is no report of her boarding a ship here.");
    scene(L"settlement-pleiades-678010", L"Ptolemais", 678010, 35.091044, 32.9218295, 0, Contact::Ashore,
          L"Jerome, Letter 108.8", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-14",
          L"After Tyre she reached Ptolemais. The account next describes a ride across a plain.",
          L"Jerome also calls the place Acco.");
    scene(L"settlement-pleiades-678401", L"Caesarea Maritima", 678401, 34.8924472, 32.5018388, 0, Contact::Ashore,
          L"Jerome, Letter 108.8", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-14",
          L"Paula saw a house used as a church and rooms locally associated with Philip’s daughters.",
          L"These identifications belong to the account. Only the city is mapped.");
    scene(L"feature-journey-687928", L"Jerusalem", 687928, 35.234978, 31.7771895, 0, Contact::Ashore,
          L"Jerome, Letter 108.9–10", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-15",
          L"Paula chose modest lodgings, visited the tomb venerated as Christ’s and climbed Zion. She distributed money before leaving.",
          L"The city point groups several visits within Jerusalem.");
    scene(L"feature-journey-687856", L"Bethlehem", 687856, 35.2031526, 31.7069987, 0, Contact::Ashore,
          L"Jerome, Letter 108.10", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-16",
          L"On this first visit Paula entered the cave revered as the birthplace of Jesus.",
          L"Her later return from Egypt is a separate entry at the same place.");
    scene(L"", L"Jericho", 687917, 35.4441417, 31.8710168, 1, Contact::Ashore,
          L"Jerome, Letter 108.12", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-18",
          L"After other excursions, Paula descended to the valley. She entered Jericho and viewed a spring associated with Elisha.",
          L"The representative site does not fix the spring or the path down from the hills.");
    trip(L"Egypt and the return", L"c. 386 CE",
         L"The letter compresses the outward journey into Egypt but describes the reception at Nitria. Heat led Paula to return by sea from Pelusium. The destination called Maioma is provisionally placed near Gaza.",
         L"Jerome, Letter 108.14", 386, 386, 386, 0x82e9ff);
    scene(L"settlement-alexandria", L"Alexandria", 727070, 29.909773, 31.201435, 1, Contact::NoneRecorded,
          L"Jerome, Letter 108.14", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-20",
          L"Jerome names Alexandria in a rapid survey of the journey into Egypt before turning to Nitria.",
          L"This section records no specific activity in the city.");
    scene(L"settlement-pleiades-727176", L"Nitria", 727176, 30.386142, 30.926512, 1, Contact::Ashore,
          L"Jerome, Letter 108.14", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-20",
          L"A group of monks met Paula. She visited their cells and considered staying with her companions.",
          L"The marker represents the monastic district in the western Nile Delta. Individual cells are unlocated.");
    scene(L"", L"Pelusium", 727192, 32.5471045, 31.0426271, 1, Contact::Departure,
          L"Jerome, Letter 108.14", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-20",
          L"Jerome attributes her decision to take ship here to the heat.",
          L"The transfer from Nitria and the exact place of embarkation are left undescribed.");
    scene(L"settlement-pleiades-687903", L"Maioma", 687903, 34.433158, 31.530845, 2, Contact::Harbour,
          L"Jerome, Letter 108.14", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-20",
          L"The letter names Maioma as the destination of the sea crossing. Paula soon returned inland.",
          L"The port of Gaza is one possible identification. Another Maioma lay near Ascalon. Jerome gives no qualifier.");
    scene(L"feature-journey-687856", L"Bethlehem", 687856, 35.2031526, 31.7069987, 0, Contact::Ashore,
          L"Jerome, Letter 108.14", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-20",
          L"Back in Bethlehem, Paula settled there. Jerome describes three years in temporary lodgings while she arranged quarters for her community and for travellers.",
          L"The date marks her return. Construction continued afterwards.");
    addReading(L"person-paula", L"Jerome’s letter of 404 traces Paula’s pilgrimage from [[settlement-rome:Rome]] to the eastern Mediterranean, Egypt and [[feature-journey-687856:Bethlehem]]. Three stages follow his selection of places. He says that he leaves out parts of the journey.",
               L"Jerome, Letter 108.6", L"https://intertextual.bible/read/jerome-epitaph-for-paula#v1-8");
    addReading(L"person-paula", L"", L"Jerome · chronology of the eastern journey",
               L"https://pilgrimlibrary.org/read/npnf2-06-jerome-the-principal-works-of-st-jerome/4/");
    people.push_back(std::move(journey));

    traveller(L"person-augustine", L"Augustine of Hippo", L"Augustine|Aurelius Augustinus|Augustinus Hipponensis|Augustinus",
              PersonRecord::Confessions, 2);
    trip(L"Studies in North Africa", L"c. 370–371 CE",
         L"A year at home separated two periods of study. Augustine recalls the cost of moving from a neighbouring town to a school much farther away in Carthage. The dashes show two possible road sections. The connection at his home town is unresolved.",
         L"Confessions 2.3.5–6, 3.1.1, 3.4.7", 371, 370, 371, 0xa6f37d);
    scene(L"settlement-pleiades-315065", L"Madauros", 315065, 7.902356, 36.07783, 0, Contact::Ashore,
          L"Confessions 2.3.5", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0002",
          L"Augustine says he went to nearby Madauros to study grammar and rhetoric before returning home.",
          L"The translation calls the town Madaura. The date refers to his return home. A dashed guide follows a possible road towards Thagaste.");
    scene(L"feature-journey-315198", L"Thagaste", 315198, 8.004957, 36.238412, 0, Contact::Ashore,
          L"Confessions 2.3.5–6", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0002",
          L"Back in Thagaste he paused his studies while his father raised money for the next move.",
          L"The marker locates his home town. The house is unplaced.");
    scene(L"settlement-pleiades-314921", L"Carthage", 314921, 10.323056, 36.853056, 0, Contact::Ashore,
          L"Confessions 3.1.1, 3.4.7", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0003",
          L"He describes arriving at Carthage and studying oratory there. Later in his studies he read Cicero’s Hortensius.",
          L"The year marks arrival. His reading came later in the course.");
    trip(L"Teaching in two cities", L"c. 375–376 CE",
         L"A childhood friend’s death changed the way Augustine saw his home town. In his account, leaving for Carthage took him away from places they had known together. The same road serves as a possible route on both visits. The text supplies no intermediate stops.",
         L"Confessions 4.4.7–9, 4.7.12, 6.7.11–12", 376, 375, 376, 0xffacc7);
    scene(L"feature-journey-315198", L"Thagaste", 315198, 8.004957, 36.238412, 0, Contact::Ashore,
          L"Confessions 4.4.7–9, 4.7.12", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0004",
          L"He began teaching rhetoric in his home town and renewed a friendship there. He names Thagaste when describing his departure after his friend died.",
          L"He names Carthage as the destination and gives no intervening stops.");
    scene(L"settlement-pleiades-314921", L"Carthage", 314921, 10.323056, 36.853056, 0, Contact::Ashore,
          L"Confessions 6.7.11–12", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0006",
          L"He recalls teaching rhetoric in a public school at Carthage. A former pupil from his home town came back to hear him lecture.",
          L"This is a later recollection of his teaching years in the city.");
    trip(L"Rome, then Milan", L"c. 383–384 CE",
         L"Augustine recalls a night sailing from Carthage in 383. The sea guide stops offshore because the Italian landing is unknown. After teaching in Rome he travelled to Milan in 384. The dashed road follows one possible corridor in a separate fourth-century itinerary.",
         L"Confessions 5.8.14–15, 5.12.22–5.13.23", 383, 383, 384, 0x69eed9);
    scene(L"settlement-pleiades-314921", L"Carthage", 314921, 10.323056, 36.853056, 1, Contact::Departure,
          L"Confessions 5.8.14–15", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0005",
          L"He describes leaving by night while his mother stayed near the ship at a memorial to Cyprian. Under sail, he watched the shore disappear.",
          L"The city marks the departure area. Several memorials are possible. The text identifies no quay.");
    scene(L"settlement-rome", L"Rome", 423025, 12.4916897, 41.8898697, 0, Contact::Ashore,
          L"Confessions 5.8.15, 5.12.22–5.13.23", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0005",
          L"In Rome he gathered a small group at home to teach rhetoric. He later applied for a post in Milan and gave a trial speech.",
          L"Rome is where he taught. His account leaves the passage from ship to city open.");
    scene(L"settlement-pleiades-383706", L"Milan", 383706, 9.18806, 45.463746, 0, Contact::Ashore,
          L"Confessions 5.13.23", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0005",
          L"After arriving in Milan he met Ambrose and listened closely to his public preaching, curious about his skill as a speaker.",
          L"The invitation provided for travel at public expense. No posting stations are listed.");
    trip(L"Milan to Ostia", L"c. 386–387 CE",
         L"A stay in the countryside interrupted Augustine’s time in Milan. After his return to the city he and his companions went south. At Ostia they rested before a planned voyage to Africa. The southbound dashes use a possible road to Ostia. The account leaves the waypoints and the site of the country house uncertain.",
         L"Confessions 9.2.2–9.6.14, 9.8.17, 9.10.23", 387, 386, 387, 0x87c8ff);
    scene(L"settlement-pleiades-383706", L"Milan", 383706, 9.18806, 45.463746, 0, Contact::Ashore,
          L"Confessions 9.2.2–4, 9.4.7, 9.5.13", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"He recalls finishing his teaching duties as the grape harvest holiday approached. He then left the city with his household.",
          L"He notified Milan that a replacement was needed after the holiday.");
    scene(L"feature-journey-cassiciacum", L"Cassiciacum", 0, 0, 0, 3, Contact::NoneRecorded,
          L"Confessions 9.3.5, 9.4.7–8", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"At a friend’s country estate he wrote about discussions with his companions, exchanged letters and read the Psalms.",
          L"Two sites north of Milan have been proposed. The estate is left unpinned.");
    scene(L"settlement-pleiades-383706", L"Milan", 383706, 9.18806, 45.463746, 0, Contact::Ashore,
          L"Confessions 9.6.14", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"He returned from the countryside to enrol for baptism. He describes receiving it with his son and a friend in Milan.",
          L"This return to the same city follows the stay at the villa.");
    scene(L"feature-journey-422995", L"Ostia", 422995, 12.289357418323796, 41.753575752221614, 0, Contact::Ashore,
          L"Confessions 9.8.17, 9.10.23", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"At Ostia he and his mother rested before the voyage. He recalls talking with her at a window overlooking the garden of their lodging.",
          L"The passage locates the stay in Ostia. It does not place their house or record a sailing from this port.");
    addReading(L"person-augustine", L"Augustine recalls [[settlement-pleiades-314921:Carthage]] first as a student, later as a teacher and finally as the shore he left at night for [[settlement-rome:Rome]]. The Confessions place him and his mother [[person-monica:Monica]] at [[feature-journey-422995:Ostia]] on a later journey towards Africa.",
               L"Confessions 2.3.5", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0002");
    addReading(L"person-augustine", L"", L"Opdebeeck · alternative passages from Carthage, p. 30 of PDF",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/AUTHORS/Opdebeeck2005-Shipwrecks%26Amphorae.pdf#page=30");
    addReading(L"person-augustine", L"", L"Via Ostiensis · road evidence",
               L"https://www.ostia-antica.org/vie/vie2.htm");
    addReading(L"person-augustine", L"", L"Bordeaux Pilgrim · Rome to Milan, 612–617",
               L"https://andrewjacobs.org/translations/bordeaux.html");
    addReading(L"person-augustine", L"", L"Augustine · chronology",
               L"https://web.stanford.edu/class/ihum40/augchron.pdf");
    addReading(L"person-augustine", L"", L"Confessions V · Carthage commentary",
               L"https://faculty.georgetown.edu/jod/conf/comm5.html");
    addReading(L"person-augustine", L"", L"Confessions IX · Cassiciacum commentary",
               L"https://faculty.georgetown.edu/jod/conf/comm9.html");
    #include "augustine_return.inc"
    people.push_back(std::move(journey));

    traveller(L"person-monica", L"Monica", L"Monnica|Saint Monica|Monica of Thagaste|St Monica",
              PersonRecord::Companion, 2);
    trip(L"At Carthage", L"383 CE",
         L"This was her son’s departure. Monica’s own voyage appears in a later book.",
         L"Confessions 5.8.15", 383, 383, 383, 0xfd97ae);
    scene(L"settlement-pleiades-314921", L"Carthage", 314921, 10.323056, 36.853056, 1, Contact::Ashore,
          L"Confessions 5.8.15", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0005",
          L"Monica followed her son down to the sea. He persuaded her to stay near a memorial to Cyprian and sailed while she spent the night in prayer.",
          L"The city locates the episode. Several shrines were associated with Cyprian, and the berth is unknown.");
    trip(L"Reunion in Milan", L"c. 385 CE",
         L"Augustine recalls his mother coming by sea and land. Neither a port nor an intermediate town can be placed from this account.",
         L"Confessions 6.1.1–6.2.2", 385, 385, 385, 0xffd28c);
    scene(L"place-monica-crossing", L"The voyage to Italy", 0, 0, 0, 3, Contact::NoneRecorded,
          L"Confessions 6.1.1", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0006",
          L"During a dangerous passage, Monica reassured the sailors that they would reach land safely.",
          L"The danger has no known location. No route is drawn across the sea.");
    scene(L"settlement-pleiades-383706", L"Milan", 383706, 9.18806, 45.463746, 0, Contact::Ashore,
          L"Confessions 6.1.1–6.2.2", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0006",
          L"After joining Augustine, Monica took food and wine to memorial shrines as she had done in Africa. When the doorkeeper explained the local prohibition, she gave up the practice.",
          L"The passage identifies a local custom without naming a particular shrine.");
    trip(L"Towards Ostia", L"386–387 CE",
         L"The narrative moves from Milan and a rural retreat to lodgings near the Tiber mouth. No stretch of the intervening road is specified. The road guide matches the journey shown for Augustine. Their planned crossing never took place together.",
         L"Confessions 9.4, 9.7, 9.10–11", 387, 386, 387, 0xfba6eb);
    scene(L"settlement-pleiades-383706", L"Milan", 383706, 9.18806, 45.463746, 0, Contact::Ashore,
          L"Confessions 9.7.15", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"Augustine looks back to a vigil in Milan. Monica stayed with the congregation gathered around Ambrose, spending long hours in prayer.",
          L"This recollection concerns the previous year. It precedes the stay in the countryside.");
    scene(L"feature-journey-cassiciacum", L"Cassiciacum", 0, 0, 0, 3, Contact::NoneRecorded,
          L"Confessions 9.3.5–9.4.8", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"At Verecundus’s country retreat Monica remained with Augustine and Alypius while they prepared for baptism.",
          L"The text names the estate. Its exact location is disputed, so it has no pin.");
    scene(L"feature-journey-422995", L"Ostia", 422995, 12.2893574183, 41.7535757522, 1, Contact::Ashore,
          L"Confessions 9.10.23–26", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"Resting before the voyage, Monica and Augustine stood at a window overlooking the garden of their lodging and spoke about eternal life.",
          L"The window and garden describe the lodging but do not identify a surviving building. The point represents Ostia.");
    scene(L"feature-journey-422995", L"Ostia", 422995, 12.2893574183, 41.7535757522, 1, Contact::Ashore,
          L"Confessions 9.11.27–28", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0009",
          L"Within days Monica fell ill. She told her sons that they could bury her wherever she died. She died on the ninth day of the illness, before the planned crossing.",
          L"This is a second passage about the stay at Ostia. It supplies no separate address or onward voyage.");
    addReading(L"person-monica", L"[[person-augustine:Augustine]] describes two very different waits on shore. At [[settlement-pleiades-314921:Carthage]], Monica stayed behind when he sailed. At [[feature-journey-422995:Ostia]] they waited together for a crossing she never made.",
               L"Confessions 5.8.15", L"https://www.gutenberg.org/files/3296/3296-h/3296-h.htm#link2H_4_0005");
    addReading(L"person-monica", L"", L"Via Ostiensis · road evidence",
               L"https://www.ostia-antica.org/vie/vie2.htm");
    addReading(L"person-monica", L"", L"Bordeaux Pilgrim · Rome to Milan, 612–617",
               L"https://andrewjacobs.org/translations/bordeaux.html");
    addReading(L"person-monica", L"", L"Monica and Augustine · chronology",
               L"https://content.ucpress.edu/title/9780520280410/9780520280410_partone.pdf#page=3");
    addReading(L"person-monica", L"", L"Confessions VI · arrival in Milan",
               L"https://faculty.georgetown.edu/jod/conf/comm6.html");
    addReading(L"person-monica", L"", L"Confessions IX · Cassiciacum commentary",
               L"https://faculty.georgetown.edu/jod/conf/comm9.html");
    people.push_back(std::move(journey));
    addReading(L"feature-journey-422995",
               L"Ostia stood at the mouth of the Tiber. Augustine places the family’s lodgings in the town. A window looked onto a garden, but it does not locate a building or a berth at the [[port-ostia:river harbour]].", L"", L"");
    addReading(L"feature-journey-cassiciacum",
               L"Cassiciacum was the country retreat where Augustine, Monica and their companions stayed before returning to Milan. Two proposed sites north of the city remain under discussion.", L"", L"");
    addReading(L"feature-journey-687856",
               L"At Bethlehem, Jerome distinguishes Paula’s visit to a cave from her return after the Egyptian journey. His account separates the early temporary lodgings from the buildings prepared later.", L"", L"");
    addReading(L"feature-arrian-chobus",
               L"Chobus was a harbour on the coast of Colchis. Arrian reports entering it after Phasis. Its disputed position leaves a gap in the northbound sailing guide.", L"", L"");
    addReading(L"place-monica-crossing",
               L"Monica reached Italy after a difficult voyage. Augustine describes her reassuring the crew. He gives no ports for this crossing.", L"", L"");

    linkPhrase(L"voyage-apsarus", L"Arrian", L"person-arrian");
    linkPhrase(L"voyage-apsarus", translatedKey(L"Arrian"), L"person-arrian");
    addReading(L"feature-arrian-chobus", L"", L"Chobus and the coast of Colchis · Coşkun",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Bosphorus-BlackSea/Colchis-Coskun2020.pdf#page=47");
    addReading(L"feature-journey-cassiciacum", L"", L"Confessions IX · Cassiciacum commentary",
               L"https://faculty.georgetown.edu/jod/conf/comm9.html");
    #include "imperial_travels.inc"
    // Keep the data-loading functions small as the catalogue grows.
    auto greekJourneys = [&] {
        #include "xenophon_travels.inc"
        #include "themistocles_travels.inc"
        #include "pausanias_travels.inc"
    };
    auto missionsAndEnquiries = [&] {
        #include "pheidippides_travels.inc"
        #include "alexander_travels.inc"
        #include "herodotus_travels.inc"
    };
    greekJourneys();
    missionsAndEnquiries();
}
