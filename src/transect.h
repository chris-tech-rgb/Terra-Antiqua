// Geodesic A-B tool. Unlike the quick profile, both ends are geographic
// positions. The ordinate is in metres, independent of vertical exaggeration.
struct Station {
    double x = 0, y = 0;
    Renderer::SectionSample value{};
};
vector<Station> cut;
int cutIndex = 0;
bool cutArmed = true, cutInvalid = false;
double cutLength = 0, cutDatum = NAN;
float plotLeft = 0, plotWidth = 1;
void clearCut() {
    sampled = {};
    cut.clear();
    cutLength = 0;
    cutDatum = NAN;
    cutArmed = true;
    cutIndex = 0;
    cutInvalid = false;
    scroll = 0;
}
void placeCut(double x, double y) {
    cutInvalid = false;
    if (cut.size() != 1) {
        clearCut();
        cut.push_back({x, y});
        return;
    }
    double ax = cut[0].x, ay = cut[0].y;
    double metres = separation(ax, ay, x, y), angle = metres / Earth;
    if (metres < 1 || angle > 3.14159) {
        cutInvalid = true;
        return;
    }
    cutLength = metres;
    auto v = [](double x, double y) {
        return V3{cos(x * Rad) * cos(y * Rad), sin(x * Rad) * cos(y * Rad), sin(y * Rad)};
    };
    V3 a = v(ax, ay), b = v(x, y);
    // At most two samples per chart pixel. This is a display budget, not a resolution claim.
    int n = clamp(int(ceil(metres / 30)), 96, 512);
    for (int i = 1; i < n; i++) {
        double f = double(i) / n;
        V3 p = a * sin((1 - f) * angle) + b * sin(f * angle);
        cut.push_back({atan2(p.y, p.x) / Rad, atan2(p.z, hypot(p.x, p.y)) / Rad});
    }
    sampled = {};
    cut.push_back({x, y});
    cutIndex = n / 2;
    cutArmed = false;
    scroll = 0;
}
static Str lengthLabel(double m) {
    return m >= 1000 ? decimal(m * .001, m >= 100000 ? 1 : 2) + L" km" : decimal(m, 0) + L" m";
}
void cutCursor() {
    cutIndex = int(round(clamp((mx - plotLeft) / plotWidth, 0.f, 1.f) * float(cut.size() - 1)));
}
array<int, 5> sampled{};
void paintCut() {
    array<int, 5> now{state.year, state.variant, state.ridgeChoice, int(state.direct),
                      int(gfx.drainageVisible())};
    bool refresh = sampled != now;
    sampled = now;
    float a = 0, b = 0;
    bool connected = false;
    for (int i = 0; i < int(cut.size()); i++) {
        auto& s = cut[i];
        if (refresh)
            s.value = gfx.sectionSample(s.x, s.y);
        float u, v;
        bool ok = gfx.camera.project(s.x, s.y, gfx.heightAt(s.x, s.y) * state.gain, u, v);
        if (ok) {
            u /= scale;
            v /= scale;
            if (connected) {
                line(a, b, u, v, 0x091722, 3, .82f);
                line(a, b, u, v, white, 1.2f, .91f);
            }
            a = u;
            b = v;
        }
        connected = ok;
    }
    for (int i : {0, int(cut.size()) - 1, cutIndex}) {
        if (cut.empty() || (cut.size() == 1 && i != 0))
            break;
        auto& s = cut[i];
        float u, v;
        if (!gfx.camera.project(s.x, s.y, gfx.heightAt(s.x, s.y) * state.gain, u, v))
            continue;
        u /= scale;
        v /= scale;
        dot(u, v, 6, base);
        dot(u, v, 3.8f, i == cutIndex ? gold : mint);
        if (i == 0 || i == int(cut.size()) - 1) {
            box(u - 11, v - 30, 22, 21, 6, base);
            text(i ? L"B" : L"A", u - 11, v - 30, 22, 21, 13, mint, 600, true);
        }
    }
}
Str sampleOrigin(int s) {
    static const wchar_t* origins[] = {L"Reference terrain",
                                       L"Mount Etna",
                                       L"Aegean Sea",
                                       L"Tyre",
                                       L"Pharos",
                                       L"Pearl River",
                                       L"Mobile Bay",
                                       L"Canopic mouth",
                                       L"Nile delta",
                                       L"Mount Olympus",
                                       L"Santorini",
                                       L"Mobile Bay",
                                       L"Ravenna plain",
                                       L"Lago Menor",
                                       L"SGU shoreline",
                                       L"Pre-dam survey proxy",
                                       L"Longmu Co",
                                       L"Lop Nur",
                                       L"Bodélé",
                                       L"Caspian Sea",
                                       L"Lake Fucino",
                                       L"Portus",
                                       L"Kameni",
                                       L"Greenland",
                                       L"Rhine delta",
                                       L"Yellow River",
                                       L"Dated channel"};
    return tr(origins[clamp(s, 0, int(size(origins)) - 1)]);
}
void cutPanel() {
    constexpr unsigned aqua = 0x68c5ff, guessed = 0xb0d0bb, rock = 0xe3b473;
    if (cut.size() < 2) {
        title(tr(cut.empty() ? L"Click the globe to set A." : L"Click B to finish the section."));
        if (!cut.empty())
            para(L"A   " + coordinate(cut[0].x, cut[0].y), mint);
        para(tr(L"Click two places on the globe. Drag to move between them. The shortest arc stays in place as "
                L"the year changes."),
             muted);
        if (cutInvalid)
            para(tr(L"Use distinct endpoints away from opposite poles."), gold);
        command(CutReset, tr(L"Start again"));
        command(Close, tr(L"Exit section"));
        return;
    }
    float x = left(), w = width();
    text(L"A  —  B    " + lengthLabel(cutLength), x, top, w - 100, 24, 17, white, 600);
    text(labelYear(state.year), x + w - 104, top, 104, 24, 14, gold, 600, true);
    top += 33;
    int n = int(cut.size()) - 1;
    double lo = 1e7, hi = -1e7;
    auto include = [&](double h) {
        if (isfinite(h)) {
            lo = min(lo, h);
            hi = max(hi, h);
        }
    };
    bool anyBed = false, anyGap = false, anyGuess = false;
    for (auto& p : cut) {
        auto& q = p.value;
        if (q.known)
            include(q.z);
        else
            anyGap = true;
        if (!q.water)
            include(q.ref);
        if (q.water && isfinite(q.bed)) {
            include(q.bed);
            anyBed = true;
        }
        anyGuess |= q.water && q.inferred;
    }
    if (lo > hi) {
        lo = 0;
        hi = 1;
    }
    double pad = max(.75, (hi - lo) * .095);
    lo -= pad;
    hi += pad;
    bool locked = isfinite(cutDatum);
    if (locked) {
        lo = cutDatum - 25;
        hi = cutDatum + 25;
    }
    double spacing = cutLength / n;
    plotLeft = x + 49;
    plotWidth = w - 57;
    float bottom = top + 146;
    box(x, top, w, 176, 9, 0x091722, 1);
    auto px = [&](int i) { return plotLeft + plotWidth * i / n; };
    auto fy = [&](double z) { return bottom - float(132 * (z - lo) / (hi - lo)); };
    for (int j = 0; j <= 3; j++) {
        double z = lerp(lo, hi, j / 3.);
        float y = fy(z);
        line(plotLeft, y, x + w - 7, y, stroke, .8f);
        text(decimal(z, hi - lo < 8 ? 1 : 0), x + 1, y - 9, 47, 18, 11, muted, 400, true);
    }
    text(L"m", x + 4, top + 22, 20, 16, 10, pale);
    text(L"A   0", plotLeft, bottom + 3, 65, 22, 11, mint);
    text(lengthLabel(cutLength / 2), px(n / 2) - 44, bottom + 3, 88, 22, 11, muted, 400, true);
    text(lengthLabel(cutLength) + L"  B", x + w - 91, bottom + 3, 86, 22, 11, mint, 400, true);
    for (int i = 0; i <= n; i++) {
        auto& q = cut[i].value;
        if (!i)
            gfx.canvas->PushAxisAlignedClip(RectF(plotLeft, top + 13, x + w - 6, bottom + 1),
                                            D2D1_ANTIALIAS_MODE_ALIASED);
        float at = px(i);
        if (!q.known)
            line(at, top + 11, at, bottom, 0x646e78, plotWidth / n + .1f, .42f);
        if (q.water && q.known && isfinite(q.bed) && q.bed <= q.z)
            line(at, fy(q.z), at, fy(q.bed), aqua, plotWidth / n + .25f, .22f);
        if (!i)
            continue;
        auto& p = cut[i - 1].value;
        float prev = px(i - 1);
        if (!p.water && !q.water && isfinite(p.ref) && isfinite(q.ref))
            line(prev, fy(p.ref), at, fy(q.ref), rock, 3.6f, .9f);
        if (q.water && p.water && isfinite(q.bed) && isfinite(p.bed) && q.site == p.site)
            line(prev, fy(p.bed), at, fy(q.bed), rock, 1.45f);
        if (!p.known || !q.known || p.water != q.water)
            continue;
        if (q.water && (q.site != p.site || q.src != p.src || abs(p.z - q.z) > .35))
            continue;
        if (q.water && q.inferred && i % 6 > 3)
            continue;
        line(prev, fy(p.z), at, fy(q.z), q.water ? (q.inferred ? guessed : aqua) : mint, 2);
    }
    auto& station = cut[cutIndex];
    auto& v = station.value;
    gfx.canvas->PopAxisAlignedClip();
    float cross = px(cutIndex);
    line(cross, top + 5, cross, bottom, gold, 1.2f);
    if (v.known && v.z >= lo && v.z <= hi)
        dot(cross, fy(v.z), 3.8f, gold);
    hit(plotLeft, top, plotWidth, 173, CutInspect, tr(L"Drag along the profile to inspect a sample"));
    top += 183;
    auto key = [&](float dx, unsigned c, Str t) {
        line(x + dx, top + 10, x + dx + 14, top + 10, c, 2.3f);
        text(t, x + dx + 20, top, 147, 20, 12, muted);
    };
    key(0, mint, tr(L"Ground"));
    key(171, aqua, tr(L"Model level"));
    top += 20;
    key(0, rock, tr(anyBed ? L"Reference / bed" : L"Reference DEM"));
    if (anyGuess)
        key(171, guessed, tr(L"Inferred water"));
    else if (anyGap)
        key(171, pale, tr(L"Unknown level"));
    top += 28;
    button(CutMinus, x, top, 30, 29, L"−", false, 16, 600, {}, true);
    button(CutPlus, x + w - 30, top, 30, 29, L"+", false, 16, 600, {}, true);
    text(L"A + " + lengthLabel(spacing * cutIndex) + L"    ·    " + coordinate(station.x, station.y), x + 32,
         top, w - 64, 29, 12, white, 600, true);
    top += 34;
    Str h = v.known ? decimal(v.z, 1) + L" m" : tr(L"Unknown level");
    para((v.src == 7 ? tr(L"Lake extent unknown")
          : v.water  ? tr(v.inferred ? L"Inferred water" : L"Water surface")
                     : tr(L"Ground")) +
             L"    " + h,
         v.known ? mint : gold, 15, 600);
    if (v.water)
        para(isfinite(v.bed) ? tr(v.bedInferred ? L"Scenario floor" : L"Bed reference") + L"    " +
                                   decimal(v.bed, 1) + L" m"
                             : tr(L"Bed elevation unknown"),
             muted, 13);
    else if (isfinite(v.ref))
        para(tr(L"Reference DEM") + L"    " + decimal(v.ref, 1) + L" m", rock, 13);
    if (locked || v.known) {
        button(CutRange, x, top, w, 28, tr(locked ? L"Show full height range" : L"Lock to sample height ±25 m"),
               locked, 13, 600, {}, true);
        top += 34;
    }
    button(CutReset, x, top, 162, 32, tr(L"New section"), false, 13, 600, {}, true);
    button(CutFlip, x + 170, top, w - 170, 32, tr(L"Reverse A and B"), false, 13, 600, {}, true);
    top += 45;
    tag(sampleOrigin(v.site) + L"   ·   " + tr(L"Sample spacing") + L" " + lengthLabel(spacing));
    if (v.detail)
        para(tr(L"Local grid spacing, about") + L" " + lengthLabel(v.detail), muted, 13);
    if (v.site == 13)
        para(tr(L"Lake levels use a local 3810 m reference. The bed comes from basin soundings. Dates select "
                L"core-based means."),
             muted, 13);
    else if (v.site == 16)
        para(tr(L"Shore heights relative to 5004 m are transferred to a 5010 m lake grid. The older bed is "
                L"unknown."),
             muted, 13);
    else if (v.site == 14)
        para(tr(L"The local sea is the display zero. Inland water levels are approximate."), muted, 13);
    else if (v.site == 23)
        para(tr(L"Ice surface change is sampled at 50-year steps. Ice thickness is not shown."), muted, 13);
    else if (v.site == 17 || v.site == 18 || v.site == 19 || v.site == 20)
        para(tr(L"Water is a period scenario in metres on the local terrain grid. The physical shore and "
                L"outlet may differ."),
             muted, 13);
    else if (v.src == 2)
        para(tr(L"Model sea level relative to the reference surface. A local tide is not resolved."), muted,
             13);
    else if (v.src == 8)
        para(tr(L"Channel height follows relief. Water stage and depth are not measured."), muted, 13);
    para(tr(L"Metres above the map datum. Gold shows reference relief or a supported bed. Terrain includes "
            L"selected engineering corrections. Local datums may differ."),
         muted, 12);
    para(tr(L"Grey strips mark missing surfaces. Blank beds have no supported depth. Narrow channels and low "
            L"divides can fall between samples."),
         muted, 12);
    para(L"A   " + coordinate(cut.front().x, cut.front().y) + L"\nB   " +
             coordinate(cut.back().x, cut.back().y),
         pale, 12);
    command(Close, tr(L"Exit section"));
}
