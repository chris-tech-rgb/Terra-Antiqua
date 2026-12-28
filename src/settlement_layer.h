// Opt-in dated evidence. Keep the permanent index title out of every map caption.
static constexpr int SettlementFilter = 136;
bool siteSettingSaved = true;
vector<int> shownSites;
int drawnBlocks = 0;
static Str siteCaption(const Gazetteer::SettlementRecord& site, const Gazetteer::Occupation& phase) {
    if (!phase.name.empty())
        return tr(phase.name);
    const wchar_t* descriptions[] = {L"Village site", L"Town site", L"City site", L"Settlement site"};
    return tr(descriptions[phase.type]);
}
bool sitePlanActive() const {
    return humanVisible() && settlementDisplay && settlementPlans && (settlementMask & 4) && state.year == 79 &&
           state.camera.dist <= 48000 && !directory.blocks.empty();
}
void drawBlocks() {
    // Render surveyed coordinates on the same surface as the terrain markers.
    // Never join across missing points or invent an elevation from archival Z.
    for (auto& b : directory.blocks) {
        vector<pair<float, float>> projected;
        for (auto [lon, lat] : b.ring) {
            float x, y;
            if (!gfx.camera.project(lon, lat, gfx.heightAt(lon, lat) * state.gain, x, y))
                break;
            projected.emplace_back(x / scale, y / scale);
        }
        if (projected.size() != b.ring.size())
            continue;
        ++drawnBlocks;
        for (int pass = 0; pass < 2; ++pass)
            for (size_t k = 1; k < projected.size(); ++k) {
                auto [x, y] = projected[k - 1];
                auto [u, v] = projected[k];
                line(x, y, u, v, pass ? 0xffe3a5 : 0x352519, pass ? .95f : 2.35f, pass ? .97f : .84f);
            }
    }
}
// The imported catalogue is immutable. Reformat the translated name and
// date limits only when that site's active phase or UI language changes.
struct SettlementHint {
    const Gazetteer::Occupation* phase = nullptr;
    bool zh = false;
    Str label, tip;
};
vector<SettlementHint> settlementHints;
void paintSettlements() {
    shownSites.clear();
    drawnBlocks = 0;
    if (!humanVisible() || !settlementDisplay || !settlementMask)
        return;
    settlementHints.resize(directory.settlements.size());
    const float west = panel == Closed ? 14.f : panelX + panelW + 12;
    const float east = (bookOpen ? bookX() : W) - 104;
    vector<pair<float, float>> positions;
    const float gap = state.camera.dist > 4000000 ? 22.f : state.camera.dist > 550000 ? 15.f : 12.f;
    int stride = int(W / gap) + 4;
    vector<unsigned char> used(stride * (int(H / gap) + 4));
    auto occupied = [&](float x, float y, float w, float h, bool mark) {
        bool taken = false;
        for (int j = max(0, int((y - h) / gap)); j <= min(int(H / gap) + 2, int((y + h) / gap)); ++j)
            for (int k = max(0, int((x - w) / gap)); k <= min(stride - 1, int((x + w) / gap)); ++k) {
                auto& cell = used[j * stride + k];
                taken |= cell != 0;
                if (mark)
                    cell = 1;
            }
        return taken;
    };
    // Curated symbols and labels take priority. Repaint a selected reference
    // last so close records never steal its hit area or change its coordinates.
    const int selected = bookOpen ? pageState.id : -1;
    int focused = -1;
    for (int n = 0; n <= int(directory.settlements.size()); ++n) {
        bool final = n == int(directory.settlements.size());
        if (final && focused < 0)
            break;
        const auto& site = directory.settlements[final ? focused : n];
        if (!final && site.entry == selected) {
            focused = n;
            continue;
        }

        auto p = site.at(state.year);
        if (!p || !(settlementMask & (1u << p->type)))
            continue;
        int i = site.entry;
        const auto& e = directory.all[i];
        float x, y;
        if (site.imported && !gfx.camera.project(e.x, e.y, 0, x, y))
            continue;
        if (!gfx.camera.project(e.x, e.y, gfx.heightAt(e.x, e.y) * state.gain, x, y))
            continue;
        x /= scale;
        y /= scale;
        auto id = BookEntry + i;
        bool plan = e.key == L"settlement-pompeii" && sitePlanActive();
        if (plan && x > -300 && x < W + 300 && y > -250 && y < H + 250)
            drawBlocks();
        if (x < west || x > east || y < 89 || y > H - 130)
            continue;
        bool focus = selected == i;
        if (site.imported && !focus) {
            if (occupied(x, y, 0, 0, false))
                continue;
            occupied(x, y, gap * .45f, gap * .45f, true);
            auto c = site.neighbour ? 0xffc084 : 0xffd9a1;
            dot(x, y, 5.f, 0x241b14, false, .87f);
            dot(x, y, 3.35f, c, true);
            if (hot == id)
                dot(x, y, 6.2f, white, true);
            auto& hint = settlementHints[final ? focused : n];
            if (hint.phase != p || hint.zh != chinese) {
                hint.phase = p;
                hint.zh = chinese;
                hint.label = siteCaption(site, *p);
                hint.tip = hint.label + L"  ·  " + tr(L"Display window") + L"  " +
                           labelYear(p->start) + L" – " + labelYear(p->end);
            }
            const auto& label = hint.label;
            const auto& tip = hint.tip;
            hit(x - 6, y - 6, 12, 12, id, tip);
            shownSites.push_back(i);
            if (hot == id) {
                float w = 17 + cueWidth(label, 12), u = x + 10;
                if (u + w > east)
                    u = x - 10 - w;
                if (u >= west && !occupied(u + w * .5f, y, w * .5f - 5, 9, false)) {
                    occupied(u + w * .5f, y, w * .5f, 12, true);
                    box(u, y - 11, w, 22, 5, base, .93f);
                    text(label, u + 4, y - 11, w - 8, 22, 12, c, 600, true);
                    hit(u, y - 11, w, 22, id, tip);
                }
            }
            continue;
        }
        occupied(x, y, 12, 12, true);
        if (plan) {
            // Offset the pin, never obscure the plan at its actual scale.
            float tx = x + 4, ty = y - 126;
            if (ty < 90)
                ty = y + 124;
            // Keep all annotation outside the excavated fabric.
            float edge = ty + (ty < y ? 18.f : -18.f);
            line(tx, ty, tx, edge, gold, 1.f);
            x = tx;
            y = ty;
        }
        Str label = siteCaption(site, *p);
        Str tip = label + L"  ·  " + tr(Gazetteer::settlementKind(p->type)) + L"  ·  " + tr(p->period);
        if (p->area > 0)
            tip += L"  ·  ~" + decimal(p->area, 0) + L" ha";
        if (p->seasonal)
            tip += L"  ·  " + tr(L"Seasonal occupation");
        if (!p->role.empty())
            tip += L"  ·  " + tr(p->role);
        float radius = p->area > 0 ? 3.f + .41f * sqrtf(p->area) : 5.1f;
        dot(x, y, radius + 1.9f, 0x241b14, false, .96f);
        dot(x, y, radius, 0xffce78, p->area <= 0);

        if (hot == id || (bookOpen && pageState.id == i))
            dot(x, y, radius + 3.5f, white, true);
        float size = max(radius + 2, 9.f);
        hit(x - size, y - size, size * 2, size * 2, id, tip);
        shownSites.push_back(i);
        bool closeBy = any_of(positions.begin(), positions.end(),
                              [&](auto a) { return abs(y - a.second) < 29 && abs(x - a.first) < 175; });
        positions.emplace_back(x, y);
        if ((closeBy || state.camera.dist > 3800000) && !(bookOpen && pageState.id == i))
            continue;
        if (p->name.empty() && !focus && hot != id)
            continue;
        if (!site.imported && p->name.empty() && p->area <= 0) {
            Str unknown = label + L" · " + tr(L"Ancient name unknown");
            if (cueWidth(unknown, 13) + 28 < min(245.f, east - west))
                label = unknown;
        }
        if (p->area > 0)
            label += chinese ? L"  " + tr(L"About ") + decimal(p->area, 0) + tr(L" ha")
                             : L"  ~" + decimal(p->area, 0) + L" ha";
        float w = min(249.f, 24.f + cueWidth(label, 13));
        float u = x + size + 5;
        if (u + w > east)
            u = x - size - 5 - w;
        if (u < west) {
            if (!bookOpen || pageState.id != i)
                continue;
            w = min(w, east - west - 8);
            u = clamp(x - w * .5f, west, max(west, east - w));
            y += 32;
        }
        occupied(u + w * .5f, y, w * .5f, 12, true);
        box(u, y - 12, w, 24, 6, base, .93f);
        text(label, u + 6, y - 12, w - 12, 24, 13, 0xffdc96, 600, true);
        hit(u, y - 12, w, 24, id, tip);
    }
}
