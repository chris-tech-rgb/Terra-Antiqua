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
// Resolve only structured area names with an established destination. Broader
// labels such as "Americas" are not assignments to either of two world guides.
Str openingRegion(const Str& region, const Str& localized) {
    static const map<Str, Str> guides = {
        {L"Africa", L"world-africa"},
        {L"Asia", L"world-asia"},
        {L"Europe", L"world-europe"},
        {L"Oceania", L"world-oceania"},
        {L"Antarctica", L"world-antarctica"},
        {L"North America", L"world-north-america"},
        {L"South America", L"world-south-america"},
        {L"Eurasia", L"reading-eurasia"},
        {L"Bonaire", L"feature-bonaire"},
        {L"Kerguelen Islands", L"region-1029"},
        {L"Arctic region", L"phys-arctic"},
        {L"Arctic", L"phys-arctic"},
        {L"Southeast Asia", L"phys-southeast-asia"},
        {L"Central Asia", L"phys-central-asia"},
        {L"Red Sea", L"marine-22"},
        {L"Chukchi Sea", L"marine-46"},
        {L"English Channel", L"marine-69"},
        {L"Greenland Sea", L"marine-29"},
        {L"Gulf of Oman", L"marine-60"},
        {L"Java Sea", L"marine-42"},
        {L"Mediterranean Sea", L"marine-301"},
        {L"North Sea", L"marine-38"},
        {L"Philippine Sea", L"marine-8"},
        {L"Sea of Azov", L"marine-63"},
        {L"Arabian Sea", L"marine-13"},
        {L"Arctic Ocean", L"marine-0"},
        {L"Southern Ocean", L"marine-1"},
        {L"Atlantic Ocean", L"marine-2"},
        {L"Pacific Ocean", L"marine-3"},
        {L"Indian Ocean", L"marine-5"},
    };
    Str value = localized.empty() ? tr(Gazetteer::bi(region)) : localized;
    auto guide = guides.find(region.substr(0, region.find(L'|')));
    int id = guide == guides.end() ? -1 : directory.find(guide->second);
    return id >= 0 && id != pageState.id ? internal(id, value) : value;
}
Str geographicOpening(int row) {
    const auto& e = directory.all[row];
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
    auto join = [](Str a, const Str& b) {
        if (!b.empty())
            a += (chinese ? L"" : L" ") + b;
        return a;
    };
    if (e.category == 2 && e.lakeArea > 0) {
        auto area = decimal(e.lakeArea, e.lakeArea < 1 ? 2 : e.lakeArea < 10 ? 1 : 0);
        Str lead = readingPhrase(e.waterKind == 2 ? L"HydroLAKES records a modern reservoir of about {0} km²."
                                 : e.waterKind == 3
                                     ? L"The lake covers about {0} km² today. Its water level is regulated."
                                     : L"The modern lake covers about {0} km².",
                                 {area});
        if (e.lakeHeight != -9999)
            lead = join(lead, readingPhrase(e.lakeHeight < 0
                                                ? L"The water surface lies about {0} m below sea level."
                                                : L"The water surface is at an elevation of about {0} m.",
                                            {to_wstring(abs(e.lakeHeight))}));
        return join(lead, referenceContact(row));
    }
    if (e.category == 3 && k != Waterfalls) {
        if (id == L"river-111" && e.en == L"Ural" && directory.find(L"region-714") >= 0)
            return tr(L"The Ural rises in the southern [[region-714:Ural Mountains]] and flows into the "
                      L"northern [[marine-19:Caspian Sea]].");
        auto contact = referenceContact(row);
        if (e.source == L"GAUGE")
            return join(tr(L"This site records observations along the river."), contact);
        if (!contact.empty())
            return contact;
        if (dy > 0 && max(ns, ew) > 10000 && dx >= 0 && dx < 150)
            return readingPhrase(
                ns > ew ? L"The mapped reaches of this river span about {0} km from north to south."
                        : L"The mapped reaches of this river span about {0} km from west to east.",
                {decimal(max(ns, ew) / 1000, 0)});
        return tr(L"The reference map locates this river. Its ancient course is uncertain.");
    }
    const auto& name = e.en;
    auto has = [&](Str s) { return name.find(s) != Str::npos; };
    if (id == L"region-508" && name == L"Three Gorges")
        return tr(L"The [[river-1:Yangtze]] cuts through a series of narrow gorges here.");
    if (k == Waterfalls)
        return tr(L"The river drops over a break in slope here.");
    auto subject = [&]() -> Str {
        // Some regional classes combine inland, coastal and peninsular forms.
        // Use reviewed ID/name pairs, never the parent class as a shoreline claim.
        static const auto contextual = [] {
            map<Str, pair<Str, Str>> result;
            auto describe = [&](const Str& wording, std::initializer_list<pair<Str, Str>> subjects) {
                for (auto& [key, label] : subjects)
                    result.emplace(key, make_pair(label, wording));
            };
            describe(L"This ice dome", {{L"region-809", L"Dome C"},
                                        {L"region-810", L"Dome A"},
                                        {L"region-811", L"Dome F"},
                                        {L"region-750", L"Talos Dome"}});
            describe(L"This peninsula", {{L"region-159", L"Peloponnese"},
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
            describe(L"This mountain region", {{L"region-309", L"Kolyma Mountains"},
                                               {L"region-495", L"Stanovoy Range"},
                                               {L"region-315", L"Massif Central"},
                                               {L"region-488", L"Ozarks"}});
            describe(L"This salt pan", {{L"region-84", L"Etosha pan"},
                                        {L"region-320", L"Salar de Uyuni"},
                                        {L"region-83", L"Makgadikgadi Pans"}});
            describe(L"This arid region", {{L"region-327", L"Akchâr"},
                                           {L"region-336", L"An Nafud"},
                                           {L"region-335", L"Dasht-e Kavir"},
                                           {L"region-467", L"Dasht-e Lut"},
                                           {L"region-334", L"Dasht-e Margo"},
                                           {L"region-631", L"Kyzyl Kum"},
                                           {L"region-622", L"Namib"},
                                           {L"region-700", L"Rub' al Khali"},
                                           {L"region-453", L"Ténéré"},
                                           {L"region-323", L"Negev"}});
            describe(L"This dune field", {{L"region-456", L"Calanshio Sand Sea"},
                                          {L"region-459", L"Erg Chech"},
                                          {L"region-329", L"Erg Iguidi"},
                                          {L"region-458", L"Grand Erg Occidental"},
                                          {L"region-457", L"Grand Erg Oriental"},
                                          {L"region-321", L"Wahiba Sands"},
                                          {L"region-86", L"White Sands"}});
            describe(L"This lowland", {{L"region-355", L"Aoukâr"},
                                       {L"region-644", L"Caspian Depression"},
                                       {L"region-681", L"Turan Depression"},
                                       {L"region-499", L"Kolyma Lowland"},
                                       {L"region-642", L"North Siberian Lowland"},
                                       {L"region-500", L"Vychegda Lowland"},
                                       {L"region-685", L"Central Lowlands"},
                                       {L"region-482", L"Yukon Flats"}});
            describe(L"This upland", {{L"region-603", L"Aldan Highlands"},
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
            describe(L"This plain", {{L"region-684", L"Atlantic coastal plain"},
                                     {L"region-621", L"Chaco Austral"},
                                     {L"region-620", L"Chaco Boreal"},
                                     {L"region-341", L"Darling Downs"},
                                     {L"region-686", L"Gran Chaco"},
                                     {L"region-687", L"Llanos"},
                                     {L"region-688", L"Pampas"},
                                     {L"region-342", L"Tihāmah"}});
            describe(L"This grassland", {{L"region-481", L"Iwembere Steppe"},
                                         {L"region-720", L"Kazakh Steppe"},
                                         {L"region-339", L"Maasai Steppe"},
                                         {L"region-338", L"Serengeti"}});
            describe(L"This belt of foothills", {{L"region-639", L"Piedmont"}, {L"region-640", L"Yungas"}});
            describe(L"This tundra region",
                     {{L"region-703", L"Bolshezemelskaya Tundra"}, {L"region-617", L"Barren Grounds"}});
            return result;
        }();
        if (auto it = contextual.find(id); it != contextual.end() && it->second.first == name)
            return it->second.second;
        switch (k) {
        case Oceans:
            return L"This ocean";
        case Straits:
            return L"This sea passage";
        case Estuaries:
            return L"This estuary";
        case Reefs:
            return L"This area of shallow water";
        case Wetlands:
            return L"This wetland";
        case Deltas:
            return L"This delta";
        case Isthmuses:
            return L"This isthmus";
        case 0:
            return L"This sea";
        case 1:
            return L"This stretch of coastal water";
        case 2:
            return e.source == L"NE-G" ? L"This lake group" : L"This lake";
        case 4:
            return has(L"Islands") || has(L"Archipelago") ? L"This island group" : L"This island";
        case 5:
            return has(L"eninsula") ? L"This peninsula" : has(L"Cape") ? L"This cape" : L"This coastal region";
        case 6:
            return L"This mountain region";
        case 7:
            if (has(L"Plateau"))
                return L"This plateau";
            if (has(L"Plain"))
                return L"This plain";
            break;
        case 8:
            if (has(L"Basin") || has(L"basin"))
                return L"This basin";
            if (has(L"Valley") || has(L"Canyon"))
                return L"This valley";
            break;
        case 9:
            if (has(L"Desert"))
                return L"This desert";
        }
        return L"This region";
    };
    const auto kind = subject();
    Str opening;
    if (kind == L"This ice dome")
        opening = tr(L"The ice sheet forms a broad dome here. Its crest need not follow the bedrock below.");
    else if (kind == L"This salt pan")
        opening = tr(L"This salt pan occupies a shallow depression where water evaporates and leaves "
                     L"salts behind.");
    else if (kind == L"This dune field")
        opening = tr(L"Wind has built extensive dunes here by carrying and depositing sand.");
    else if (k == Deltas)
        opening = tr(L"Sediment deposited at the river mouth builds up the low ground of this delta.");
    else if (k == Isthmuses)
        opening = tr(L"A narrow strip of land links larger land areas on either side of this isthmus.");
    else if (kind == L"This cape")
        opening = tr(L"The coast projects into the sea at this headland.");
    else if (kind == L"This belt of foothills")
        opening = tr(L"These foothills form a transition between mountains and lower ground.");
    else if (e.shapes && (ns > 0 || (ew > 0 && dx < 160))) {
        // This is a span on the source map, not an inferred ancient perimeter, length or area.
        const bool meridional = dx >= 160 || ns > ew;
        const double km = (meridional ? ns : ew) / 1000;
        opening = readingPhrase(meridional ? L"{0} spans about {1} km from north to south on the reference map."
                                           : L"{0} spans about {1} km from west to east on the reference map.",
                                {tr(kind), decimal(km, km < 1    ? 2
                                                       : km < 10 ? 1
                                                                 : 0)});
    } else
        opening = readingPhrase(L"{0} is marked by a reference point. Its extent is uncertain.", {tr(kind)});
    if (e.category == 2)
        opening = join(opening, referenceContact(row));
    return opening;
}
