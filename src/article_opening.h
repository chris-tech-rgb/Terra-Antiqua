// Inside UI. Only static, indexed facts belong here. A moving camera or date
// must never rewrite a library article or change its layout.
Str readingPhrase(Str key, std::initializer_list<Str> fields) {
    Str line = tr(key);
    int index = 0;
    for (const auto& field : fields) {
        const Str token = L"{" + to_wstring(index++) + L"}";
        const auto pos = line.find(token);
        if (pos != Str::npos)
            line.replace(pos, token.size(), field);
    }
    return line;
}
#include "seabed_opening.h"

Str referenceContact(int row) {
    auto& e = directory.all[row];
    for (int n : e.related) {
        auto it = directory.contacts.find({min(row, n), max(row, n)});
        if (it == directory.contacts.end())
            continue;
        const auto& target = directory.all[n];
        if (target.en.empty() || target.en.starts_with(L"Unnamed ") || target.en == e.en)
            continue;
        auto noun = internal(n, entryTitle(n));
        if (it->second == L"junction" && target.category == 3)
            return readingPhrase(L"The mapped channel joins {0}.", {noun});
        if (it->second == L"lake-contact")
            return readingPhrase(L"The reference water network shows a connection with {0}.", {noun});
    }
    return {};
}
// The structured location field is a reference to the conventional
// world guide. It is not a membership list on that guide, a boundary
// or an invitation to link every occurrence of the same string elsewhere.
Str openingRegion(const Gazetteer::Entry& e) {
    static const map<Str, Str> guides = {{L"Africa", L"world-africa"},
                                         {L"Asia", L"world-asia"},
                                         {L"Europe", L"world-europe"},
                                         {L"Oceania", L"world-oceania"},
                                         {L"Antarctica", L"world-antarctica"},
                                         {L"North America", L"world-north-america"},
                                         {L"South America", L"world-south-america"},
                                         {L"Eurasia", L"reading-eurasia"},
                                         {L"Bonaire", L"feature-bonaire"},
                                         {L"Kerguelen Islands", L"region-1029"},
                                         {L"Arctic region", L"phys-arctic"}};
    Str value = tr(Gazetteer::bi(e.region));
    if (!chinese && e.region == L"Kerguelen Islands")
        value = L"the " + value;
    if (!chinese && e.region == L"Arctic region")
        value = L"the " + value;
    auto guide = guides.find(e.region.substr(0, e.region.find(L'|')));
    int id = guide == guides.end() ? -1 : directory.find(guide->second);
    return id >= 0 && id != pageState.id ? internal(id, value) : value;
}
Str geographicOpening(int row) {
    const auto& e = directory.all[row];
    const Str position = coordinate(e.x, e.y);
    const auto& id = e.key;
    int k = facets[row];
    if (e.category >= 17 && e.category <= 29)
        return seabedOpening(row);
    if (id == L"work-lingqu")
        return tr(
            L"The Lingqu Canal crosses a low divide at Xing’an. It diverts water from the [[river-457:Xiang]] "
            L"into the [[river-li-guangxi:Li]], connecting the upper reaches of two river systems.");
    if (id == L"water-sudarsana")
        return tr(L"The Sudarshana reservoir collected runoff from hill streams near Junagadh. During heavy "
                  L"rain, floods could breach its embankment.");
    if (id == L"water-corriental")
        return tr(L"Corriental was a reservoir at Tikal fed by rain running off unpaved ground.");
    if (id == L"water-tae-rak")
        return tr(
            L"Tae Rak is a lake in the volcanic landscape of southeastern [[reading-australia:Australia]]. "
            L"Channels and weirs around the lake directed water as flood levels changed.");
    if (id == L"water-fucino")
        return tr(L"Lake Fucino once occupied a closed basin in the central Apennines. Water spread across the "
                  L"low basin floor before drainage exposed it.");
    const double dx = e.east - e.west, dy = e.north - e.south;
    const double ns = dy * Rad * Earth, ew = dx * Rad * Earth * cos((e.north + e.south) * .5 * Rad);
    const bool elongated =
        e.shapes == 1 && dx > 0 && dx < 160 && dy > 0 && max(ns, ew) > 1000 && max(ns, ew) > 1.8 * min(ns, ew);
    auto direction = [&]() -> Str {
        if (!elongated)
            return {};
        return tr(ns > ew ? L"Its mapped extent is longer north to south than east to west."
                          : L"Its mapped extent is longer east to west than north to south.");
    };
    auto join = [](Str a, const Str& b) {
        if (!b.empty())
            a += (chinese ? L"" : L" ") + b;
        return a;
    };
    if (e.category == 2 && e.lakeArea > 0) {
        auto where = openingRegion(e);
        Str start = readingPhrase(
            e.waterKind == 2   ? L"The water body near {0} in {1} is classified as a reservoir in HydroLAKES."
            : e.waterKind == 3 ? L"This lake in {1}, near {0}, has a regulated water level today."
                               : L"This lake lies in {1} near {0}.",
            {position, where});
        Str area = decimal(e.lakeArea, e.lakeArea < 1 ? 2 : e.lakeArea < 10 ? 1 : 0);
        auto measures =
            e.lakeHeight == -9999
                ? readingPhrase(L"The modern reference area is about {0} km².", {area})
                : readingPhrase(
                      L"The modern water surface covers about {0} km² at roughly {1} m above sea level.",
                      {area, to_wstring(e.lakeHeight)});
        if (e.lakeHeight < 0 && e.lakeHeight != -9999)
            measures = readingPhrase(
                L"The modern water surface covers about {0} km² and lies roughly {1} m below sea level.",
                {area, to_wstring(-e.lakeHeight)});
        return join(join(start, measures), referenceContact(row));
    }
    if (e.category == 3 && k != Waterfalls) {
        if (id == L"river-111" && e.en == L"Ural" && directory.find(L"region-714") >= 0)
            return tr(L"The Ural rises in the southern [[region-714:Ural Mountains]] and flows into the "
                      L"northern [[marine-19:Caspian Sea]].");
        Str lead = readingPhrase(e.source == L"GAUGE" ? L"The observation site lies along the river near {0}."
                                                      : L"The river passes near {0} on the reference map.",
                                 {position});
        auto contact = referenceContact(row);
        if (!contact.empty())
            return join(lead, contact);
        if (dy > 0 && max(ns, ew) > 10000 && dx >= 0 && dx < 150)
            return join(lead,
                        readingPhrase(ns > ew ? L"Its indexed reaches span about {0} km from north to south."
                                              : L"Its indexed reaches span about {0} km from west to east.",
                                      {decimal(max(ns, ew) / 1000, 0)}));
        return lead;
    }
    const auto& name = e.en;
    auto has = [&](Str s) { return name.find(s) != Str::npos; };
    auto phrase = [&]() -> Str {
        // Some regional classes combine inland, coastal and peninsular forms.
        // Use reviewed ID/name pairs, never the parent class as a shoreline claim.
        static const auto contextual = [] {
            map<Str, pair<Str, Str>> result;
            auto describe = [&](const Str& wording, std::initializer_list<pair<Str, Str>> subjects) {
                for (auto& [key, label] : subjects)
                    result.emplace(key, make_pair(label, wording));
            };
            describe(L"The surface of the Antarctic ice sheet forms a broad dome near {0}. Its crest is an ice "
                     L"surface and need not follow the bedrock below.",
                     {{L"region-809", L"Dome C"},
                      {L"region-810", L"Dome A"},
                      {L"region-811", L"Dome F"},
                      {L"region-750", L"Talos Dome"}});
            describe(L"This peninsula extends into the surrounding waters near {0}.",
                     {{L"region-159", L"Peloponnese"},
                      {L"region-281", L"Península de Taitao"},
                      {L"region-289", L"Taygonos"},
                      {L"region-479", L"Kathiawar"},
                      {L"region-519", L"Nova Scotia"},
                      {L"region-522", L"Labrador"},
                      {L"region-593", L"Kola"},
                      {L"region-696", L"Horn of Africa"},
                      {L"region-697", L"Balkans"},
                      {L"region-726", L"Scandinavia"},
                      {L"region-851", L"Jutland"}});
            describe(L"This mountain region rises above the surrounding country near {0}.",
                     {{L"region-309", L"Kolyma Mountains"},
                      {L"region-495", L"Stanovoy Range"},
                      {L"region-315", L"Massif Central"},
                      {L"region-488", L"Ozarks"}});
            describe(L"The [[river-1:Yangtze]] cuts through a series of narrow gorges near {0}.",
                     {{L"region-508", L"Three Gorges"}});
            describe(L"This salt pan occupies a shallow depression near {0}. Water collecting on the floor can "
                     L"leave salts behind as it evaporates.",
                     {{L"region-84", L"Etosha pan"},
                      {L"region-320", L"Salar de Uyuni"},
                      {L"region-83", L"Makgadikgadi Pans"}});
            describe(L"This arid region extends around {0}.", {{L"region-327", L"Akchâr"},
                                                               {L"region-336", L"An Nafud"},
                                                               {L"region-335", L"Dasht-e Kavir"},
                                                               {L"region-467", L"Dasht-e Lut"},
                                                               {L"region-334", L"Dasht-e Margo"},
                                                               {L"region-631", L"Kyzyl Kum"},
                                                               {L"region-622", L"Namib"},
                                                               {L"region-700", L"Rub' al Khali"},
                                                               {L"region-453", L"Ténéré"},
                                                               {L"region-323", L"Negev"}});
            describe(L"Wind has built extensive dunes in the sandy terrain near {0}.",
                     {{L"region-456", L"Calanshio Sand Sea"},
                      {L"region-459", L"Erg Chech"},
                      {L"region-329", L"Erg Iguidi"},
                      {L"region-458", L"Grand Erg Occidental"},
                      {L"region-457", L"Grand Erg Oriental"},
                      {L"region-321", L"Wahiba Sands"},
                      {L"region-86", L"White Sands"}});
            describe(L"This area of low relief lies near {0}, below the surrounding higher ground.",
                     {{L"region-355", L"Aoukâr"},
                      {L"region-644", L"Caspian Depression"},
                      {L"region-681", L"Turan Depression"},
                      {L"region-499", L"Kolyma Lowland"},
                      {L"region-642", L"North Siberian Lowland"},
                      {L"region-500", L"Vychegda Lowland"},
                      {L"region-685", L"Central Lowlands"},
                      {L"region-482", L"Yukon Flats"}});
            describe(L"This expanse of high ground lies near {0}.", {{L"region-603", L"Aldan Highlands"},
                                                                     {L"region-614", L"Altiplano"},
                                                                     {L"region-753", L"American Highland"},
                                                                     {L"region-307", L"Atherton Tableland"},
                                                                     {L"region-314", L"Azov Upland"},
                                                                     {L"region-308", L"Barkly Tableland"},
                                                                     {L"region-616", L"Brazilian Highlands"},
                                                                     {L"region-306", L"Buckland Tableland"},
                                                                     {L"region-602", L"Central Russian Upland"},
                                                                     {L"region-317", L"Chapada do Araripe"},
                                                                     {L"region-313", L"Dnieper Upland"},
                                                                     {L"region-316", L"Finnmarksvidda"},
                                                                     {L"region-301", L"Fouta Djallon"},
                                                                     {L"region-303", L"Gilf Kebir"},
                                                                     {L"region-615", L"Guiana Highlands"},
                                                                     {L"region-493", L"Kazakh Uplands"},
                                                                     {L"region-90", L"Khomas Highland"},
                                                                     {L"region-491", L"Laurentian Upland"},
                                                                     {L"region-346", L"Llano Estacado"},
                                                                     {L"region-311", L"Stavropol Upland"},
                                                                     {L"region-312", L"Volga Upland"}});
            describe(L"This broad plain extends across the area around {0}.",
                     {{L"region-684", L"Atlantic coastal plain"},
                      {L"region-621", L"Chaco Austral"},
                      {L"region-620", L"Chaco Boreal"},
                      {L"region-341", L"Darling Downs"},
                      {L"region-686", L"Gran Chaco"},
                      {L"region-687", L"Llanos"},
                      {L"region-688", L"Pampas"},
                      {L"region-342", L"Tihāmah"}});
            describe(L"This grassland region extends around {0}.", {{L"region-481", L"Iwembere Steppe"},
                                                                    {L"region-720", L"Kazakh Steppe"},
                                                                    {L"region-339", L"Maasai Steppe"},
                                                                    {L"region-683", L"Pontic-Caspian steppe"},
                                                                    {L"region-338", L"Serengeti"}});
            describe(L"This belt of foothills lies near {0}, between mountains and lower ground.",
                     {{L"region-639", L"Piedmont"}, {L"region-640", L"Yungas"}});
            describe(L"This tundra region lies near {0}.",
                     {{L"region-703", L"Bolshezemelskaya Tundra"}, {L"region-617", L"Barren Grounds"}});
            return result;
        }();
        if (auto it = contextual.find(id); it != contextual.end() && it->second.first == name)
            return it->second.second;
        switch (k) {
        case Oceans:
            return L"This ocean extends around {0}.";
        case Straits:
            return L"This passage links stretches of sea near {0}.";
        case Estuaries:
            return L"This stretch of coastal water lies near {0}.";
        case Reefs:
            return L"This shallow marine feature lies near {0}.";
        case Wetlands:
            return L"This lowland water system lies near {0}.";
        case Deltas:
            return L"The delta occupies low ground near {0}, where sediment accumulates at the river mouth.";
        case Isthmuses:
            return L"This narrow stretch of land connects larger land areas near {0}.";
        case Waterfalls:
            return L"The river drops over a break in slope near {0}.";
        case 0:
            return L"This sea occupies the waters around {0}.";
        case 1:
            return L"This stretch of water lies along the coast near {0}.";
        case 2:
            return e.source == L"NE-G" ? L"This group of lakes lies near {0}."
                                       : L"The lake basin lies near {0}.";
        case 4:
            return has(L"Islands") || has(L"Archipelago") ? L"These islands lie in the waters around {0}."
                                                          : L"This island feature lies near {0}.";
        case 5:
            return has(L"eninsula") ? L"The peninsula projects into the water near {0}."
                   : has(L"Cape")   ? L"At this cape the coast projects into the sea near {0}."
                                    : L"This coastal region lies near {0}.";
        case 6:
            return L"This belt of mountainous terrain lies near {0}.";
        case 7:
            if (has(L"Plateau"))
                return L"This plateau rises above the surrounding terrain near {0}.";
            if (has(L"Plain"))
                return L"This plain extends across relatively level ground near {0}.";
            break;
        case 8:
            if (has(L"Basin") || has(L"basin"))
                return L"This basin extends across the area around {0}.";
            if (has(L"Valley") || has(L"Canyon"))
                return L"This valley cuts through higher ground near {0}.";
            break;
        case 9:
            if (has(L"Desert"))
                return L"This desert extends across arid terrain near {0}.";
        }
        return L"This region extends around {0}.";
    };
    auto loc = position;
    if (!e.region.empty() && e.category >= 4 && e.category <= 9)
        loc += L" (" + openingRegion(e) + L")";
    auto opening = readingPhrase(phrase(), {loc});
    if (e.category == 2)
        opening = join(opening, referenceContact(row));
    return join(opening, direction());
}
