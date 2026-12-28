// The live comparison uses exactly the three groups in tools/audit_nile_routes.py.
// Recheck the installed files once. A partial edition keeps its ordinary road
// article without presenting the published graph result as a local observation.
struct DesertCheck {
    bool checked = false, valid = false;
    array<unsigned char, 1500> paths{};
};
mutable DesertCheck desertCheck;

static DesertCheck auditDesert(const Gazetteer& data) {
    DesertCheck result;
    result.checked = true;
    const auto main = data.roadStudies.find(data.find(L"road-coptos-berenike"));
    const auto south = data.roadStudies.find(data.find(L"road-edfu-berenike"));
    if (main == data.roadStudies.end() || main->second.ids.size() != 39 ||
        south == data.roadStudies.end() || south->second.ids.size() != 29 || data.desertRoad < 0)
        return result;

    // The 14 Myos Hormos lines come from the higher precision example file.
    // Use the seven-decimal endpoint representation of the other 68 records.
    using Point = pair<int, int>;
    auto point = [](const auto& xy) {
        return Point{int(lround(xy.first * 1.e7)), int(lround(xy.second * 1.e7))};
    };
    struct Edge {
        Point a, b;
        int first, last, grade;
    };
    map<int, Edge> edges;
    set<int> cuts{0, 1500};
    auto add = [&](int id, int first, int last, int grade, const auto& line) {
        if (!first || !last || first < -1000 || first > last || last > 500 || line.size() < 2 || edges.size() >= 82)
            return false;
        cuts.insert(yearIndex(first));
        cuts.insert(yearIndex(last) + 1);
        return edges.emplace(id, Edge{point(line.front()), point(line.back()), first, last, grade}).second;
    };
    for (const auto& part : data.roadParts)
        if (part.article == data.desertRoad && !add(part.fid, part.start, part.end, part.style, part.path))
            return result;
    for (const auto* group : {&main->second, &south->second})
        for (int id : group->ids) {
            auto it = data.network.find(id);
            if (it == data.network.end())
                return result;
            const auto& r = it->second;
            if (!add(id, r.first, r.last, r.grade, r.points))
                return result;
        }
    if (edges.size() != 82 || !edges.contains(1815) || !edges.contains(1915) ||
        !edges.contains(1814) || edges.at(1814).first != 100 || !edges.contains(1842) || edges.at(1842).last != 100)
        return result;
    const auto start = edges.at(1815).a, end = edges.at(1915).b;
    if (start != Point{328157870, 259964020} || end != Point{354726619, 239142283})
        return result;
    constexpr int expected[] = {17, 22, 21};
    for (int y = 99; y <= 101; ++y)
        if (count_if(main->second.ids.begin(), main->second.ids.end(), [&](int id) {
                return data.network.at(id).overlaps(y);
            }) != expected[y - 99])
            return result;

    // Undirected simple paths. Reuse each graph up to the next inclusive
    // date change. Limit work even if a user-supplied table has many cycles.
    int budget = 50000;
    for (auto it = cuts.begin(); *it < 1500; ++it) {
        const int year = fromIndex(*it);
        map<Point, vector<pair<Point, int>>> outgoing;
        for (const auto& [id, r] : edges)
            if (r.first <= year && year <= r.last) {
                outgoing[r.a].emplace_back(r.b, id);
                outgoing[r.b].emplace_back(r.a, id);
            }
        set<Point> visited;
        int count = 0;
        auto walk = [&](auto&& self, Point here, bool conjectured, bool west, bool east) -> bool {
            if (--budget < 0)
                return false;
            if (here == end)
                return conjectured && west && east && ++count <= 4;
            visited.insert(here);
            for (auto [nextPoint, id] : outgoing[here])
                if (!visited.contains(nextPoint) &&
                    !self(self, nextPoint, conjectured && edges.at(id).grade == 1, west || id == 1814, east || id == 1842))
                    return false;
            visited.erase(here);
            return true;
        };
        if (!walk(walk, start, true, false, false))
            return result;
        for (int index = *it; index < *std::next(it); ++index) {
            if (count != (fromIndex(index) == 100 ? 4 : 0))
                return result;
            result.paths[index] = static_cast<unsigned char>(count);
        }
    }
    result.valid = true;
    return result;
}
bool hasDesertComparison(int row) const {
    if (directory.all[row].key != L"road-coptos-berenike")
        return false;
    if (!desertCheck.checked)
        desertCheck = auditDesert(directory);
    return desertCheck.valid;
}
