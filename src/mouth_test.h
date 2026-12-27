// Included by atlas.cpp. Run against the edition with the lower Yellow
// River corridors and the two inferred tidal margins.
void verifyMouths(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto snap = [&](Str name) { frame(root / (name + L".png")); };
    auto place = [&](double x, double y, double distance) {
        state.camera = {x, y, distance, 0, 0};
        state.camera.bound();
    };
    auto surface = [&](double x, double y, int reference = -1) {
        int wet = 0;
        gfx.heightAt(x, y, reference, &wet);
        return wet;
    };
    struct Outlet {
        const wchar_t* label;
        double x, y, bayX, bayY, seaX, seaY;
    };
    const Outlet tianjin{L"tianjin", 117.370, 39.013, 117.50, 39.00, 118.15, 38.63};
    const Outlet huanghua{L"huanghua", 117.469495, 38.509789, 117.55, 38.43, 118.15, 38.63};
    const Outlet huzi{L"huzi", 119.693, 34.013, 119.78, 34.05, 120.57, 34.05};
    const Outlet lijin{L"lijin", 118.529, 37.572, 118.58, 37.60, 118.92, 38.44};
    int id = directory.find(L"river-66"), change = directory.find(L"change-yellow");
    test(id >= 0 && change >= 0 && !gfx.estuaries.empty(), "River, study and estuary grid present");
    ui.changeLanguage(false, false);
    state.changeYear(-1000);
    place(116.67, 36.48, 970000);
    frame();
    ui.bookArticle(id);
    frame();
    ui.key('F');
    frame();
    test(ui.panel == UI::Trace && ui.traceId == id && ui.traceVisible(), "F tracks the named river");
    if (ui.bookOpen)
        ui.action(UI::BookClose);

    // Walk the directed links the application actually drew. A missing part,
    // an old outlet still active or a detached tail must all fail this check.
    auto route = [&](const Outlet& end) {
        double x = 113.54565, y = 34.97570;
        bool continuous = true, mask = false, possible = false;
        int edges = 0;
        vector<int> active;
        for (int n : gfx.currentPhases) {
            const auto& p = gfx.phases[n];
            if (p.id != L"yellow")
                continue;
            if (!p.mask.empty() && find(p.affected.begin(), p.affected.end(), L"river-66") != p.affected.end())
                mask = true;
            if (!p.links.empty())
                active.push_back(n);
            for (const auto& s : p.links) {
                continuous &= hypot(x - s.x, y - s.y) < 1e-8;
                x = s.a;
                y = s.b;
                possible = s.tentative;
                ++edges;
            }
        }
        log << "Year " << state.year << " segments " << edges << " outlet " << x << " " << y << endl;
        test(mask && edges && continuous, "Connected to the upstream join and replacing river-66");
        test(ui.traceId == id && active == ui.traceDates, "F follows all and only current river phases");
        test(possible && hypot(x - end.x, y - end.y) < 1e-6, "Expected possible outlet");
        test(gfx.formerBay(x, y) && gfx.formerBay(end.seaX, end.seaY) && surface(end.seaX, end.seaY, 1) == 1,
             "Route enters a tidal zone overlapping the reference sea");
    };
    auto at = [&](int year, const Outlet& end, Str image = {}) {
        state.changeYear(year);
        if (image.empty())
            frame();
        else
            snap(image);
        route(end);
    };
    at(-1000, tianjin, L"01-early");
    at(-603, tianjin);
    at(-602, huanghua, L"02-west");
    at(-133, huanghua);
    at(-132, huzi, L"03-southeast");
    at(-110, huzi);
    at(-109, huanghua, L"04-return");
    at(10, huanghua);
    at(11, lijin, L"05-transition");
    auto transition = ui.traceDates;
    at(69, lijin);
    at(70, lijin, L"06-east");
    test(transition != ui.traceDates, "Eastern trunk changes phase without a camera move");
    at(500, lijin);
    test(!gfx.formerBay(116.37, 37.45) && !gfx.formerBay(118.06, 36.79), "Inland controls stay outside");

    auto detail = [&](int year, const Outlet& end) {
        Str name = end.label;
        state.changeYear(year);
        place(end.x, end.y, 42500);
        snap(name + L"-trace");
        route(end);
        const auto& part = gfx.phases[ui.traceDates.back()].links;
        // Probe each centreline vertex on the last 8 km, not just a
        // reference point picked independently of the displayed geometry.
        int channel = 0, tidal = 0, dry = 0;
        double pickX = 0, pickY = 0;
        for (auto it = part.rbegin(); it != part.rend(); ++it) {
            double x = it->x, y = it->y;
            if (UI::separation(x, y, end.x, end.y) > 8000.)
                break;
            int wet = surface(x, y);
            dry += wet == 0;
            if (gfx.formerBay(x, y))
                tidal += wet == 1;
            else if (wet == 3) {
                ++channel;
                pickX = x;
                pickY = y;
            }
        }
        log << "Terminal channel " << channel << " tidal " << tidal << " dry " << dry << endl;
        test(channel && tidal && !dry, "No exposed centreline gap at the tidal crossing");
        test(surface(end.x, end.y) == 1, "Sea takes precedence at the overlapping channel tip");
        auto q = gfx.sectionSample(end.bayX, end.bayY);
        test(gfx.formerBay(end.bayX, end.bayY) && surface(end.bayX, end.bayY) == 1 &&
                 surface(end.bayX, end.bayY, 1) == 0 && q.water && q.known && q.inferred && !isfinite(q.bed),
             "Additional bay has inferred level, no invented bed, and no reference override");
        ui.key(VK_ESCAPE);
        snap(name + L"-surface");
        ui.key('F');
        frame();
        ui.tracePick(pickX, pickY);
        frame();
        bool found = ui.traceId == change || ui.traceId == id;
        for (int k : ui.traceCandidates)
            found |= k == id || k == change;
        test(found, "F can pick the active river corridor at detail scale");
        ui.focusNetwork(id, false);
        frame();
        route(end);
    };
    detail(-850, tianjin);
    detail(-300, huanghua);
    detail(-120, huzi);
    detail(450, lijin);
    auto before = state.camera;
    int x = gfx.width / 2, y = gfx.height / 2;
    ui.down(x, y, false);
    ui.move(x + 68, y + 37);
    ui.up(x + 68, y + 37);
    snap(L"lijin-pan");
    test((state.camera.x != before.x || state.camera.y != before.y) && state.camera.dist == before.dist,
         "Pan retains detail scale");
    route(lijin);
    at(10, huanghua, L"lijin-same-view-before");
    at(11, lijin, L"lijin-same-view-after");
    test(surface(lijin.x, lijin.y) == 1, "Panning and switching phases retain the marine outlet");
    state.changeYear(-1);
    state.play();
    for (int to : {1, 10, 11, 69, 70, 500}) {
        int steps = yearIndex(to) - yearIndex(state.year);
        test(state.tick((steps + .01) / state.rate()) && state.year == to, "Playback reaches requested phase");
        frame();
        route(to <= 10 ? huanghua : lijin);
    }
    test(!state.playing && state.year == 500, "Playback stops at final year");
    log << "Mouth checks complete" << endl;
}
