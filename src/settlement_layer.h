// Opt-in dated evidence. Keep the permanent index title out of every map caption.
static constexpr int SettlementFilter = 136;
bool siteSettingSaved = true;
vector<int> shownSites;
int drawnBlocks = 0;
static Str siteCaption(const Gazetteer::SettlementRecord& site, const Gazetteer::Occupation& phase) {
    return phase.name.empty() ? tr(L"Site code") + L" " + site.code : tr(phase.name);
}
bool sitePlanActive() const {
    return settlementDisplay && settlementPlans && (settlementMask & 4) && state.year == 79 &&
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
void paintSettlements() {
    shownSites.clear();
    drawnBlocks = 0;
    if (!settlementDisplay || !settlementMask)
        return;
    const float west = panel == Closed ? 14.f : panelX + panelW + 12;
    const float east = (bookOpen ? bookX() : W) - 104;
    vector<pair<float, float>> positions;
    for (const auto& site : directory.settlements) {
        auto p = site.at(state.year);
        if (!p || !(settlementMask & (1u << p->type)))
            continue;
        int i = site.entry;
        const auto& e = directory.all[i];
        float x, y;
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
        if (p->area > 0)
            label += chinese ? L"  " + tr(L"About ") + decimal(p->area, 0) + tr(L" ha")
                             : L"  ~" + decimal(p->area, 0) + L" ha";
        float w = min(220.f, 22.f + float(label.size()) * (Gazetteer::hasHan(label) ? 13.2f : 7.7f));
        float u = x + size + 5;
        if (u + w > east)
            u = x - size - 5 - w;
        if (u < west)
            continue;
        box(u, y - 12, w, 24, 6, base, .93f);
        text(label, u + 6, y - 12, w - 12, 24, 13, 0xffdc96, 600, true);
        hit(u, y - 12, w, 24, id, tip);
    }
}
