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
        {L"Natural", L"Estimated surface", {0x234356, 0x789066, 0xB19A69, 0xEDE6DC}, {}, L"", 0},
        {L"Relief", L"Elevation and depth", {0x224268, 0x267A93, 0x709753, 0xB9A062, 0xF0E7D7}, {}, L"", 1},
        {L"Water", L"Water and local change", {0x215B94, 0x4AAFD0, 0xE7D5A0, 0xE89948}, {}, L"", 0},
        {L"Evidence", L"Sites and study areas", {0x566673, 0x7CDBCC, 0xF0D099}, {}, L"", 0},
        {L"Contours",
         L"Elevation (m)",
         {0x497967, 0x87A96C, 0xC3C778, 0xD8AD69, 0xAF7758, 0xF1E9DA},
         {L"0", L"200", L"500", L"1500", L"3000", L"5000"},
         L"The interval follows viewing distance. Every fifth line is heavier. The elevation model cannot "
         L"resolve individual banks, paths or structures.",
         1},
        {L"Hillshade",
         L"Light from northwest",
         {0x223145, 0xF4EDDA},
         {L"Shade", L"Light"},
         L"Relief under a fixed light from the northwest, 45 degrees above the horizon. This is a terrain "
         L"reading aid, independent of season and time of day.",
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
         {0xB4E7DA, 0x66C7C8, 0x329BBF, 0x2463A6, 0x1B3872, 0x101D42},
         {L"0", L"50", L"200", L"1000", L"3000", L"6000"},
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
         L"Nearest BIOME4 class on the original half-degree grid. Rectangular cells are model support. They "
         L"cannot outline ancient fields, forest edges or glaciers.",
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
         L"Sample the height at the centre and eight directions 5 km away. The difference between the highest "
         L"and lowest sample can include submerged ground near a coast.",
         1},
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
void mapStrip(const Theme& t, float x, float y, float w, float h) {
    int count = (int)t.colours.size();
    for (int k = 0; k < count; ++k)
        box(x + w * k / count, y, w / count + .3f, h, 0, t.colours[k], 1);
}
void mapToggle() {
    float cx = min(W * .5f, W - (windowMode.full ? 402 : 326) - 171);
    float x = cx - 153;
    const auto& t = themes()[state.material];
    box(x, 18, 306, 44, 12, mapOpen || hot == MapPicker ? raised : base, .97f, true);
    text(L"\uE81E", x + 9, 18, 32, 44, 17, gold, 1, true);
    text(tr(L"Maps"), x + 44, 18, 57, 44, 14, muted, 600);
    line(x + 95, 30, x + 95, 50, stroke, 1);
    text(tr(t.title), x + 110, 17, 168, 40, 14, white, 600);
    mapStrip(t, x + 110, 53, 80, 2.5f);
    text(mapOpen ? L"\uE70E" : L"\uE70D", x + 267, 18, 33, 44, 14, mint, 1, true);
    hit(x, 18, 306, 44, MapPicker, tr(L"Map menu  /  M"));
}
void drawMaps() {
    constexpr float w = 848, step = 60, cell = 268;
    float x = (W - w) * .5f, y = 72;
    const wchar_t* names[] = {L"Views and water", L"Landforms", L"Climate and vegetation"};
    vector<int> groups[3];
    const auto& catalog = themes();
    int longest = 0;
    for (int i = 0; i < int(catalog.size()); ++i) {
        const auto& t = catalog[i];
        Str match = tr(t.title) + L" " + tr(t.measure) + L" " + t.title + L" " + tr(names[t.group]);
        if (!mapQuery.empty() && lower(match).find(lower(mapQuery)) == Str::npos)
            continue;
        groups[t.group].push_back(i);
        longest = max(longest, (int)groups[t.group].size());
    }
    mapPages = max(1, (longest + 5) / 6);
    mapPage = clamp(mapPage, 0, mapPages - 1);
    int rows = max(1, min(6, longest - mapPage * 6));
    float height = 128 + step * rows;
    box(x - 5, y + 5, w + 10, height + 7, 19, 0x02080d, .36f);
    box(x, y, w, height, 16, 0x101e2a, .995f, true);
    hit(x, y, w, height, None);
    text(tr(L"Choose map"), x + 22, y + 8, 185, 44, 18, white, 600);
    box(x + 203, y + 14, 364, 34, 7, edit == 3 ? active : raised, 1, true);
    text(L"\uE721", x + 212, y + 14, 26, 34, 15, mint, 1, true);
    text(mapQuery.empty() && edit != 3 ? tr(L"Search maps") : mapQuery + (edit == 3 ? L"|" : L""), x + 245,
         y + 14, 278, 34, 14, mapQuery.empty() ? muted : white);
    hit(x + 203, y + 14, 364, 34, MapSearch);
    if (!mapQuery.empty())
        glyph(MapClear, x + 531, y + 14, 35, 34, L"\uE894", tr(L"Clear search"));
    glyph(MapPicker, x + w - 51, y + 13, 35, 34, L"\uE711", tr(L"Close"));
    if (mapPages > 1) {
        glyph(MapEarlier, x + 624, y + 13, 34, 34, L"\uE76B", tr(L"Previous maps"));
        text(to_wstring(mapPage + 1) + L" / " + to_wstring(mapPages), x + 660, y + 13, 61, 34, 13, muted, 600,
             true);
        glyph(MapLater, x + 723, y + 13, 34, 34, L"\uE76C", tr(L"Next maps"));
    }
    matchedMaps.clear();
    for (int g = 0; g < 3; ++g) {
        float u = x + 16 + (cell + 6) * g;
        text(tr(names[g]), u + 8, y + 58, cell - 42, 26, 13, mint, 600);
        text(to_wstring(groups[g].size()), u + cell - 36, y + 58, 34, 26, 13, pale, 600, true);
        for (int j = 0; j < 6 && j + mapPage * 6 < (int)groups[g].size(); ++j) {
            int i = groups[g][j + mapPage * 6], id = Layer + i;
            matchedMaps.push_back(i);
            float v = y + 91 + j * step;
            auto& t = catalog[i];
            bool on = state.material == i;
            box(u, v, cell, 55, 8, on ? active : hot == id ? 0x253d4d : 0x192b38, 1, on);
            mapStrip(t, u + 11, v + 14, 39, 27);
            text(tr(t.title), u + 61, v + 5, cell - 80, 23, 14, on ? gold : white, 600);
            text(tr(t.measure), u + 61, v + 26, cell - 68, 23, 12, on ? white : muted);
            if (on)
                text(L"\uE73E", u + cell - 29, v + 6, 26, 20, 13, gold, 1, true);
            hit(u, v, cell, 55, id);
        }
    }
    if (!longest)
        text(tr(L"No maps found"), x, y + 88, w, 49, 15, muted, 600, true);
    text(tr(L"Map selection stays on this view"), x + 23, y + height - 35, w - 48, 31, 12, muted);
}
Str themeDate(int i) const {
    if (i == 4) {
        double d = state.camera.dist;
        return tr(L"Interval") + L"   " +
               to_wstring(d < 60000     ? 50
                          : d < 250000  ? 100
                          : d < 1000000 ? 250
                          : d < 4000000 ? 500
                                        : 1000) +
               L" m";
    }
    if (i == 17)
        return tr(L"5 km radius");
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
float themeLegend(float x, float y, bool compact) {
    int i = state.material;
    const auto& t = themes()[i];
    float w = compact ? 330 : width();
    float height = i == 14 ? 238.f : 141.f;
    box(x, y, w, height, 11, base, .96f, true);
    if (compact)
        hit(x, y, w, height, Legend, tr(L"Open map key"));
    text(tr(t.measure), x + 15, y + 6, w - 72, 29, 14, gold, 600);
    if (compact)
        text(tr(L"Key") + L"  ›", x + w - 61, y + 6, 56, 29, 13, mint, 600, true);
    int count = (int)t.labels.size();
    if (i == 14) {
        for (int j = 0; j < count; ++j) {
            float u = x + 16 + (j % 2) * (w - 24) * .5f, v = y + 37 + (j / 2) * 26;
            box(u, v + 5, 12, 12, 3, t.colours[j], 1);
            text(tr(t.labels[j]), u + 20, v, w * .5f - 32, 23, 13, white);
        }
    } else {
        mapStrip(t, x + 15, y + 41, w - 30, 13);
        float cell = (w - 30) / count;
        for (int j = 0; j < count; ++j)
            text(tr(t.labels[j]), x + 15 + j * cell - 2, y + 55, cell + 4, 22, 12, white, 400, true);
    }
    text(themeDate(i), x + 15, y + height - 60, w - 28, 25, 13, mint, 600);
    if (i == 7 || i == 8 || i == 10 || (i >= 11 && i <= 16)) {
        box(x + 16, y + height - 28, 11, 11, 2, 0x717a80, 1);
        text(tr(i == 7 ? L"Flat or undefined" : L"Grey / outside coverage"), x + 35, y + height - 35, w - 39,
             25, 12, muted);
    } else
        text(coordinate(state.camera.x, state.camera.y), x + 15, y + height - 35, w - 20, 25, 13, muted);
    return height;
}
