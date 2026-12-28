// Included by loadRoadStudies after all study rows exist. These anchors are
// site references, independent of a fort's occupation or a road's date range.
// See docs/nile-journeys.md and Cuvigny's catalogue, sections 121–144.
if (const int road = find(L"road-coptos-berenike"); road >= 0) {
    const Str overview = L"road-coptos-berenike";
    const Str stationPrefix = L"feature-desert-";
    const Str source = L"https://books.openedition.org/cdf/5231?lang=en#para-";
    struct Station {
        const wchar_t *key, *name, *aliases;
        double lon, lat;
        int section;
        const wchar_t *citation, *description;
    };
    static constexpr Station places[] = {
        {L"phoinikon", L"Phoinikon", L"Al-Laqita|El-Laqeita|Laqeita", 33.1227778, 25.8825, 122,
         L"Cuvigny · §122",
         L"At Phoinikon the roads from [[settlement-coptos:Coptos]] divided near a palm grove. One led east to "
         L"[[port-myos-hormos:Myos Hormos]], the other southeast to [[port-berenike:Berenike]]. The grove gave "
         L"the station its name."},
        {L"didymoi", L"Didymoi", L"Didymos|Khasm al-Minayh", 33.3944444, 25.7544444, 123,
         L"Cuvigny · §§123–124",
         L"Didymoi had a well on the [[road-coptos-berenike:road to Berenike]]. An order written on a potsherd "
         L"asks the well contractor to provide rations for two passing drivers. The text leaves open whether "
         L"they drove donkeys or camels."},
        {L"aphrodite", L"Aphrodite of the Desert", L"Aphrodites Orous|Aphrodite Orous", 33.6241667, 25.6058333, 125,
         L"Cuvigny · §§125–126",
         L"The fort known as Aphrodite of the Desert lay southeast of [[feature-desert-didymoi:Didymoi]]. Two "
         L"texts found at that neighbouring fort give the full name. One names the post as a meeting place. The "
         L"other identifies its officer."},
        {L"kompasi", L"Kompasi", L"Compasi|Biʾr Daghbagh|Bir Daghbagh", 33.8188889, 25.3977778, 127,
         L"Cuvigny · §127",
         L"The well at Kompasi served more than the travellers who stopped here. Documents found at "
         L"[[feature-desert-dios:Dios]] show that people there ordered fresh vegetables from Kompasi and sent "
         L"clothes here for washing. The water supported gardens along the desert road."},
        {L"dios", L"Dios", L"Iovis|Tatoudios", 34.0341667, 25.2144444, 128,
         L"Cuvigny · §§128–129",
         L"At Dios a dedication dates construction of the fort to 115/116 CE. Excavation suggests that a nearby "
         L"fort was older. A road mapped through this area for 100 CE gives no grounds for placing the later "
         L"building in that year."},
        {L"xeron", L"Xeron Pelagos", L"Xeron|Wadi Jirf", 34.2305556, 24.9275, 130,
         L"Cuvigny · §§130–132",
         L"Xeron Pelagos was a fort on the [[road-coptos-berenike:road to Berenike]]. The dedication is lost, so "
         L"its foundation date remains uncertain. In Itiner-e 2024 the nearest line in this road group lies "
         L"about 3.7 km from the site for 100 BCE and within 0.1 km for 150 CE. The comparison cannot date a "
         L"diversion."},
        {L"duwayj", L"Duwayj", L"Wadi Duwayj", 34.4277778, 24.7358333, 133,
         L"Cuvigny · §§133–135",
         L"The fort at Duwayj lies southeast of [[feature-desert-xeron:Xeron Pelagos]]. A poem on wells found at "
         L"that neighbouring post mentions Phalakron. This may be the ancient name of the fort at Duwayj, but it "
         L"is absent from the few inscribed sherds found here."},
        {L"apollonos", L"Apollonos Hydreuma", L"Wadi Jamal|Hydreuma Apollinis|Apollo’s Hydreuma|Hydreuma of Apollo", 34.7375, 24.535, 136,
         L"Cuvigny · §§136–137",
         L"Apollonos Hydreuma was a watering place on the [[road-coptos-berenike:desert crossing to Berenike]]. "
         L"Pliny puts it 184 Roman miles from [[settlement-coptos:Coptos]]. The figure measures progress along "
         L"the journey. It cannot be used as a straight-line radius to locate the well."},
        {L"novum", L"Novum Hydreuma", L"Kainon Hydreuma|Cenon Hidreuma|New Hydreuma|New Well", 0, 0, 140,
         L"Cuvigny · §§140–144",
         L"Novum Hydreuma was the last station before [[port-berenike:Berenike]] in a poem on wells found at "
         L"[[feature-desert-xeron:Xeron Pelagos]]. One English translation of Pliny gives 230 Roman miles from "
         L"[[settlement-coptos:Coptos]]. Cuvigny reads 236. Proposed locations differ, so the site remains "
         L"unplaced."},
        {L"trogodyticum", L"Trogodyticum", L"Trogodytic Well", 0, 0, 143,
         L"Cuvigny · §§143–144",
         L"Pliny describes Trogodyticum as an older well seven Roman miles from [[feature-desert-novum:Novum "
         L"Hydreuma]]. Cuvigny reads the passage as placing the guard two miles off the main route. The "
         L"direction is unknown. Adding seven miles to the onward journey would misplace the well."},
    };

    // Resolve every local cross-reference before attaching linked descriptions.
    for (const auto& site : places) {
        Entry e;
        e.key = stationPrefix + site.key;
        e.en = site.name;
        e.zh = translatedKey(site.name);
        e.aliases = site.aliases;
        e.category = GeographicReference;
        e.subject = ReferenceType::Localities;
        e.x = site.lon;
        e.y = site.lat;
        int row = add(std::move(e));
        connect(road, row);
        // Useful searches, but neither term is a secure alternative name.
        if (site.section == 133)
            all[row].words += fold(L"Phalakron") + L"|";
        if (site.section == 143)
            all[row].words += fold(L"Vetus Hydreuma") + L"|";
    }
    for (const auto& site : places) {
        Str key = stationPrefix + site.key;
        addReading(key, site.description, site.citation, source + to_wstring(site.section));
        if (site.section >= 136)
            addReading(key, L"", L"Pliny · Natural History 6.102–104", L"https://www.attalus.org/pliny/hn6b.html#102");
    }
    addReading(overview, L"", L"Cuvigny · Water stations and forts, §§121–144", source + L"121");
    addReading(overview, L"", L"Cohen · Desert junctions, pp. 323–324",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/RedSea-Cohen2006.pdf#page=337");
    addReading(overview, L"", L"Strabo · Geography 17.1.45",
               L"https://beta.perseus.tufts.edu/urn:cts:greekLit:tlg0099.tlg001.perseus-eng4/section:17.1.45/");
    addReading(stationPrefix + L"phoinikon", L"", L"Cohen · Desert junctions, pp. 323–324",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/RedSea-Cohen2006.pdf#page=337");
    addReading(stationPrefix + L"xeron", L"", L"Itiner-e · de Soto et al. · CC BY 4.0",
               L"https://doi.org/10.5281/zenodo.17122148");

    auto& notes = roadStudies.at(road).stationNotes;
    if (const int edfu = find(L"road-edfu-berenike"); edfu >= 0 && desertRoad >= 0) {
        connect(road, desertRoad);
        connect(road, edfu);
        notes.push_back(
            L"The western approach overlaps the [[road-coptos:road to Myos Hormos]] near "
            L"[[feature-desert-phoinikon:Phoinikon]]. Closer to the coast, caravans could join the "
            L"[[road-edfu-berenike:road from Edfu]]. Wells and rainwater storage are documented. Regular detours "
            L"after rain remain unproven.");
    }
    notes.push_back(
        L"Potsherds from [[feature-desert-didymoi:Didymoi]] name [[feature-desert-aphrodite:Aphrodite of the "
        L"Desert]]. Others record how [[feature-desert-kompasi:Kompasi]] supplied [[feature-desert-dios:Dios]] "
        L"with vegetables. These records span several periods.");
    notes.push_back(
        L"South of [[feature-desert-xeron:Xeron Pelagos]], the corridor passes [[feature-desert-duwayj:Duwayj]] "
        L"and [[feature-desert-apollonos:Apollonos Hydreuma]]. The positions of [[feature-desert-novum:Novum "
        L"Hydreuma]] and [[feature-desert-trogodyticum:Trogodyticum]] near the port remain uncertain.");
}
