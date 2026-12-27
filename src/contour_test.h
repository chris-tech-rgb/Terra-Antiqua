#pragma once
// Include alongside verify.h after frame(). Exercise the normal controls,
// then compare colour buffers without overlay text or presentation.
void verifyContourSettings(fs::path root) {
    fs::create_directories(root);
    ofstream out(root / L"map-settings.txt");
    auto saved = state;
    auto expanded = ui.expandedMaps;
    auto panel = ui.panel;
    bool language = chinese, filter = ui.filter, hidden = ui.hidden;
    auto click = [&](int id) {
        auto b = find_if(ui.buttons.begin(), ui.buttons.end(), [&](auto& item) { return item.action == id; });
        ensure(b != ui.buttons.end(), "Missing map control");
        int x = int((b->x + b->w * .5f) * ui.scale), y = int((b->y + b->h * .5f) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
    };
    auto type = [&](const Str& s, int action = UI::DialEdit) {
        click(action);
        ensure(ui.editingDial(), "Map entry field did not receive focus");
        for (auto c : s)
            ui.character(c);
        ui.key(VK_RETURN);
    };
    auto colour = [&] {
        gfx.draw(0);
        auto pixels = gfx.readback(false);
        check(gfx.canvas->EndDraw());
        return pixels;
    };
    auto compare = [&](const vector<unsigned>& before, const char* label) {
        auto after = colour();
        size_t count = 0;
        for (size_t i = 0; i < before.size(); ++i)
            count += before[i] != after[i];
        out << label << "   changed pixels without UI: " << count << endl;
        ensure(count > 64, "Map setting had no visible effect");
    };
    state = State{};
    ui.hidden = ui.filter = false;
    ui.open(UI::Closed);
    state.camera = {14.996, 37.749, 14600, 26, 338};
    state.material = 4;
    ui.expandedMaps[4] = true;
    frame(root / L"contour-auto.png");
    auto depth = gfx.readback(true);
    auto reference = colour();
    ensure(state.contourInterval() == 50 && gfx.args.window.w == 0, "Initial automatic contour pitch");
    type(L"0");
    ensure(ui.dialError && ui.editingDial() && !state.contourMetres, "Reject zero as a manual interval");
    ui.key(VK_ESCAPE);
    type(L"1.5");
    ensure(ui.dialError && !state.contourMetres, "Reject fractional pitch without discarding punctuation");
    ui.key(VK_ESCAPE);
    type(L"5001");
    ensure(ui.dialError && !state.contourMetres, "Reject excessive contour pitch");
    ui.key(VK_ESCAPE);
    type(L"1");
    frame(root / L"contour-1m.png");
    ensure(state.contourMetres == 1 && gfx.args.window.w == 1 && gfx.readback(true) == depth,
           "Manual one-metre contours must preserve depth");
    compare(reference, "Auto versus 1 m");
    click(UI::DialEdit);
    ui.character(L'1');
    ui.character(L'6');
    ui.key(VK_BACK);
    ui.character(L'7');
    frame(root / L"contour-entry.png");
    click(UI::DialApply);
    ensure(state.contourMetres == 17 && !ui.editingDial(), "Apply a custom interval");
    frame(root / L"contour-17m.png");
    state.camera.dist = 4800000;
    frame(root / L"contour-wide.png");
    ensure(state.contourInterval() == 17 && gfx.args.window.w == 17, "Manual interval follows zoom unchanged");
    ui.action(UI::Layer + 5);
    ui.action(UI::Layer + 4);
    ensure(state.contourMetres == 17, "Contour interval retained on return");
    click(UI::MapAuto);
    ensure(state.contourInterval() == 1000 && !state.contourMetres, "Resume automatic spacing");
    out << "PASS  Auto, custom input, invalid values, cancellation, zoom and depth" << endl;

    state.camera = {15, 46, 4200000, 0, 0};
    state.material = 14;
    ui.expandedMaps[14] = true;
    frame(root / L"vegetation-smooth.png");
    ensure(gfx.args.themeSettings.y == 1, "Default vegetation palette smoothing");
    depth = gfx.readback(true);
    reference = colour();
    click(UI::MapRaw);
    frame(root / L"vegetation-grid.png");
    ensure(gfx.args.themeSettings.y == 0 && gfx.readback(true) == depth, "Source cells preserve depth");
    compare(reference, "Blended versus original vegetation colours");
    click(UI::MapSmooth);
    ensure(colour() == reference, "Vegetation colour toggle is reversible");
    click(UI::DialUp);
    frame(root / L"vegetation-class.png");
    ensure(gfx.args.themeSettings.x == 1, "Vegetation group focus");
    click(UI::MapReset);
    if (!localeText.empty()) {
        ui.changeLanguage(true, false);
        frame(root / L"vegetation-settings-zh.png");
        state.material = 4;
        frame(root / L"contour-settings-zh.png");
        ui.changeLanguage(language, false);
    }
    out << "PASS  Vegetation palette smoothing, source grid and class focus" << endl;
    auto view = state.camera;
    for (int i = 0; i < int(ui.themes().size()); ++i) {
        ui.action(UI::Layer + i);
        ui.expandedMaps[i] = false;
        frame();
        click(UI::MapControls);
        frame();
        ensure(ui.expandedMaps[i], "Unable to open map settings");
        if (i == 3) {
            click(UI::Only);
            click(UI::DateFilter);
            ensure(state.direct && ui.filter, "Evidence controls");
        } else if (i == 4) {
            click(UI::DialDown);
            ensure(state.contourMetres == 500, "Contour preset step");
        } else {
            click(UI::DialUp);
            ensure(state.mapValues[i] != State::defaults(i), "First setting did not change");
            if (State::hasRange(i)) {
                click(UI::DialDown2);
                ensure(state.themeSettings()[3] == 1, "Upper range setting");
            }
            if (i == 11) {
                type(L"-10");
                type(L"-20", UI::DialEdit2);
                ensure(ui.dialError && state.mapValues[i][0] == -10, "Reject reversed signed range");
                ui.key(VK_ESCAPE);
            }
        }
        frame();
        auto a = state.themeSettings();
        ensure(gfx.args.themeSettings.x == a[0] && gfx.args.themeSettings.y == a[1] &&
                   gfx.args.themeSettings.z == a[2] && gfx.args.themeSettings.w == a[3],
               "Map settings failed to reach the scene");
        click(UI::MapReset);
        ensure(state.mapValues[i] == State::defaults(i) && !ui.filter && !state.direct &&
                   !state.contourMetres && state.year == -300 && state.camera.x == view.x &&
                   state.camera.y == view.y && state.camera.dist == view.dist && state.camera.tilt == view.tilt &&
                   state.camera.heading == view.heading, "Reset changed atlas state");
        out << "PASS  Adjust and reset map " << i << endl;
    }
    state = saved;
    ui.expandedMaps = expanded;
    ui.hidden = hidden;
    ui.filter = filter;
    ui.open(panel);
    frame();
}
