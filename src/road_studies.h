// Included in Gazetteer. A study groups immutable Itiner-e segments for
// browsing. Even identical labels can cover several disconnected lines.
struct RoadStudy {
    vector<int> ids;
    Box bounds{180, 90, -180, -90};
    int earlier = 0, later = 0, open = 0, undated = 0, hypothetical = 0;
    bool byTitle = false;
    double mappedKm = 0;
    int components = 0;
    vector<int> limits;
    vector<Str> stationNotes;
    bool linksStation(const Str& key) const {
        for (const auto& note : stationNotes)
            if (note.find(L"[[" + key + L":") != Str::npos)
                return true;
        return false;
    }
    int dated() const { return int(ids.size()) - open - undated; }
    bool showHypotheses() const { return hypothetical == int(ids.size()); }
};
map<int, RoadStudy> roadStudies;
bool inNamedRoad(int article, int id) const {
    auto study = roadStudies.find(article);
    if (study == roadStudies.end() || !study->second.byTitle)
        return false;
    auto& rows = study->second.ids;
    return binary_search(rows.begin(), rows.end(), id);
}
int roadPage(int id) const {
    if (auto it = hellenicNetwork.find(id); it != hellenicNetwork.end())
        return it->second.article;
    auto pos = network.find(id);
    return pos == network.end() || pos->second.article < 0 ? networkIndex : pos->second.article;
}
static bool roadHeading(const Str& name) {
    if (name.empty() || name.back() == L'-' || name.find_first_of(L"0123456789?…") != Str::npos ||
        name.find(L"...") != Str::npos)
        return false;
    const Str label = lower(name);
    if (label.find(L"road network") != Str::npos || label == L"road connecting segment" ||
        label == L"hypothetical road")
        return false;
    for (Str phrase : {L"connecting road", L"connection road", L"road system"}) {
        for (auto p = label.find(phrase); p != Str::npos; p = label.find(phrase, p + 1)) {
            const size_t end = p + phrase.size();
            if ((!p || !iswalnum(label[p - 1])) && (end == label.size() || !iswalnum(label[end])))
                return false;
        }
    }
    return true;
}
static Str roadCredit(Str s) {
    for (Str tag : {L", LimesLimitsID", L", LimisLimitsID"}) {
        auto p = s.find(tag);
        if (p != Str::npos)
            s.erase(p, s.find_first_not_of(L" ,0123456789", p + tag.size()) - p);
    }
    if (auto p = s.find(L", Grant Agreement"); p != Str::npos)
        s.erase(p, s.find(L" |", p) - p);
    if (auto p = s.find(L" (c. 50 BC"); p != Str::npos)
        s = s.substr(1, p - 1) + L" …";
    return s;
}
void loadRoadStudies() {
    if (network.empty() || networkIndex < 0)
        return;
    map<Str, vector<int>> byName;
    for (const auto& [id, r] : network)
        if (roadHeading(r.name))
            byName[r.name].push_back(id);
    // A named road can overlap one or both early case studies. Reuse
    // those same features in the summary without painting a second copy.
    map<int, NetworkRow> original;
    for (const auto& part : roadParts) {
        auto& r = original[part.fid];
        r.article = part.article;
        r.first = part.start;
        r.last = part.end;
        r.grade = part.style;
        r.points = part.path;
    }
    auto buildStudy = [&](Str key, Str title, Str names, int early, int late, Str prose,
                          Str citation = {}, Str url = {}, Str lookup = {}, vector<int> assigned = {}) {
        const bool featured = early != 0;
        RoadStudy s;
        s.byTitle = !assigned.empty();
        s.ids = move(assigned);
        s.earlier = early;
        s.later = late;
        wistringstream in(names);
        Str label;
        while (getline(in, label, L'|')) {
            auto group = byName.find(label);
            if (group == byName.end())
                continue;
            s.ids.insert(s.ids.end(), group->second.begin(), group->second.end());
        }
        if (s.ids.empty())
            return;
        sort(s.ids.begin(), s.ids.end());
        // Count exact shared endpoints. A crossing in a projected map
        // or a near miss is not a recorded connection.
        map<NetworkRow::XY, int> ends;
        vector<int> parent;
        auto rootOf = [&](int a) {
            while (parent[a] != a)
                a = parent[a];
            return a;
        };
        set<int> limits;
        for (int id : s.ids) {
            if (!network.contains(id) && !original.contains(id))
                return; // Legacy editions can omit the optional examples.
            const auto& r = network.contains(id) ? network.at(id) : original.at(id);
            for (auto [x, y] : r.points) {
                s.bounds.w = min(s.bounds.w, x);
                s.bounds.e = max(s.bounds.e, x);
                s.bounds.n = max(s.bounds.n, y);
                s.bounds.s = min(s.bounds.s, y);
            }
            s.open += r.open();
            s.undated += r.undated();
            s.hypothetical += r.grade == 2;
            if (r.open())
                limits.insert(r.first ? r.first : r.last);
            int current = int(parent.size());
            parent.push_back(current);
            ++s.components;
            for (auto xy : {r.points.front(), r.points.back()}) {
                auto [it, fresh] = ends.emplace(xy, current);
                int a = rootOf(current), b = rootOf(it->second);
                if (!fresh && a != b) {
                    parent[a] = b;
                    --s.components;
                }
            }
            auto prev = r.points.front();
            for (auto xy : r.points) {
                double dy = xy.second - prev.second, dx = xy.first - prev.first;
                s.mappedKm += Earth * Rad * .001 * hypot(dy, dx * cos((xy.second + prev.second) * .5 * Rad));
                prev = xy;
            }
        }
        s.limits.assign(limits.begin(), limits.end());
        Entry e;
        e.key = L"road-" + key;
        e.en = title;
        e.category = Road;
        if (featured) {
            e.zh = translatedKey(title);
            e.aliases = names + L"|" + lookup;
        }
        const int index = add(move(e));
        for (int id : s.ids) {
            if (s.byTitle) {
                connect(index, network.contains(id) ? network.at(id).article : original.at(id).article);
            } else {
                ensure(network.at(id).article == -1, "Repeated segment in route index");
                network.at(id).article = index;
            }
        }
        if (featured) {
            connect(index, networkIndex);
            all[index].words += fold(translatedKey(L"Route search / " + title)) + L"|";
        }
        roadStudies.emplace(index, move(s));
        addReading(all[index].key, prose, L"Itiner-e · de Soto et al. · CC BY 4.0",
                   L"https://doi.org/10.5281/zenodo.17122148");
        if (!url.empty())
            addReading(all[index].key, L"", citation, url);
    };
#include "road_comparisons.h"
    for (const auto& [label, ids] : byName) {
        if (network.at(ids.front()).article >= 0)
            continue;
        bool partial = false;
        for (int id : ids)
            partial |= network.at(id).open();
        buildStudy((partial ? L"limit-" : L"reference-") + to_wstring(ids.front()), label, label, 0, 0,
                   partial ? L"This source heading includes segments with only one date limit. The other limit is unknown."
                           : L"Itiner-e gives no date limits for the lines under this heading. They appear only as cross-period references.");
    }
    auto heading = [&](Str label, vector<int> ids) {
        if (label == L"Hodos Myshormitike") {
            // The complete label corresponds to the existing 14-segment example.
            all[desertRoad].words += fold(label) + L"|";
            return;
        }
        Str key = L"named-";
        for (wchar_t c : lower(label))
            if ((c >= L'a' && c <= L'z') || c == L' ')
                key += c == L' ' ? L'-' : c;
        buildStudy(key, label, {}, 0, 0,
                   L"Itiner-e groups these sections under a road name. Some may also belong to other routes. The name alone cannot establish continuous use or a single course.",
                   {}, {}, {}, move(ids));
    };
#include "road_headings.inc"
#include "desert_stations.inc"
}
