// Full-edition acceptance test. Only the hidden verification window is resized.
// All selection changes go through rendered hit regions or the keyboard handler.
void verifyLabelMenu(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* check) {
        log << (ok ? "PASS " : "FAIL ") << check << endl;
        ensure(ok, check);
    };
    test(!IsWindowVisible(gfx.hwnd), "Hidden verification window");
    test(!ui.labels.empty() && !directory.ports.empty() && directory.trenchCount &&
             !directory.margins.empty() && ui.totals[12],
         "Surface, port, trench, boundary and waterwork data installed");
    const bool language = chinese, rivers = gfx.showDrainage, plates = ui.platesOn, ice = gfx.showSeaIce;
    const int year = state.year, layer = state.material;
    const auto camera = state.camera;
    const float dpi = ui.testDpi;
    auto selection = [&]() { return make_pair(ui.nameBits, ui.oceanBits); };
    auto human = [&]() { return make_pair(ui.portNames, ui.waterworkNames); };
    const auto none = make_pair(0u, 0u);
    const auto all = make_pair(1023u, UI::allOcean);
    const auto off = make_pair(false, false);
    const auto portsAndWorks = make_pair(true, true);
    auto draw = [&](const Str& label = L"") {
        fs::path capture;
        if (!label.empty())
            capture = root / (label + (chinese ? L"-zh.png" : L"-en.png"));
        frame(capture);
        ensure(!ui.cueOverflow && ui.hintShown('L') && ui.hintShown('R'),
               "Name and river shortcuts must fit the view");
    };
    auto visible = [&](int id) -> const UI::Button* {
        for (const auto& b : ui.buttons)
            if (b.action == id && b.h >= 12 && b.x >= 0 && b.y >= 0 && b.x + b.w <= ui.W + .1f &&
                b.y + b.h <= ui.H + .1f)
                return &b;
        return nullptr;
    };
    auto wheel = [&](int steps) {
        ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale), int((ui.panelY + ui.panelH / 2) * ui.scale),
                 steps);
        draw();
    };
    auto click = [&](int id, const Str& label = L"") {
        if (ui.panel == UI::Names && !visible(id) && id != UI::LabelTab && id != UI::OverlayTab) {
            wheel(16);
            for (int n = 0; n < 20 && !visible(id) && ui.scroll < ui.maxScroll; ++n)
                wheel(-1);
        }
        const auto* b = visible(id);
        if (!b) {
            log << "Missing action " << id << " at scroll " << ui.scroll << endl;
            ensure(false, "Expected a visible label control");
        }
        int x = int((b->x + .5f * b->w) * ui.scale), y = int((b->y + .5f * b->h) * ui.scale);
        ui.mx = x / ui.scale;
        ui.my = y / ui.scale;
        ensure(ui.under() == id, "Rendered control has an unobstructed hit target");
        ui.down(x, y, false);
        ui.up(x, y);
        draw(label);
    };
    auto resize = [&](int w, int h, float scale) {
        log << w << "x" << h << " DPI factor " << scale << endl;
        ui.testDpi = scale;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, w, h, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Resize hidden window");
        draw();
        test(int(gfx.width) == w && int(gfx.height) == h && !IsWindowVisible(gfx.hwnd),
             "Requested client size without showing window");
    };
    auto collapsed = [&]() {
        test(ui.panel == UI::Names && ui.naturalSection == -1 && !ui.oceanMenu,
             "Aa opens with independent headings collapsed");
        const int actions[] = {UI::NamesAll,        UI::NamesNone,        UI::NaturalMenu,
                               UI::NaturalMenu + 1, UI::NaturalMenu + 2,  UI::OceanMenu,
                               UI::NaturalGroup,    UI::NaturalGroup + 1, UI::NaturalGroup + 2,
                               UI::OceanAll,        UI::LabelTab,         UI::OverlayTab};
        ensure(!visible(UI::HarbourNames) && !visible(UI::WaterworkNames) && !visible(UI::PlateSwitch) &&
                   !visible(UI::RiverVisibility),
               "Label tab has no human or physical overlay switches");
        for (int id : actions) {
            const auto* a = visible(id);
            if (!a)
                log << "Unavailable heading or switch " << id << endl;
            ensure(a && a->h >= 27, "Complete switch visible without scrolling");
            for (int other : actions)
                if (auto* b = visible(other); b && other != id)
                    ensure(a->x + a->w <= b->x || b->x + b->w <= a->x || a->y + a->h <= b->y ||
                               b->y + b->h <= a->y,
                           "Overlapping label controls");
        }
    };
    resize(1366, 768, 1.f);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, "Session language available");
        log << (zh ? "Chinese" : "English") << endl;
        draw();
        click(UI::NameMenu, L"1366x768-overview");
        collapsed();
        click(UI::NamesAll, L"all");
        test(selection() == all && !ui.evidenceNames() && human() == off && gfx.showDrainage == rivers &&
                 ui.platesOn == plates,
             "All names include land and seabed labels without activating evidence");
        click(UI::OverlayTab);
        test(!visible(UI::NamesAll) && !visible(UI::NamesNone), "Overlay tab excludes label switches");
        click(UI::HarbourNames);
        test(human() == make_pair(true, false), "Harbours alone");
        click(UI::WaterworkNames, L"human");
        test(human() == portsAndWorks, "Human overlays combine independently");
        ui.key('L');
        draw();
        test(selection() == none && human() == portsAndWorks, "L hides place names and preserves both overlays");
        ui.key('L');
        draw();
        test(selection() == all && human() == portsAndWorks, "L restores natural names alone");
        click(UI::HarbourNames);
        test(human() == make_pair(false, true), "Waterworks alone");
        click(UI::LabelTab);
        click(UI::NamesAll, L"natural");
        test(selection() == all && human() == make_pair(false, true),
             "Natural names include the seabed and preserve waterworks");
        click(UI::OverlayTab);
        click(UI::RiverVisibility);
        click(UI::PlateSwitch, L"overlays");
        test(ui.showingPlateText(), "Plate text available with lines");
        click(UI::PlateText);
        test(!ui.showingPlateText() && ui.platesOn, "Plate text alone may be suppressed");
        click(UI::PlateText);
        click(UI::LabelTab);
        click(UI::NamesNone);
        test(ui.showingPlateText() && selection() == none && ui.platesOn != plates &&
                 gfx.showDrainage != rivers && human() == make_pair(false, true),
             "Hide all labels preserves plate names, waterworks and physical overlays");
        ui.key('L');
        draw();
        test(selection() == all && ui.showingPlateText() && gfx.showDrainage != rivers,
             "L restores the label selection preceding Hide all");
        click(UI::NamesNone);
        const unsigned masks[] = {0x3c0u, 0x00cu, 0x033u};
        for (int i = 0; i < 3; ++i) {
            click(UI::NaturalGroup + i);
            test(ui.nameBits == masks[i] && ui.naturalSection == -1, "Group switch acts without expanding");
            click(UI::NaturalGroup + i);
            test(selection() == none, "Group switches off independently");
        }
        const unsigned mountain = 1u << 6, uplandInland = mountain | masks[1],
                       combined = uplandInland | (1u << 1);
        click(UI::NaturalMenu);
        click(UI::GroupName + 6, L"mountains");
        test(ui.nameBits == mountain && ui.naturalSection == 0, "Mountain ranges alone");
        click(UI::NaturalMenu + 1);
        click(UI::GroupName + 2);
        click(UI::GroupName + 3, L"inland");
        test(ui.nameBits == uplandInland && !visible(UI::GroupName + 6), "Inland detail replaces landforms");
        click(UI::NaturalMenu + 2);
        click(UI::GroupName + 1);
        test(ui.nameBits == combined && ui.naturalSection == 2,
             "Coastal class adds to inland and mountain names");
        click(UI::OceanMenu);
        test(ui.oceanMenu && ui.naturalSection == 3 && ui.nameBits == combined,
             "Expand seabed without changing names");
        click(UI::NamesNone);
        click(UI::OceanAll);
        test(ui.oceanBits == UI::allOcean && !ui.nameBits, "Seabed group alone");
        click(UI::OceanAll);
        click(UI::OceanGroup, L"trenches");
        test(selection() == make_pair(0u, 1u) && ui.oceanEnabled(17), "Trenches alone");
        for (int n = 0; !visible(UI::OceanGroup + 10) && n < 10; ++n)
            wheel(-1);
        click(UI::OceanGroup + 10, L"seabed-scroll");
        const unsigned trenchAndOther = 1u | (1u << 10);
        test(ui.oceanBits == trenchAndOther, "Last seabed class reachable by scrolling");
        wheel(16);
        click(UI::OceanMenu);
        click(UI::NaturalGroup + 1, L"mixed");
        const auto mixed = selection();
        test(mixed == make_pair(masks[1], trenchAndOther) && human() == make_pair(false, true),
             "Independent mixed selection");
        click(UI::NamesNone);
        click(UI::NamesNone);
        ui.key('L');
        draw();
        test(selection() == mixed, "Repeated Hide all keeps the last nonempty selection");
        ui.key(VK_ESCAPE);
        draw();
        test(ui.panel == UI::Closed, "Escape closes Aa");
        ui.key('L');
        draw();
        test(selection() == none && ui.showingPlateText() && gfx.showDrainage != rivers &&
                 human() == make_pair(false, true), "Globe L hides only labels");
        ui.key('L');
        draw();
        click(UI::NameMenu);
        collapsed();
        test(selection() == mixed, "Reopening Aa retains the restored combination");
        click(UI::OverlayTab);
        click(UI::WaterworkNames);
        click(UI::PlateSwitch);
        ui.key('R');
        draw();
        test(ui.platesOn == plates && gfx.showDrainage == rivers && selection() == mixed && human() == off,
             "Overlay controls and R are independent of labels");
        click(UI::LabelTab);
        click(UI::NamesNone);
        click(UI::OceanMenu);
        click(UI::OceanGroup);
        click(UI::OceanGroup);
        ui.key('L');
        draw();
        test(selection() == make_pair(0u, 1u),
             "Restore only last manually cleared family");
        click(UI::OceanMenu);
        click(UI::NamesNone);
        click(UI::NameMenu);
        test(ui.panel == UI::Closed && selection() == none, "Close Aa with the toolbar button");
    }

    // Carry a sparse selection through all size and language changes.
    click(UI::NameMenu);
    click(UI::NaturalGroup + 2);
    click(UI::OverlayTab);
    click(UI::WaterworkNames);
    click(UI::LabelTab);
    const auto kept = selection();
    struct Layout {
        int w, h;
        float dpi;
    };
    for (auto size : {Layout{1000, 670, 1.f}, Layout{1920, 1080, 1.5f}, Layout{2560, 1440, 2.f}}) {
        resize(size.w, size.h, size.dpi);
        Str prefix = to_wstring(size.w) + L"x" + to_wstring(size.h);
        for (bool zh : {false, true}) {
            ui.changeLanguage(zh, false);
            draw(prefix + L"-overview");
            collapsed();
            click(UI::OceanMenu, prefix + L"-seabed");
            test(visible(UI::OceanGroup) && !visible(UI::GroupName), "Trench switch usable at this scale");
            click(UI::OceanMenu);
            click(UI::OverlayTab);
            wheel(16);
            draw(prefix + L"-overlays");
            test(visible(UI::LabelTab) && visible(UI::OverlayTab), "Both tabs visible over overlay rows");
            wheel(-16);
            draw(prefix + L"-human");
            test(visible(UI::LabelTab) && visible(UI::OverlayTab), "Both tabs reachable while scrolled");
            click(UI::LabelTab);
            test(chinese == zh && selection() == kept && human() == make_pair(false, true),
                 "Sizing, tab changes and translation preserve choices");
        }
    }
    test(gfx.showSeaIce == ice, "Label categories and overlay commands preserve marine ice visibility");
    test(state.year == year && state.material == layer && abs(state.camera.x - camera.x) < 1e-10 &&
             abs(state.camera.y - camera.y) < 1e-10 && state.camera.dist == camera.dist &&
             state.camera.tilt == camera.tilt && abs(state.camera.heading - camera.heading) < 1e-10,
         "Scrolling and changing labels preserve date, map and globe pose");
    click(UI::NamesNone);
    click(UI::OverlayTab);
    click(UI::WaterworkNames);
    click(UI::Close);

    // Markers and their directory captions are different hit regions. Verify both
    // on the rendered map, including the year and sample-site filters.
    resize(1366, 768, 1.f);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        auto evidence = [&](const Str& key, bool expected, const Str& capture = L"") {
            draw(capture);
            int row = directory.find(L"site-" + key);
            ensure(row >= 0 && directory.all[row].category == 10, "Missing evidence site");
            int marker = UI::Marker + byId.at(key);
            bool drawn = find(ui.labelled.begin(), ui.labelled.end(), row) != ui.labelled.end();
            test(ui.evidenceNames() == (state.material == 3) && drawn == expected &&
                     bool(visible(UI::BookEntry + row)) == expected && bool(visible(marker)) == expected,
                 expected ? "Evidence caption and pin visible" : "No stale evidence caption or pin");
        };
        const Str directSite = L"vacchi-poz-58971";
        const auto& site = records.at(byId.at(directSite));
        state.camera = {site.x, site.y, 52000., 0, 0};
        state.changeYear(-300);
        test(site.direct && site.covers(state.year) && !state.direct && !ui.filter, "Dated sample in view");
        ui.action(UI::NamesAll);
        evidence(directSite, false);
        ui.action(UI::NamesNone);
        ui.action(UI::Layer + 3);
        evidence(directSite, true, L"evidence-auto");
        test(selection() == none, "Evidence annotations require no place names");
        ui.key('L');
        evidence(directSite, true);
        test(selection() == all, "Evidence leaves the saved place names intact");
        ui.key('L');
        evidence(directSite, true);
        test(selection() == none, "L leaves annotations visible on the evidence map");
        ui.action(UI::NamesAll);
        evidence(directSite, true);
        ui.action(UI::NamesNone);
        evidence(directSite, true);
        ui.action(UI::Layer + 2);
        evidence(directSite, false, L"evidence-exit");
        ui.action(UI::Layer + 3);
        evidence(directSite, true);
        ui.action(UI::Only);
        ui.action(UI::DateFilter);
        state.changeYear(site.b);
        evidence(directSite, true);
        state.changeYear(site.b + 1);
        evidence(directSite, false);
        ui.action(UI::DateFilter);
        const auto& study = records.at(byId.at(L"miletus"));
        state.camera = {study.x, study.y, 12000., 0, 0};
        state.changeYear(-300);
        evidence(L"miletus", false);
        ui.action(UI::Only);
        evidence(L"miletus", true);
        ui.action(UI::Layer + layer);
        evidence(L"miletus", false);
        state.camera = camera;
        state.changeYear(year);
    }
    ui.changeLanguage(language, false);
    ui.testDpi = dpi;
    log << "Grouped label checks complete" << endl;
}
