// Included in UI. The tests inspect the keys actually painted, not a parallel
// shortcut inventory. Context is shared with the dispatch functions.
static constexpr int quickMapCount = 3;
static bool quickMapKey(int k) {
    return k >= '1' && k < '1' + quickMapCount;
}
bool globeKeys() const {
    return !edit && !mapOpen;
}
bool toolKeys() const {
    return globeKeys() && !hidden;
}
bool directoryKeys() const {
    return !hidden && !mapOpen;
}
bool toolEscape() const {
    return toolKeys() && (panel == Transect || panel == Trace);
}
bool closeLeftKey() const {
    return toolKeys() && panel != Closed && (toolEscape() || !bookOpen);
}
bool closeRightKey() const {
    return toolKeys() && bookOpen && !toolEscape();
}
bool mapCloseKey() const {
    return mapOpen && edit != 3;
}
bool canExportKey() const {
    return globeKeys();
}
array<bool, 512> shownKeys{};
bool hintShown(int k, bool ctrl = false) const {
    return shownKeys[k + (ctrl ? 256 : 0)];
}
void markKey(int k, bool ctrl = false) {
    if (k > 0)
        shownKeys[k + (ctrl ? 256 : 0)] = true;
}
// DrawText would lay out each name five times (halo and foreground) on
// every frame. Reuse only the shaped, single-line semibold text. Position,
// colour, clipping, hit tests and visibility are still evaluated each frame.
// Dimensions are logical pixels, so the current canvas transform sets DPI.
struct CaptionSlot {
    Str value;
    int size = 0;
    float width = 0, height = 0;
    bool centred = false;
    ComPtr<IDWriteTextLayout> layout;
};
vector<CaptionSlot> captionSlots;
void paintCaption(const Str& value, float x, float y, float w, float h, int size, unsigned colour,
                  bool centred = true) {
    if (value.empty() || w <= 0)
        return;
    if (printing) {
        text(value, x, y, w, h, size, colour, 600, centred);
        return;
    }
    if (checkDisplay)
        checkDisplay(value);
    // Bounded even on a long tour of the world. A hash collision replaces
    // one entry, never the whole working set. Check all layout inputs.
    if (captionSlots.empty())
        captionSlots.resize(1024);
    auto& slot = captionSlots[(std::hash<Str>{}(value) + size * 31u) % captionSlots.size()];
    if (!slot.layout || slot.size != size || slot.width != w || slot.height != h || slot.centred != centred ||
        slot.value != value) {
        auto format = font(size, 600);
        format->SetTextAlignment(centred ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
        ComPtr<IDWriteTextLayout> layout;
        check(gfx.write->CreateTextLayout(value.c_str(), UINT(value.size()), format, w, h, &layout));
        slot = {value, size, w, h, centred, std::move(layout)};
    }
    gfx.canvas->DrawTextLayout(Point2F(x, y), slot.layout.Get(), ink(colour), D2D1_DRAW_TEXT_OPTIONS_CLIP);
}
// Measure a small, fixed vocabulary once per UI (including the local font fallback).
map<pair<Str, int>, float> keyMetrics;
float cueWidth(const Str& label, int size = 12) {
    if (label.empty())
        return 0;
    auto& w = keyMetrics[{label, size}];
    if (!w) {
        ComPtr<IDWriteTextLayout> layout;
        check(
            gfx.write->CreateTextLayout(label.c_str(), UINT(label.size()), font(size, 600), 2048, 40, &layout));
        DWRITE_TEXT_METRICS metrics{};
        layout->GetMetrics(&metrics);
        w = ceilf(metrics.widthIncludingTrailingWhitespace) + 3;
    }
    return w;
}
bool cueOverflow = false;
void keycap(float x, float y, float width, const Str& name, int k = 0, bool ctrl = false, int size = 12,
            bool plain = false) {
    if (printing)
        return;
    while (size > 10 && cueWidth(name, size) > width - 4)
        --size;
    if (x < -.1f || x + width > W + .1f || y < 0 || y + 19 > H + .1f || cueWidth(name, size) > width + .1f)
        cueOverflow = true;
    markKey(k, ctrl);
    const bool primary = quickMapKey(k);
    const bool chosen = (primary && state.material == k - '1') || (k == 'R' && !ctrl && legendChannels());
    if (!plain)
        box(x, y, width, 19, 5, chosen ? 0x564731 : primary ? 0x305268 : 0x203846);
    paintCaption(name, x, y - .5f, width, 19, size,
                 chosen    ? gold
                 : primary ? white
                 : plain   ? 0xaac1cd
                           : 0xc3dce6);
}
struct Cue {
    int key;
    Str cap, meaning;
    bool ctrl = false;
};
void cueRow(const vector<Cue>& row, float x, float y, float width, bool compact = false) {
    if (row.empty() || printing)
        return;
    int size = compact ? 11 : 13;
    float space = 0;
    for (; size >= 10; --size) {
        space = 0;
        for (auto& a : row)
            space += cueWidth(a.cap, size) + 10 + (a.meaning.empty() ? 0 : cueWidth(a.meaning, size) + 5);
        if (space + 7 * (row.size() - 1) <= width || size == 10)
            break;
    }
    if (space > width + .1f)
        cueOverflow = true;
    float gap = min(compact ? 10.f : 23.f, max(0.f, (width - space) / max(1.f, float(row.size() - 1))));
    float pos = x + (width - space - gap * (row.size() - 1)) * .5f;
    for (auto& a : row) {
        float w = cueWidth(a.cap, size) + 10;
        keycap(pos, y, w, a.cap, a.key, a.ctrl, size);
        pos += w;
        if (!a.meaning.empty()) {
            pos += 5;
            float t = cueWidth(a.meaning, size);
            paintCaption(a.meaning, pos, y - 1, t, 21, size, 0xc5d4db, false);
            pos += t;
        }
        pos += gap;
    }
}
void bookHints(float x, float y, float width) {
    if (mapOpen || (edit && edit != BookEdit))
        return;
    vector<Cue> keys;
    if (!edit && !previousPages.empty())
        keys.push_back({VK_BACK, L"Backspace", tr(L"Back")});
    bool up = pageState.scroll > .5f, down = pageState.scroll + .5f < bookMax;
    if (up || down) {
        if (up)
            markKey(VK_PRIOR);
        if (down)
            markKey(VK_NEXT);
        keys.push_back({0, up && down ? L"PgUp/Dn" : up ? L"PgUp" : L"PgDn", tr(L"Page")});
        if (up)
            markKey(VK_HOME, true);
        if (down)
            markKey(VK_END, true);
        keys.push_back({0,
                        up && down ? L"Ctrl+Home/End"
                        : up       ? L"Ctrl+Home"
                                   : L"Ctrl+End",
                        tr(up && down ? L"Top/end"
                           : up       ? L"Top"
                                      : L"End")});
    }
    cueRow(keys, x, y, width, true);
}
float keyStripHeight() const {
    return hidden && W < 1610 ? 54.f : 30.f;
}
void keyStrip() {
    if (printing)
        return;
    vector<Cue> row;
    auto add = [&](int k, Str name, const wchar_t* title, bool ctrl = false) {
        row.push_back({k, name, tr(title), ctrl});
    };
    if (mapOpen) {
        add(VK_ESCAPE, mapCloseKey() ? L"Esc / M" : L"Esc", L"Close maps");
        if (mapCloseKey())
            markKey('M');
        if (!matchedMaps.empty())
            add(VK_RETURN, L"Enter", L"First visible map");
        if (mapPage > 0)
            add(VK_PRIOR, L"PgUp", L"Previous maps");
        if (mapPage + 1 < mapPages)
            add(VK_NEXT, L"PgDn", L"Next maps");
        if (!mapQuery.empty())
            add(VK_BACK, L"Backspace", L"Erase last");
    } else if (edit) {
        if (edit == BookEdit) {
            if (!pageState.query.empty())
                add('A', L"Ctrl+A", L"Select all", true);
            add('V', L"Ctrl+V", L"Paste", true);
            if (!pageState.query.empty()) {
                markKey(VK_DELETE);
                add(VK_BACK, L"Backspace / Del", bookSelectAll ? L"Clear selection" : L"Erase last");
            }
            if (!bookRows.empty())
                add(VK_RETURN, L"Enter", L"First result");
            add(VK_ESCAPE, L"Esc", L"Leave search");
        } else {
            if (edit == 1) {
                add('B', L"B", L"BCE");
                add('C', L"C", L"CE");
                add(0, L"0–9", L"Year");
            }
            if (!(edit == 1 ? typed : edit == 2 ? query : dialDraft).empty())
                add(VK_BACK, L"Backspace", L"Erase last");
            add(VK_RETURN, L"Enter", edit == 2 ? L"Finish search" : L"Apply");
            add(VK_ESCAPE, L"Esc", edit == 2 ? L"Leave search" : L"Cancel edit");
        }
    } else {
        if (hidden) {
            markKey(VK_ESCAPE);
            add('H', L"H / Esc", L"Show controls");
            add(VK_HOME, L"Home", L"Globe");
            markKey(VK_DOWN);
            add(VK_UP, L"↑↓", L"Tilt");
            markKey(VK_ADD);
            markKey(VK_SUBTRACT);
            markKey(VK_OEM_MINUS);
            add(VK_OEM_PLUS, L"+ = − / Num ±", L"Zoom");
            markKey(VK_RIGHT);
            add(VK_LEFT, L"←→", L"Year");
            add(VK_SPACE, L"Space", state.playing ? L"Pause" : L"Play");
            add('C', L"C", L"Swap dates");
            add('E', L"Ctrl+E", L"PNG", true);
        }
        for (int i = 0; i < quickMapCount; ++i)
            add('1' + i, to_wstring(1 + i), themes()[i].title.c_str());
        const auto* rivers = !gfx.drainageVisible() || legendChannels() ? L"River layer"
                             : state.direct                             ? L"Rivers filtered"
                             : state.camera.dist >= 5200000             ? L"Zoom for rivers"
                                                                        : L"No river lines";
        add('R', L"R", rivers);
        add('L', L"L", L"Toggle names");
        if (!hidden)
            add('H', L"H", L"Hide controls");
        if (panel != Trace && !(panel == Transect && cutArmed))
            add(0, tr(L"Ctrl+click"), L"Inspect ground");
        add(0, tr(L"Shift+drag / right / middle"), L"Orbit");
    }
    if (!windowMode.full || hidden) {
        if (hidden)
            add(VK_F11, L"F11", windowMode.full ? L"Window" : L"Full screen");
        add(VK_F4, L"Alt+F4", L"Quit");
    }
    if (keyStripHeight() > 30) {
        box(0, H - 54, W, 54, 0, base, .86f);
        auto middle = row.begin() + row.size() / 2;
        cueRow(vector<Cue>(row.begin(), middle), 10, H - 50, W - 20, true);
        cueRow(vector<Cue>(middle, row.end()), 10, H - 25, W - 20, true);
    } else {
        box(0, H - 30, W, 30, 0, base, hidden ? .86f : .96f);
        cueRow(row, 10, H - 25, W - 20, hidden);
    }
    if (!hidden)
        hit(0, H - 30, W, 30, None);
}
void toolButton(int id, float x, float width, const Str& title, int k, bool on) {
    bool available = toolKeys();
    const float reserve = available ? 32.f : 0.f;
    if (on || hot == id)
        box(x, 21, width, 38, 8, on ? active : raised);
    int size = 14;
    while (size > 11 && cueWidth(title, size) + reserve + 12 > width)
        --size;
    const float label = cueWidth(title, size), start = x + (width - label - reserve) * .5f;
    if (label + reserve + 8 > width)
        cueOverflow = true;
    paintCaption(title, start, 21, label, 38, size, on ? gold : white);
    if (available)
        keycap(start + label + 8, 30.5f, 24, Str(1, wchar_t(k)), k);
    hit(x, 21, width, 38, id, title);
}
