// Entries and selectable labels share IDs. Pre-existing label positions
// contribute editorial priority, never membership of the candidate set.
vector<int> labelled;
vector<int> eligible;
vector<int> priorities;
vector<unsigned char> hasRoute;
bool evidenceNames = false, previousEvidence = false;
struct MapName {
    int id;
    double score;
    int rank;
    vector<pair<float, float>> anchors;
};
void paintNames() {
    labelsDrawn = 0;
    labelled.clear();
    eligible.clear();
    if (!nameBits && !evidenceNames)
        return;
    auto& items = directory.all;
    auto& t = state.camera;
    if (items.empty())
        return;
    if (priorities.size() != items.size()) {
        priorities.assign(items.size(), 5);
        hasRoute.assign(items.size(), 0);
        for (auto& p : labels)
            if (p.feature >= 0)
                priorities[p.feature] = min(priorities[p.feature], p.rank);
        for (auto i : directory.river)
            if (i >= 0)
                hasRoute[i] = 1;
    }
    float l = panel == Closed ? 12 : panelX + panelW + 13, r = (bookOpen ? bookX() : W) - 64;
    if (r < l + 55)
        return;
    int chosen = bookOpen ? pageState.id : -1;
    int maxRank = t.dist > 11000000 ? 0 : t.dist > 5200000 ? 1 : t.dist > 1900000 ? 2 : t.dist > 650000 ? 3 : 4;
    double mpp = t.dist * 2 * gfx.camera.angle / max(1, gfx.height);
    vector<MapName> names;
    vector<int> slots(items.size(), -1);
    auto enabled = [&](int c) {
        return c < 10 ? bool(nameBits & (1u << c)) : c == 12 ? bool(nameBits & 8) : c <= 11 && evidenceNames;
    };
    auto offer = [&](int i, double x, double y, int rank, bool activeWater = false, bool channel = false) {
        if (i < 0)
            return;
        auto& e = items[i];
        if (!enabled(e.category))
            return;
        if (rank > maxRank && i != chosen)
            return;
        if (t.dist > 11000000 && priorities[i] > 1 && i != chosen && e.category != 0 && e.category != 2)
            return;
        int k = slots[i];
        float u, v;
        if (!gfx.camera.project(x, y, 0., u, v) && t.dist > 140000)
            return;
        int wet = 0;
        auto height = gfx.heightAt(x, y, -1, &wet);
        if ((e.category == 2 || activeWater) && wet != 2)
            return;
        if (e.category == 2 && !activeWater) {
            double z;
            int lake = gfx.lakeAt(x, y, z);
            if (lake >= 0 && gfx.historicalLakes[lake].feature != e.key)
                return;
        }
        if (e.category < 2 && !wet && t.dist < 1500000)
            return;
        if (e.category == 4 && wet)
            return;
        if (e.category > 4 && e.category < 10 && (wet == 1 || wet == 2) && e.category != 9)
            return;
        if (channel && (wet == 1 || wet == 2))
            return;
        if (!gfx.camera.project(x, y, height * state.gain, u, v))
            return;
        u /= scale;
        v /= scale;
        if (u < l || u > r || v < 86 || v > H - 100 || (u < 340 && v < 207))
            return;
        auto cost = [&](float a, float b) { return hypot(a - (l + r) * .5, b - H * .5); };
        double distance = cost(u, v);
        bool anon = e.en.starts_with(L"Unnamed ") || e.en.empty();
        double score = (i == chosen ? -1e6 : 0) + rank * 60. + distance * .18 + (anon ? 195. : 0.) -
                       (activeWater ? 125 : 0) + (e.category >= 10 ? 210 : 0);
        if (k == -1) {
            k = slots[i] = int(names.size());
            names.push_back({i, score, rank, {}});
            eligible.push_back(i);
        }
        auto& obj = names[k];
        obj.score = min(obj.score, score);
        obj.rank = min(obj.rank, rank);
        for (auto& p : obj.anchors)
            if (hypot(p.first - u, p.second - v) < 60) {
                if (cost(p.first, p.second) > distance)
                    p = {u, v};
                return;
            }
        // Retain a dispersed set per object, never a global feature limit.
        if (obj.anchors.size() < 12)
            obj.anchors.emplace_back(u, v);
        else {
            auto at = max_element(obj.anchors.begin(), obj.anchors.end(), [&](auto a, auto b) {
                return cost(a.first, a.second) < cost(b.first, b.second);
            });
            if (cost(at->first, at->second) > distance)
                *at = {u, v};
        }
    };
    auto rankAt = [&](int i) {
        auto& e = items[i];
        double km = e.shapes ? 111.2 * max((e.east - e.west) * cos(e.y * Rad), e.north - e.south) : 0;
        int rank = km > 900 ? 0 : km > 390 ? 1 : km > 105 ? 2 : km > 30 ? 3 : 4;
        if (e.category == 2 && km > 300)
            rank = 1;
        return min(priorities[i], rank);
    };
    for (int i = 0; i < int(items.size()); i++) {
        auto& e = items[i];
        if (!enabled(e.category))
            continue;
        if (i >= directory.physical && e.category == 2 &&
            (e.key.starts_with(L"basin-") || e.key == L"water-fucino"))
            continue;
        if (e.category == 3 && hasRoute[i])
            continue;
        if (e.category == 3 && e.source == L"GAUGE" && !evidenceNames)
            continue;
        if (e.key == L"volcano-kameni" && state.year <= 47)
            continue;
        if (e.category == 10) {
            auto it = byId.find(e.source);
            if (it == byId.end() || !records[it->second].covers(state.year) ||
                (state.direct && !records[it->second].direct))
                continue;
        }
        if (e.category == 11) {
            auto& h = readings[e.sourceRow];
            if (state.year < h.start || state.year > h.end)
                continue;
        }
        if (e.category == 12 && none_of(e.works.begin(), e.works.end(), [&](int n) {
                auto& a = directory.works[n];
                return (a[1].empty() || state.year >= stoi(a[1])) && (a[2].empty() || state.year <= stoi(a[2]));
            }))
            continue;
        int rank = rankAt(i);
        if (i != chosen) {
            if (abs(e.y - t.y) > t.dist / 26000. + .3 || rank > maxRank)
                continue;
            if (e.category == 2 && t.dist > 42500 && e.en.starts_with(L"Unnamed "))
                continue;
            if (e.category == 2 && rank >= 4 && t.dist > 60000 &&
                max(e.north - e.south, e.east - e.west) * 111195 < 16 * mpp)
                continue;
        }
        offer(i, e.x, e.y, rank);
    }
    if ((nameBits & 4) && t.dist < 4100000) {
        for (auto [i, xy] : directory.alternatives) {
            if (slots[i] >= 0 || abs(t.y - xy.second) > t.dist / 26000. + .25)
                continue;
            if (t.dist > 42500 && items[i].en.starts_with(L"Unnamed ") && chosen != i)
                continue;
            offer(i, xy.first, xy.second, rankAt(i));
        }
    }
    // The shared layer is cropped to the current view. Anchors follow
    // the exact curves used by the taper rasterizer, including dated routes.
    if ((nameBits & 8) && gfx.showDrainage && !state.direct && t.dist < 5200000) {
        auto consider = [&](int id, auto& s, bool historical) {
            if (id < 0)
                return;
            int rank = historical ? 2 : min(priorities[id], 2 + s.rank);
            if (rank > maxRank && id != chosen)
                return;
            double dx = remainder(s.x - t.x, 360.), dy = s.y - t.y, du = s.a - s.x, dv = s.b - s.y;
            double c = max(.05, cos(t.y * Rad));
            double q = clamp(-(dx * du * c * c + dy * dv) / max(1.e-18, du * du * c * c + dv * dv), 0., 1.);
            if (hypot((dx + q * du) * c, dy + q * dv) * 111195 > t.dist * 2.5)
                return;
            for (double u : {q, .5}) {
                double x = s.x + u * du, y = s.y + u * dv;
                if (!historical && gfx.superseded(s, x, y))
                    continue;
                offer(id, x, y, rank, false, true);
            }
        };
        for (auto n : gfx.pageReaches) {
            auto& s = gfx.drainage[n];
            if (s.reach && s.reach <= directory.river.size())
                consider(directory.river[s.reach - 1], s, false);
        }
        for (auto k : gfx.currentPhases) {
            auto& ph = gfx.phases[k];
            int change = directory.find(L"change-" + ph.id);
            if (change < 0)
                continue;
            int id = -1;
            for (int a : items[change].related)
                if (items[a].category == 3) {
                    if (id >= 0) {
                        id = -1;
                        break;
                    }
                    id = a;
                }
            // Multiple possible names do not identify one channel.
            for (auto& a : ph.links)
                consider(id >= 0 ? id : change, a, true);
        }
    }
    if ((nameBits & 4) && !state.direct) {
        for (int slot : gfx.lakeSlots) {
            if (slot < 0)
                break;
            auto& lake = gfx.historicalLakes[slot];
            if (lake.exposed || lake.mode == L"harbour")
                continue;
            int id = directory.find(lake.feature.empty() ? lake.id : lake.feature);
            if (id < 0)
                id = directory.find(L"basin-" + lake.id);
            if (id < 0)
                continue;
            int rank = rankAt(id);
            if (!items[id].shapes)
                rank = (lake.box.e - lake.box.w) > 2 ? 2 : 4;
            auto put = [&](double x, double y) {
                if (!lake.box.contains(x, y))
                    return;
                double z;
                if (gfx.lakeAt(x, y, z) == slot && z <= lake.level + .001)
                    offer(id, x, y, rank, true);
            };
            put(items[id].x, items[id].y);
            put(t.x, t.y);
            for (int v = 1; v < 14; v++)
                for (int u = 1; u < 14; u++)
                    put(lerp(lake.box.w, lake.box.e, u / 14.), lerp(lake.box.s, lake.box.n, v / 14.));
        }
    }
    // A fixed atlas point can leave the screen while the actual polygon
    // fills it. Look through the viewport into the static spatial index
    // and recheck every sampled anchor against this year's wet surface.
    if (t.dist < 4100000 && nameBits) {
        for (int y = 1; y < 6; y++)
            for (int x = 1; x < 8; x++) {
                double a, b;
                float sx = lerp(l, r, x / 8.f), sy = H * y / 6.f;
                if (!gfx.camera.unproject(sx * scale, sy * scale, 0, a, b))
                    continue;
                int wet = 0;
                double h = gfx.heightAt(a, b, -1, &wet);
                if (!gfx.camera.unproject(sx * scale, sy * scale, h * state.gain, a, b))
                    continue;
                for (auto i : directory.nearby(a, b, 1)) {
                    auto& e = items[i];
                    if (e.category == 3 || !enabled(e.category) ||
                        (e.en.starts_with(L"Unnamed ") && t.dist > 42500 && i != chosen))
                        continue;
                    if (e.shapes && e.east - e.west < .03 && e.north - e.south < .03)
                        continue;
                    offer(i, a, b, rankAt(i));
                }
            }
    }
    sort(names.begin(), names.end(),
         [](const auto& a, const auto& b) { return a.score == b.score ? a.id < b.id : a.score < b.score; });
    struct Placed {
        float x, y, r;
    };
    vector<Placed> occupied;
    for (auto& obj : names) {
        int i = obj.id;
        auto& e = items[i];
        Str title = entryTitle(i);
        bool anon = e.en.empty() || e.en.starts_with(L"Unnamed ");
        int size = i == chosen ? 17 : anon ? 12 : obj.rank <= 1 ? 16 : obj.rank <= 3 ? 14 : 13;
        if (anon)
            title = tr(e.category == 2   ? L"Unnamed lake"
                       : e.category == 3 ? L"Unnamed river"
                                         : L"Unnamed feature") +
                    L" · " + e.key;
        if (title.size() > 40)
            title = title.substr(0, 38) + L"…";
        float radius = 7;
        for (auto c : title)
            radius += size * (c >= 0x2e80 ? .52f : .304f);
        radius = min(radius, (r - l - 4) * .5f);
        bool placed = false;
        stable_sort(obj.anchors.begin(), obj.anchors.end(), [&](auto a, auto b) {
            auto d = [&](auto p) { return hypot(p.first - (r + l) * .5, p.second - H * .5); };
            return d(a) < d(b);
        });
        for (int offset : {0, -28, 28, -54, 54}) {
            if (t.dist > 5000000 && offset && i != chosen)
                continue;
            if (placed)
                break;
            for (auto [a, b] : obj.anchors) {
                float x = clamp(a, l + radius, r - radius), y = b + offset;
                if (y < 91 || y > H - 106 || (x - radius < 339 && y < 218))
                    continue;
                if (any_of(occupied.begin(), occupied.end(), [&](auto box) {
                        return abs(box.x - x) < radius + box.r + (t.dist > 5000000 ? 30 : 9) &&
                               abs(box.y - y) < (t.dist > 5000000 ? 55 : 28);
                    }))
                    continue;
                occupied.push_back({x, y, radius});
                if (offset || abs(x - a) > 9) {
                    line(a, b, x, y, 0x142331, 3, .82f);
                    line(a, b, x, y, white, 1, .9f);
                    dot(a, b, 2, white);
                }
                unsigned color = e.category < 4 ? 0xc7ecfd : e.category >= 10 ? gold : 0xfff3d8;
                if (offset || anon || i == chosen)
                    box(x - radius, y - 12, radius * 2, 24, 6, base, .81f);
                for (auto [dx, dy] : {pair{0, 1}, pair{0, -1}, pair{1, 0}, pair{-1, 0}})
                    text(title, x - radius + dx, y - 13 + dy, radius * 2, 26, size, 0x102331, 600, true);
                text(title, x - radius, y - 13, radius * 2, 26, size, color, 600, true);
                hit(x - radius, y - 13, 2 * radius, 26, BookEntry + i, entryTitle(i));
                labelled.push_back(i);
                placed = true;
                break;
            }
        }
    }
    labelsDrawn = int(labelled.size());
}
