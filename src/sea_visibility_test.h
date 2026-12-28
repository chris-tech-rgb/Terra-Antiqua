// Full seasonal edition, verification window only. Paired captures use the
// same pose and month. The North Sea in September is a zero-ice control.
void verifySeaVisibility(fs::path root) {
    fs::create_directories(root);
    if (!fs::is_empty(root)) {
        auto base = root;
        for (int n = 2; !fs::create_directory(root = base / (L"run-" + to_wstring(n))); ++n) {
        }
    }
    const auto originalPreference = seaIcePreference;
    seaIcePreference = root / L"sea-ice.txt";
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* message) {
        log << (ok ? "PASS " : "FAIL ") << message << endl;
        ensure(ok, message);
    };
    test(!IsWindowVisible(gfx.hwnd) && gfx.hasFloe, "Hidden verification window with seasonal data");
    test(gfx.showSeaIce && !fs::exists(seaIcePreference), "New session defaults to visible ice");
    const bool language = chinese;
    loadSeaIce();
    test(gfx.showSeaIce, "Missing preference keeps sea ice enabled");
    ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1366, 768, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) !=
               FALSE,
           "Resize hidden verification view");
    auto image = [&](const Str& name) { return root / (name + (chinese ? L"-zh.png" : L"-en.png")); };
    auto draw = [&](const Str& name = L"") { frame(name.empty() ? fs::path() : image(name)); };
    auto click = [&](int id) {
        for (const auto& b : ui.buttons) {
            if (b.action != id || b.h < 12)
                continue;
            int x = int((b.x + b.w * .5f) * ui.scale), y = int((b.y + b.h * .5f) * ui.scale);
            ui.down(x, y, false);
            ui.up(x, y);
            return;
        }
        log << "Missing control " << id << endl;
        ensure(false, "Expected a visible control");
    };
    auto snapshot = [&]() {
        auto& c = state.camera;
        return make_tuple(make_tuple(c.x, c.y, c.dist, c.tilt, c.heading, state.gain),
                          make_tuple(state.year, state.fractions, state.playing, state.march, state.material,
                                     state.direct, state.mapValues, state.contourMetres, state.selected),
                          make_tuple(gfx.showDrainage, ui.nameBits, ui.oceanBits, ui.platesOn, ui.plateText,
                                     ui.evidenceNames(), ui.portNames, ui.waterworkNames, chinese));
    };
    auto toggle = [&](bool expected, bool inspect) {
        auto before = snapshot();
        click(UI::NameMenu);
        draw();
        ensure(ui.panel == UI::Names && gfx.showSeaIce != expected, "Open Aa before toggling ice");
        click(UI::OverlayTab);
        draw();
        click(UI::SeaIceSwitch);
        draw(inspect ? (expected ? L"menu-on" : L"menu-off") : L"");
        test(gfx.showSeaIce == expected && snapshot() == before, "Ice switch changes only sea ice");
        string saved;
        ifstream(seaIcePreference) >> saved;
        test(saved == (expected ? "on" : "off"), "Aa saved the local preference");
        // Start from the opposite value to prove that the saved value is read.
        gfx.showSeaIce = !expected;
        loadSeaIce();
        test(gfx.showSeaIce == expected, "Reload restores the visibility selected in Aa");
        click(UI::Close);
        draw();
        test(ui.panel == UI::Closed && snapshot() == before, "Closing Aa preserves map and label state");
    };

    auto inspect = [&](const Str& suffix) {
        auto before = snapshot();
        const bool visible = gfx.showSeaIce;
        exportPng(image(L"export-" + suffix));
        draw();
        click(UI::Legend);
        draw(L"key-" + suffix);
        ensure(ui.panel == UI::Key, "Map key opens");
        click(UI::Close);
        draw();
        // Reuse the point inspector after a real depth pick. There is no
        // synthetic system-wide Ctrl press and no dependency on index hits.
        ensure(gfx.pick(gfx.width / 2, gfx.height / 2, ui.gx, ui.gy), "Pick an Arctic water point");
        ui.open(UI::Point);
        draw(L"point-" + suffix);
        ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale), int((ui.panelY + ui.panelH / 2) * ui.scale), -4);
        draw(L"point-detail-" + suffix);
        click(UI::Close);
        draw();
        test(visible == gfx.showSeaIce && before == snapshot(), "Point, key and export preserve state");
    };
    auto relief = [&](const Str& suffix) {
        const bool visible = gfx.showSeaIce;
        ui.key('2');
        draw(L"relief-" + suffix);
        ensure(state.material == 1 && gfx.showSeaIce == visible, "Relief retains the natural map preference");
        ui.key('1');
        draw();
        ensure(state.material == 0 && gfx.showSeaIce == visible, "Return to natural without resetting ice");
    };
    struct Site {
        const wchar_t* name;
        double x, y, distance;
    };
    const Site sites[] = {{L"arctic", 18.5, 83.5, 2600000},
                          {L"weddell", -37.5, -70.5, 2450000},
                          {L"north-sea", 3.5, 56.5, 780000}};
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, "Session language available");
        log << (zh ? "Chinese" : "English") << endl;
        ui.key('1');
        draw();
        for (const auto& site : sites) {
            state.camera = {site.x, site.y, site.distance, 0, 0};
            for (bool march : {true, false}) {
                draw();
                click(march ? UI::MonthMarch : UI::MonthSeptember);
                Str name = Str(site.name) + (march ? L"-march-" : L"-september-");
                draw(name + L"on");
                const auto depth = gfx.readback(true);
                const auto original = snapshot();
                int wet = 0;
                double level = gfx.heightAt(site.x, site.y, -1, &wet);
                double pack = gfx.packAt(site.x, site.y, true);
                log << "x " << site.x << " y " << site.y << " March " << march << " concentration " << pack
                    << " level " << level << endl;
                test(gfx.showSeaIce && state.march == march && state.material == 0 && wet &&
                         gfx.marineAt(site.x, site.y) > .5,
                     "Natural globe centred on marine water in the requested month");
                bool detail = site.y > 80 && march;
                if (detail) {
                    inspect(L"on");
                    relief(L"on");
                }
                toggle(false, detail);
                draw(name + L"off");
                int type = 0;
                test(gfx.readback(true) == depth && gfx.heightAt(site.x, site.y, -1, &type) == level &&
                         type == wet && gfx.packAt(site.x, site.y, true) == pack && snapshot() == original,
                     "Hiding ice preserves depth, surface, water type and source concentration");
                if (detail) {
                    inspect(L"off");
                    relief(L"off");
                    click(UI::MonthSeptember);
                    draw(L"hidden-september");
                    test(!state.march && !gfx.showSeaIce, "Changing month keeps ice hidden");
                    click(UI::MonthMarch);
                    draw();
                    const bool rivers = gfx.showDrainage;
                    const auto names = ui.nameBits;
                    ui.key('L');
                    ui.key('R');
                    draw();
                    test(!gfx.showSeaIce && gfx.showDrainage != rivers && names != ui.nameBits,
                         "River and label shortcuts do not unhide ice");
                    ui.key('R');
                    ui.key('L');
                    draw();
                    test(snapshot() == original, "Overlay shortcuts and month selection are reversible");
                }
                toggle(true, detail);
                draw(name + L"restored");
                test(gfx.showSeaIce && snapshot() == original && gfx.readback(true) == depth,
                     "Restoring ice preserves terrain and returns to the original view");
                if (detail)
                    relief(L"restored");
            }
        }
    }
    test(!IsWindowVisible(gfx.hwnd), "Window stayed hidden");
    ui.changeLanguage(language, false);
    seaIcePreference = originalPreference;
    log << "Sea ice visibility checks complete" << endl;
}
