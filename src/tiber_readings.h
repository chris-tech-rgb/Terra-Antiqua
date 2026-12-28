// WMD-TIB. Use survey positions for the evidence map. The two competing
// southern outlets are kept in the reading and have no invented geometry.
map<int, vector<Str>> deltaNotes;
void loadTiberStudy() {
    auto insertPage = [&](const Str& key, const Str& title, ReferenceType subject, const Str& aliases) {
        Entry e;
        e.key = key;
        e.en = title;
        e.zh = translatedKey(title);
        e.category = GeographicReference;
        e.subject = subject;
        e.aliases = aliases;
        add(std::move(e));
    };
    insertPage(L"feature-tiber-mouth", L"Tiber mouth and harbour basins", ReferenceType::Deltas,
               L"Tiber mouth bar|Ostia shoals|Tiber estuary|Ostia and Portus");
    insertPage(L"feature-portus-ostia-canal", L"Portus to Ostia canal", ReferenceType::Waterworks,
               L"Portus–Ostia canal|Isola Sacra canal|Canale di Isola Sacra");
    insertPage(L"feature-portus-outer", L"Claudian harbour at Portus", ReferenceType::Harbours,
               L"Claudian basin|Port of Claudius|Outer basin at Portus");
    insertPage(L"feature-canale-traverso", L"Canale Traverso", ReferenceType::Waterworks,
               L"Traverso canal");
    insertPage(L"feature-isola-sacra", L"Isola Sacra", ReferenceType::Islands,
               L"Insula Sacra");
    // Store linked paragraphs separately so that the chart stays above them.
    auto more = [&](const Str& key, const Str& body) {
        int id = find(key);
        deltaNotes[id].push_back(body);
        connectReading(id, body);
    };
    addReading(L"feature-tiber-mouth",
               L"The [[river-443:Tiber]] carried sand to the sea by [[port-ostia:Ostia]]. A shifting shoal could limit access even with deep water inside a basin. Farther north, the [[feature-portus-outer:outer harbour]] at [[port-portus:Portus]] lay between separate outlets.",
               L"Salomon et al. (2023) · figs. 4–6", L"https://doi.org/10.1007/s12685-023-00324-3");
    more(L"feature-tiber-mouth",
         L"Strabo describes silt at the mouth. Dionysius disputes the presence of a sand barrier. Both describe transferring cargo from large ships offshore to smaller vessels.");
    more(L"feature-tiber-mouth",
         L"Flood deposits filled part of the harbour at [[port-ostia:Ostia]]. By the shipsheds, another study reconstructs at most about 1.2 m of water and suggests that shallow craft could still use this margin in the fourth century CE. The two sites record different parts of the harbour.");
    more(L"feature-tiber-mouth",
         L"The four cores along the [[feature-portus-ostia-canal:Portus to Ostia canal]] help distinguish channel deposits from the old estuary. None fixes the height or position of a coastal bar in a particular year.");
    addReading(L"feature-tiber-mouth", L"", L"Strabo · Geography 5.3.5", L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng4/section:5.3.5/");
    addReading(L"feature-tiber-mouth", L"", L"Dionysius · Roman Antiquities 3.44", L"https://www.ostia-antica.org/~atexts/dionysiu.htm");
    addReading(L"feature-tiber-mouth", L"", L"Vött et al. (2020) · Ostia", L"https://doi.org/10.1007/s12520-020-01035-z");
    addReading(L"feature-portus-ostia-canal",
               L"The canal crossed [[feature-isola-sacra:Isola Sacra]] south from [[port-portus:Portus]] towards [[port-ostia:Ostia]]. Its southern end could have joined the river or reached the sea. The cores leave that choice open.",
               L"Salomon et al. · Isola Sacra, ch. 5", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/ItalyWest/Portus/PortusOstiaCanal-Salomon2020.pdf#page=7");
    more(L"feature-portus-ostia-canal",
         L"The excavators tentatively place construction around the turn of the second century CE and abandonment around the beginning of the third. Older wood could have washed into the channel. Its age cannot date excavation.");
    more(L"feature-portus-ostia-canal",
         L"The [[site-tiber-cpo3:eastern]] and [[site-tiber-cpo2:western]] cores in the north are about 61 m apart. Their different sediments suggest a possible westward shift. In the south, only about 228 m separate the [[site-tiber-isn1:canal core]] and the [[site-tiber-isf1:old river mouth]].");
    more(L"feature-portus-ostia-canal",
         L"Farther north the [[feature-canale-romano:Canale Romano]] ran beside the hexagonal basin. It was a different waterway.");
    addReading(L"feature-portus-ostia-canal", L"", L"Salomon et al. (2023) · figs. 4–6", L"https://doi.org/10.1007/s12685-023-00324-3");
    addReading(L"feature-portus-outer",
               L"The seaward basin of [[port-portus:Portus]] dates to the mid-first century CE. The later [[change-portus:hexagonal basin]] lay inland. The main flow of the [[river-443:Tiber]] passed outside the basins, so much of the river sand could settle elsewhere.",
               L"Goiran et al. (2010) · CL3 and TR XX", L"https://doi.org/10.1016/j.quaint.2009.10.030");
    more(L"feature-portus-outer",
         L"Mud overlain by sand in the western basin suggests changing exposure to the sea. At the entrance to the inner basin, a separate core reached 7.60 m below modern sea level. Using the study’s Roman reference 0.80 m lower gives 6.80 m there.");
    more(L"feature-portus-outer",
         L"That local value cannot establish the depth across either basin or at the [[feature-tiber-mouth:river mouth]]. The [[feature-canale-traverso:Canale Traverso]] linked the harbour system to the [[feature-fossa-traiana:Fossa Traiana]].");
    addReading(L"feature-portus-outer", L"", L"Salomon et al. (2023) · figs. 4–6", L"https://doi.org/10.1007/s12685-023-00324-3");
    addReading(L"feature-canale-traverso",
               L"The Canale Traverso led south from the basins at [[port-portus:Portus]] to the [[feature-fossa-traiana:Fossa Traiana]]. Fine mud at the bottom resembles sheltered harbour deposits. The neighbouring [[feature-canale-romano:Canale Romano]] carried coarser sand.",
               L"Salomon et al. (2023) · figs. 4–6", L"https://doi.org/10.1007/s12685-023-00324-3");
    more(L"feature-canale-traverso",
         L"Dredging may have helped keep the channel open. A gate could also have limited the current, although the sediment alone cannot establish when a gate operated.");
    addReading(L"feature-canale-traverso", L"", L"Lisé-Pronovost et al. · Canale Traverso", L"https://www.sciencedirect.com/science/article/pii/S1040618217313976");
    addReading(L"feature-isola-sacra",
               L"Isola Sacra is the low island in the [[feature-tiber-delta:Tiber delta]] between the [[river-443:Tiber]] and the [[feature-fossa-traiana:Fossa Traiana]]. The [[feature-portus-ostia-canal:Portus to Ostia canal]] crossed the island. Former channels and beach ridges survive beneath the plain.",
               L"Salomon et al. · Isola Sacra, ch. 5", L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/ItalyWest/Portus/PortusOstiaCanal-Salomon2020.pdf#page=7");
    addReading(L"feature-isola-sacra", L"", L"Salomon et al. (2023) · figs. 4–6", L"https://doi.org/10.1007/s12685-023-00324-3");
    addReading(L"port-ostia",
               L"Ostia was a river harbour on the lower [[river-443:Tiber]]. Mobile [[feature-tiber-mouth:shoals at the mouth]] could restrict access. [[port-portus:Portus]] lay to the northwest.", L"", L"");
    addReading(L"port-portus",
               L"The hexagonal basin at Portus lay in the [[feature-tiber-delta:Tiber delta]], behind the [[feature-portus-outer:outer harbour]] on the [[marine-61:Tyrrhenian Sea]].", L"", L"");
    for (const auto& core : deltaCores) {
        auto key = L"site-" + Str(core.id);
        addReading(key, core.description, L"Salomon et al. · Table 5.1", Str(deltaReport) + L"#page=7");
    }
    connect(find(deltaStudy), find(L"feature-tiber-mouth"));
    connect(find(deltaStudy), find(L"feature-canale-romano"));
}
