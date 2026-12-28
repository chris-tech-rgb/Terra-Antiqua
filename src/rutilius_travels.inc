// De reditu suo. Each contact is independent of the accuracy of the
// representative point. A sighted island is never used to steer a course.
Entry poet;
poet.key = L"person-rutilius";
poet.category = Person;
poet.en = L"Rutilius Namatianus";
poet.zh = translatedKey(poet.en);
poet.aliases = L"Claudius Rutilius Namatianus|Rutilius Claudius Namatianus|Rutilius|De reditu suo|On His Return to Gaul";
poet.sourceRow = int(people.size());
journey = {add(std::move(poet)), {}, PersonRecord::ReturnPoem};
using Contact = PersonStop::Contact;
auto duff = [](const Str& anchor) { return L"https://topostext.org/work/723#" + anchor; };
vector<pair<Str, Str>> coastalReadings;
auto passage = [&](Str key, int id, const Str& name, int kind, Contact role, double x, double y,
                   const Str& verse, const Str& section, const Str& act, const Str& note,
                   const Str& description, const Str& aliases, const Str& other) {
    if (key.empty()) {
        key = L"settlement-pleiades-" + to_wstring(id);
        if (find(key) < 0) key = L"feature-journey-" + to_wstring(id);
    }
    const bool fresh = find(key) < 0;
    stop(key, name, verse, kind, id, x, y, note, aliases);
    auto& record = journey.stops.back();
    record.contact = role;
    record.activity = act;
    record.passageUrl = duff(section);
    if (!other.empty()) record.parallel = {L"De reditu suo " + other, duff(other)};
    if (fresh) {
        addReading(key, L"", verse, record.passageUrl);
        coastalReadings.emplace_back(key, description.empty() ? act : description);
        if (!other.empty()) addReading(key, L"", record.parallel.first, record.parallel.second);
    }
};
addReading(L"person-rutilius", L"In autumn 417 Rutilius left [[settlement-rome:Rome]] for Gaul. His poem describes [[voyage-centumcellae:the passage from Portus to Centumcellae]], a detour to hot springs and the coastal voyage north towards [[settlement-pleiades-403235:Luna]].",
           L"De reditu suo 1.37–46", duff(L"1.37"));

trip(L"Rome to the baths", L"Autumn 417 CE",
     L"After fifteen days at the port the boats headed north. The party moored at Centumcellae, then went inland to the springs. Diamonds mark landmarks passed or seen from the water. An older edition dates the trip to 416. A later fragment supports 417.",
     L"De reditu suo 1.37–276", 417, 417, 417, 0x69e8fc);
passage(L"settlement-rome", 423025, L"Rome", 0, Contact::Ashore, 12.4916897, 41.8898697,
        L"De reditu suo 1.37–46, 165–178", L"1.37",
        L"He describes flooded low roads, damaged bridges and blocked hillsides. Friends accompanied him out of Rome. Rufius stayed beside him after the others turned back.",
        L"His choice of a sea passage concerns the conditions he describes on this journey.",
        L"", L"", L"1.165");
passage(L"port-portus", 423012, L"Portus", 1, Contact::Departure, 12.2563223, 41.7770469,
        L"De reditu suo 1.179–216, 217–222", L"1.179",
        L"He joined the boats on the right branch of the Tiber, waited fifteen days for better sailing weather and left at first light. Small boats could run for a beach if the wind turned.",
        L"The harbour complex is the reference. He does not name a berth or specify the hexagonal basin.",
        L"", L"", L"1.205");
passage(L"", 422831, L"Alsium", 1, Contact::Passing, 12.101258, 41.9340466,
        L"De reditu suo 1.223–224", L"1.217",
        L"He describes skirting the territory of Alsium. He contrasts the large villas along this coast with the smaller towns of the past.",
        L"The site locates the stretch of coast. The poem does not report a landing.",
        L"", L"", L"");
passage(L"", 433061, L"Pyrgi", 0, Contact::Sighted, 11.9626995, 42.0155261,
        L"De reditu suo 1.223–224", L"1.217",
        L"He watched Pyrgi recede behind the boats as they followed the coast. The account gives no stop here.",
        L"",
        L"Pyrgi was a coastal settlement serving [[feature-journey-422859:Caere]]. As the boats headed north, [[person-rutilius:Rutilius]] saw it recede behind them.", L"Santa Severa", L"");
passage(L"", 422859, L"Caere", 1, Contact::Sighted, 12.1077785, 42.002487,
        L"De reditu suo 1.225–226", L"1.217",
        L"A sailor pointed out the limits of the territory of Caere. The narrator recalled its older name, Agylla.",
        L"The marker identifies the inland town. Neither a visit to it nor the line of its ancient territory can be inferred.",
        L"Caere stood inland from [[feature-journey-433061:Pyrgi]]. A sailor pointed out the extent of its territory to [[person-rutilius:Rutilius]] from the ship.", L"Agylla|Cerveteri", L"");
passage(L"", 432772, L"Castrum Novum (Etruria)", 2, Contact::Passing, 11.8334515, 42.0352849,
        L"De reditu suo 1.227–236", L"1.217",
        L"As the boats passed Castrum, he singled out an old gate among the ruins and related a local name for the site.",
        L"The sequence between Pyrgi and Centumcellae suggests the Etruscan coastal site. The identification is provisional.",
        L"Castrum Novum stood on the coast between [[feature-journey-433061:Pyrgi]] and [[settlement-pleiades-413076:Centumcellae]]. The order of landmarks in the poem by [[person-rutilius:Rutilius]] suggests this site for the ruined gate.", L"Castrum|Castrum Novum|Santa Marinella", L"");
passage(L"", 413076, L"Centumcellae", 0, Contact::Moored, 11.79681, 42.091179,
        L"De reditu suo 1.237–246", L"1.237",
        L"In a strong southerly wind the party changed course and moored in sheltered water. He described the artificial island, its twin towers, two entrances and a calm inner basin.",
        L"This is the first explicit mooring after the departure from Portus. The comparison with baths elsewhere does not add another visit.",
        L"", L"", L"");
passage(L"", 413026, L"Aquae Tauri", 1, Contact::Ashore, 11.8361099, 42.1090611,
        L"De reditu suo 1.249–254, 267–270", L"1.249",
        L"The party made a detour of three miles to the hot springs. He described the taste and smell of the water and read verses at the entrance.",
        L"The marker represents the thermal district. The poem leaves the road and any bathing unspecified.",
        L"Aquae Tauri was a thermal site in the hills northeast of [[settlement-pleiades-413076:Centumcellae]]. [[person-rutilius:Rutilius]] describes a short excursion here from the coast.", L"", L"");

trip(L"Around Argentarius", L"Autumn 417 CE",
     L"The crew avoided shoals, reached a harbour at dusk and rounded the headland the next morning. The last beach in this section has no known name.",
     L"De reditu suo 1.277–348", 417, 417, 417, 0xffc781);
passage(L"", 413076, L"Centumcellae", 1, Contact::Departure, 11.79681, 42.091179,
        L"De reditu suo 1.237–249, 277–280", L"1.277",
        L"The next sailing scene opens in the half-light. After the harbour call and the visit to the springs the crew set the sails at an angle.",
        L"The preceding scene supplies the departure area. The text does not name the quay.",
        L"", L"", L"1.237");
passage(L"place-rutilius-munio", 413202, L"Mouth of the Munio", 1, Contact::Passing, 11.734, 42.177,
        L"De reditu suo 1.277–280", L"1.277",
        L"The boats stood away from the shore to avoid shoals and breaking waves at the river entrance.",
        L"The modern mouth of the Mignone gives a coastal reference. The channel in 417 is uncertain.",
        L"The Mignone flows into the [[marine-61:Tyrrhenian Sea]] north of [[settlement-pleiades-413076:Centumcellae]]. The modern mouth is a reference for the shoals avoided by the boats in the account of [[person-rutilius:Rutilius]].", L"Minio|Mignone|Munio", L"");
passage(L"", 413157, L"Graviscae", 0, Contact::Sighted, 11.7104317, 42.2128332,
        L"De reditu suo 1.281–284", L"1.277",
        L"He made out scattered rooftops and described the shade of pine trees near the houses. He gives no account of going ashore.",
        L"",
        L"", L"", L"");
passage(L"", 413107, L"Cosa", 0, Contact::Sighted, 11.2885286, 42.4113264,
        L"De reditu suo 1.285–292", L"1.277",
        L"He saw abandoned walls from offshore. He expressed doubts about a story that mice had driven away the inhabitants.",
        L"The ruins are a visual reference. The story cannot date the abandonment.",
        L"Cosa occupied a height on the coast east of [[feature-journey-403179:Argentarius]]. [[person-rutilius:Rutilius]] describes its walls from the sea before the harbour call at [[settlement-pleiades-403260:Portus Herculis]].", L"", L"");
passage(L"", 403260, L"Portus Herculis", 0, Contact::Moored, 11.203981, 42.394886,
        L"De reditu suo 1.293–298, 313–314", L"1.277",
        L"The party reached the harbour as daylight faded. They talked about an earlier retreat by Lepidus and set out again before daylight.",
        L"The earlier retreat belongs to the conversation. It adds no leg to this voyage.",
        L"", L"", L"1.313");
passage(L"", 403179, L"Mount Argentarius", 1, Contact::Passing, 11.151516, 42.406938,
        L"De reditu suo 1.313–324", L"1.313",
        L"He contrasts a short crossing by land with the much longer sail around the promontory. Shifting winds made the helmsman change tack repeatedly among the rocks.",
        L"The marker identifies the headland. He describes rounding it by sea.",
        L"Argentarius is a rocky promontory projecting into the [[marine-61:Tyrrhenian Sea]]. [[person-rutilius:Rutilius]] contrasts the long sea passage around it with the shorter distance over the ridges.", L"Monte Argentario|Argentarius", L"");
passage(L"", 403221, L"Igilium", 0, Contact::Sighted, 10.9019989, 42.3548574,
        L"De reditu suo 1.325–336", L"1.313",
        L"He admired the wooded heights from a distance. He then recalled how the island had sheltered people fleeing Rome.",
        L"He does not describe going to the island himself.",
        L"Igilium, now Giglio, lies west of [[feature-journey-403179:Argentarius]]. [[person-rutilius:Rutilius]] saw its wooded heights while rounding the headland.", L"Giglio|Isola del Giglio", L"");
passage(L"place-rutilius-umbro", 403285, L"Mouth of the Umbro", 1, Contact::Passing, 11.013, 42.659,
        L"De reditu suo 1.337–342", L"1.313",
        L"At the river mouth he wanted to go ashore. The crew wished to press on and he went with them.",
        L"The modern Ombrone mouth gives the vicinity only. Sediment has moved the shoreline. The night camp belongs farther on.",
        L"The Ombrone flows into the [[marine-61:Tyrrhenian Sea]] north of [[feature-journey-403179:Argentarius]]. [[person-rutilius:Rutilius]] describes a sheltered entrance at the mouth. The marker uses the modern outlet as a regional reference.", L"Umbro|Ombrone", L"");
passage(L"place-rutilius-beach", 0, L"Unnamed beach beyond the Umbro", 3, Contact::Ashore, 0., 0.,
        L"De reditu suo 1.343–348", L"1.313",
        L"When the wind died the party camped on a sandy beach, lit fires with myrtle wood and used oars to hold up their tents.",
        L"The beach is unnamed. Its location cannot be recovered from the sequence alone.",
        L"An unnamed stretch of sand served as the party’s campsite after they passed the [[place-rutilius-umbro:mouth of the Umbro]]. [[person-rutilius:Rutilius]] describes how they rigged the tents but gives no position for the beach.", L"", L"");

trip(L"Elba to the salt pans", L"Autumn 417 CE",
     L"The party saw the iron-bearing island from offshore, landed near Falesia and later took shelter by the salt pans. The course stays off the islands seen to the west.",
     L"De reditu suo 1.349–510", 417, 417, 417, 0xbdabff);
passage(L"", 403222, L"Ilva (Elba)", 0, Contact::Sighted, 10.2728, 42.770911,
        L"De reditu suo 1.349–358", L"1.349",
        L"At daybreak the rowers could judge their slow progress by the receding shore. The sight of Elba prompted his reflections on its iron mines.",
        L"The poem gives no visit to the mines or landing on Elba.",
        L"Elba lies off the coast near [[feature-journey-403206:Falesia]]. The island’s iron prompted [[person-rutilius:Rutilius]] to reflect on the uses of the metal in farming and construction.", L"Ilva|Elba|Aethalia", L"");
passage(L"", 403206, L"Faleria (Falesia)", 1, Contact::Ashore, 10.5404874, 42.9260272,
        L"De reditu suo 1.371–388", L"1.371",
        L"He landed during festivities for Osiris. While looking for lodging the party walked in a grove, inspected shallow fishponds and disputed charges with the tenant.",
        L"The translation reads Faleria. Coastal studies place Falesia near Piombino. The ponds and lodging remain unidentified.",
        L"The harbour district of Falesia faced [[feature-journey-403222:Elba]]. The translation of the poem by [[person-rutilius:Rutilius]] uses the form Faleria. Archaeological studies place the port in the Piombino area.", L"Falesia|Faleria|Falesiae Portus|Piombino", L"");
passage(L"", 403212, L"Populonia", 1, Contact::Harbour, 10.4896465, 42.9882439,
        L"De reditu suo 1.399–428", L"1.399",
        L"They rowed against a northerly wind towards a sheltered bay. He described a ruined hilltop lookout and heard of Rufius’s appointment in Rome. For a moment he considered turning back.",
        L"The marker locates the headland settlement. The text leaves the precise landing open and the journey continues north.",
        L"Populonia overlooks a natural bay north of [[feature-journey-403206:Falesia]]. [[person-rutilius:Rutilius]] describes a lookout on the heights that once served both sailors and defenders on land.", L"Populonium|Fufluna", L"1.415");
passage(L"region-536", 472063, L"Corsica", 0, Contact::Sighted, 9.1868494, 41.9340138,
        L"De reditu suo 1.429–438", L"1.429",
        L"Under sail again, he picked out a dim mountain outline. In his account the clouds above Corsica made the peaks seem higher.",
        L"The point represents the island. It cannot locate the ship or identify a particular summit.",
        L"", L"", L"");
passage(L"", 403193, L"Capraria", 0, Contact::Sighted, 9.817982, 43.037616,
        L"De reditu suo 1.439–452", L"1.439",
        L"The island came into view as the party sailed north. He commented on the people living in seclusion there.",
        L"His comments do not establish a visit or a conversation with the islanders.",
        L"Capraria, now Capraia, lies between [[region-536:Corsica]] and the Italian coast. It appears in the poem by [[person-rutilius:Rutilius]] before the account of the shoals at [[feature-journey-403288:Vada]].", L"Caprasia|Capraia", L"");
passage(L"", 403288, L"Vada Volaterrana", 1, Contact::Harbour, 10.4480069, 43.3594371,
        L"De reditu suo 1.453–474", L"1.453",
        L"A lookout called directions from the bow as they threaded a narrow channel marked by leafy laurels on posts. Wind and rain forced a halt. Albinus’s nearby house offered shelter.",
        L"The marker locates the harbour district. The moving banks prevent a precise reconstruction of the channel.",
        L"Vada Volaterrana was a harbour district on a shallow coast north of [[feature-journey-403212:Populonia]]. [[person-rutilius:Rutilius]] first describes a marked channel and later the salt pans near his shelter.", L"Vada|Volaterrae harbour", L"");
passage(L"", 403288, L"Vada Volaterrana", 1, Contact::Ashore, 10.4480069, 43.3594371,
        L"De reditu suo 1.475–510", L"1.475",
        L"He inspected salt pans near the house and described how seawater entered the ponds before the sluices were closed for evaporation. The delay also gave him time to meet Victorinus.",
        L"The estate and salt pans have no separate coordinates. His description of summer salt making does not date the visit to summer.",
        L"", L"Vada|Volaterrae harbour", L"1.491");

trip(L"Pisa and Luna", L"Autumn 417 CE",
     L"He left the boats in the harbour and travelled to Pisa by road. After a storm the boats put out again. The continuous account ends as they approach Luna.",
     L"De reditu suo 1.511–644, 2.11–16, 2.61–68", 417, 417, 417, 0x8bf2af);
passage(L"", 403288, L"Vada Volaterrana", 1, Contact::Departure, 10.4480069, 43.3594371,
        L"De reditu suo 1.491–496, 511–514", L"1.511",
        L"When the weather eased at dawn the crew hoisted the yards and set out with a gentle wind from the land.",
        L"The departure area follows from the preceding halt.",
        L"", L"Vada|Volaterrae harbour", L"1.491");
passage(L"", 403286, L"Gorgon (Gorgona)", 0, Contact::Sighted, 9.8996084, 43.4293039,
        L"De reditu suo 1.515–526", L"1.511",
        L"He saw the island between the Pisan coast and Corsica and describes keeping clear of its cliffs.",
        L"",
        L"Gorgona is an island off the coast near Livorno. The poem by [[person-rutilius:Rutilius]] mentions its cliffs on the passage north from [[feature-journey-403288:Vada Volaterrana]].", L"Gorgon|Urgo|Gorgona", L"");
passage(L"", 409239, L"Triturrita", 3, Contact::Approach, 0., 0.,
        L"De reditu suo 1.527–530", L"1.527",
        L"He described approaching a residence on a projection built out into the sea with stone.",
        L"The villa may have stood near Livorno. Its exact site is unknown. The harbour nearby is a separate place.",
        L"Triturrita was a residence by [[place-rutilius-portus-pisanus:Pisa’s ancient harbour]]. [[person-rutilius:Rutilius]] describes a stone projection into the sea. The location remains uncertain, even though the harbour basin can be identified.", L"", L"");
passage(L"place-rutilius-portus-pisanus", 0, L"Portus Pisanus", 1, Contact::Moored, 10.36, 43.60,
        L"De reditu suo 1.531–540, 559–564", L"1.527",
        L"He observed an open anchorage sheltered by beds of marine plants and moored the boats. He obtained horses for the trip inland to Pisa.",
        L"A sediment core inside the former basin locates the harbour area. Neither the berth nor the road can be fixed.",
        L"Portus Pisanus linked [[settlement-pleiades-403253:Pisa]] to the sea. Sediment cores reveal a former harbour basin inland of today’s coast. [[person-rutilius:Rutilius]] distinguishes it from the nearby villa of [[feature-journey-409239:Triturrita]].", L"Harbour of Pisa|Porto Pisano|Pisa harbour", L"1.559");
passage(L"", 403253, L"Pisae", 0, Contact::Ashore, 10.400106, 43.719417,
        L"De reditu suo 1.559–578", L"1.559",
        L"He travelled by road into Pisa. He described the two rivers meeting by the town and wept on seeing the statue of his father in the forum.",
        L"His account describes the confluence in his own terms. The marker shows the city and does not locate the statue.",
        L"", L"", L"");
passage(L"", 409239, L"Triturrita", 3, Contact::Ashore, 0., 0.,
        L"De reditu suo 1.615–644", L"1.615",
        L"Back from Pisa, he was preparing to sail when storms closed in. His host provided hunting gear and dogs. The party hunted a boar and later saw sea foam spread over pasture.",
        L"The return to the villa is explicit. Neither the hunting ground nor the length of the delay is pinned down.",
        L"", L"", L"1.631");
passage(L"place-rutilius-portus-pisanus", 0, L"Portus Pisanus", 1, Contact::Departure, 10.36, 43.60,
        L"De reditu suo 2.11–16", L"2.11",
        L"After the storms they sailed out of Pisa’s harbour on calm water. He saw mountain slopes above a windswept point.",
        L"The following description ranges across Italy. It does not document an inland crossing.",
        L"", L"Harbour of Pisa|Porto Pisano|Pisa harbour", L"");
passage(L"", 403235, L"Luna", 1, Contact::Approach, 10.0167935, 44.0639916,
        L"De reditu suo 2.61–68", L"2.61",
        L"He describes sailing towards bright walls and the gleam of the local marble.",
        L"The continuous text breaks off here. It gives no explicit landing and no secure onward itinerary to Gaul.",
        L"", L"", L"");
addReading(L"person-rutilius", L"", L"Chronology · Turin fragments",
           L"https://www.pure.ed.ac.uk/ws/portalfiles/portal/203909545/KellyG2021RutiliusNamatianus.pdf#page=3");
addReading(L"person-rutilius", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
addReading(L"place-rutilius-portus-pisanus", L"", L"Portus Pisanus · core PP3",
           L"https://doi.org/10.1038/s41598-018-29890-w");
addReading(L"place-rutilius-munio", L"", L"Pleiades · Mignone",
           L"https://pleiades.stoa.org/places/413202/osm-location-of-mignone");
addReading(L"place-rutilius-umbro", L"", L"Pleiades · Ombrone",
           L"https://pleiades.stoa.org/places/403285/location-of-the-mouth-of-umbro-fl");
addReading(L"feature-journey-403206", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
addReading(L"feature-journey-403212", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
addReading(L"feature-journey-403288", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
addReading(L"feature-journey-409239", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
addReading(L"place-rutilius-portus-pisanus", L"", L"North Etruria · coastal archaeology",
           L"https://link.springer.com/chapter/10.1007/978-3-031-23133-9_8");
// Link neighbouring places only after the full index exists.
for (const auto& [key, prose] : coastalReadings)
    addReading(key, prose, L"", L"");
linkPhrase(L"voyage-centumcellae", L"Rutilius", L"person-rutilius");
linkPhrase(L"voyage-centumcellae", translatedKey(L"Rutilius"), L"person-rutilius");
people.push_back(std::move(journey));
