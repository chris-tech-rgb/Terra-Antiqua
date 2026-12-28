// Symbols locate independent observations. Their screen size is not a radius.
vector<int> visiblePorts;
// Reserve the actual symbols and measured captions before placing names.
struct PortMark {
    int article;
    float x, y, start = 0, width = 0;
};
vector<PortMark> portMarks;
void placePorts() {
    portMarks.clear();
    visiblePorts.clear();
    if (!humanVisible() || !portNames || directory.portIds.empty())
        return;
    struct Label {
        float x, y, w;
    };
    vector<Label> captions;
    vector<pair<float, float>> symbols;
    // Draw the selected site last so that its target wins a coincident hit.
    auto ids = directory.portIds;
    if (bookOpen) {
        auto active = find(ids.begin(), ids.end(), pageState.id);
        if (active != ids.end())
            iter_swap(active, ids.end() - 1);
    }
    for (int i : ids) {
        auto& e = directory.all[i];
        if (!directory.portVisible(e, state.year))
            continue;
        float x, y;
        if (!gfx.camera.project(e.x, e.y, gfx.heightAt(e.x, e.y) * state.gain, x, y))
            continue;
        x /= scale;
        y /= scale;
        float leftEdge = panel == Closed ? 16.f : panelX + panelW + 13;
        float rightEdge = (bookOpen ? bookX() : W) - 108;
        if (x < leftEdge || x > rightEdge || y < 88 || y > H - 132 || (panel == Closed && x < 339 && y < 194))
            continue;
        bool current = bookOpen && pageState.id == i;
        bool nearbySymbol = any_of(symbols.begin(), symbols.end(),
                                   [&](auto a) { return hypot(x - a.first, y - a.second) < 14; });
        auto& mark = portMarks.emplace_back(PortMark{i, x, y});
        visiblePorts.push_back(i);
        symbols.push_back({x, y});
        if ((nearbySymbol || state.camera.dist > 4900000) && !current)
            continue;
        float width = min(217.f, 16.f + ceilf(cueWidth(entryTitle(i), 13)));
        for (int side : {1, -1}) {
            float u = side > 0 ? x + 12 : x - 12 - width;
            if (u < leftEdge || u + width > rightEdge)
                continue;
            if (any_of(captions.begin(), captions.end(),
                       [&](auto a) { return abs(y - a.y) < 29 && u < a.x + a.w + 6 && u + width + 6 > a.x; }))
                continue;
            if (any_of(symbols.begin(), symbols.end(), [&](auto a) {
                    return abs(y - a.second) < 19 && a.first > u - 7 && a.first < u + width + 7;
                }))
                continue;
            captions.push_back({u, y, width});
            mark.start = u;
            mark.width = width;
            break;
        }
    }
}
void paintPorts() {
    for (const auto& mark : portMarks) {
        int i = mark.article;
        const auto& e = directory.all[i];
        const bool current = bookOpen && pageState.id == i;
        float x = mark.x, y = mark.y;
        auto id = BookEntry + i;
        Str s = entryTitle(i);
        auto tooltip = s + L"  ·  " + Gazetteer::precision(e.source);
        unsigned colour = e.source == L"basin" ? gold : 0x83f5e2;
        if (current || hot == id)
            dot(x, y, 11, white, true, .9f);
        if (e.source == L"structure") {
            box(x - 6, y - 6, 12, 12, 2, 0x071523, 1);
            box(x - 4, y - 4, 8, 8, 1, colour, 1);
        } else {
            dot(x, y, 6, 0x071523, false, .88f);
            dot(x, y, 4.5f, colour, e.source != L"site");
            if (e.source == L"basin")
                dot(x, y, 2, colour);
        }
        hit(x - 8, y - 8, 16, 16, id, tooltip);
        if (mark.width > 0) {
            float u = mark.start, width = mark.width;
            box(u, y - 12, width, 24, 6, base, .91f);
            text(s, u + 6, y - 12, width - 12, 24, 13, colour, 600, true);
            hit(u, y - 12, width, 24, id, tooltip);
        }
    }
}
