// Directed spans are an optional, versioned subset of the atlas geometry.
// Each contact names the two actual endpoint vertices. Never draw an extra
// link between them, including across the interior of a lake.
struct Span {
    int id, row;
    unsigned first, last;
    int from, to;
    vector<pair<int, int>> edges[2];
};
struct Contact {
    int up, down, first, last;
    double x, y;
    Str kind, basis;
    bool active() const { return first <= state.year && state.year <= last; }
};
vector<Span> spans;
vector<Contact> contacts;
map<int, vector<int>> traceById;
map<int, int> traceBodies;
vector<vector<int>> traceRows;
vector<pair<int, int>> traceHistory;
int traceId = -1, traceSeed = -1, traceFocus = -1;
vector<int> traceCandidates;
bool traceMiss = false;
double traceX = 0, traceY = 0;
static constexpr unsigned blueIn = 0x49e3ff, amberOut = 0xffb669, phased = 0xe4a6ff;
bool traceable(int id) {
    if (id < 0 || id >= int(directory.all.size()))
        return false;
    auto& e = directory.all[id];
    if (e.category == 2 || e.category == 3 || traceBodies.contains(id))
        return true;
    for (auto& l : gfx.historicalLakes)
        if (l.mode != L"harbour" && (e.key == l.feature || e.key == L"change-" + l.id))
            return true;
    for (auto& p : gfx.phases)
        if (e.key == L"change-" + p.id)
            return true;
    return false;
}
void loadTrace() {
    auto a = researchRoot / L"drainage-lines.tsv", b = researchRoot / L"drainage-links.tsv";
    if (!fs::exists(a) || !fs::exists(b) || gfx.networkPaths.size() != directory.river.size())
        return;
    using End = pair<int, int>;
    using Joint = tuple<int, int, int>;
    map<End, int> starts, ends;
    map<Joint, vector<int>> startAt, endAt;
    auto connect = [&](int s, int d, int k) {
        if (s == d)
            return;
        spans[s].edges[1].emplace_back(d, k);
        spans[d].edges[0].emplace_back(s, k);
    };
    traceRows.resize(gfx.networkPaths.size());
    rows(a.wstring(), 3, [&](auto& v) {
        int r = stoi(v[0]), u = stoi(v[1]), w = stoi(v[2]);
        auto& list = gfx.networkPaths.at(r).offsets;
        int id = directory.river.at(r);
        unsigned i = list.at(min(u, w)), j = list.at(max(u, w));
        if (id < 0 || i >= j || j > gfx.drainage.size())
            return;
        int n = int(spans.size());
        spans.push_back({id, r, i, j, u, w});
        traceById[id].push_back(n);
        traceRows[r].push_back(n);
        starts[{r, u}] = n;
        ends[{r, w}] = n;
        auto joint = [&](int h) {
            auto k = list[h];
            bool terminal = h + 1 == int(list.size());
            auto& s = gfx.drainage[k - terminal];
            return Joint{id, int(round((terminal ? s.a : s.x) * 1000000)),
                         int(round((terminal ? s.b : s.y) * 1000000))};
        };
        startAt[joint(u)].push_back(n);
        endAt[joint(w)].push_back(n);
    });
    for (auto& [k, from] : endAt)
        if (startAt.contains(k))
            for (int s : from)
                for (int d : startAt[k])
                    connect(s, d, -1);
    rows(b.wstring(), 12, [&](auto& v) {
        int key[2], edge[2];
        for (int side = 0; side < 2; side++) {
            int id = v[side] == L"ocean" ? -2 : directory.find(v[side]);
            if (id == -1)
                return;
            key[side] = id;
            int r = stoi(v[8 + side * 2]), h = stoi(v[9 + side * 2]);
            if (r >= 0) {
                auto& slots = side ? starts : ends;
                auto it = slots.find({r, h});
                if (it == slots.end() || spans[it->second].id != id)
                    return;
                edge[side] = it->second;
            } else {
                if (!traceBodies.contains(id)) {
                    traceBodies[id] = int(spans.size());
                    traceById[id].push_back(int(spans.size()));
                    spans.push_back({id, -1, 0, 0, 0, 0});
                }
                edge[side] = traceBodies[id];
            }
        }
        int k = int(contacts.size());
        contacts.push_back({key[0], key[1], v[5].empty() ? -1000 : stoi(v[5]), v[6].empty() ? 500 : stoi(v[6]),
                            stod(v[3]), stod(v[4]), v[2], v[7]});
        connect(edge[0], edge[1], k);
    });
}
int clickedSpan(int id, double x, double y) {
    // Distance disambiguates already selected geometry, never joins two reaches.
    double best = clamp(state.camera.dist * 2 * gfx.camera.angle / max(1, gfx.height) * 9., 70., 65000.);
    int hit = -1;
    if (traceBodies.contains(id))
        return traceBodies[id];
    if (!traceById.contains(id))
        return -1;
    for (int n : traceById[id])
        for (unsigned i = spans[n].first; i < spans[n].last; i++) {
            auto& s = gfx.drainage[i];
            double c = cos(y * Rad), a = remainder(s.x - x, 360.) * c, b = s.y - y, dx = (s.a - s.x) * c,
                   dy = s.b - s.y;
            double u = clamp(-(a * dx + b * dy) / max(1e-14, dx * dx + dy * dy), 0., 1.);
            double dist = hypot(a + dx * u, b + dy * u) * 111195.;
            if (dist < best && !gfx.superseded(s, lerp(s.x, s.a, u), lerp(s.y, s.b, u))) {
                best = dist;
                hit = n;
            }
        }
    return hit;
}
int lastTrace = -99, traceYear = 0;
void focusNetwork(int id, bool keep, int selected = -3) {
    if (!traceable(id))
        return;
    if (keep && traceId >= 0) {
        if (traceHistory.size() >= 80)
            traceHistory.erase(traceHistory.begin());
        traceHistory.push_back({traceId, traceSeed});
    } else if (selected == -3)
        traceHistory.clear();
    traceId = id;
    traceSeed = selected;
    traceMiss = false;
    traceCandidates.clear();
    if (selected == -3) {
        traceSeed = -1;
        if (traceById.contains(id))
            for (int n : traceById[id])
                if (traceSeed < 0 ||
                    spans[n].last - spans[n].first > spans[traceSeed].last - spans[traceSeed].first)
                    traceSeed = n;
    }
    lastTrace = -99;
    traceFocus = -1;
    open(Trace);
}
void tracePick(double x, double y, int label = -1) {
    vector<int> candidates;
    bookPick(x, y, label, &candidates);
    erase_if(candidates, [&](int i) { return !traceable(i); });
    traceX = x;
    traceY = y;
    if (traceable(label)) {
        int picked = clickedSpan(label, x, y);
        focusNetwork(label, true, picked < 0 ? -3 : picked);
    } else if (candidates.size() == 1)
        focusNetwork(candidates.front(), true, clickedSpan(candidates.front(), x, y));
    else {
        traceCandidates = std::move(candidates);
        traceMiss = traceCandidates.empty();
        if (!traceMiss) {
            traceId = -1;
            scroll = 0;
        }
    }
}
struct TraceItem {
    int id, seed, contact;
};
vector<TraceItem> traceItems;
void traceAction(int j) {
    if (!j) {
        focusNetwork(pageState.id, false);
        return;
    }
    if (j > int(traceItems.size()))
        return;
    auto v = traceItems[j - 1];
    if (v.contact >= 0) {
        auto& e = contacts[v.contact];
        state.camera.x = e.x;
        state.camera.y = e.y;
        state.camera.dist = min(145000., state.camera.dist);
        state.camera.bound();
        traceFocus = v.contact;
        return;
    }
    if (v.seed == -4)
        v.seed = clickedSpan(v.id, traceX, traceY);
    focusNetwork(v.id, true, v.seed);
}
vector<pair<int, int>> traceOrder;
vector<int> traceContacts[2], traceDates;
vector<pair<int, int>> traceObjects[2];
bool traceStops = false;
bool interrupted(const Span& p) {
    for (unsigned k = p.first; k < p.last; k++) {
        auto& s = gfx.drainage[k];
        for (double t : {0., .5, 1.})
            if (gfx.superseded(s, lerp(s.x, s.a, t), lerp(s.y, s.b, t)))
                return true;
    }
    return false;
}
void updateTrace() {
    if (traceId == lastTrace && traceYear == state.year)
        return;
    lastTrace = traceId;
    traceYear = state.year;
    traceOrder.clear();
    traceDates.clear();
    traceStops = false;
    traceContacts[0].clear();
    traceContacts[1].clear();
    traceObjects[0].clear();
    traceObjects[1].clear();
    if (traceId < 0)
        return;
    auto& key = directory.all[traceId].key;
    // The exclusion and the alternative branches of one system need
    // not have identical date windows (notably the lower Yellow River).
    for (int n : gfx.currentPhases) {
        auto& p = gfx.phases[n];
        if (p.links.empty())
            continue;
        bool linked = key == L"change-" + p.id;
        for (int m : gfx.currentPhases) {
            auto& zone = gfx.phases[m];
            if (p.id == zone.id && find(zone.affected.begin(), zone.affected.end(), key) != zone.affected.end())
                linked = true;
        }
        if (linked)
            traceDates.push_back(n);
    }
    if (traceSeed < 0)
        return;
    traceOrder.emplace_back(traceSeed, 2);
    for (int side : {0, 1}) {
        vector<int> queue{traceSeed};
        vector<bool> visited(spans.size());
        visited[traceSeed] = true;
        map<int, bool> shown;
        shown[traceId] = true;
        for (size_t j = 0; j < queue.size(); ++j) {
            auto& p = spans[queue[j]];
            if (interrupted(p)) {
                traceStops = true;
                continue;
            }
            for (auto [n, k] : p.edges[side]) {
                if (k >= 0 && !contacts[k].active())
                    continue;
                auto& next = spans[n];
                if (interrupted(next)) {
                    traceStops = true;
                    continue;
                }
                if (k >= 0)
                    traceContacts[side].push_back(k);
                if (visited[n])
                    continue;
                visited[n] = true;
                queue.push_back(n);
                if (!shown[next.id]) {
                    traceObjects[side].push_back({next.id, n});
                    shown[next.id] = true;
                }
                traceOrder.emplace_back(n, side);
            }
        }
    }
}
Str traceTitle(int id) {
    return id < 0 ? tr(L"Open sea") : entryTitle(id);
}
void fitTrace() {
    if (traceId < 0)
        return;
    double x = directory.all[traceId].x, y = directory.all[traceId].y, d = 350000;
    if (!traceDates.empty()) {
        auto& p = gfx.phases[traceDates.front()];
        if (!p.links.empty()) {
            x = p.links[p.links.size() / 2].x;
            y = p.links[p.links.size() / 2].y;
            d = 580000;
        }
    } else if (traceSeed >= 0) {
        auto& p = spans[traceSeed];
        if (p.row >= 0) {
            auto& s = gfx.drainage[(p.first + p.last) / 2];
            x = s.x;
            y = s.y;
        }
    }
    state.camera = {x, y, d, 0, 0};
    state.camera.bound();
}
bool traceVisible() {
    return gfx.drainageVisible() && !state.direct;
}
void paintTrace() {
    updateTrace();
    if (traceId < 0)
        return;
    auto project = [&](double x, double y, float& a, float& b) {
        bool ok = gfx.camera.project(x, y, gfx.heightAt(x, y) * state.gain, a, b);
        a /= scale;
        b /= scale;
        return ok;
    };
    auto render = [&](const auto& s, unsigned c, float w, bool tentative, bool check) {
        if (abs(s.y - state.camera.y) > state.camera.dist / 23000. + abs(s.y - s.b) + .5)
            return;
        if (check && gfx.superseded(s, (s.x + s.a) * .5, (s.y + s.b) * .5))
            return;
        float x = 0, y = 0, a = 0, b = 0;
        if (!project(s.x, s.y, x, y) || !project(s.a, s.b, a, b))
            return;
        if (hypot(x - a, y - b) > W * .6)
            return;
        line(x, y, a, b, base, w + 1.8f, .57f);
        line(x, y, a, b, c, w, tentative ? .45f : .96f);
    };
    if (traceVisible()) {
        for (auto [n, side] : traceOrder) {
            auto& p = spans[n];
            for (unsigned i = p.first; i < p.last; i++)
                render(gfx.drainage[i],
                       side == 2 ? gold
                       : side    ? amberOut
                                 : blueIn,
                       side == 2 ? 3.1f : 2.2f, false, true);
        }
        for (int n : traceDates)
            for (auto& s : gfx.phases[n].links)
                render(s, phased, s.tentative ? 1.5f : 2.2f, s.tentative, false);
    }
    for (int side : {0, 1})
        for (int k : traceContacts[side]) {
            auto& c = contacts[k];
            float x = 0, y = 0;
            if (!project(c.x, c.y, x, y))
                continue;
            dot(x, y, k == traceFocus ? 8.f : 5.f, base);
            dot(x, y, k == traceFocus ? 6 : 3.2f, side ? amberOut : blueIn);
        }
    auto& e = directory.all[traceId];
    if ((traceSeed < 0 || spans[traceSeed].row < 0) && traceDates.empty()) {
        float x = 0, y = 0;
        if (project(e.x, e.y, x, y)) {
            dot(x, y, 9, base, true);
            dot(x, y, 7, gold, true);
            dot(x, y, 2.7f, gold);
        }
    }
}
void tracePanel() {
    traceItems.clear();
    auto itemLink = [&](int id, int n, int k, Str label, Str note) {
        if (traceItems.size() >= 9998)
            return;
        traceItems.push_back({id, n, k});
        item(TraceRow + int(traceItems.size()), label, note);
    };
    if (traceMiss)
        para(tr(L"No mapped water feature here. Zoom in or try a name."), gold);
    if (traceId < 0) {
        if (!traceCandidates.empty()) {
            tag(tr(L"Choose a water feature"));
            for (int id : traceCandidates)
                itemLink(id, -4, -1, entryTitle(id), Gazetteer::kind(directory.all[id].category));
            return;
        }
        title(tr(L"Follow a waterway"));
        para(tr(L"Click a river or lake on the globe. Coloured reaches follow recorded joins. A break marks a "
                L"limit of this network."),
             muted);
        tag(tr(L"Inspect examples"));
        for (auto key : {L"lake-535", L"river-111", L"river-92", L"river-66", L"basin-lop", L"water-fucino"}) {
            int id = directory.find(key);
            if (id >= 0)
                itemLink(id, -3, -1, entryTitle(id), tr(L"Open connections"));
        }
        return;
    }
    auto& e = directory.all[traceId];
    auto& key = e.key;
    title(entryTitle(traceId));
    float x = left(), w = width();
    button(TraceClear, x, top, 78, 31, tr(L"Clear"), false, 13, 600, {}, true);
    button(TraceView, x + 84, top, 116, 31, tr(L"Locate"), true, 13, 600);
    button(BookEntry + traceId, x + 206, top, w - 206, 31, tr(L"Directory"), false, 13, 600, {}, true);
    top += 40;
    if (!traceHistory.empty()) {
        button(TraceBack, x, top, w, 26, L"‹   " + traceTitle(traceHistory.back().first), false, 13, 600, {},
               true);
        top += 34;
    }
    tag(labelYear(state.year) + L"   /   " + tr(L"Reference network"));
    for (int k : gfx.lakeSlots) {
        if (k < 0)
            break;
        auto& s = gfx.historicalLakes[k];
        if ((key != s.feature && key != s.id && key != L"change-" + s.id) || s.mode == L"harbour")
            continue;
        para(tr(s.unknown()    ? L"Lake extent unknown"
                : s.exposed    ? L"Local exposure scenario"
                : s.possible() ? L"Inferred water"
                               : L"Model level") +
                 (s.exposed || s.unknown() ? L"" : L"   " + decimal(s.level, 1) + L" m") + L"    ·    " +
                 labelYear(s.start) + L" – " + labelYear(s.end),
             mint, 13);
    }
    if (key == L"lake-483" && !gfx.bed.empty())
        para(tr(L"Lago Menor") + L"   ·   " + waterCaption(13), mint);
    if (key == L"hydro-14954" && !gfx.plateau.empty())
        para(waterCaption(16), mint);
    if (!traceVisible())
        para(tr(L"Indicative channels are hidden. Restore river display and leave direct-only mode to inspect "
                L"the routes."),
             gold, 13);
    if (!traceDates.empty()) {
        int start = -1000, end = 500;
        for (auto& phase : gfx.phases) {
            if (phase.id != gfx.phases[traceDates.front()].id)
                continue;
            if (phase.includes(state.year)) {
                start = max(start, phase.start);
                end = min(end, phase.end);
            } else if (phase.end < state.year)
                start = max(start, fromIndex(yearIndex(phase.end) + 1));
            else
                end = min(end, fromIndex(yearIndex(phase.start) - 1));
        }
        para(tr(L"Period routes") + L"   ·   " + labelYear(start) + L" – " + labelYear(end), phased, 14, 600);
        if (traceVisible())
            para(tr(L"Violet follows the dated system. Faint reaches are possible routes. A shared belt cannot "
                    L"identify each branch."),
                 muted, 13);
    }
    bool tidalOutlet = false;
    for (int n : traceDates)
        for (auto& reach : gfx.phases[n].links)
            if (gfx.formerBay(reach.a, reach.b)) {
                tidalOutlet = true;
                break;
            }
    if (tidalOutlet) {
        para(tr(L"Possible tidal water and flats"), mint, 13);
        para(tr(L"The reconstructed route reaches a former coastal zone. Its exact mouth and branch widths are "
                L"unknown."),
             muted, 13);
    }
    if (!tidalOutlet && (traceStops || !traceDates.empty()))
        para(tr(L"Tracing stops at a replacement area. The new channel is not attached to old outlets "
                L"automatically."),
             gold, 12);
    if (traceVisible() && traceSeed >= 0) {
        keyItems({tr(L"Upstream"), blueIn, KeyMark::River, L"upstream"},
                 {tr(L"Downstream"), amberOut, KeyMark::River, L"downstream"});
        keyItems({tr(L"Selected reach or lake"), gold, KeyMark::River, L"trace"});
        top += 6;
    }
    if (traceSeed < 0 && !tidalOutlet)
        para(tr(L"No verified direction for this selection. The outlet and contributing area are unknown."),
             gold, 14);
    else {
        if (key == L"marine-19")
            para(tr(L"Dated contact inside the lake model. The mouth position is uncertain."), muted, 12);
        para(tr(L"Mapped reaches only. The drainage divide and ancient flow are unresolved."), muted, 13);
        for (int side : {1, 0}) {
            if (tidalOutlet && traceContacts[side].empty() && traceOrder.empty())
                continue;
            int count = 0;
            for (auto [n, d] : traceOrder)
                if (d == side && spans[n].row >= 0)
                    count++;
            tag(tr(side ? L"Downstream" : L"Upstream") + L"   ·   " + to_wstring(count) + L" " +
                tr(L"mapped reaches"));
            if (tidalOutlet && side && traceContacts[side].empty())
                para(tr(L"Possible tidal water and flats"), mint, 13);
            else if (traceContacts[side].empty())
                para(tr(side ? L"No further outlet established." : L"No further feeder established."), muted,
                     13);
            for (int k : traceContacts[side]) {
                auto& c = contacts[k];
                Str kind = tr(c.kind == L"tributary" ? L"Joins"
                              : c.kind == L"mouth"   ? L"Sea contact"
                              : c.kind == L"inlet"   ? L"Inlet"
                                                     : L"Outlet");
                itemLink(-1, -1, k, traceTitle(c.up) + L"  ›  " + traceTitle(c.down),
                         kind + L"   ·   " + tr(c.basis == L"dated" ? L"Period model" : L"Reference") +
                             L"   ·   " + tr(L"Locate"));
            }
        }
        tag(tr(L"Inspect connected features"));
        for (int side : {0, 1})
            for (auto [id, n] : traceObjects[side])
                if (traceable(id))
                    itemLink(id, n, -1, traceTitle(id),
                             tr(side ? L"Downstream" : L"Upstream") + L"   ·   " +
                                 Gazetteer::kind(directory.all[id].category));
    }
    para(tr(L"Directions use screened Natural Earth reaches, lake contacts and terrain. Links can end at an "
            L"unmapped fork or reservoir."),
         muted, 12);
    para(
        tr(L"Contacts with a dated lake use the selected surface. No line is extended across a lake or a gap."),
        muted, 12);
}
