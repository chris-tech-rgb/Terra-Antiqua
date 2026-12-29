Entry pliny;
pliny.key = L"person-pliny-elder";
pliny.category = Person;
pliny.en = L"Pliny the Elder";
pliny.zh = translatedKey(pliny.en);
pliny.aliases = L"Gaius Plinius Secundus|Plinius Maior|Pliny";
pliny.sourceRow = int(people.size());
journey = {add(std::move(pliny)), {}, PersonRecord::Pliny};
trip(L"Rescue voyage", L"79 CE", L"Pliny the Younger stayed at Misenum. His letter distinguishes what he witnessed from reports of the crossing. The bay marker gives regional context. The precise turn and the final beach are unknown.", L"Pliny the Younger · Letters 6.16", 79, 79, 79, 0xb7f579);
visit(L"settlement-pleiades-432941", L"Misenum", L"Pliny the Younger, Letters 6.16.4–9", 0, 432941, 14.084884, 40.786279,
      L"His nephew reports that Pliny saw the cloud here and put to sea to help people on the coast.",
      L"The marker locates the naval base in 79 CE. The exact point of departure is unknown.");
visit(L"", L"Bay of Naples", L"Pliny the Younger, Letters 6.16.9–12", 1, 433059, 14.2297959, 40.7263126,
      L"The letter describes ash falling on the ships and a change of course when shallows blocked the approach.",
      L"This marker represents the bay as a whole. The shoal, turning point and precise course are unknown.");
visit(L"", L"Stabiae", L"Pliny the Younger, Letters 6.16.12–16", 0, 433128, 14.4989227, 40.70297,
      L"His nephew says a following wind brought Pliny to Pomponianus, whose party later left the shaking buildings.",
      L"The point locates the ancient settlement. The landing and the house cannot be identified from the letter.");
visit(L"place-text-shore-near-stabiae", L"Shore near Stabiae", L"Pliny the Younger, Letters 6.16.17–22", 3, 0, 0, 0,
      L"His nephew recounts a visit to the shore to check the sea, where Pliny collapsed and died.",
      L"The writer remained at Misenum. He gives no precise location on the beach.");
addReading(L"person-pliny-elder", L"In a letter to Tacitus, [[person-pliny-younger:Pliny the Younger]] recounts how his uncle sailed from Misenum across the Bay of Naples to Stabiae during the eruption of [[feature-vesuvius:Mount Vesuvius]].", L"Pliny the Younger · Letters 6.16", L"https://dcc.dickinson.edu/pliny-letters/6-16");
addReading(L"person-pliny-elder", L"", L"English translation · Letter LXV", L"https://www.gutenberg.org/files/2811/2811-h/2811-h.htm");
addReading(L"person-pliny-elder", L"", L"Dickinson College · Bay of Naples", L"https://dcc.dickinson.edu/images/sketch-bay-naples-79ad-showing-approximate-route-taken-pliny-elder");
people.push_back(std::move(journey));
