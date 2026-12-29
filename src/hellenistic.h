// An account dates a journey or a phase of use. It cannot establish
// construction dates. Keep the series outside the Itiner-e inventory.
void loadHellenistic() {
    bool eastern = false;
    int parent = -1;
    auto page = [&](const Str& key, const Str& title, const Str& prose, const Str& citation, const Str& url) {
        Entry e;
        e.key = (eastern ? L"road-east" : L"road-hellenistic") + key;
        e.category = Road;
        e.en = title;
        e.zh = translatedKey(title);
        if (!eastern && key.empty()) e.aliases = L"Hellenistic roads|" + translatedKey(L"Hellenistic roads");
        int i = add(move(e));
        // A collection heading is a search term, not an alternative name
        // for each road in it.
        if (eastern)
            all[i].words += fold(L"Eastern roads") + L"|" + fold(translatedKey(L"Eastern roads")) + L"|";
        else all[i].words += fold(L"Hellenistic roads") + L"|" + fold(L"Hellenistic routes") + L"|" +
                        fold(translatedKey(L"Hellenistic routes")) + L"|" +
                        fold(translatedKey(L"Hellenistic roads")) + L"|";
        addReading(all[i].key, prose, citation, url);
        return i;
    };
    auto grow = [](Box& b, double x, double y) {
        b.w = min(b.w, x); b.e = max(b.e, x);
        b.n = max(b.n, y); b.s = min(b.s, y);
    };
    auto group = [&](const Str& key, const Str& title, int a, int b, const Str& kind,
                     const Str& prose, const Str& citation, const Str& url,
                     const vector<vector<NetworkRow::XY>>& legs) {
        ensure(((a && b) || (eastern && !a && !b)) && a <= b && !legs.empty() &&
               (eastern ? (a >= -1000 && b <= 500) : (a >= -323 && b <= -30)), "Route evidence interval");
        int index = page(L"-" + key, title, prose, citation, url);
        const int section = eastern ? parent : hellenicIndex;
        connect(index, section);
        auto& study = hellenicGroups[index];
        study.eastern = eastern; study.parent = section;
        study.first = a; study.last = b; study.kind = kind;
        for (auto& path : legs) {
            ensure(path.size() >= 2, "Empty Hellenistic guide");
            NetworkRow r{};
            r.id = (eastern ? easternBase : hellenicBase) + int(hellenicNetwork.size());
            ensure(r.id < (eastern ? 32000 : easternBase), "Route pick range");
            r.article = index; r.first = a; r.last = b;
            r.grade = 1; r.mainRoad = true; r.name = title; r.credit = citation;
            for (auto [x,y] : path) {
                ensure(isfinite(x) && isfinite(y) && abs(x) <= 180 && abs(y) <= 90, "Guide coordinate");
                if (!r.points.empty()) {
                    const auto [u,v] = r.points.back();
                    if (x == u && y == v) continue;
                    int pieces = max(1, int(ceil(hypot(x - u,y - v) * 112)));
                    for (int k = 1; k < pieces; ++k)
                        r.points.emplace_back(lerp(u,x,double(k)/pieces),lerp(v,y,double(k)/pieces));
                }
                r.points.emplace_back(x,y);
                grow(r.bounds,x,y); grow(study.bounds,x,y); grow(hellenicGroups.at(section).bounds,x,y);
                if (eastern) grow(hellenicGroups.at(easternIndex).bounds,x,y);
            }
            ensure(r.points.size() >= 2, "Collapsed Hellenistic guide");
            r.reduce();
            ++study.count;
            ++hellenicGroups.at(section).count;
            if (eastern) ++hellenicGroups.at(easternIndex).count;
            hellenicNetwork.emplace(r.id,move(r));
        }
    };
    #include "hellenistic_routes.inc"
    eastern = true;
    auto easternSection = [&](const Str& key, const Str& title, const Str& prose, const Str& citation, const Str& url) {
        parent = page(key, title, prose, citation, url);
        auto& h = hellenicGroups[parent];
        h.eastern = true;
        h.parent = easternIndex;
        if (key.empty()) easternIndex = parent;
        else connect(parent, easternIndex);
    };
    #include "eastern_routes.inc"
}
