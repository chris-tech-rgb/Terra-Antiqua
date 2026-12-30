// Geographic map picker. Identifiers are stable across locales and sessions.
struct Theme {
    Str title, measure;
    vector<unsigned> colours;
    vector<Str> labels;
    Str notes;
    int group;
};
const vector<Theme>& themes() const {
    static const vector<Theme> catalog{
        {L"Natural", L"Estimated surface", {0x0E354D, 0x2D4A3F, 0x808044, 0xCAA576, 0xEEF4F9}, {}, L"", 0},
        {L"Relief",
         L"Elevation and depth",
         {0x0F2F4F, 0x268296, 0x386B4D, 0xA6AB61, 0xBF8A4F, 0x826654, 0xF0EBDB},
         {},
         L"",
         1},
        {L"Water", L"Water and local change", {0x247DC4, 0x3DD6D1, 0xF0A83C, 0xD46630}, {}, L"", 0},
        {L"Evidence", L"Sites and study areas", {0x566673, 0x7CDBCC, 0xF0D099}, {}, L"", 0},
        {L"Contours",
         L"Elevation (m)",
         {0x497967, 0x87A96C, 0xC3C778, 0xD8AD69, 0xAF7758, 0xF1E9DA},
         {L"0", L"200", L"500", L"1500", L"3000", L"5000"},
         L"Auto follows zoom. Enter 1 to 5000 metres for a fixed interval. Every fifth contour is stronger. "
         L"Dense contours fade. A small interval cannot improve the terrain data.",
         1},
        {L"Hillshade",
         L"Terrain illumination",
         {0x223145, 0xF4EDDA},
         {L"Shade", L"Light"},
         L"Azimuth runs clockwise from north. Elevation is the angle above the horizon. These light settings "
         L"help read slopes and are independent of season and time of day.",
         1},
        {L"Slope",
         L"Slope (degrees)",
         {0xF4EFCE, 0xBDD796, 0x65AF88, 0xE1B858, 0xD67243, 0x873844},
         {L"0", L"5", L"15", L"25", L"40", L"60"},
         L"Inclination of the local height grid without vertical exaggeration. Coarser terrain averages out "
         L"small steep faces.",
         1},
        {L"Aspect",
         L"Downslope direction",
         {0x5178BD, 0x4AB2BC, 0x6FC784, 0xCBC765, 0xE29F4C, 0xCC6057, 0xA35A94, 0x7760AD},
         {L"N", L"NE", L"E", L"SE", L"S", L"SW", L"W", L"NW"},
         L"The direction of steepest descent on the height grid. Slopes under one degree are treated as flat "
         L"and have no assigned bearing.",
         1},
        {L"Ocean depth",
         L"Depth (m)",
         {0xB4E7DA, 0x66C7C8, 0x329BBF, 0x2463A6, 0x1B3872, 0x101D42, 0x080D21},
         {L"0", L"50", L"200", L"1000", L"3000", L"6000", L"11000"},
         L"Depth uses the reference seabed in modelled marine water. It cannot locate an ancient harbour "
         L"floor. Inland depths and positive reference beds are excluded.",
         0},
        {L"Land and water",
         L"Surface classes",
         {0xE5DBBE, 0x246590, 0x40BBC1},
         {L"Land", L"Sea", L"Inland"},
         L"Separates estimated land, marine water and inland water. The optional channel overlay is "
         L"indicative. Local models can change the water boundary.",
         0},
        {L"Relative sea level",
         L"Sea-level change (m)",
         {0x344991, 0x4F88BF, 0x91C9D6, 0xEEEADB, 0xEAC086, 0xDB7956, 0x953F4D},
         {L"-10", L"-3", L"-1", L"0", L"1", L"3", L"10"},
         L"Regional change relative to the model reference, sampled at the nearest 500-year step. The field "
         L"cannot resolve individual harbours, deltas or lake levels.",
         0},
        {L"Mean temperature",
         L"Annual mean (°C)",
         {0x493F89, 0x4E83BB, 0x8FCDD1, 0xDDE6B2, 0xF8CC75, 0xE67B4D, 0xA6374C},
         {L"-30", L"-10", L"0", L"10", L"20", L"30", L"40"},
         L"CHELSA-TraCE21k estimates annual mean air temperature. The view interpolates between century "
         L"averages at 500-year steps and cannot describe weather in a specific year.",
         2},
        {L"Warmest quarter",
         L"Warmest 3 months (°C)",
         {0x493F89, 0x4E83BB, 0x8FCDD1, 0xDDE6B2, 0xF8CC75, 0xE67B4D, 0xA6374C},
         {L"-30", L"-10", L"0", L"10", L"20", L"30", L"40"},
         L"Mean temperature over the warmest three consecutive months, from the climate model. The months vary "
         L"with latitude and hemisphere.",
         2},
        {L"Precipitation",
         L"Precipitation (mm / year)",
         {0xD2A057, 0xF4D99B, 0xD3E3AE, 0x6BC1AD, 0x337DA5, 0x393A82},
         {L"0", L"250", L"500", L"1000", L"2000", L"4000"},
         L"Modelled annual precipitation including the water equivalent of snowfall. It does not specify "
         L"runoff, lake level or how rainfall was distributed through the year.",
         2},
        {L"Potential vegetation",
         L"Modelled biomes",
         {0x176A4B, 0x58904E, 0x326C69, 0x9FB665, 0xCB9958, 0xD5CE78, 0xE8BD84, 0xA096B7, 0xE5F6FD},
         {L"Tropical forest", L"Temperate forest", L"Boreal forest", L"Open woodland", L"Dry scrub",
          L"Grassland", L"Desert or bare", L"Tundra", L"Ice class"},
         L"BIOME4 models vegetation on a half-degree grid. Smooth colours blend nearby classes for display. "
         L"Source grid shows the original cells. Neither view locates ancient forest edges.",
         2},
        {L"Forest cover",
         L"Forest area (%)",
         {0xEDDDA4, 0xD2CF78, 0x98BB69, 0x5A9D68, 0x267B61, 0x104C49},
         {L"0", L"20", L"40", L"60", L"80", L"100"},
         L"Zanon and colleagues infer forest area from pollen in Europe and nearby regions. The percentage is "
         L"area cover. Grey outside the study does not mean treeless land.",
         2},
        {L"Warm-season contrast",
         L"Warm quarter minus annual (°C)",
         {0x294A77, 0x3D8CAA, 0x82CBB7, 0xE5D773, 0xE9904D, 0xAD4256},
         {L"0", L"5", L"10", L"15", L"20", L"25"},
         L"Subtract the annual mean from the warmest-quarter mean in the same climate model. This is different "
         L"from the temperature range between summer and winter.",
         2},
        {L"Local relief",
         L"Local height range (m)",
         {0xF4EDC9, 0xBAD08A, 0x62AB8E, 0x3D8793, 0x505F91, 0x573965},
         {L"0", L"100", L"300", L"750", L"1500", L"3000"},
         L"Compare the centre with eight samples at the selected radius. The highest minus the lowest gives "
         L"local relief and can include submerged ground near a coast.",
         1},
        {L"Roads",
         L"Road evidence",
         {0x2A1E14, RoadDated},
         {L"Well located", L"Conjectured alignment", L"Hypothetical"},
         L"Line styles describe the evidence for a route. Gaps may reflect missing evidence.",
         3},
    };
    return catalog;
}

bool mapOpen = false;
Str mapQuery;
int mapPage = 0, mapPages = 1;
vector<int> matchedMaps;
void dismissMaps() {
    mapOpen = false;
    mapPage = 0;
    mapQuery.clear();
    if (edit == 3)
        edit = 0;
    hot = 0;
    hint.clear();
}
void roadSample(float x, float y, float w, int kind) {
    const auto pen = roadPen(kind, false, false, true, .75f, true);
    if (!kind)
        line(x, y, x + w, y, pen.ink, pen.width);
    else if (kind == 1) {
        for (float a = x; a < x + w; a += pen.cycle)
            line(a, y, min(a + pen.cycle * pen.duty, x + w), y, pen.ink, pen.width);
    } else {
        for (float center = x + 2; center < x + w - 1; center += pen.cycle)
            dot(center, y, pen.width * .5f, pen.ink);
    }
}
void mapStrip(const Theme& t, float x, float y, float w, float h) {
    if (&t == &themes()[State::Roads] && h >= 24) {
        for (int i = 0; i < 2; ++i)
            roadSample(x, y + (i + .5f) * h / 2, w, i);
        return;
    }
    int count = (int)t.colours.size();
    for (int k = 0; k < count; ++k)
        box(x + w * k / count, y, w / count + .3f, h, 0, t.colours[k], 1);
}
void mapToggle(float left, float right) {
    const float width = min(320.f, right - left);
    const float x = clamp((W - width) * .5f, left, max(left, right - width));
    const auto& t = themes()[state.material];
    box(x, 16, width, 48, 12, mapOpen || hot == MapPicker ? raised : base, .97f, true);
    if (toolKeys() || mapCloseKey())
        keycap(x + 11, 30.5f, 25, L"M", 'M');
    else
        text(L"\uE81E", x + 8, 16, 32, 48, 17, gold, 1, true);
    text(tr(L"Maps"), x + 44, 16, 48, 48, 14, muted, 600);
    line(x + 94, 29, x + 94, 51, stroke);
    int size = 14;
    while (size > 10 && cueWidth(tr(t.title), size) > width - 144)
        --size;
    paintCaption(tr(t.title), x + 108, 17, width - 144, 38, size, white, false);
    mapStrip(t, x + 109, 53, 80, 2.5f);
    text(mapOpen ? L"\uE70E" : L"\uE70D", x + width - 36, 16, 30, 48, 13, mint, 1, true);
    hit(x, 16, width, 48, MapPicker, tr(L"Maps"));
}
static constexpr const wchar_t* mapFamilies[] = {L"Views and water", L"Landforms", L"Climate and vegetation",
                                                 L"Human geography"};
using MapGroups = array<vector<int>, std::size(mapFamilies)>;
// A single human geography map gets a horizontal row below the existing
// three families, keeping every map reachable on the smallest viewport.
static constexpr float pickerY = 72, pickerBase = 128, familyRow = 62, mapStep = 58;
int mapRows = 6;
int collectMaps(MapGroups& groups) {
    const auto& catalog = themes();
    const Str needle = lower(mapQuery);
    int longest = 0;
    for (int i = 0; i < int(catalog.size()); ++i) {
        const auto& t = catalog[i];
        if (!needle.empty()) {
            const auto family = mapFamilies[t.group];
            Str match = tr(t.title) + L" " + tr(t.measure) + L" " + tr(family);
            if (chinese)
                match += L" " + t.title + L" " + t.measure + L" " + family;
            if (lower(match).find(needle) == Str::npos)
                continue;
        }
        groups[t.group].push_back(i);
        longest = max(longest, (int)groups[t.group].size());
    }
    mapRows = clamp(int((H - pickerY - pickerBase - familyRow - 112) / mapStep), 1, 6);
    mapPages = max(1, (longest + mapRows - 1) / mapRows);
    mapPage = clamp(mapPage, 0, mapPages - 1);
    matchedMaps.clear();
    for (auto& g : groups)
        for (int j = mapPage * mapRows; j < (int)g.size() && j < (mapPage + 1) * mapRows; ++j)
            matchedMaps.push_back(g[j]);
    return longest;
}
void drawMaps() {
    MapGroups groups{};
    const auto& catalog = themes();
    int longest = collectMaps(groups);
    int first = mapPage * mapRows;
    vector<int> visible;
    for (int g = 0; g < int(groups.size()); ++g)
        if (int(groups[g].size()) > first)
            visible.push_back(g);
    bool row = visible.size() == 4 && groups.back().size() == 1;
    int columns = max(1, int(visible.size()) - int(row));
    int rows = clamp(longest - first, 1, mapRows);
    float w = min(W - 40, max(574.f, 26.f + columns * 274.f));
    float cell = (w - 26) / columns - 6;
    float x = (W - w) * .5f, y = pickerY;
    float height = pickerBase + mapStep * rows + (row ? familyRow : 0);
    box(x - 5, y + 5, w + 10, height + 7, 19, 0x02080d, .36f);
    box(x, y, w, height, 16, 0x101e2a, .995f, true);
    hit(x, y, w, height, None);
    text(tr(L"Choose map"), x + 22, y + 8, 185, 44, 18, white, 600);
    float searchWidth = min(364.f, w - 203 - (mapPages > 1 ? 226 : 66));
    box(x + 203, y + 14, searchWidth, 34, 7, edit == 3 ? active : raised, 1, true);
    text(L"\uE721", x + 212, y + 14, 26, 34, 15, mint, 1, true);
    text(mapQuery.empty() && edit != 3 ? tr(L"Search maps") : mapQuery + (edit == 3 ? L"|" : L""), x + 245,
         y + 14, searchWidth - 80, 34, 14, mapQuery.empty() ? muted : white);
    hit(x + 203, y + 14, searchWidth, 34, MapSearch);
    if (!mapQuery.empty())
        glyph(MapClear, x + 203 + searchWidth - 36, y + 14, 35, 34, L"\uE894", tr(L"Clear search"));
    glyph(MapPicker, x + w - 51, y + 13, 35, 34, L"\uE711", tr(L"Close"));
    if (mapPages > 1) {
        if (mapPage > 0)
            glyph(MapEarlier, x + w - 207, y + 13, 34, 34, L"\uE76B", tr(L"Previous maps"));
        text(to_wstring(mapPage + 1) + L" / " + to_wstring(mapPages), x + w - 171, y + 13, 61, 34, 13, muted,
             600, true);
        if (mapPage + 1 < mapPages)
            glyph(MapLater, x + w - 108, y + 13, 34, 34, L"\uE76C", tr(L"Next maps"));
    }
    for (int c = 0; c < int(visible.size()); ++c) {
        int g = visible[c];
        bool lastRow = row && c == columns;
        float u = x + 16 + (lastRow ? 0 : (cell + 6) * c);
        float v = y + 91 + (lastRow ? mapStep * rows + 6 : 0);
        float header = lastRow ? v + 14 : y + 58;
        text(tr(mapFamilies[g]), u + 8, header, cell - 42, 26, 13, mint, 600);
        text(to_wstring(groups[g].size()), u + cell - 36, header, 34, 26, 13, pale, 600, true);
        float tile = lastRow ? cell * 2 + 6 : cell;
        if (lastRow)
            u += cell + 6;
        for (int j = first; j < first + mapRows && j < int(groups[g].size()); ++j, v += mapStep) {
            int i = groups[g][j], id = Layer + i;
            auto& t = catalog[i];
            bool on = state.material == i;
            box(u, v, tile, 54, 8, on ? active : hot == id ? 0x253d4d : 0x192b38, 1, on);
            mapStrip(t, u + 11, v + 14, 39, 27);
            text(tr(t.title), u + 61, v + 5, tile - 94, 23, 14, on ? gold : white, 600);
            text(tr(t.measure), u + 61, v + 26, tile - 68, 23, 12, on ? white : muted);
            if (on)
                text(L"\uE73E", u + tile - 29, v + 6, 26, 20, 13, gold, 1, true);
            hit(u, v, tile, 54, id);
        }
    }
    if (!longest)
        text(tr(L"No maps found"), x, y + 88, w, 49, 15, muted, 600, true);
    text(tr(L"Map selection stays on this view"), x + 23, y + height - 35, w - 48, 31, 12, muted);
}
// Keep display choices with their individual views. The numeric draft is
// separate from the timeline and never reaches the shader before acceptance.
array<bool, State::MapCount> expandedMaps = [] {
    array<bool, State::MapCount> result{};
    result[4] = result[14] = result[State::Roads] = true;
    return result;
}();
Str dialDraft;
bool dialError = false;
bool editingDial() const {
    return edit == 4 || edit == 5;
}
float mapControls(float x, float y, float w, bool compact) {
    int mode = state.material;
    bool expanded = !compact || expandedMaps[mode], category = State::hasClass(mode);
    bool dual = mode <= 2 || mode == 5 || mode == 14 || State::hasRange(mode);
    bool changed = state.mapValues[mode] != State::defaults(mode);
    if (mode == State::Roads)
        changed |= modelledRoads || networkReference || singleDateRoads || networkHypotheses || !showItiner || !showHellenistic || !showEastern;
    if (mode == 3)
        changed = state.direct || filter;
    if (mode == 4)
        changed = state.contourMetres > 0;
    float h = expanded ? (dual ? 144.f : 108.f) : 36.f;
    bool extraRoads = mode == State::Roads && (!directory.network.empty() || !directory.roadParts.empty());
    if (expanded && extraRoads)
        h += directory.modelIndex >= 0 ? 72 : 36;
    box(x, y, w, h, 10, base, .97f, true);
    hit(x, y, w, h, None);
    if (compact) {
        hit(x, y, w, 36, MapControls);
        text(expanded ? L"\uE70E" : L"\uE70D", x + 7, y, 24, 36, 13, mint, 1, true);
    }
    text(tr(L"Map settings"), x + (compact ? 36 : 12), y, w - 135, 36, 14, changed ? gold : mint, 600);
    if (expanded || changed)
        button(MapReset, x + w - 91, y + 4, 82, 28, tr(L"Reset"), false, 12, 600,
               tr(L"Reset this map's settings"));
    if (!expanded)
        return h;
    auto& v = state.mapValues[mode];
    float leftEdge = x + 12, inner = w - 24;
    auto choices = [&](float row, int a, int b, const Str& first, const Str& second, bool onA, bool onB) {
        float half = (inner - 6) * .5f;
        button(a, leftEdge, row, half, 30, first, onA, 13, 600, {}, true);
        button(b, leftEdge + half + 6, row, half, 30, second, onB, 13, 600, {}, true);
    };
    Str caption = tr(L"Click a value to enter a whole number");
    if (mode == 3) {
        choices(y + 38, Only, DateFilter, tr(L"Sample sites only"), tr(L"Selected date"), state.direct, filter);
        caption = tr(L"Filters also apply to Records");
    } else if (mode == State::Roads) {
        bool direct = state.documentedRoadsOnly();
        choices(y + 38, DialDown, DialUp, tr(L"All evidence"), tr(L"Well located only"), !direct, direct);
        if (extraRoads) {
            if (showItiner)
                choices(y + 74, SingleDate, ReferenceGrid, tr(L"Single-limit emphasis"), tr(L"Cross-period roads"),
                        singleDateRoads, networkReference);
            else if (showHellenistic || showEastern)
                button(ReferenceGrid, leftEdge, y + 74, inner, 30, tr(L"Cross-period roads"), networkReference, 13, 600);
            else
                button(MapReset, leftEdge, y + 74, inner, 30, tr(L"Reset"), false, 13, 600);
            if (directory.modelIndex >= 0)
                choices(y + 110, ModelLayer, BookEntry + directory.modelIndex, tr(L"Modelled roads"),
                        tr(L"Browse models") + L"  ›", modelledRoads, false);
            caption = tr(modelledRoads && direct ? L"Choose All evidence to see modelled roads."
                         : !showItiner && !showHellenistic && !showEastern && !modelledRoads ? L"All road collections are hidden."
                         : modelledRoads ? L"Blue and pink dots show undated models."
                         : waterOverlap       ? L"Faint dots · trace over model water"
                         : networkReference ? L"Pale lines do not establish use in this year."
                                            : L"Time limits do not prove use in a given year.");
        } else
            caption = tr(L"Regional road network unavailable.");
    } else if (category) {
        int k = v[0];
        Str label = k ? tr(themes()[mode].labels[k - 1]) : tr(L"All classes");
        button(DialDown, leftEdge, y + 38, 34, 30, L"‹", false, 18, 600, tr(L"Previous class"), true);
        button(DialEdit, leftEdge + 39, y + 38, inner - 78, 30, label, k != 0, 13, 600, tr(L"Next class"),
               true);
        button(DialUp, leftEdge + inner - 34, y + 38, 34, 30, L"›", false, 18, 600, tr(L"Next class"), true);
        caption = tr(L"Other classes are dimmed");
        if (mode == 14) {
            choices(y + 74, MapSmooth, MapRaw, tr(L"Smooth colours"), tr(L"Source grid"), v[1] != 0, !v[1]);
            caption = tr(L"0.5° cells · colours only are blended");
            if (!v[1])
                caption = tr(L"0.5° cells · original classes");
        }
    } else {
        if (State::hasRange(mode))
            caption = tr(L"Values outside the range are dimmed");
        for (int j = 0; j <= int(dual); ++j) {
            auto d = State::dial(mode, j);
            int value = mode == 4 ? state.contourInterval() : v[j];
            bool focused = edit == 4 + j;
            float row = y + 38 + j * 36;
            float start = leftEdge + inner - 162;
            if (mode == 4) {
                button(MapAuto, leftEdge, row, 60, 30, tr(L"Auto"), !state.contourMetres, 13, 600,
                       tr(L"Follow zoom"), true);
                text(tr(L"Interval"), leftEdge + 64, row, start - leftEdge - 68, 30, 13, white, 600, true);
                caption = tr(L"Dense lines fade · zoom in for detail");
            } else
                text(tr(d.title), leftEdge, row, inner - 165, 30, 13, white, 600);
            Str label = to_wstring(value);
            if (State::hasRange(mode) && value == d.initial)
                label = tr(L"No limit");
            if (mode == 5)
                label += L"°";
            if (mode == 4)
                label += L" m";
            if (focused)
                label = dialDraft + L"|";
            int action0 = DialDown + j * 3;
            button(action0, start, row, 31, 30, L"−", false, 16, 600, tr(L"Decrease"), true);
            button(action0 + 1, start + 35, row, 92, 30, label, focused, 14, 600,
                   tr(L"Type a whole number and press Enter"), true);
            button(action0 + 2, start + 131, row, 31, 30, L"+", false, 16, 600, tr(L"Increase"), true);
        }
    }
    if (editingDial()) {
        int j = edit - 4;
        auto d = State::dial(mode, j);
        if (State::hasRange(mode)) {
            if (j == 0 && v[1] != State::defaults(mode)[1])
                d.high = v[1];
            if (j == 1 && v[0] != State::defaults(mode)[0])
                d.low = v[0];
        }
        caption = tr(dialError ? L"Enter a value in" : L"Allowed range") + L"  " + to_wstring(d.low) + L" … " +
                  to_wstring(d.high);
        button(DialApply, x + w - 82, y + h - 33, 70, 26, tr(L"Apply"), true, 12);
    }
    text(caption, leftEdge, y + h - 34, inner - (editingDial() ? 74 : 0), 27, 12,
         editingDial() && dialError ? 0xffb390 : muted);
    return h;
}
Str themeDate(int i) const {
    if (i == State::Roads)
        return tr(L"Selected year") + L"   " + labelYear(state.year);
    if (i == 4)
        return tr(L"Interval") + L"   " + to_wstring(state.contourInterval()) + L" m   ·   " +
               tr(state.contourMetres ? L"Manual" : L"Auto");
    if (i == 5)
        return tr(L"Light azimuth") + L"  " + to_wstring(state.mapValues[i][0]) + L"°   ·   " +
               tr(L"Light elevation") + L"  " + to_wstring(state.mapValues[i][1]) + L"°";
    if (i == 17)
        return tr(L"Grid radius") + L"   " + to_wstring(state.mapValues[i][0]) + L" km";
    if (i == 14)
        return tr(L"Nearest model") + L"  " +
               to_wstring(state.bp() >= 2500   ? 3000
                          : state.bp() >= 1500 ? 2000
                                               : 1000) +
               L" BP";
    if (i == 8)
        return tr(L"Ocean reference");
    if (i == 9)
        return tr(L"Estimated shores");
    if (i == 10)
        return tr(L"Sea model") + L"  " + to_wstring(500 * state.epoch()) + L" BP";
    if (i >= 11 && i <= 16) {
        if (i != 15 && (!gfx.climateReady || ((i == 12 || i == 16) && !gfx.hasWarm)))
            return tr(L"No local climate grid");
        int span = i == 15 ? 250 : 500;
        double k = i == 15 ? state.forestFrame() : state.climateFrame();
        int a = 3000 - int(floor(k)) * span, b = 3000 - int(ceil(k)) * span;
        return tr(i == 15 ? L"Pollen estimate" : L"Climate model") + L"  " + to_wstring(a) +
               (a == b ? Str{} : L"–" + to_wstring(b)) + L" BP";
    }
    return tr(L"Relief model");
}
// Interpolate the same RGB stops as the shader. Tick positions identify
// the exact numeric breakpoints even when their spacing is nonlinear.
static unsigned keyMix(unsigned a, unsigned b, double fraction) {
    unsigned value = 0;
    for (int k : {0, 8, 16})
        value |= unsigned(lround(lerp(double((a >> k) & 255), double((b >> k) & 255), fraction))) << k;
    return value;
}
unsigned keyClass(int mode, int k, unsigned colour) const {
    int selected = state.mapValues[mode][0];
    if (selected == 0 || selected == k + 1)
        return colour;
    return mode == 7 ? 0x354351 : keyMix(0x303D4B, colour, .22);
}
Str keyRange(int mode) const {
    if (!State::hasRange(mode))
        return {};
    auto v = state.mapValues[mode], defaults = State::defaults(mode);
    bool low = v[0] != defaults[0], high = v[1] != defaults[1];
    if (!low && !high)
        return {};
    auto number = [&](int n) { return mode == 10 ? decimal(n * .01, 2) : to_wstring(n); };
    Str limits = low && high ? number(v[0]) + L" … " + number(v[1])
                 : low       ? L"≥ " + number(v[0])
                             : L"≤ " + number(v[1]);
    return tr(L"Highlighted") + L"   " + limits +
           (mode == 6                 ? L"°"
            : mode == 13              ? L" " + tr(L"mm / year")
            : mode == 15              ? L"%"
            : mode == 8 || mode == 10 ? L" m"
                                      : L" °C");
}
void keyScale(float x, float y, float w, const vector<unsigned>& colours, const vector<Str>& stops, int mode) {
    int n = int(stops.size());
    if (!n || int(colours.size()) != n)
        return;
    float cell = w / n;
    bool discrete = State::hasClass(mode);
    bool limited = State::hasRange(mode) && state.mapValues[mode] != State::defaults(mode);
    // Direct2D interpolates continuously in the same RGB space as the
    // material. Place numerical knots directly above their printed values.
    // Hillshade is a continuous light intensity with no numeric breakpoints.
    if (!discrete) {
        auto at = [&](int j) { return mode == 5 ? x + j * w : x + (j + .5f) * cell; };
        auto paintRamp = [&](bool dim) {
            vector<D2D1_GRADIENT_STOP> palette;
            palette.reserve(n);
            for (int j = 0; j < n; ++j)
                palette.push_back(
                    {(at(j) - x) / w, ColorF(dim ? keyMix(0x303D4B, colours[j], .22) : colours[j])});
            ComPtr<ID2D1GradientStopCollection> stops;
            check(gfx.canvas->CreateGradientStopCollection(palette.data(), UINT(n), D2D1_GAMMA_1_0,
                                                           D2D1_EXTEND_MODE_CLAMP, &stops));
            ComPtr<ID2D1LinearGradientBrush> brush;
            auto props = LinearGradientBrushProperties(Point2F(x, y), Point2F(x + w, y));
            check(gfx.canvas->CreateLinearGradientBrush(props, stops.Get(), &brush));
            gfx.canvas->FillRectangle(RectF(x, y, x + w, y + 13), brush.Get());
        };
        paintRamp(limited);
        if (limited) {
            auto active = state.themeSettings();
            auto position = [&](double value) {
                if (mode == 10)
                    value *= .01; // Sea-level filters use centimetres.
                double lo = stod(stops[0]);
                if (value < lo)
                    return x;
                for (int k = 1; k < n; ++k) {
                    double hi = stod(stops[k]);
                    if (value <= hi)
                        return lerp(at(k - 1), at(k), float((value - lo) / (hi - lo)));
                    lo = hi;
                }
                return x + w;
            };
            float start = active[2] ? position(active[0]) : x;
            float end = active[3] ? position(active[1]) : x + w;
            // An exact or subpixel interval keeps a visible sample, even
            // beyond the final colour stop where the palette saturates.
            if (end - start < 2) {
                start = clamp((start + end) * .5f - 1, x, x + w - 2);
                end = start + 2;
            }
            gfx.canvas->PushAxisAlignedClip(RectF(start, y, end, y + 13), D2D1_ANTIALIAS_MODE_ALIASED);
            paintRamp(false);
            gfx.canvas->PopAxisAlignedClip();
        }
    }
    for (int j = 0; j < n; ++j) {
        float leftEdge = x + j * cell;
        if (discrete)
            box(leftEdge, y, cell + .3f, 13, 0, keyClass(mode, j, colours[j]), 1);
        bool focused = discrete && state.mapValues[mode][0] == j + 1;
        if (mode == 9 && !printing)
            keyText(classConcept(mode, j), tr(stops[j]), leftEdge, y + 14, cell, 22, 12, focused ? gold : white,
                    focused ? 600 : 400, true);
        else
            text(tr(stops[j]), leftEdge - 2, y + 14, cell + 4, 22, 12, focused ? gold : white,
                 focused ? 600 : 400, true);
        if (mode != 1 && discrete)
            keyZone(classConcept(mode, j), leftEdge, y, cell, 36);
    }
}
float themeLegend(float x, float y, bool compact) {
    int i = state.material;
    const auto& t = themes()[i];
    float w = compact ? 330 : width();
    bool missingClimate = (i == 11 || i == 12 || i == 13 || i == 16) &&
                          (!gfx.climateReady || ((i == 12 || i == 16) && !gfx.hasWarm));
    bool missingKey = (i >= 5 && i <= 8) || (i >= 10 && i <= 16);
    Str limit = keyRange(i);
    float h = missingClimate ? 39.f : i == 14 ? 168.f : 81.f;
    int roadRows = state.documentedRoadsOnly() ? 1 : 2;
    const bool hellenicKey = showHellenistic && directory.hellenicIndex >= 0 && roadRows == 2;
    const bool easternKey = showEastern && directory.easternIndex >= 0 && roadRows == 2;
    const bool modelKey = modelledRoads && directory.modelIndex >= 0 && roadRows == 2;
    if (!showItiner) roadRows = 0;
    const bool refKey = networkReference && (showItiner || hellenicKey || easternKey);
    const int extras = showItiner ? 53 : 30;
    if (i == State::Roads)
        h = 38.f + 24 * roadRows + 23 * max(int(!showItiner), int(hellenicKey) + int(easternKey) + int(modelKey)) + (compact ? extras + 23 * refKey : 0);
    float height = h + 34 + (missingKey ? 24 : 0) + (!limit.empty() && !missingClimate ? 23 : 0);
    box(x, y, w, height, 11, base, .96f, true);
    if (compact) {
        hit(x, y, w, height, KeyBackground, tr(L"Open map key"));
        hit(x + w - 64, y + 3, 63, 31, Legend, tr(L"Open map key"));
    }
    keyText(missingClimate ? L"missing" : scaleConcept(i), tr(t.measure), x + 15, y + 6,
            w - (compact ? 80 : 30), 29, 14, gold, 600);
    if (compact)
        text(tr(L"Key") + L"  ›", x + w - 61, y + 6, 56, 29, 13, mint, 600, true);
    if (i == State::Roads) {
        for (int j = 0; j < roadRows; ++j) {
            float v = y + 36 + 24.f * j;
            roadSample(x + 16, v + 12, 47, j);
            keyText(L"roads", tr(t.labels[j]), x + 75, v, w - 90, 24, 13, white, 400, false, 60);
        }
        {
            if (hellenicKey) {
                const float pos = y + 36 + 24.f * roadRows;
                for (int k = 0; k < 3; ++k)
                    line(x + 16 + k * 17, pos + 11, x + 27 + k * 17, pos + 11, HellenicColour, 2.f);
                keyText(L"@road-hellenistic", tr(L"Hellenistic routes"), x + 75, pos, w - 90, 23, 13, white, 400, false, 60);
            }
            if (easternKey) {
                const float pos = y + 36 + 24.f * roadRows + 23.f * hellenicKey;
                for (int k = 0; k < 3; ++k)
                    line(x + 16 + k * 17, pos + 11, x + 27 + k * 17, pos + 11, EasternColour, 2.f);
                keyText(L"@road-east", tr(L"Eastern roads"), x + 75, pos, w - 90, 23, 13, white, 400, false, 60);
            }
            if (modelKey) {
                const float pos = y + 36 + 24.f * roadRows + 23.f * (hellenicKey + easternKey);
                for (int k = 0; k < 7; ++k)
                    dot(x + 17 + k * 7, pos + 11, 1.15f, k < 4 ? ModelColour : SpanColour);
                keyText(L"@road-east-models", tr(L"Modelled roads"), x + 75, pos, w - 90, 23, 13, white, 400, false, 60);
            }
            if (!showItiner && !hellenicKey && !easternKey && !modelKey)
                text(tr(showHellenistic || showEastern ? L"No inferred alignments" : L"All road collections are hidden."),
                     x + 16, y + 36, w - 32, 23, 13, muted, 400);
        }
        if (compact) {
            if (refKey) {
                float v = y + h - extras - 23;
                line(x + 16, v + 11, x + 63, v + 11, RoadUnknown, 1.6f);
                keyText(showItiner ? L"@road-network" : hellenicKey ? L"@road-hellenistic" : L"@road-east", tr(showItiner ? referenceCaption() : L"Cross-period reference"), x + 75, v, w - 90, 23, 13,
                        white, 400, false, 60);
            }
            if (showItiner) keyText(L"@road-appia", tr(L"Via Appia"), x + 15, y + h - 53, 102, 23, 13, mint, 600);
            if (showItiner) keyText(L"@road-coptos", tr(L"Coptos to Myos Hormos"), x + 120, y + h - 53, w - 135, 23, 13, mint,
                    600);
            float cell = (w - 36) / 3;
            button(BookCategory + Gazetteer::Road, x + 12, y + h - 26, cell, 25,
                   tr(L"Compare"), false, 12, 600, {}, true);
            button(BookCategory + NamedRoads, x + 18 + cell, y + h - 26, cell, 25,
                   tr(L"By name"), false, 12, 600, {}, true);
            button(VoyagePicker, x + 24 + 2 * cell, y + h - 26, cell, 25,
                   tr(L"Sea voyages"), false, 12, 600, {}, true);
        }
    } else if (i == 14) {
        for (int j = 0; j < int(t.labels.size()); ++j) {
            float u = x + 16 + (j % 2) * (w - 24) * .5f, v = y + 37 + (j / 2) * 26;
            bool selected = state.mapValues[i][0] == j + 1;
            box(u, v + 5, 12, 12, 3, keyClass(i, j, t.colours[j]), 1);
            keyText(classConcept(i, j), tr(t.labels[j]), u + 20, v, w * .5f - 32, 23, 13,
                    selected ? gold : white, 400, false, 20);
        }
    } else if (!missingClimate) {
        keyScale(x + 15, y + 40, w - 30, t.colours, t.labels, i);
        if (!State::hasClass(i))
            keyZone(scaleConcept(i), x + 15, y + 40, w - 30, 37);
    }
    keyText(missingClimate ? L"missing" : mapConcept(i), themeDate(i), x + 15, y + h, w - 28, 23, 13, mint,
            600);
    h += 24;
    if (!limit.empty() && !missingClimate) {
        keyText(mapConcept(i), limit, x + 15, y + h, w - 28, 22, 13, gold, 600);
        h += 23;
    }
    if (missingKey) {
        box(x + 16, y + h + 6, 11, 11, 2, 0x717A80, 1);
        keyText(i == 7              ? L"flat"
                : i == 8 || i == 10 ? L"outside-marine"
                                    : L"missing",
                tr(i == 7              ? L"Flat or undefined"
                   : i == 8 || i == 10 ? L"Land, inland water or no marine data"
                                       : L"Grey / outside coverage"),
                x + 35, y + h, w - 39, 23, 12, muted, 400, false, 19);
    }
    return height;
}
