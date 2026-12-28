// Full seasonal and dated-water edition. The hidden test owns both settings
// files. Never read or update the desktop user's display or language choices.
void verifyOverlays(fs::path root) {
    fs::create_directories(root);
    if (!fs::is_empty(root)) {
        auto parent = root;
        for (int n = 2; !fs::create_directory(root = parent / (L"run-" + to_wstring(n))); ++n) {
        }
    }
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* message) {
        log << (ok ? "PASS " : "FAIL ") << message << endl;
        ensure(ok, message);
    };
    test(!IsWindowVisible(gfx.hwnd) && gfx.hasFloe && !gfx.estuaries.empty(),
         "Hidden full-edition overlay verification");
    const auto originalFile = overlayPreference, originalIceFile = seaIcePreference;
    overlayPreference = root / L"layers.txt";
    seaIcePreference = root / L"sea-ice.txt";
    const bool language = chinese;
    const float dpi = ui.testDpi;
    const auto defaults = gfx.layers;
    test(defaults.snow && defaults.vegetation && !defaults.contours && !defaults.isobaths &&
             !defaults.highlight && !defaults.spacing && gfx.showSeaIce,
         "Fresh display defaults");
    auto alternative = defaults;
    alternative.snow = alternative.vegetation = false;
    alternative.contours = alternative.isobaths = alternative.highlight = true;
    // Simulate a pre-overlay installation with an explicit sea ice preference.
    ofstream(seaIcePreference) << "off\n";
    gfx.layers = alternative;
    loadSeaIce();
    loadOverlays();
    test(!gfx.showSeaIce && gfx.layers == defaults, "Upgrade respects the independent sea ice file");
    ofstream(overlayPreference) << "corrupt settings\n";
    gfx.layers = alternative;
    loadOverlays();
    test(!gfx.showSeaIce && gfx.layers == defaults, "Unreadable layer settings use safe defaults");

    auto path = [&](const Str& name) { return root / (name + (chinese ? L"-zh.png" : L"-en.png")); };
    auto draw = [&](const Str& name = L"") {
        frame(name.empty() ? fs::path() : path(name));
        ensure(!ui.cueOverflow && ui.hintShown('T') && ui.hintShown('F') && ui.hintShown('L'),
               "Globe shortcuts remain available in overlay verification");
    };
    auto resize = [&](int w, int h, float factor) {
        ui.testDpi = factor;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE) != FALSE,
               "Set hidden viewport size");
        draw();
        test(!IsWindowVisible(gfx.hwnd) && gfx.width == w && gfx.height == h, "Hidden viewport size");
    };
    auto visible = [&](int id) -> const UI::Button* {
        for (auto& b : ui.buttons)
            if (b.action == id && b.h >= 16 && b.x >= 0 && b.y >= 0 && b.x + b.w <= ui.W + .1f &&
                b.y + b.h <= ui.H + .1f)
                return &b;
        return nullptr;
    };
    auto scroll = [&](int steps) {
        ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale), int((ui.panelY + ui.panelH / 2) * ui.scale),
                 steps);
        draw();
    };
    auto click = [&](int id) {
        if (ui.panel == UI::Names && !visible(id)) {
            scroll(16);
            for (int n = 0; n < 14 && !visible(id) && ui.scroll < ui.maxScroll; ++n)
                scroll(-1);
        }
        const auto* b = visible(id);
        if (!b)
            log << "Missing action " << id << " offset " << ui.scroll << endl;
        ensure(b != nullptr, "Overlay control reachable by clicking or scrolling");
        int x = int((b->x + b->w * .5f) * ui.scale), y = int((b->y + b->h * .5f) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
        draw();
    };
    auto snapshot = [&]() {
        const auto& c = state.camera;
        return make_tuple(make_tuple(c.x, c.y, c.dist, c.tilt, c.heading, state.gain),
                          make_tuple(state.year, state.march, state.fractions, state.playing, state.material,
                                     state.selected, state.direct, state.contourMetres, state.mapValues),
                          make_tuple(gfx.showDrainage, gfx.showSeaIce, ui.nameBits, ui.oceanBits, ui.platesOn,
                                     ui.plateText, ui.portNames, ui.waterworkNames, ui.evidenceNames(), chinese));
    };
    const int switches[] = {UI::SnowSwitch, UI::VegetationSwitch, UI::ContourSwitch, UI::DepthSwitch,
                            UI::HighlightSwitch};
    auto selected = [&](int bits) {
        auto expected = defaults;
        if (bits & 1)
            expected.snow = false;
        if (bits & 2)
            expected.vegetation = false;
        expected.contours = (bits & 4) != 0;
        expected.isobaths = (bits & 8) != 0;
        expected.highlight = (bits & 16) != 0;
        return expected;
    };
    auto reload = [&]() {
        auto expected = gfx.layers;
        gfx.layers = expected == defaults ? alternative : defaults;
        loadOverlays();
        ensure(gfx.layers == expected, "Reload recovers the exact selection and contour spacing");
    };
    auto choose = [&](int bits, const Str& menu = L"") {
        const auto previous = snapshot();
        const auto goal = selected(bits);
        int current = 0;
        for (int n = 0; n < 32; ++n)
            if (gfx.layers == selected(n))
                current = n;
        ensure(gfx.layers == selected(current), "Starting combination uses automatic intervals");
        click(UI::NameMenu);
        ensure(ui.panel == UI::Names, "Aa opens map labels");
        click(UI::OverlayTab);
        for (int i = 0; i < 5; ++i) {
            if (!((bits ^ current) & (1 << i)))
                continue;
            click(switches[i]);
            current ^= 1 << i;
            if (!(gfx.layers == selected(current) && previous == snapshot())) {
                auto now = snapshot();
                log << "Switch " << switches[i] << " matched " << (gfx.layers == selected(current))
                    << " camera " << (get<0>(previous) == get<0>(now)) << " time/map "
                    << (get<1>(previous) == get<1>(now)) << " names " << (get<2>(previous) == get<2>(now))
                    << endl;
            }
            ensure(gfx.layers == selected(current) && previous == snapshot(),
                   "An individual display switch leaves unrelated settings untouched");
            reload();
        }
        if (!menu.empty()) {
            scroll(-16);
            draw(menu);
        }
        click(UI::Close);
        test(ui.panel == UI::Closed && snapshot() == previous && gfx.layers == goal,
             "Map layer selection and persistence");
    };
    // This is the shader's material classification before the UI pass.
    // The flip/discard swap chain does not guarantee back-buffer
    // contents after Present. Read both colour and classification here.
    auto pixels = [&](bool mask) {
        gfx.probeCoverage = mask;
        gfx.draw(ui.shift());
        check(gfx.canvas->EndDraw(), "Overlay water-mask readback");
        auto result = gfx.readback(false);
        // The swap chain uses alpha-ignore. Match capture() on that byte.
        for (auto& value : result)
            value |= 0xff000000u;
        gfx.probeCoverage = false;
        check(gfx.chain->Present(1, 0), "Overlay mask presentation");
        return result;
    };
    auto station = [&]() {
        int wet = 0;
        double x = state.camera.x, y = state.camera.y, z = gfx.heightAt(x, y, -1, &wet);
        return make_tuple(z, wet, gfx.packAt(x, y, false), gfx.packAt(x, y, true));
    };

    resize(1000, 670, 1.f);
    choose(31, L"small");
    loadSeaIce();
    test(!gfx.showSeaIce, "Changing five display layers preserves the earlier sea ice preference");
    click(UI::NameMenu);
    click(UI::OverlayTab);
    click(UI::SeaIceSwitch);
    click(UI::Close);
    ui.key('L');
    ui.key('R');
    ui.key(VK_SPACE);
    draw();
    test(gfx.showSeaIce && gfx.layers == alternative && state.playing,
         "Sea ice, L, R and playback independent");
    choose(0);
    ui.key(VK_SPACE);
    ui.key('R');
    ui.key('L');
    draw();
    test(!state.playing && gfx.layers == defaults, "Layer changes preserve the playback state");

    struct SceneCase {
        const wchar_t* id;
        double x, y, distance;
        int year, bits;
        bool march;
    };
    const SceneCase cases[] = {{L"north-march", -99, 48, 1650000, -1000, 1, true},
                               {L"north-september", -99, 48, 1650000, -1000, 1, false},
                               {L"south-march", -71.7, -47.5, 1380000, 500, 1, true},
                               {L"south-september", -71.7, -47.5, 1380000, 500, 1, false},
                               {L"dateline", 179.9, 66.5, 1350000, 1, 1, true},
                               {L"vegetation", -62.3, -4, 3150000, -300, 2, false},
                               {L"caspian", 48.56, 46.06, 191000, -300, 16, false},
                               {L"bohai", 117.47, 38.51, 218000, -300, 16, true},
                               {L"lop", 90.55, 40.25, 235000, -700, 16, false},
                               {L"land", 142.0, 39.7, 528000, 1, 4, false},
                               {L"depth", 142.0, 39.7, 528000, 1, 8, false},
                               {L"both", 142.0, 39.7, 528000, 1, 12, false},
                               {L"lake-depth", 51.4, 41.3, 115000, 1, 8, false},
                               {L"detail", 141.86, 39.31, 38000, 500, 12, false},
                               {L"overview", 29.4, 35.2, 15300000, -1000, 12, true},
                               {L"polar", -50, -77, 2250000, 1, 31, false},
                               {L"wrap", -179.9, 59, 2700000, 1, 12, true}};
    resize(1366, 768, 1.f);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, "Requested language available");
        for (auto& site : cases) {
            log << "Camera " << site.x << " " << site.y << " " << site.distance << " year " << site.year
                << " March " << site.march << " selection " << site.bits << endl;
            state.changeYear(site.year);
            state.camera = {site.x, site.y, site.distance, 0, 0};
            state.camera.bound();
            draw();
            click(site.march ? UI::MonthMarch : UI::MonthSeptember);
            Str prefix = site.id;
            draw(prefix + L"-base");
            const auto depth = gfx.readback(true);
            const auto colour = pixels(false);
            const auto control = pixels(false);
            size_t repeated = 0;
            for (size_t i = 0; i < colour.size(); ++i)
                repeated += colour[i] != control[i];
            log << "Unchanged repeat differences " << repeated << endl;
            const auto sample = station();
            const auto mask = pixels(true);
            const auto before = snapshot();
            choose(site.bits);
            draw(prefix + L"-changed");
            test(gfx.readback(true) == depth && sample == station() && before == snapshot(),
                 "Depth, station elevation, water class, climate and pose retained");
            if (prefix == L"lake-depth")
                test(colour == pixels(false), "No marine depth lines on an inland sea");
            if (prefix == L"land" || prefix == L"depth" || prefix == L"vegetation" ||
                prefix == L"north-march" || prefix == L"bohai" || prefix == L"lop")
                test(colour != pixels(false), "Visible overlay effect");
            test(pixels(true) == mask, "Same channel and water coverage at every screen pixel");
            if (prefix == L"bohai" || prefix == L"both") {
                exportPng(path(prefix + L"-export"));
                draw();
                click(UI::Legend);
                draw(prefix + L"-key");
                click(UI::Close);
            }
            choose(0);
            draw(prefix + L"-restored");
            test(gfx.readback(true) == depth && sample == station() && before == snapshot(),
                 "Original map restored");
            auto restored = pixels(false);
            size_t changed = 0;
            int maximum = 0;
            for (size_t i = 0; i < colour.size(); ++i)
                if (colour[i] != restored[i]) {
                    if (!changed)
                        log << "First difference x " << i % gfx.width << " y " << i / gfx.width << " " << hex
                            << colour[i] << " " << restored[i] << dec << endl;
                    ++changed;
                    for (int shift : {0, 8, 16})
                        maximum = max(maximum,
                                      abs(int((colour[i] >> shift) & 255) - int((restored[i] >> shift) & 255)));
                }
            log << "Restored RGB differences " << changed << " maximum " << maximum << endl;
            // Allow one 8-bit quantization step per colour channel. Do
            // not tolerate any change in the water mask or depth buffer.
            test(maximum <= 1, "Restored RGB within one quantization step");
        }
        choose(31, L"menu");
        click(UI::Legend);
        draw(L"key");
        scroll(-4);
        draw(L"key-scroll");
        click(UI::Close);
        exportPng(path(L"export"));
        draw();
        test(gfx.layers == alternative, "Map key and PNG preserve the selected layers");
        choose(0);
    }

    resize(1920, 1080, 1.5f);
    state.contourMetres = 250;
    choose(31, L"large");
    click(UI::NameMenu);
    click(UI::OverlayTab);
    click(UI::OverlaySpacing);
    draw(L"spacing");
    reload();
    test(gfx.layers.spacing > 0 && state.contourMetres == 250,
         "Overlay spacing independent of the dedicated contour interval");
    click(UI::Close);
    const auto all = gfx.layers;
    resize(1366, 768, 1.f);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        state.camera = {142, 39.7, 528000, 0, 0};
        state.changeYear(1);
        draw();
        const auto depth = gfx.readback(true);
        const auto sample = station();
        for (int mode = 0; mode < State::MapCount; ++mode) {
            ui.action(UI::Layer + mode);
            draw(Str(L"mode-") + (mode < 10 ? L"0" : L"") + to_wstring(mode));
            test(state.material == mode && chinese == zh && gfx.layers == all && state.contourMetres == 250 &&
                     gfx.readback(true) == depth && station() == sample,
                 "Thematic change preserves geometry, reported values and display settings");
        }
        ui.key('1');
        draw();
        click(UI::MonthMarch);
        ui.key(VK_LEFT);
        draw();
        test(state.year == -1 && state.march && gfx.layers == all, "Cross-era step keeps overlay state");
        ui.key(VK_RIGHT);
        click(UI::MonthSeptember);
        test(state.year == 1 && !state.march && gfx.layers == all, "Both months retain the chosen layers");
    }
    state.camera = {29, 35, 15300000, 0, 0};
    draw(L"globe");
    test(gfx.layers == all && !IsWindowVisible(gfx.hwnd), "Globe overlay test stayed hidden");
    ui.changeLanguage(language, false);
    ui.testDpi = dpi;
    seaIcePreference = originalIceFile;
    overlayPreference = originalFile;
    log << "Overlay verification complete" << endl;
}
