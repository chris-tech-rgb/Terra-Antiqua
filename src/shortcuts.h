// Included in UI. The tests inspect the keys actually painted, not a parallel
// shortcut inventory. Context is shared with the dispatch functions.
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
void keycap(float x, float y, float width, const Str& name, int k = 0, bool ctrl = false, int size = 12) {
    if (printing)
        return;
    while (size > 10 && cueWidth(name, size) > width)
        --size;
    if (x < -.1f || x + width > W + .1f || y < 0 || y + 19 > H + .1f || cueWidth(name, size) > width + .1f)
        cueOverflow = true;
    markKey(k, ctrl);
    box(x, y, width, 19, 4, 0x243b4b, 1, true);
    text(name, x, y - .5f, width, 19, size, 0xc7e3ed, 600, true);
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
            text(a.meaning, pos, y - 1, t, 21, size, 0xc5d4db, 600);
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
        for (int i = 0; i < 4; ++i)
            add('1' + i, to_wstring(1 + i), themes()[i].title.c_str());
        add('R', L"R", L"River layer");
        add('L', L"L", L"Toggle names");
        if (!hidden)
            add('H', L"H", L"Hide controls");
        if (panel != Trace && !(panel == Transect && cutArmed))
            add(0, tr(L"Ctrl+click"), L"Inspect ground");
        add(0, tr(L"Shift+drag / right / middle"), L"Orbit");
    }
    if (!windowMode.full || hidden) {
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
    float w = width - (available ? 32.f : 0.f);
    if (on || hot == id)
        box(x, 22, width, 36, 7, on ? active : raised, 1);
    int size = 14;
    while (size > 11 && cueWidth(title, size) > w - 2)
        --size;
    if (cueWidth(title, size) > w)
        cueOverflow = true;
    text(title, x, 22, w, 36, size, on ? gold : white, 600, true);
    if (available)
        keycap(x + width - 31, 30.5f, 24, Str(1, wchar_t(k)), k);
    hit(x, 22, width, 36, id, title);
}
