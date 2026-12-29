// Herodotus gives the two cities. The mountain belongs to the runner's
// account of the mission and cannot be assigned to either leg securely.
    traveller(L"person-pheidippides", L"Pheidippides", L"Philippides|Phidippides|Pheidippides of Athens",
              PersonRecord::Herald, 0);
    trip(L"Appeal to Sparta", L"490 BCE",
         L"Herodotus says the runner reached Sparta the next day. The mountain appears in a story the runner told afterwards. The arrows compare possible approaches near the two cities. They leave the crossing of the mountains open.",
         L"Herodotus, Histories 6.105–106", -490, -490, -490, 0xffbd81);
    scene(L"feature-journey-579885", L"Athens", 579885, 23.7239548, 37.9716475, 0, Contact::Departure,
          L"Herodotus, Histories 6.105", L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0016.tlg001.perseus-eng2:6.105/",
          L"The Athenian generals sent a professional distance runner to seek help before they left the city.",
          L"The account gives neither a starting gate nor the path out of Athens.");
    scene(L"feature-journey-570566", L"Mount Parthenion", 570566, 22.55, 37.46667, 1, Contact::Reference,
          L"Herodotus, Histories 6.105", L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0016.tlg001.perseus-eng2:6.105/",
          L"Herodotus reports that the messenger later told the Athenians of meeting Pan in the hills above [[settlement-pleiades-570707:Tegea]].",
          L"The marker represents a mountain area. Neither the exact spot nor the direction of travel at the time is certain.");
    scene(L"feature-journey-570685", L"Sparta", 570685, 22.424672282445528, 37.0817824552019, 0, Contact::Ashore,
          L"Herodotus, Histories 6.106", L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0016.tlg001.perseus-eng2:6.106/",
          L"The runner delivered the request for help. The Spartans agreed to help but said they had to wait for the full moon before leaving.",
          L"Sparta marks the audience. The text gives no location within the city.");
    addReading(L"person-pheidippides", L"Herodotus describes how Pheidippides ran from [[feature-journey-579885:Athens]] to [[feature-journey-570685:Sparta]] to ask for help. He records the messenger’s own account of [[feature-journey-570566:Mount Parthenion]].",
               L"Herodotus, Histories 6.105–106", L"https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Herodotus/6c%2A.html#105");
    addReading(L"person-pheidippides", L"", L"Christensen et al. · Paths and carriage roads, p. 151",
               L"https://bpb-us-w2.wpmucdn.com/u.osu.edu/dist/b/125508/files/2024/09/Christensen-HerodotosHemerodromoiPheidippides-2009.pdf#page=5");
    people.push_back(std::move(journey));
