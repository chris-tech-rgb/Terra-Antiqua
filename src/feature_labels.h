// Entries and selectable labels share IDs. Pre-existing label positions
// contribute editorial priority, never membership of the candidate set.
vector<int> labelled;
vector<int> eligible;
vector<int> priorities;
#include "label_index.h"
// The Evidence map owns its site names and symbols. The natural-name
// selection and its L shortcut never enable or suppress evidence.
bool evidenceNames() const { return state.material == 3; }
bool includeSite(int i) const {
    const auto& record = records[i];
    return (!state.direct || record.direct) && (!filter || record.covers(state.year));
}
struct LabelAnchor {
    float x, y;
    double distance;
};
struct MapName {
    int id;
    double score;
    int rank;
    vector<LabelAnchor> anchors;
};
vector<int> labelSlots;
void paintNames() {
    labelsDrawn = 0;
    labelled.clear();
    for (int i : eligible)
        labelSlots[i] = -1;
    eligible.clear();
    drawMargins();
    placePorts();
    const bool showWorks = humanVisible() && waterworkNames;
    const bool evidence = evidenceNames();
    if (!nameBits && !showWorks && !evidence && !oceanBits && !showingPlateText())
        return;
    auto& items = directory.all;
    auto& t = state.camera;
    if (items.empty())
        return;
    if (priorities.size() != items.size()) {
        indexLabels();
        labelSlots.assign(items.size(), -1);
    }
    float l = panel == Closed ? 12 : panelX + panelW + 13, r = (bookOpen ? bookX() : W) - 108;
    if (r < l + 55)
        return;
    int chosen = bookOpen ? pageState.id : -1;
    int maxRank = t.dist > 11000000 ? 0 : t.dist > 5200000 ? 1 : t.dist > 1900000 ? 2 : t.dist > 650000 ? 3 : 4;
    double mpp = t.dist * 2 * gfx.camera.angle / max(1, gfx.height);
    vector<MapName> names;
    auto& slots = labelSlots;
    auto enabled = [&](int c) {
        return c >= 17   ? oceanEnabled(c) && (c < 28 || plateText)
               : c < 10  ? bool(nameBits & (1u << c))
               : c == 12 ? showWorks
                         : evidence && (c == 10 || (!state.direct && (c == 11 || c == 16)));
    };
    auto distanceToCentre = [&](float u, float v) { return hypot(u - (l + r) * .5, v - H * .5); };
    auto locate = [&](int i, double x, double y, int rank, bool activeWater, bool channel, float& u, float& v) {
        if (i < 0)
            return false;
        auto& e = items[i];
        const bool gauge = e.category == 3 && e.source == L"GAUGE";
        if (e.directoryOnly() || e.referenceName ||
            (gauge ? !evidence || state.direct : !enabled(e.category)))
            return false;
        if (rank > maxRank && i != chosen)
            return false;
        if (t.dist > 11000000 && priorities[i] > 1 && i != chosen && e.category != 0 && e.category != 2)
            return false;
        // At close range relief can move points into view. The first
        // projection was never a rejection test at these distances.
        if (t.dist > 140000 && !gfx.camera.project(x, y, 0., u, v))
            return false;
        int wet = 0;
        auto height = gfx.heightAt(x, y, -1, &wet);
        if ((e.category == 2 || activeWater) && wet != 2)
            return false;
        if (e.category == 2 && !activeWater) {
            double z;
            int lake = gfx.lakeAt(x, y, z);
            if (lake >= 0 && gfx.historicalLakes[lake].feature != e.key)
                return false;
        }
        if (e.category >= 17 && e.category <= 27 && wet != 1 && i != chosen)
            return false;
        if (e.category < 2 && !wet && t.dist < 1500000)
            return false;
        if (e.category == 4 && wet)
            return false;
        if (e.category > 4 && e.category < 10 && (wet == 1 || wet == 2) && e.category != 9)
            return false;
        if (channel && (wet == 1 || wet == 2))
            return false;
        if ((t.dist <= 140000 || height * state.gain != 0.) &&
            !gfx.camera.project(x, y, height * state.gain, u, v))
            return false;
        u /= scale;
        v /= scale;
        if (u < l || u > r || v < 86 || v > H - 122 || (u < 340 && v < 207))
            return false;
        return true;
    };
    auto place = [&](int i, float u, float v, int rank, bool activeWater, double distance) {
        int k = slots[i];
        auto& e = items[i];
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
            if (abs(p.x - u) < 60 && abs(p.y - v) < 60 && hypot(p.x - u, p.y - v) < 60) {
                if (p.distance > distance)
                    p = {u, v, distance};
                return;
            }
        // Retain a dispersed set per object, never a global feature limit.
        if (obj.anchors.size() < 12)
            obj.anchors.push_back({u, v, distance});
        else {
            auto at = max_element(obj.anchors.begin(), obj.anchors.end(),
                                  [](auto a, auto b) { return a.distance < b.distance; });
            if (at->distance > distance)
                *at = {u, v, distance};
        }
    };
    auto offer = [&](int i, double x, double y, int rank, bool activeWater = false) {
        float u = 0, v = 0;
        if (locate(i, x, y, rank, activeWater, false, u, v))
            place(i, u, v, rank, activeWater, distanceToCentre(u, v));
    };
    if (oceanBits || showingPlateText()) {
        double padding = t.dist / 26000. + 1.;
        double span = abs(t.y) + padding >= 85. ? 180. : min(180., padding / cos((abs(t.y) + padding) * Rad));
        for (auto& obj : directory.offshore) {
            int i = obj.id;
            auto& e = items[i];
            if (!enabled(e.category))
                continue;
            int rank = labelRanks[i];
            if (rank > maxRank && i != chosen)
                continue;
            if (abs(e.y - t.y) < padding && abs(remainder(e.x - t.x, 360.)) <= span)
                offer(i, e.x, e.y, rank);
            if (t.dist > 2000000 && slots[i] >= 0)
                continue;
            for (auto& path : obj.paths) {
                if (e.category >= 28 || path.kind == L"area" || path.south > t.y + padding ||
                    path.north < t.y - padding || !path.nearLongitude(t.x, span))
                    continue;
                size_t j = 0;
                for (auto [x, y] : path.nodes) {
                    if (j && t.dist < 350000) {
                        auto [a, b] = path.nodes[j - 1];
                        double dx = remainder(x - a, 360.);
                        double d = dx * dx + (y - b) * (y - b);
                        double k = clamp((remainder(t.x - a, 360.) * dx + (t.y - b) * (y - b)) / max(1.e-14, d),
                                         0., 1.);
                        offer(i, remainder(a + k * dx, 360.), lerp(b, y, k), rank);
                    }
                    offer(i, x, y, rank);
                    j++;
                }
            }
            if (slots[i] < 0 && t.dist < 2200000 && !obj.paths.empty() &&
                Gazetteer::containsWaterFeature(obj, t.x, t.y, 0.))
                offer(i, t.x, t.y, rank);
        }
    }
    // Both lists follow directory order, including the selected unnamed
    // lake exception. Only static membership and ranks are cached.
    bool selectedLake = chosen >= 0 && chosen < int(items.size()) && unnamedLake[chosen];
    bool allLakes = (nameBits & 4) && (t.dist <= 42500 || selectedLake);
    double latitudeBand = t.dist / 26000.;
    for (auto [latitude, i, category] : (allLakes ? fixedRows : namedRows)) {
        const bool gauge = category == 3 && items[i].source == L"GAUGE";
        if (gauge ? !evidence || state.direct : !enabled(category))
            continue;
        int rank = labelRanks[i];
        if (i != chosen &&
            (abs(latitude - t.y) > latitudeBand + .3 || rank > maxRank || (t.dist > 42500 && unnamedLake[i])))
            continue;
        auto& e = items[i];
        if (e.key == L"volcano-kameni" && state.year <= 47)
            continue;
        if (e.category == 10) {
            auto it = byId.find(e.source);
            if (it == byId.end() || !includeSite(it->second))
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
        if (i != chosen && e.category == 2 && rank >= 4 && t.dist > 60000 &&
            max(e.north - e.south, e.east - e.west) * 111195 < 16 * mpp)
            continue;
        offer(i, e.x, e.y, rank);
    }
    if ((nameBits & 4) && t.dist < 4100000) {
        for (int n : (allLakes ? allAlternates : namedAlternates)) {
            auto [i, xy] = directory.alternatives[n];
            if (slots[i] >= 0 || abs(t.y - xy.second) > latitudeBand + .25)
                continue;
            if (t.dist > 42500 && unnamedLake[i] && chosen != i)
                continue;
            offer(i, xy.first, xy.second, labelRanks[i]);
        }
    }
    // The shared layer is cropped to the current view. Anchors follow
    // the exact curves used by the taper rasterizer, including dated routes.
    if ((nameBits & 8) && gfx.drainageVisible() && !state.direct && t.dist < 5200000) {
        double c = max(.05, cos(t.y * Rad));
        double outer = t.dist * 2.5 / 111195 + .00001;
        auto consider = [&](int id, const auto& s, bool historical, auto emit) {
            if (id < 0)
                return;
            int rank = historical ? 2 : min(priorities[id], 2 + s.rank);
            if (rank > maxRank && id != chosen)
                return;
            double dx = s.x - t.x, dy = s.y - t.y, du = s.a - s.x, dv = s.b - s.y;
            // Cheap conservative bounds before the exact closest point.
            if (abs(dy) > outer + abs(dv))
                return;
            if (abs(dx) > 180.)
                dx = remainder(dx, 360.);
            if ((abs(dx) - abs(du)) * c > outer)
                return;
            double q = clamp(-(dx * du * c * c + dy * dv) / max(1.e-18, du * du * c * c + dv * dv), 0., 1.);
            if (hypot((dx + q * du) * c, dy + q * dv) * 111195 > t.dist * 2.5)
                return;
            for (double u : {q, .5}) {
                double x = s.x + u * du, y = s.y + u * dv;
                if (!historical && gfx.superseded(s, x, y))
                    continue;
                float px = 0, py = 0;
                if (locate(id, x, y, rank, false, true, px, py))
                    emit(LabelPoint{id, rank, px, py, distanceToCentre(px, py)});
            }
        };
        auto record = [&](LabelPoint p) { place(p.id, p.u, p.v, p.rank, false, p.distance); };
        // Use bounded scratch space even on the largest regional page.
        // Do not reuse a result across camera, page or date changes.
        const auto& reaches = gfx.pageReaches;
        const auto& segments = gfx.drainage;
        const auto& ids = directory.river;
        constexpr size_t wave = 1024 * labelBatchSize;
        for (size_t base = 0; base < reaches.size(); base += wave) {
            size_t end = min(reaches.size(), base + wave);
            unsigned count = unsigned((end - base + labelBatchSize - 1) / labelBatchSize);
            if (labelBatches.size() < count)
                vector<LabelBatch>(min(1024u, count + count / 2)).swap(labelBatches);
            auto prepare = [&](unsigned batch) {
                auto& out = labelBatches[batch];
                out.count = 0;
                size_t start = base + batch * labelBatchSize;
                size_t stop = min(end, start + labelBatchSize);
                for (size_t group = start; group < stop; group += 32) {
                    size_t next = min(stop, group + 32);
                    if (t.dist > 140000) {
                        double west = 180, south = 90, east = -180, north = -90;
                        for (size_t j = group; j < next; ++j) {
                            auto& s = segments[reaches[j]];
                            west = min(west, min(s.x, s.a));
                            south = min(south, min(s.y, s.b));
                            east = max(east, max(s.x, s.a));
                            north = max(north, max(s.y, s.b));
                        }
                        if (!labelBlockVisible(west, south, east, north))
                            continue;
                    }
                    for (size_t j = group; j < next; ++j) {
                        auto& s = segments[reaches[j]];
                        if (s.reach && s.reach <= ids.size())
                            consider(ids[s.reach - 1], s, false,
                                     [&](LabelPoint p) { out.points[out.count++] = p; });
                    }
                }
            };
            prepareLabels(count, prepare);
            for (unsigned k = 0; k < count; ++k) {
                auto& batch = labelBatches[k];
                for (unsigned j = 0; j < batch.count; ++j)
                    record(batch.points[j]);
            }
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
                consider(id >= 0 ? id : change, a, true, record);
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
            int rank = labelRanks[id];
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
                viewportLabels(
                    a, b,
                    [&](int i) {
                        auto& e = items[i];
                        if (e.category == 3 || !enabled(e.category) ||
                            (e.en.starts_with(L"Unnamed ") && t.dist > 42500 && i != chosen))
                            return false;
                        return !(e.shapes && e.east - e.west < .03 && e.north - e.south < .03);
                    },
                    [&](int i) { offer(i, a, b, labelRanks[i]); });
            }
    }
    struct Placed {
        float x, y, r;
    };
    vector<Placed> occupied;
    for(const auto& port:portMarks){
        occupied.push_back({port.x,port.y,8});
        if(port.width>0)
            occupied.push_back({port.start+port.width/2,port.y,port.width/2});
    }
    // Two short columns beside the soil transects. Split and sort in
    // screen space so the labels adapt to rotation without moving samples.
    bool soilLabels = false;
    if (evidence && t.dist <= 15000) {
        struct SoilPin { int row; float x, y; const wchar_t* label; };
        vector<SoilPin> pins;
        for (const auto& s : sarnoSoils) {
            int row = directory.find(Str(L"site-") + s.id);
            if (row < 0 || slots[row] < 0) continue;
            const auto& a = names[slots[row]].anchors.front();
            pins.push_back({row, a.x, a.y, s.label});
        }
        if (pins.size() == std::size(sarnoSoils)) {
            sort(pins.begin(), pins.end(), [](auto& a, auto& b) { return a.x < b.x; });
            float west = pins.front().x - 31, east = pins.back().x + 31;
            const float width = chinese ? 78.f : 104.f;
            auto byHeight = [](auto& a, auto& b) { return a.y < b.y; };
            auto mid = pins.begin() + 2;
            sort(pins.begin(), mid, byHeight);
            sort(mid, pins.end(), byHeight);
            float baseY = pins[2].y - 18;
            float gap = max(36.f, (pins[4].y - pins[2].y) * .5f + 18);
            float bottom = max(pins[1].y + 15, baseY + 2 * gap);
            float top = min(pins[0].y - 15, baseY);
            if (west - width > l && east + width < r && top > 105 && bottom < H - 132 &&
                (west - width > 339 || top > 260)) {
                soilLabels = true;
                for (int j = 0; j < int(pins.size()); ++j) {
                    auto& p = pins[j];
                    float x = j < 2 ? west - width : east;
                    float y = j < 2 ? p.y + (j == 0 ? -15.f : 15.f) : baseY + (j - 2) * gap;
                    float edge = j < 2 ? west : east;
                    bool active = chosen == p.row || hot == BookEntry + p.row;
                    unsigned ink = active ? gold : white;
                    line(p.x, p.y, edge, y, 0x112332, 3, .9f);
                    line(p.x, p.y, edge, y, ink, 1.2f);
                    box(x, y - 12, width, 24, 6, active ? 0x264555 : base, .96f);
                    Str caption = tr(Str(p.label) + L" core");
                    paintCaption(caption, x, y - 13, width, 26, 13, ink);
                    hit(x, y - 12, width, 24, BookEntry + p.row, entryTitle(p.row));
                    occupied.push_back({x + width * .5f, y, width * .5f});
                    occupied.push_back({p.x, p.y, 9});
                    labelled.push_back(p.row);
                }
            }
        }
    }
    sort(names.begin(), names.end(),
         [](const auto& a, const auto& b) { return a.score == b.score ? a.id < b.id : a.score < b.score; });
    for (auto& obj : names) {
        int i = obj.id;
        auto& e = items[i];
        if (soilLabels && e.key.starts_with(L"site-sarno-")) continue;
        Str fullTitle = entryTitle(i);
        Str title = fullTitle;
        bool anon = e.en.empty() || e.en.starts_with(L"Unnamed ");
        int size = i == chosen ? 17 : anon ? 12 : obj.rank <= 1 ? 16 : obj.rank <= 3 ? 14 : 13;
        if (anon) {
            title = tr(e.category == 2   ? L"Unnamed lake"
                       : e.category == 3 ? L"Unnamed river"
                                         : L"Unnamed feature");
            fullTitle = title + L"   ·   " + coordinate(e.x, e.y);
        }
        if (title.size() > 40)
            title = title.substr(0, 38) + L"…";
        float radius = 7;
        for (auto c : title)
            radius += size * (c >= 0x2e80 ? .52f : .304f);
        radius = min(radius, (r - l - 4) * .5f);
        bool placed = false;
        stable_sort(obj.anchors.begin(), obj.anchors.end(),
                    [](auto a, auto b) { return a.distance < b.distance; });
        for (int offset : {0, -28, 28, -54, 54}) {
            if (!offset && e.category == 10)
                continue; // Keep the sample symbol and its hit area clear.
            if (t.dist > 5000000 && offset && i != chosen)
                continue;
            if (placed)
                break;
            for (auto& anchor : obj.anchors) {
                float a = anchor.x, b = anchor.y;
                float x = clamp(a, l + radius, r - radius), y = b + offset;
                if (y < 91 || y > H - 128 || (x - radius < 339 && y < 218))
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
                unsigned color = e.category >= 17 && e.category <= 27 ? 0xADECFB
                                 : e.category < 4                     ? 0xc7ecfd
                                 : e.category >= 10                   ? gold
                                                                      : 0xfff3d8;
                if (offset || anon || i == chosen)
                    box(x - radius, y - 12, radius * 2, 24, 6, base, .81f);
                for (auto [dx, dy] : {pair{0, 1}, pair{0, -1}, pair{1, 0}, pair{-1, 0}})
                    paintCaption(title, x - radius + dx, y - 13 + dy, radius * 2, 26, size, 0x102331);
                paintCaption(title, x - radius, y - 13, radius * 2, 26, size, color);
                hit(x - radius, y - 13, 2 * radius, 26, BookEntry + i, std::move(fullTitle));
                labelled.push_back(i);
                placed = true;
                break;
            }
        }
    }
    labelsDrawn = int(labelled.size());
}
