#pragma once
// All controls are drawn in logical pixels on the same Direct2D swap-chain surface.
struct Tour {
    Str title, caption;
    Pose pos;
    float gain;
    int date;
    Str record;
};
const vector<Tour> tours{
    {L"Mount Etna", L"Volcanic relief  /  Sicily", {14.996, 37.749, 14600, 64, 338}, 1.5f, 0, {}},
    {L"Latmian Gulf", L"Delta growth  /  300 BCE", {27.32, 37.565, 47500, 47, 325}, 2, -300, L"miletus"},
    {L"Northeast Greenland",
     L"Ice surface  /  31 model steps",
     {-21.65, 80.35, 96000, 61, 252},
     1.5f,
     -1000,
     {}},
    {L"Ravenna plain", L"Buried land  /  1000 BCE & 100 CE", {11.95025, 44.39975, 5800, 70, 30}, 30, -1000, {}},
    {L"Mobile Bay",
     L"Three coastal scenarios  /  3500–2300 BP",
     {-87.98, 30.263, 31500, 36, 5},
     30,
     -700,
     L"mobile"},
    {L"Tyre", L"Two island outlines  /  332 BCE", {35.201, 33.272, 6600, 38, 335}, 3, -332, L"tyre"},
    {L"Pearl River", L"Estuary  /  550 BCE", {113.31, 22.28, 62000, 40, 347}, 2, -550, L"pearl"},
    {L"Pharos", L"Island chain  /  331 BCE", {29.87, 31.196, 10200, 38, 0}, 2, -331, L"pharos"},
    {L"Nile delta", L"Channels and wetlands  /  100 BCE", {30.97, 31.2, 235000, 28, 12}, 3, -100, L"nile"},
    {L"Canopic mouth", L"River mouth  /  500 BCE", {30.26, 31.34, 44000, 35, 0}, 2, -500, L"canopic"},
    {L"Gulf of Ephesus", L"Delta growth  /  300 BCE", {27.312, 37.965, 19500, 40, 0}, 2, -300, L"ephesus"},
    {L"Santorini", L"Volcanic caldera  /  Aegean", {25.42, 36.4, 19800, 56, 20}, 2, 0, {}},
    {L"Mount Olympus", L"Mountain slopes  /  Greece", {22.36, 40.085, 22000, 62, 285}, 1.5f, 0, {}},
    {L"Lago Menor", L"Titicaca  /  30 lake levels", {-69.00875, -16.5004167, 32000, 38, 340}, 3, -800, {}},
    {L"Norrtalje Bay", L"Swedish coastal uplift  /  15 stages", {18.78, 59.78, 20500, 32, 9}, 3, -950, {}},
    {L"Second Cataract", L"Nile valley before impoundment", {31.30625, 21.91264, 16400, 43, 338}, 3, 0, {}},
    {L"Longmu Co", L"Tibetan shoreline alternatives", {80.46, 34.61, 21800, 40, 326}, 2.5f, -267, {}}};
struct Source {
    Str status, title, period, grid, limits, rights, url;
};
vector<Source> sources;
void loadSources() {
    sources.clear();
    Str name = chinese ? L"sources.zh.tsv" : L"sources.tsv";
    if (!fs::exists(dataRoot / name))
        name = L"sources.tsv";
    if (fs::exists(dataRoot / name))
        rows(name, 7, [](auto& a) { sources.push_back({a[0], a[1], a[2], a[3], a[4], a[5], a[6]}); });
    auto extra = reconstruction / (chinese ? L"sources.zh.tsv" : L"sources.tsv");
    if (!fs::exists(extra))
        extra = reconstruction / L"sources.tsv";
    if (fs::exists(extra))
        rows(extra.wstring(), 7,
             [](auto& a) { sources.push_back({a[0], a[1], a[2], a[3], a[4], a[5], a[6]}); });
    auto current = researchRoot / L"edition-sources.tsv";
    if (fs::exists(current))
        rows(current.wstring(), 7,
             [](auto& a) { sources.push_back({a[0], a[1], a[2], a[3], a[4], a[5], a[6]}); });
}
struct UI {
    enum Action {
        None,
        Start,
        Rate,
        Year,
        Era,
        Prev,
        Next,
        Slider,
        ExportMap,
        MonthMarch,
        MonthSeptember,
        Compare,
        Settings,
        Explore,
        Library,
        Legend,
        KeyBackground,
        Home,
        In,
        Out,
        TiltUp,
        TiltDown,
        North,
        Hide,
        Close,
        Back,
        Find,
        Clear,
        Only,
        DateFilter,
        Language,
        Gain,
        ResetGain,
        GoDate,
        URL,
        Variant,
        Older,
        Younger,
        Read,
        Focus,
        PriorPage,
        NextPage,
        Section,
        Screen,
        ExitApp,
        RiverVisibility,
        NameMenu,
        NamesAll,
        NamesNone,
        MapPicker,
        MapSearch,
        MapClear,
        MapEarlier,
        MapLater,
        MapControls,
        MapReset,
        MapSmooth,
        MapRaw,
        MapAuto,
        DialDown,
        DialEdit,
        DialUp,
        DialDown2,
        DialEdit2,
        DialUp2,
        DialApply,
        HarbourNames = 75,
        PlateSwitch = 77,
        OceanMenu,
        OceanAll,
        OceanGroup = 120,
        OceanMap = 131,
        GroupName = 80,
        TraceTool = 90,
        CutTool,
        CutReset,
        CutFlip,
        CutMinus,
        CutPlus,
        CutInspect,
        TraceClear,
        TraceBack,
        TraceView,
        CutRange = 150,
        SeaIceSwitch = 151,
        SnowSwitch = 152,
        VegetationSwitch,
        ContourSwitch,
        DepthSwitch,
        HighlightSwitch,
        OverlaySpacing,
        SettlementSwitch,
        SettlementPlanSwitch,
        TraceRow = 40000,
        Layer = 100,
        Tab = 160,
        Tour0 = 200,
        Place = 1000,
        Paper = 10000,
        Marker = 20000
    };
    enum Panel {
        Closed,
        Tours,
        Places,
        Sources,
        Options,
        Key,
        Site,
        Study,
        Point,
        Case,
        Names,
        Trace,
        Transect
    };
    struct Button {
        float x, y, w, h;
        int action;
        Str hint;
        int roadPart = -1;
        bool footprint = false;
        bool has(float a, float b) const { return a >= x && a < x + w && b >= y && b < y + h; }
    };
    static constexpr unsigned gold = 0xf0d099, white = 0xf1f5f7, muted = 0xa6b7c3, pale = 0x8299aa,
                              mint = 0x7cdbcc, base = 0x101d29, stroke = 0x344653, raised = 0x20313f,
                              active = 0x2c4552;
    float W = 0, H = 0, scale = 1, mx = -1, my = -1, px = 0, py = 0, scroll = 0, maxScroll = 0, trackX = 0,
          trackW = 0;
    float panelX = 20, panelY = 80, panelW = 372, panelH = 0, clipTop = 0, clipBottom = 0, top = 0;
    double ax = 0, ay = 0, gx = 0, gy = 0;
    vector<Button> buttons;
    Panel panel = Closed;
    int hot = 0, drag = 0, edit = 0, currentSource = 0, currentTour = -1, reading = -1;
    bool moved = false, animating = false, hidden = false, ce = false, filter = false, invalid = false;
    Str query, typed, hint;
    int hoveredRoadYear = 0;
#include "labels.h"
    struct WaterReading {
        double x, y, radius;
        int start, end;
        Str en, note, zh, local, link;
    };
    vector<WaterReading> readings;
    Str readingLink;
    void load() {
        auto h = reconstruction / L"hydro-notes.tsv";
        if (fs::exists(h))
            rows(h.wstring(), 10, [&](auto& a) {
                WaterReading item{stod(a[0]), stod(a[1]), stod(a[2]), stoi(a[3]), stoi(a[4]),
                                  a[5],       a[6],       a[7],       a[8],       a[9]};
                ensure(item.start && item.end && item.end >= item.start && item.link.starts_with(L"https://"),
                       "Invalid river or lake reference");
                readings.push_back(std::move(item));
            });
        loadSources();
        checkData();
        directory.load();
        loadNames();
        groupDirectory();
    }
    bool enabled(int i) const {
        static const int ids[] = {0, 1, -1, -1, -1, 2, 4, 3, 7, 6, 1, 9, 8};
        if (i == 13)
            return !gfx.bed.empty();
        if (i == 14)
            return gfx.hasBaltic;
        if (i == 15)
            return !gfx.survey.empty();
        if (i == 16)
            return !gfx.plateau.empty();
        if (i == 2)
            return hasIce;
        if (i == 3)
            return hasPlain;
        if (i == 4)
            return hasBay;
        return available[ids[i]] && (tours[i].record.empty() || byId.contains(tours[i].record));
    }
    double shift() { return 0; }
    ID2D1SolidColorBrush* ink(unsigned col, float alpha = 1) {
        gfx.brush->SetColor(ColorF(col, alpha));
        return gfx.brush.Get();
    }
    void box(float x, float y, float w, float h, float r, unsigned c = base, float a = .945f,
             bool edge = false) {
        auto rect = RoundedRect(RectF(x, y, x + w, y + h), r, r);
        gfx.canvas->FillRoundedRectangle(rect, ink(c, a));
        if (edge)
            gfx.canvas->DrawRoundedRectangle(rect, ink(stroke, .88f), .85f);
    }
    void dot(float x, float y, float r, unsigned c, bool hollow = false, float a = 1) {
        auto ell = Ellipse(Point2F(x, y), r, r);
        if (hollow)
            gfx.canvas->DrawEllipse(ell, ink(c, a), 1.65f);
        else
            gfx.canvas->FillEllipse(ell, ink(c, a));
    }
    void line(float x, float y, float x2, float y2, unsigned c, float w = 1, float a = 1) {
        gfx.canvas->DrawLine(Point2F(x, y), Point2F(x2, y2), ink(c, a), w);
    }
    IDWriteTextFormat* font(int size, int weight) {
        auto& f = gfx.fonts[{size, weight}];
        if (!f) {
            auto family = weight == 1 ? L"Segoe MDL2 Assets" : weight == 2 ? L"Georgia" : L"Segoe UI";
            check(gfx.write->CreateTextFormat(
                family, nullptr, weight == 600 ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, float(size), L"en-US", &f));
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        return f.Get();
    }
    void (*checkDisplay)(const Str&)=nullptr;
    void text(const Str& s, float x, float y, float w, float h, int size = 14, unsigned c = white,
              int weight = 400, bool center = false) {
        if (s.empty() || w <= 0)
            return;
        if(checkDisplay)checkDisplay(s);
        auto f = font(size, weight);
        f->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
        gfx.canvas->DrawText(s.c_str(), (UINT)s.size(), f, RectF(x, y, x + w, y + h), ink(c),
                             D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    float paragraph(const Str& s, float x, float y, float w, int size = 14, unsigned c = white,
                    int weight = 400) {
        auto f = font(size, weight);
        ComPtr<IDWriteTextLayout> layout;
        check(gfx.write->CreateTextLayout(s.c_str(), (UINT)s.size(), f, w, 10000, &layout));
        layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        DWRITE_TEXT_METRICS metric;
        layout->GetMetrics(&metric);
        gfx.canvas->DrawTextLayout(Point2F(x, y), layout.Get(), ink(c));
        return ceilf(metric.height);
    }
    void hit(float x, float y, float w, float h, int id, Str note = L"", int roadPart = -1) {
        if (clipBottom > 0) {
            h = min(h + y, clipBottom) - max(y, clipTop);
            y = max(y, clipTop);
        }
        if (h > 0)
            buttons.push_back({x, y, w, h, id, note, roadPart});
    }
    void button(int id, float x, float y, float w, float h, Str s, bool on = false, int size = 14,
                int weight = 600, Str note = {}, bool outline = false) {
        if (on || hot == id || outline)
            box(x, y, w, h, 7, on ? active : hot == id ? raised : base, 1, outline);
        text(s, x, y, w, h, size, on ? gold : hot == id ? white : 0xd6e0e7, weight, true);
        hit(x, y, w, h, id, note);
    }
    void glyph(int id, float x, float y, float w, float h, const wchar_t* s, Str hint, bool on = false) {
        button(id, x, y, w, h, s, on, 16, 1, hint);
    }
    float testDpi = 0;
    bool composing = false;
    void setup() {
        W = float(gfx.width);
        H = float(gfx.height);
        float dpi = testDpi > 0 ? testDpi : float(GetDpiForWindow(gfx.hwnd)) / 96.f;
        scale = min({W / 1190.f, H / 730.f, max(1.35f, dpi)});
        W /= scale;
        H /= scale;
        gfx.canvas->SetTransform(Matrix3x2F::Scale(scale, scale));
    }
    void splash() {
        gfx.canvas->BeginDraw();
        gfx.canvas->Clear(ColorF(0x050c13));
        setup();
        text(L"Terra Antiqua", 0, H / 2 - 50, W, 50, 34, white, 2, true);
        text(tr(L"Loading terrain and imagery…"), 0, H / 2 + 6, W, 26, 14, mint, 400, true);
        gfx.canvas->EndDraw();
        gfx.chain->Present(1, 0);
    }
#include "key_links.h"
#include "map_menu.h"
#include "reference.h"
#include "shortcuts.h"
    bool exportRequested = false, printing = false;
    void toolbar() {
        bool brand = W >= 1380;
        if (state.camera.dist < 4000000)
            box(17, 18, brand ? 211.f : 44.f, 44, 12, base, .85f);
        gfx.drawBrand(scale);
        if (brand)
            text(L"Terra Antiqua", 66, 15, 210, 48, 24, white, 2);
        float tx = brand ? 236.f : 69.f;
        box(tx, 16, 277, 48, 12, base, .96f, true);
        toolButton(TraceTool, tx + 5, 117, tr(L"Water flow"), 'F', panel == Trace);
        toolButton(CutTool, tx + 124, 148, tr(L"Terrain section"), 'T', panel == Transect);
        const float controls = windowMode.full ? 106.f : 50.f;
        float x = W - 16 - controls - 10 - 258;
        mapToggle(tx + 289, x - 140);
        box(x - 128, 16, 118, 48, 12, bookOpen ? active : hot == BookToggle ? raised : base, .95f, true);
        text(tr(L"Directory"), x - 123, directoryKeys() ? 19.f : 16.f, 108, directoryKeys() ? 21.f : 48.f, 14,
             bookOpen ? gold : white, 600, true);
        if (directoryKeys())
            keycap(x - 120, 39, 102, L"Ctrl+F  " + tr(L"Find"), 'F', true, 11, true);
        hit(x - 128, 16, 118, 48, BookToggle, tr(L"Directory"));
        box(x, 16, 258, 48, 12, base, .95f, true);
        button(Explore, x + 5, 23, 88, 34, tr(L"Explore"),
               panel == Tours || panel == Places || panel == Site || panel == Case);
        button(Library, x + 95, 23, 82, 34, tr(L"Sources"), panel == Sources || panel == Study);
        glyph(Legend, x + 178, 23, 36, 34, L"\uE897", tr(L"Map key"), panel == Key);
        glyph(Settings, x + 217, 23, 36, 34, L"\uE713", tr(L"Settings"), panel == Options);
        x += 268;
        box(x, 16, controls, 48, 12, base, .95f, true);
        auto windowButton = [&](int id, float start, float width, const wchar_t* icon, Str cap, int key,
                                Str note) {
            if (hot == id)
                box(start + 3, 19, width - 6, 42, 8, id == ExitApp ? 0x723b37 : raised);
            text(icon, start, 19, width, 22, 14, white, 1, true);
            keycap(start + 3, 39, width - 6, cap, key, false, 11, true);
            hit(start, 16, width, 48, id, note);
        };
        windowButton(Screen, x, 50, windowMode.full ? L"\uE73F" : L"\uE740", L"F11", VK_F11,
                     tr(windowMode.full ? L"Exit full screen  /  F11" : L"Full screen  /  F11"));
        if (windowMode.full) {
            line(x + 50, 27, x + 50, 53, stroke);
            windowButton(ExitApp, x + 50, 56, L"\uE8BB", L"Alt+F4", VK_F4,
                         tr(L"Close Terra Antiqua  /  Alt+F4"));
        }
        x = (bookOpen ? bookX() - 10 : W - 16) - 96;
        float y = (H - 300) * .5f;
        bool names = panel == Names || nameBits || oceanBits ||
                     (humanVisible() && anyHumanChoice()) || (physicalVisible() && platesOn);
        box(x, y - 56, 96, 48, 10, hot == NameMenu ? raised : names ? active : base, .96f, true);
        text(L"Aa", x, y - 54, 96, 22, 16, names ? gold : white, 600, true);
        text(tr(L"Map labels"), x, y - 33, 96, 21, 12, white, 600, true);
        hit(x, y - 56, 96, 48, NameMenu);
        box(x, y, 96, 258, 12, base, .96f, true);
        auto nav = [&](int id, float dy, const wchar_t* icon, const wchar_t* label, int k, const wchar_t* cap) {
            if (hot == id)
                box(x + 4, y + dy, 88, 34, 7, raised);
            text(icon, x + 6, y + dy, globeKeys() ? 24.f : 84.f, 34, 15, white, 1, true);
            if (globeKeys())
                keycap(x + 33, y + dy + 7.5f, 56, cap, k, false, 11);
            hit(x + 4, y + dy, 88, 34, id, tr(label));
        };
        nav(Home, 4, L"\uE774", L"Globe", VK_HOME, L"Home");
        line(x + 10, y + 41, x + 86, y + 41, stroke);
        nav(In, 45, L"\uE710", L"Zoom in", VK_OEM_PLUS, L"+ = Num+");
        nav(Out, 81, L"\uE738", L"Zoom out", VK_OEM_MINUS, L"− Num−");
        if (globeKeys()) {
            markKey(VK_ADD);
            markKey(VK_SUBTRACT);
        }
        line(x + 10, y + 119, x + 86, y + 119, stroke);
        nav(TiltUp, 123, L"\uE70E", L"Tilt towards horizon", VK_UP, L"↑");
        text(decimal(state.camera.tilt, 0) + L"°", x, y + 157, 96, 21, 12, gold, 600, true);
        nav(TiltDown, 178, L"\uE70D", L"Tilt down", VK_DOWN, L"↓");
        line(x + 10, y + 215, x + 86, y + 215, stroke);
        button(North, x + 4, y + 219, 88, 34, tr(L"North up"), false, 13, 600, tr(L"North up  /  overhead"));
        box(x, y + 266, 96, 48, 10, hot == ExportMap ? raised : base, .96f, true);
        text(L"PNG", x, y + 268, 96, canExportKey() ? 21.f : 44.f, 13, white, 600, true);
        if (canExportKey())
            keycap(x + 10, y + 289, 76, L"Ctrl+E", 'E', true, 11, true);
        hit(x, y + 266, 96, 48, ExportMap, tr(L"Export map"));
    }
    void timeline() {
        float w = min(gfx.hasFloe ? 1074.f : 922.f, W - 170), x = (W - w) / 2, y = H - 100;
        box(x, y, w, 62, 15, base, .97f, true);
        const float play = x + (globeKeys() ? 27 : 51);
        dot(play, y + 31, 15, hot == Start ? 0xffe3b2 : gold);
        text(state.playing ? L"\uE769" : L"\uE768", play - 19, y + 12, 38, 38, 14, 0x172734, 1, true);
        if (globeKeys())
            keycap(x + 50, y + 21.5f, 42, tr(L"Space"), VK_SPACE, false, 11);
        hit(x + 6, y + 10, 91, 42, Start, tr(state.playing ? L"Pause" : L"Play"));
        button(Rate, x + 99, y + 13, 68, 36, to_wstring(state.rate()) + tr(L" yr/s"), false, 13, 600,
               tr(L"Change playback speed"));
        line(x + 172, y + 16, x + 172, y + 46, stroke);
        auto step = [&](int id, float dx, const wchar_t* cap, int key, const wchar_t* symbol, Str tip) {
            if (globeKeys()) {
                keycap(x + dx + 3, y + 21.5f, 24, cap, key);
                hit(x + dx, y + 13, 30, 36, id, tip);
            } else
                glyph(id, x + dx, y + 13, 30, 36, symbol, tip);
        };
        step(Prev, 180, L"\u2190", VK_LEFT, L"\uE76B", tr(L"Previous year"));
        box(x + 216, y + 13, 118, 36, 7, invalid ? 0x783f34 : edit == 1 ? active : raised);
        float number = x + (chinese ? 275 : 216), era = x + (chinese ? 216 : 275);
        text(edit == 1 ? typed + L"|" : to_wstring(abs(state.year)), number, y + 12, 59, 36, 18, white, 600,
             true);
        hit(number, y + 13, 59, 36, Year, tr(L"Enter year, then press Enter"));
        button(Era, era, y + 13, 59, 36, tr((edit == 1 ? ce : state.year > 0) ? L"CE" : L"BCE"), false, 13, 600,
               tr(L"Switch era"));
        step(Next, 340, L"\u2192", VK_RIGHT, L"\uE76C", tr(L"Next year"));
        if (gfx.hasFloe) {
            Str tip =
                tr(gfx.seaIceVisible()
                       ? L"Typical ice and snow in Natural Earth. The year and the water boundary stay fixed."
                       : L"Typical month. Sea ice cover is hidden. The year and water boundary stay fixed.");
            button(MonthMarch, x + 376, y + 13, 59, 36, tr(L"March"), state.march, 12, 600, tip);
            button(MonthSeptember, x + 440, y + 13, 87, 36, tr(L"September"), !state.march, 12, 600, tip);
        }
        trackX = x + (gfx.hasFloe ? 546 : 390);
        trackW = x + w - 185 - trackX;
        float end = trackX + trackW, thumb = trackX + trackW * yearIndex(state.year) / 1499.f;
        line(trackX, y + 23, end, y + 23, stroke, 3);
        line(trackX, y + 23, thumb, y + 23, gold, 3);
        for (int i = 0; i <= 15; i++) {
            float a = trackX + i * trackW / 15;
            line(a, y + 28, a, y + (i % 5 ? 31 : 34), muted, 1, .65f);
        }
        dot(thumb, y + 23, 9, gold, false, .19f);
        dot(thumb, y + 23, 5.3f, gold);
        text(labelYear(-1000), trackX - 3, y + 34, 110, 19, 11, muted, 600);
        text(labelYear(1), trackX + trackW * 1000 / 1499 - 40, y + 34, 80, 19, 11, muted, 600, true);
        text(labelYear(500), end - 66, y + 34, 86, 19, 11, muted, 600, true);
        hit(trackX - 9, y + 5, trackW + 18, 52, Slider);
        int other = state.bookmark == state.year ? (state.year == -1000 ? 500 : -1000) : state.bookmark;
        const Str swapped = L"\u21c4 " + labelYear(other);
        const float cw = cueWidth(swapped, 12), start = x + w - 85 - (cw + (globeKeys() ? 30 : 0)) * .5f;
        box(x + w - 158, y + 13, 146, 36, 8, hot == Compare ? raised : base, 1, true);
        if (globeKeys())
            keycap(start, y + 21.5f, 22, L"C", 'C');
        paintCaption(swapped, start + (globeKeys() ? 30 : 0), y + 13, cw, 36, 12, white);
        hit(x + w - 158, y + 13, 146, 36, Compare, tr(L"Swap dates"));
        if (invalid) {
            box(x + 100, y - 42, 268, 34, 7, 0x723829, 1);
            text(tr(L"Enter 1–1000 BCE or 1–500 CE"), x + 100, y - 42, 268, 34, 13, white, 600, true);
        }
    }
    void pins() {
        if (!evidenceNames())
            return;
        vector<pair<float, float>> used;
        auto pin = [&](int i) {
            auto& r = records[i];
            bool here = r.covers(state.year);
            if (!includeSite(i))
                return;
            float u, v;
            if (!gfx.camera.project(r.x, r.y, gfx.heightAt(r.x, r.y) * state.gain, u, v))
                return;
            u /= scale;
            v /= scale;
            if (i != state.selected) {
                for (auto [a, b] : used)
                    if (abs(a - u) < 12 && abs(b - v) < 12)
                        return;
                used.emplace_back(u, v);
            }
            bool chosen = i == state.selected;
            unsigned color = (r.a == 0 && r.b == 0) || !here ? pale : r.direct ? mint : gold;
            dot(u, v, chosen ? 8 : 5.2f, 0x08131d, false, .88f);
            dot(u, v, chosen ? 5 : 3.6f, color, !r.direct);
            if (chosen)
                dot(u, v, 11, white, true);
            hit(u - 9, v - 9, 18, 18, Marker + i, r.title);
        };
        if (state.selected >= 0)
            pin(state.selected);
        for (int j = 1; j >= 0; j--)
            for (int i = 0; i < (int)records.size(); i++)
                if (state.selected != i && records[i].covers(state.year) == bool(j))
                    pin(i);
    }
    void info() {
        if (state.material >= 4 && panel == Closed) {
            float h = themeLegend(20, 82, true);
            mapControls(20, 82 + h + 6, 330, true);
            return;
        }
        if (state.material == 0 && state.camera.dist > 3000000 && !state.direct && state.gain == 1) {
            if (panel == Closed)
                mapControls(20, 82, 315, true);
            return;
        }
        if (panel != Closed) {
            if (state.camera.dist > 3000000)
                return;
            Str s = tr(L"Sea model") + L"   " + to_wstring(500 * state.epoch()) + L" BP";
            if (hasIce && iceBox.contains(state.camera.x, state.camera.y))
                s = tr(L"Ice model") + L"   ·   " + to_wstring(gfx.iceIdx * 50) + tr(L" years before 2000");
            if (state.history() == 2)
                s = tr(L"Buried surface model") + L"  ~" + labelYear(state.historyIndex() == 1 ? -1000 : 100);
            if (state.history() == 1)
                s = state.historyIndex() ? tr(L"Mobile Bay  /  scenario") + L"   ·   " + variantName()
                                         : tr(L"Mobile Bay  /  control");
            if (int local = activeRegion(state.camera.x, state.camera.y))
                s = waterCaption(local);
            if (gfx.maskIndex())
                s = tr(L"Generalised coast") + L"   ·   " + labelYear(state.year);
            s += L"    /    " + decimal(state.gain, 1) + L"×";
            box(W - 386, H - 143, 366, 30, 8, base, .9f);
            text(s, W - 378, H - 143, 350, 30, 13, mint, 600, true);
            return;
        }
        float x = 20, y = 82;
        int lines = state.material == 3 ? 4 : state.material == 2 ? 3 : 2;
        box(x, y, 315, 36 + 22.f * lines, 11, base, .92f, true);
        hit(x, y, 315, 36 + 22.f * lines, KeyBackground, tr(L"Map key"));
        hit(x + 248, y + 3, 63, 31, Legend, tr(L"Open map key"));
        x += 15;
        y += 8;
        Str head = state.direct ? tr(L"Sites only")
                                : tr(L"Sea model") + L"   " + to_wstring(state.epoch() * 500) + L" BP";
        ConceptId topic = state.direct ? L"sample-site" : L"relative-sea";
        int local = activeRegion(state.camera.x, state.camera.y);
        if (local && state.camera.dist < 900000) {
            head = tr(L"Local reconstruction");
            topic = local == 13   ? L"@change-titicaca"
                    : local == 14 ? L"@change-baltic"
                    : local == 16 ? L"@change-longmu"
                                  : L"study-water";
        }
        Str interpretation;
        if (state.camera.dist < 1250000) {
            auto& cam = state.camera;
            for (auto& item : gfx.historicalLakes)
                if (item.box.contains(cam.x, cam.y) &&
                    (item.mode == L"harbour" ||
                     (item.includes(state.year) && !item.grid.empty() &&
                      item.grid[item.box.index(cam.x, cam.y, item.width, item.height)] != SHRT_MIN))) {
                    bool harbour = directory.find(L"port-" + item.id) >= 0;
                    topic = harbour ? L"harbour-basin" : L"lake-stage";
                    head = tr(harbour ? L"Harbour scenario" : L"Lake scenario");
                    interpretation = tr(L"No dated shoreline in this window");
                    if (item.includes(state.year)) {
                        if (item.mode == L"highstand")
                            head = tr(L"Highstand scenario");
                        if (item.mode == L"reference") {
                            topic = L"inferred-water";
                            head = tr(L"Approximate water margin");
                            interpretation = tr(L"Unknown shore · terrain proxy");
                            break;
                        }
                        if (item.unknown()) {
                            topic = L"unknown-water";
                            head = tr(L"Lake extent unknown");
                            interpretation = tr(L"No water or dry-bed inference");
                            break;
                        }
                        if (item.possible()) {
                            topic = L"inferred-water";
                            head = tr(L"Possible lake extent");
                            interpretation = tr(L"Grey-green · inferred water") + L"  " +
                                             labelYear(item.start) + L" – " + labelYear(item.end);
                            break;
                        }
                        if (item.exposed) {
                            topic = L"exposed-bed";
                            head = tr(L"Exposed bed scenario");
                        } else
                            head += L"   ·   " + decimal(item.level, 1) + L" m";
                        interpretation = labelYear(item.start) + L" – " + labelYear(item.end);
                        break;
                    }
                }
            if (!state.direct && gfx.drainageVisible() && interpretation.empty())
                for (int ph : gfx.currentPhases) {
                    auto& p = gfx.phases[ph];
                    if (p.mask.empty() || !p.box.contains(cam.x, cam.y) ||
                        !p.mask[p.box.index(cam.x, cam.y, p.w, p.h)])
                        continue;
                    topic = L"rivers";
                    head = tr(L"Indicative route");
                    interpretation =
                        tr(L"Water phases") + L"   ·   " + labelYear(p.start) + L" – " + labelYear(p.end);
                    int lo = p.start, hi = p.end;
                    for (auto& q : gfx.phases)
                        if (q.id == p.id) {
                            if (q.includes(state.year)) {
                                lo = max(lo, q.start);
                                hi = min(hi, q.end);
                            }
                            if (q.end < state.year)
                                lo = max(lo, fromIndex(yearIndex(q.end) + 1));
                            if (q.start > state.year)
                                hi = min(hi, fromIndex(yearIndex(q.start) - 1));
                        }
                    interpretation = tr(L"Water phases") + L"   ·   " + labelYear(lo) + L" – " + labelYear(hi);
                    break;
                }
        }
        if (gfx.formerBay(state.camera.x, state.camera.y)) {
            topic = L"tidal-flats";
            head = tr(L"Possible tidal water and flats");
            interpretation = tr(L"Grey-green · inferred water");
        }
        keyText(topic, head, x, y, 228, 22, 13, gold, 600);
        text(tr(L"Key") + L"  ›", x + 238, y, 53, 22, 13, muted, 600);
        y += 25;
        auto row = [&](ConceptId id, Str s, unsigned c = white) {
            keyText(id, s, x, y, 290, 22, 13, c);
            y += 22;
        };
        if (state.material == 3) {
            dot(x + 5, y + 11, 4, mint);
            keyText(L"sample-site", tr(L"Sample site"), x + 18, y, 118, 22, 13, mint, 400, false, 18);
            if (!state.direct) {
                dot(x + 147, y + 11, 4, gold, true);
                keyText(L"study-area", tr(L"Study area"), x + 160, y, 129, 22, 13, gold, 400, false, 18);
            }
            y += 22;
            row(L"dating", tr(filter ? L"Undated record" : L"Grey • other dates or undated"), muted);
        }
        if (state.material == 2)
            row(L"relative-sea", tr(L"Blue • lower    Orange • higher"), mint);
        if (!interpretation.empty())
            row(topic, interpretation, mint);
        else if (local && state.camera.dist < 900000)
            row(topic, waterCaption(local), mint);
        else if (calderaBox.contains(state.camera.x, state.camera.y) && state.camera.dist < 90000)
            row(L"@change-kameni", kameniLabel(), mint);
        else if (gfx.maskIndex())
            row(L"study-water", tr(L"Generalised coast") + L"   ·   " + labelYear(state.year), mint);
        else if (state.history() == 1)
            row(L"@change-place-mobile",
                state.historyIndex() ? tr(L"Mobile Bay  /  scenario") : tr(L"Mobile Bay  /  control"), mint);
        else if (state.history() == 2)
            row(L"@change-ravenna",
                tr(L"Buried surface model") + L"  ~" + labelYear(state.historyIndex() == 1 ? -1000 : 100),
                mint);
        else if (hasIce && iceBox.contains(state.camera.x, state.camera.y))
            row(L"@change-greenland",
                tr(L"Ice model") + L"   ·   " + to_wstring(gfx.iceIdx * 50) + tr(L" years before 2000"), mint);
        else
            row(L"surface", tr(L"Estimated land cover and sea"), muted);
        row(L"coordinates",
            coordinate(state.camera.x, state.camera.y) + L"    ·    " + decimal(state.gain, 1) + L"×", muted);
        mapControls(20, 82 + 36 + 22.f * lines + 6, 315, true);
    }
    void paint() {
        setup();
        buttons.clear();
        clipBottom = 0;
        shownKeys.fill(false);
        cueOverflow = false;
        if (hidden) {
            paintRoads();
            paintVoyage();
            keyStrip();
            return;
        }
        if (panel == Point)
            profile(true);
        if (panel == Transect)
            paintCut();
        if (panel == Trace)
            paintTrace();
        bookActions.clear();
        // During navigation both layers share one instanced pass, in map order.
        // At rest and for export keep the original full-precision D2D strokes.
        const bool batch = inMotion() && showPersonRoutes && showPeople && humanVisible() && !footprints.empty();
        paintRoads(batch);
        paintPersonRoutes(batch);
        if (batch)
            gfx.drawStrokes();
        paintNames();
        pins();
        paintPorts();
        paintSettlements();
        paintVoyage();
        paintFootprints();
        bookPin();
        info();
        voyageList();
        personList();
        toolbar();
        timeline();
        if (panel != Closed)
            drawer();
        if (bookOpen)
            bookDrawer();
        if (mapOpen)
            drawMaps();
        keyStrip();
        hoverPerson();
        if (hot >= RoadArchive && hot < RoadArchive + 32000 && hoveredRoadYear != state.year)
            hint.clear();
        if (enlarged < 0 && !hint.empty() && !drag && !edit && !mapOpen) {
            float w = min(370.f, max(110.f, float(hint.size()) * (chinese ? 14.2f : 7.4f) + 24));
            float x = clamp(mx - w / 2, 6.f, W - w - 6), y = my > H - 100 ? my - 46 : my + 23;
            box(x, y, w, 30, 7, 0x263848, 1, true);
            text(hint, x + 8, y, w - 16, 30, 13, white, 400, true);
        }
    }
#include "profile.h"
#include "transect.h"
#include "connections.h"
#include "drawer.h"
#include "input.h"
} ui;
