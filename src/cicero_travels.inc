// The groups describe surviving letters, including retrospective passages.
// Keep the dates of writing separate from the dates of events in the text.
Entry cicero;
cicero.key = L"person-cicero";
cicero.category = Person;
cicero.en = L"Cicero";
cicero.zh = translatedKey(cicero.en);
cicero.aliases = L"Marcus Tullius Cicero|M. Tullius Cicero|Tully";
cicero.sourceRow = int(people.size());
journey = {add(std::move(cicero)), {}, PersonRecord::Correspondence};
auto letterUrl = [](const Str& ref) -> Str {
    if (ref == L"Brutus 1")
        return L"https://www.attalus.org/cicero/brutus1.html";
    bool att = ref.starts_with(L"Att. ");
    ensure(att || ref.starts_with(L"Fam. "), "Unexpected letter collection");
    Str code = ref.substr(5);
    auto first = code.find(L'.');
    auto next = code.find(L'.', first + 1);
    ensure(first != Str::npos && first + 1 < code.size(), "Missing letter number");
    return Str(L"https://www.attalus.org/cicero/") + (att ? L"atticus" : L"adfam") +
           code.substr(0, first) + L".html#" + code.substr(first + 1, next - first - 1);
};
auto letterStop = [&](Str key, const Str& name, int id, int kind, double x, double y,
                      const Str& cite, const Str& act, const Str& note, const Str& parallel = {}) {
    if (key.empty()) {
        key = L"settlement-pleiades-" + to_wstring(id);
        if (find(key) < 0)
            key = L"feature-journey-" + to_wstring(id);
    }
    const bool fresh = find(key) < 0;
    stop(key, name, cite, kind, id, x, y, note);
    auto& p = journey.stops.back();
    p.activity = act;
    p.passageUrl = letterUrl(cite);
    if (!parallel.empty())
        p.parallel = {parallel, letterUrl(parallel)};
    if (fresh) {
        addReading(key, act, cite, p.passageUrl);
        if (!parallel.empty())
            addReading(key, L"", parallel, p.parallel.second);
    }
};
addReading(L"person-cicero", L"In 51 BCE Cicero travelled from Italy to Cilicia. His letters follow his passage through [[feature-journey-599612:Ephesus]], his visits to inland towns and his return to Italy in 50 BCE.",
           L"Att. 5.13.1–2", letterUrl(L"Att. 5.13.1–2"));

trip(L"Italy to Actium", L"May–June 51 BCE",
     L"He travelled east through Italy, waited at Brundisium and crossed to the Greek coast. Only part of the land route can be compared with road records. The landing places remain open.",
     L"Letters to Atticus 5.1–9", -51, -51, -51, 0xff858a);
letterStop(L"", L"Arpinum", 432700, 0, 13.609876, 41.648422, L"Att. 5.1.3",
           L"In early May Cicero met his brother Quintus here. They talked at length about Atticus before leaving the next day.",
           L"");
letterStop(L"", L"Arcanum", 438683, 1, 13.58542, 41.58715, L"Att. 5.1.3–4",
           L"The brothers stopped for lunch at Quintus’s estate. Quintus stayed for a festival while Cicero went on.",
           L"The marker represents the estate area. The house is uncertain.");
letterStop(L"", L"Aquinum", 432695, 1, 13.705626, 41.492208, L"Att. 5.1.3",
           L"Cicero names Aquinum as his own destination when the brothers parted at Arcanum.",
           L"");
letterStop(L"", L"Cumae", 432808, 1, 14.0563813, 40.8479497, L"Att. 5.2.1–2",
           L"Hortensius called on him at his villa. Cicero remarked on the number of visitors in the neighbourhood.",
           L"The town locates the visit approximately. The letter looks back on this stay.");
letterStop(L"", L"Puteoli", 432815, 1, 14.1217415, 40.825838, L"Att. 5.2.2",
           L"He recalls greeting an acquaintance while passing through the market.",
           L"The day of this encounter is unclear.");
letterStop(L"settlement-pompeii", L"Pompeii", 433032, 1, 14.485429, 40.74941, L"Att. 5.2.1",
           L"On 10 May he left his villa and handed a letter for Atticus to Philotimus.",
           L"The town gives a general position. The later excavated blocks cannot identify the house.", L"Att. 5.3.1");
letterStop(L"", L"Trebula", 433164, 2, 14.2608726, 41.2279743, L"Att. 5.3.1",
           L"Cicero recalls arriving at Pontius’s villa on 10 May, receiving two letters and sending a reply from there.",
           L"The route suggests Trebula in Campania. Several towns shared this name and the villa is unlocated.", L"Att. 5.4.1");
letterStop(L"", L"Beneventum", 432721, 0, 14.781161, 41.130437, L"Att. 5.4.1",
           L"He arrived on 11 May and records two letters from Atticus brought by different messengers.",
           L"");
letterStop(L"", L"Venusia", 442847, 0, 15.8272682, 40.9688992, L"Att. 5.5",
           L"On the morning of 15 May he sent a short letter at departure, asking for news from Rome.",
           L"");
letterStop(L"", L"Tarentum", 442810, 0, 17.2330416, 40.4737866, L"Att. 5.6.1",
           L"He arrived on 18 May. While waiting for Pomptinus he spent three days with Pompey before setting out for Brundisium.",
           L"", L"Att. 5.7");
letterStop(L"", L"Brundisium", 442509, 0, 17.9429115, 40.638663, L"Att. 5.8.1",
           L"By 2 June he reported a twelve-day delay through illness and waiting for Pomptinus. He was looking for a chance to sail.",
           L"This letter predates departure. It supplies no sailing date.");
letterStop(L"", L"Corcyra", 530835, 1, 19.8665416, 39.6199696, L"Att. 5.9.1",
           L"Cicero thanks Atticus for the provisions sent to him here and at the Sybota islands.",
           L"The island is named. The meal cannot be placed at a particular harbour.");
letterStop(L"", L"Sybota islands", 531107, 1, 20.221289, 39.4043165, L"Att. 5.9.1",
           L"He recalls a second generous reception on these islands before he reached Actium.",
           L"The account leaves the particular island open.");
letterStop(L"", L"Actium", 530771, 0, 20.765852, 38.953891, L"Att. 5.9.1",
           L"On 14 June he reached Actium. After a rough crossing he preferred to continue overland rather than round the exposed cape by sea.",
           L"The onward road is unknown. He discusses a landing at Patrae as an option he rejected.");

trip(L"Across the Aegean", L"June–July 51 BCE",
     L"The letters give a sailing sequence from Piraeus and separate dates at Ephesus and Tralles. The dashes suggest possible passages offshore and a road corridor inland. An island marker leaves the harbour open.",
     L"Atticus 5.10–14 · Friends 3.5", -51, -51, -51, 0x41e7cd);
letterStop(L"", L"Athens", 579885, 0, 23.7239548, 37.9716475, L"Att. 5.10.1",
           L"In late June he waited for Pomptinus. On 6 July he wrote that his party had assembled and several kinds of vessel were available.",
           L"The English edition gives 25 June for arrival. The Cambridge chronology gives 24 June.", L"Att. 5.11.4");
letterStop(L"", L"Piraeus", 580062, 0, 23.644609, 37.937222, L"Att. 5.12.1",
           L"On 6 July he sailed from the port of Athens and made only a short passage against the wind.",
           L"");
letterStop(L"", L"Cape Zoster", 580140, 1, 23.77335, 37.800717, L"Att. 5.12.1",
           L"A headwind brought the party to a halt at Zoster and kept them there through 7 July.",
           L"The cape identifies the area. No anchorage is specified.");
letterStop(L"", L"Ceos", 570348, 1, 24.3265549, 37.6138595, L"Att. 5.12.1",
           L"On 8 July the weather cleared and the boats reached the island. The wind strengthened as they went on.",
           L"");
letterStop(L"", L"Gyaros", 589797, 1, 24.7068829, 37.61004, L"Att. 5.12.1–2",
           L"Cicero says he sent a letter from here as soon as news of Messalla reached him.",
           L"");
letterStop(L"", L"Syros", 590067, 1, 24.9094594, 37.4328651, L"Att. 5.12.1",
           L"He reports a very fast passage to Syros and another from Syros to Delos.",
           L"");
letterStop(L"", L"Delos", 599588, 1, 25.2702389, 37.3920222, L"Att. 5.12.1–2",
           L"Concerned about the open boats in rough water, he resolved to wait for clear visibility before sailing on.",
           L"His decision to wait supplies no date of departure or berth.");
letterStop(L"", L"Samos", 599926, 1, 26.8391253, 37.7324601, L"Att. 5.13.1",
           L"Cicero remembers being met by a crowd. In another letter he recalls tax contractors approaching him here.",
           L"", L"Fam. 3.8.4");
letterStop(L"", L"Ephesus", 599612, 0, 27.342403, 37.9401643, L"Att. 5.13.1–2",
           L"Cicero gives 22 July for his arrival. He met delegations and introduced two of Atticus’s associates to Thermus.",
           L"The edition dates this letter to 26 July. On the next day he recalled writing from Ephesus the day before. Dispatch time is unknown.", L"Att. 5.14.1");
letterStop(L"", L"Tralles", 599987, 0, 27.8346031, 37.8598379, L"Att. 5.14.1",
           L"On 27 July he wrote from Tralles about the heat and dust. A letter to Appius confirms his arrival that day and describes reading a dispatch and hearing its bearer Lucilius.",
           L"The two letters establish successive locations. The road shown between them is a reconstruction.", L"Fam. 3.5.1");

trip(L"Across the Taurus", L"July–Dec 51 BCE",
     L"Cicero held hearings on the way to his camp. He explains that meeting the delegations here spared them a crossing of the Taurus. His accounts differ on how many days he spent in several towns.",
     L"Atticus 5.15–20 · Friends 3.8, 15.4", -51, -51, -51, 0xcdadff);
letterStop(L"", L"Laodicea on the Lycus", 638955, 0, 29.1073888, 37.8359393, L"Att. 5.15.1",
           L"He reports entering the province here on 31 July. His account of the first towns describes residents struggling to pay taxes.",
           L"This is the city in the Lycus valley. The journey rules out the coastal namesake in Syria.", L"Att. 5.16.2");
letterStop(L"", L"Colossae", 638811, 0, 29.2599209, 37.7867947, L"Att. 5.20.1",
           L"Looking back in December, he includes a reception at Colossae between Laodicea and Apamea.",
           L"He gives no duration for this visit.");
letterStop(L"", L"Apamea in Phrygia", 638751, 0, 30.1716214, 38.0700756, L"Fam. 3.8.2–3",
           L"At the hearings, local representatives objected to the cost of sending delegations to Rome when their towns were already in debt.",
           L"Cicero gives three days here in Atticus 5.16, five in 5.20 and four in Friends 15.4. The stop is clearer than its length.", L"Fam. 15.4.2");
letterStop(L"", L"Synnada", 609538, 0, 30.5461288, 38.5339612, L"Fam. 3.8.3",
           L"From the bench he discussed why the towns should not have to bear such heavy costs for deputations.",
           L"", L"Att. 5.20.1");
letterStop(L"", L"Philomelium", 609501, 0, 31.429822, 38.356716, L"Fam. 15.4.2–3",
           L"He held hearings here and ordered five cohorts bivouacked in the town to rejoin the main force.",
           L"", L"Fam. 3.8.6");
letterStop(L"", L"Iconium", 648647, 1, 32.492295, 37.8724559, L"Att. 5.20.1–2",
           L"After his stay in town he joined the camp on 24 August and reviewed the troops on 28 August.",
           L"The point locates the town. The camp was a separate place.");
letterStop(L"", L"Cybistra", 648614, 1, 34.1527925, 37.589731, L"Fam. 15.2.2–6",
           L"In September he established a camp near the foot of the Taurus. He describes meeting Ariobarzanes there and sending news from the camp.",
           L"The settlement places the camp only approximately.", L"Att. 5.18");
letterStop(L"", L"Cilician Gates", 648670, 0, 34.7862498, 37.2851391, L"Att. 5.20.2",
           L"Learning that the threat had shifted towards Cilicia, he hurried across the Taurus through the pass.",
           L"The named pass constrains the crossing. The detailed path through it is reconstructed.");
letterStop(L"", L"Tarsus", 648789, 0, 34.8964667, 36.9140431, L"Att. 5.20.3",
           L"He reached Tarsus on 5 October and left on 7 October in the direction of the Amanus range.",
           L"", L"Fam. 3.8.10");
letterStop(L"", L"Mopsuestia", 658538, 1, 35.6223738, 36.9580405, L"Fam. 3.8.10",
           L"He tells Appius that he is writing the day after camping in the vicinity of Mopsuestia.",
           L"His place of writing need not have been the campsite.");
letterStop(L"", L"Epiphaneia in Cilicia", 658556, 1, 36.1544147, 36.9618923, L"Fam. 15.4.8",
           L"On 12 October he camped near Epiphaneia and set out again by night to approach the mountains.",
           L"");
letterStop(L"", L"Amanus range", 658376, 1, 36.333333, 36.75, L"Fam. 15.4.8",
           L"He describes an ascent at daybreak on 13 October. He notes that the watershed separates Cilicia and Syria.",
           L"The range is known. No single summit or path can be assigned to him.", L"Att. 5.20.3");
letterStop(L"", L"Issus", 658490, 1, 36.1570388, 36.8536681, L"Att. 5.20.3",
           L"He reports spending several days in camp near Issus after the ascent.",
           L"He compares his camp with Alexander’s. That association does not fix its coordinates.", L"Fam. 15.4.9");
letterStop(L"", L"Pindenissus", 662197, 3, 0., 0., L"Att. 5.20.5",
           L"He describes a prolonged siege of a fortified hill town and its capture in December.",
           L"No secure position has been identified. The sequence ends here without a map point.", L"Fam. 15.4.10");

trip(L"Court circuit", L"Jan–July 50 BCE",
     L"Cicero held hearings on both sides of the Taurus. A possible road links Laodicea and Apamea. Neither the route he took nor the date of the encounter at Apamea is known. The riverside camp remains unplaced.",
     L"Atticus 5.21, 6.1–4 · Friends 2.17, 3.11", -50, -50, -50, 0xebf584);
letterStop(L"", L"Tarsus", 648789, 0, 34.8964667, 36.9140431, L"Att. 5.21.7–8",
           L"He says he left Tarsus on 5 January. Beyond the Taurus he urged grain holders to make their stores available after a poor harvest.",
           L"He does not name the towns where he discussed grain supplies.");
letterStop(L"", L"Laodicea on the Lycus", 638955, 0, 29.1073888, 37.8359393, L"Att. 5.21.4",
           L"On 11 February he received a letter dated the previous September. He reports hearings here from 13 February to 1 May, including cases about civic debts.",
           L"", L"Att. 6.2.4–6");
letterStop(L"", L"Apamea in Phrygia", 638751, 0, 30.1716214, 38.0700756, L"Att. 6.3.6",
           L"Writing in June, he recalls a recent encounter here with Gavius, who asked what payment he could expect.",
           L"The letter gives no day for the encounter.");
letterStop(L"", L"Tarsus", 648789, 0, 34.8964667, 36.9140431, L"Att. 6.4.1",
           L"He reports his arrival on 5 June. With little time left he considered whom to leave in charge.",
           L"");
letterStop(L"place-cicero-pyramus", L"Camp on the Pyramus", 0, 3, 0., 0., L"Fam. 3.11.1",
           L"Two letters forwarded together from Tarsus reached him at a riverside camp. He noted that one carried no date.",
           L"The river is named, but no position along it can be fixed for this camp.");
letterStop(L"", L"Tarsus", 648789, 0, 34.8964667, 36.9140431, L"Fam. 2.17.1",
           L"Back in Tarsus on 17 July, he received two letters and wrote that he expected to be able to leave on schedule.",
           L"This is evidence of his presence before departure. The sailing date is separate.");

trip(L"Return to Italy", L"Aug–Dec 50 BCE",
     L"Cicero wrote to Tiro about the crossing and delays on shore. The dashes show possible sea passages and part of the Appian road after Brundisium. Other roads were available. The final approach to Formiae remains open.",
     L"Friends 16.1–9 · Atticus 6.8–7.8 · Brutus 1", -50, -50, -50, 0xff9ec6);
letterStop(L"", L"Side", 639105, 1, 31.3921629, 36.7683614, L"Fam. 3.12.4",
           L"On 3 August a letter from home reached him aboard ship as he approached Side.",
           L"The city is a coastal landmark. No landing is reported.");
letterStop(L"region-160", L"Rhodes", 590030, 1, 28.2244, 36.4408, L"Brutus 1",
           L"In Brutus he recalls hearing of Hortensius’s death at Rhodes. An earlier letter discussed a visit as a plan.",
           L"A later recollection supports the visit. The date and berth remain uncertain.", L"Att. 6.7.2");
letterStop(L"", L"Ephesus", 599612, 0, 27.342403, 37.9401643, L"Att. 6.8.1–4",
           L"He received a letter on 29 September. On 1 October, after delays he attributed to seasonal winds and the boats, he handed over a reply while boarding.",
           L"");
letterStop(L"", L"Piraeus", 580062, 0, 23.644609, 37.937222, L"Att. 7.1.1",
           L"When he disembarked on 14 October, Acastus delivered a letter from Atticus.",
           L"The Latin names Piraeus. The English translation calls it the port.", L"Att. 6.9.1");
letterStop(L"", L"Athens", 579885, 1, 23.7239548, 37.9716475, L"Att. 6.9.5",
           L"He wrote the following day that he was staying on the Acropolis in Athens.",
           L"The city is shown. His lodging cannot be identified.", L"Att. 7.1.1");
letterStop(L"", L"Patrae", 570567, 0, 21.738518, 38.243265, L"Att. 7.2.3",
           L"On the way home he left Tiro, who was ill, at Patrae. His letter back to Tiro dates the party’s departure to 2 November.",
           L"", L"Fam. 16.9.1");
letterStop(L"", L"Alyzia", 530793, 0, 20.9477092, 38.7089133, L"Fam. 16.3.1",
           L"He spent 5 November waiting for Quintus to catch up and wrote again just before leaving in the dark on the 6th.",
           L"");
letterStop(L"", L"Leucas", 530974, 0, 20.713116, 38.807342, L"Fam. 16.4.1–4",
           L"After arriving on 6 November, he wrote to Tiro about his care and arranged for money to be advanced for treatment.",
           L"", L"Fam. 16.9.1");
letterStop(L"", L"Thyrreum", 531123, 1, 20.9875525, 38.853254, L"Fam. 16.5",
           L"He mentions a short stay and his host’s offer to help Tiro. The same letter closes with a departure from Leucas.",
           L"The position of this visit within the day’s travel is uncertain. No connecting line is drawn.");
letterStop(L"", L"Actium", 530771, 0, 20.765852, 38.953891, L"Fam. 16.6",
           L"He wrote to Tiro here on the evening of 7 November. Bad weather kept the party another day.",
           L"", L"Fam. 16.9.1");
letterStop(L"", L"Corcyra", 530835, 1, 19.8665416, 39.6199696, L"Fam. 16.7",
           L"He reports a good crossing on 9 November, followed by days of storms. While waiting he wrote to ask about Tiro’s health.",
           L"The first anchorage on the island is unknown.", L"Fam. 16.9.1");
letterStop(L"", L"Cassiope", 530920, 1, 19.922609, 39.791031, L"Fam. 16.9.1–2",
           L"The party moved to a harbour on the north of Corcyra. Contrary winds detained them until they weighed anchor after dinner on 22 November.",
           L"The marker identifies the harbour area. The dashes show only a possible offshore crossing.");
letterStop(L"", L"Hydruntum", 442615, 1, 18.4910835, 40.1458515, L"Fam. 16.9.2",
           L"With a light southerly wind they reached the Italian coast here after sailing through the night and the next day.",
           L"The account does not identify a berth.");
letterStop(L"", L"Brundisium", 442509, 0, 17.9429115, 40.638663, L"Att. 7.2.1–2",
           L"In late November he entered the harbour as Terentia reached the city gate. They met in the forum.",
           L"The translations give 24 and 25 November. Both Latin letters give the same Roman date. This is one arrival.", L"Fam. 16.9.2");
letterStop(L"feature-formiae", L"Formiae", 432839, 0, 13.6035325, 41.2560395, L"Att. 7.8.4",
           L"On 25 December he reached Formiae with Pompey. They talked in private about prospects for peace until evening.",
           L"This group ends with a documented visit. A proposed next stop is not plotted.");
addReading(L"person-cicero", L"", L"Strabo · Geography 6.3.7, alternative roads in Italy",
           L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng3/section:6.3.7/");
addReading(L"person-cicero", L"", L"Att. 5.14.1",
           L"https://www.attalus.org/cicero/atticus5.html#14");
addReading(L"person-cicero", L"", L"Fam. 3.5.1",
           L"https://www.attalus.org/cicero/adfam3.html#5");
addReading(L"person-cicero", L"", L"Treggiari · Itinerary and dates",
           L"https://assets.cambridge.org/97810093/83172/excerpt/9781009383172_excerpt.pdf#page=3");
addReading(L"person-cicero", L"", L"Latin · Disembarking at Piraeus",
           L"https://texts.alpheios.net/text/urn:cts:latinLit:phi0474.phi057.perseus-lat1/passage/7.1");
addReading(L"person-cicero", L"", L"Latin · Arrival in Italy, to Tiro",
           L"https://texts.alpheios.net/text/urn:cts:latinLit:phi0474.phi056.perseus-lat1/passage/16.9");
addReading(L"person-cicero", L"", L"Latin · Arrival in Italy, to Atticus",
           L"https://texts.alpheios.net/text/urn:cts:latinLit:phi0474.phi057.perseus-lat1/passage/7.2");

// Site pages identify the locality even when opened outside the itinerary.
addReading(L"feature-journey-432700", L"Arpinum lay in the hills of central Italy. [[person-cicero:Cicero]] and his brother set out from here before pausing for a meal at [[feature-journey-438683:Arcanum]].", L"", L"");
addReading(L"feature-journey-438683", L"Arcanum was the estate of Quintus near [[feature-journey-432700:Arpinum]]. [[person-cicero:Cicero]] describes a pause here on his way to Aquinum. The position is approximate.", L"", L"");
addReading(L"feature-journey-433164", L"The Trebula mentioned by [[person-cicero:Cicero]] lay on a journey between Pompeii and Beneventum. The Campanian town is a possible identification. The villa he visited remains unlocated.", L"", L"");
addReading(L"feature-journey-442810", L"Tarentum was a coastal city in southern Italy. [[person-cicero:Cicero]] stayed here with Pompey in May 51 BCE before travelling east to Brundisium.", L"", L"");
addReading(L"feature-journey-530835", L"Corcyra is an island off the western Greek coast. [[person-cicero:Cicero]] mentions it on both crossings. On his return he moved to [[feature-journey-530920:Cassiope]] on its north coast.", L"", L"");
addReading(L"feature-journey-531107", L"The Sybota islands lie off the mainland southeast of [[feature-journey-530835:Corcyra]]. [[person-cicero:Cicero]] recalls the provisions he received here on the outward passage.", L"", L"");
addReading(L"feature-journey-530771", L"Actium lay at the narrow entrance to a gulf on the western Greek coast. Here [[person-cicero:Cicero]] decided to continue by land on the outward journey. He came back by sea the following year.", L"", L"");
addReading(L"feature-journey-580062", L"Piraeus was the seaport of [[feature-journey-579885:Athens]]. [[person-cicero:Cicero]] sailed east from here in 51 BCE and describes receiving mail as he disembarked on his return.", L"", L"");
addReading(L"feature-journey-580140", L"Cape Zoster projects into the sea southeast of [[feature-journey-580062:Piraeus]]. Headwinds held [[person-cicero:Cicero]] in this area before his crossing to [[feature-journey-570348:Ceos]].", L"", L"");
addReading(L"feature-journey-570348", L"Ceos is an island east of the southern tip of Attica. [[person-cicero:Cicero]] reports reaching it after a delay near [[feature-journey-580140:Cape Zoster]].", L"", L"");
addReading(L"feature-journey-589797", L"Gyaros lies between [[feature-journey-570348:Ceos]] and [[feature-journey-590067:Syros]] in the itinerary of [[person-cicero:Cicero]]. He recalls sending a letter from here during the crossing.", L"", L"");
addReading(L"feature-journey-590067", L"Syros lies west of [[feature-journey-599588:Delos]] in the [[marine-100:Aegean]]. [[person-cicero:Cicero]] recalls a fast passage between the two islands.", L"", L"");
addReading(L"feature-journey-599588", L"Delos is an island in the [[marine-100:Aegean]] east of [[feature-journey-590067:Syros]]. [[person-cicero:Cicero]] describes waiting here for clearer conditions. His letter does not identify a quay.", L"", L"");
addReading(L"feature-journey-638955", L"Laodicea lay west of [[feature-journey-638811:Colossae]] in the Lycus valley. [[person-cicero:Cicero]] held hearings here on visits in both 51 and 50 BCE.", L"", L"");
addReading(L"feature-journey-638811", L"Colossae lay in the Lycus valley east of [[feature-journey-638955:Laodicea]]. [[person-cicero:Cicero]] places a visit here on the way to [[feature-journey-638751:Apamea]].", L"", L"");
addReading(L"feature-journey-638751", L"This Apamea lay in Phrygia, southwest of [[feature-journey-609538:Synnada]]. [[person-cicero:Cicero]] describes complaints about travel expenses at a hearing here. His accounts give different lengths for his stay.", L"", L"");
addReading(L"feature-journey-609538", L"Synnada was an inland town of Phrygia. [[person-cicero:Cicero]] held hearings here between stops at [[feature-journey-638751:Apamea]] and [[feature-journey-609501:Philomelium]].", L"", L"");
addReading(L"feature-journey-609501", L"Philomelium lay northwest of [[feature-journey-648647:Iconium]]. [[person-cicero:Cicero]] mentions both a court visit and troops staying apart from the main force.", L"", L"");
addReading(L"feature-journey-648670", L"The Cilician Gates form a passage through the Taurus north of [[feature-journey-648789:Tarsus]]. [[person-cicero:Cicero]] describes a hurried march through the pass in 51 BCE.", L"", L"");
addReading(L"feature-journey-658376", L"The Amanus range rises east of the gulf near [[feature-journey-658490:Issus]]. [[person-cicero:Cicero]] describes the watershed and an ascent in October 51 BCE. The point represents the range as a whole.", L"", L"");
addReading(L"feature-journey-658490", L"Issus lay near the head of a gulf west of the [[feature-journey-658376:Amanus range]]. [[person-cicero:Cicero]] describes camping nearby. The exact campsite remains unknown.", L"", L"");
addReading(L"feature-journey-662197", L"Pindenissus was a fortified hill town. [[person-cicero:Cicero]] describes a siege there in 51 BCE. Its location remains unresolved.", L"", L"");
addReading(L"place-cicero-pyramus", L"The camp mentioned by [[person-cicero:Cicero]] in June 50 BCE stood by the Pyramus. Letters sent on from [[feature-journey-648789:Tarsus]] reached him here. He does not identify the stretch of river.", L"", L"");
addReading(L"feature-journey-530793", L"Alyzia lay on the mainland southeast of [[feature-journey-530974:Leucas]]. [[person-cicero:Cicero]] says he paused here in November 50 BCE to wait for his brother.", L"", L"");
addReading(L"feature-journey-530974", L"Leucas stood on the narrow channel separating the island from the mainland. [[person-cicero:Cicero]] wrote from here about care for a companion who had fallen ill.", L"", L"");
addReading(L"feature-journey-530920", L"Cassiope was a harbour on the north coast of [[feature-journey-530835:Corcyra]]. [[person-cicero:Cicero]] waited here for a change of wind before crossing to Italy.", L"", L"");
people.push_back(std::move(journey));
