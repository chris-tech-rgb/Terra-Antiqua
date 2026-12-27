// Exercise actual atlas picking, panels and year changes on a hidden swap chain.
void verifyFlow(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto snap = [&](Str name) { frame(root / (name + L".png")); };
    auto click = [&](int id) {
        for (auto b : ui.buttons)
            if (b.action == id) {
                int x = int((b.x + .5 * b.w) * ui.scale), y = int((b.y + .5 * b.h) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                return;
            }
        log << "Missing control " << id << endl;
        ensure(false, "Missing control");
    };
    auto pick = [&](double x, double y) {
        float a, b;
        test(gfx.camera.project(x, y, gfx.heightAt(x, y) * state.gain, a, b), "Projected globe target");
        log << "Pixel " << a << " " << b << endl;
        ui.down(int(a), int(b), false);
        ui.up(int(a), int(b));
    };
    auto place = [&](double x, double y, double d, int year) {
        state.camera = {x, y, d, 0, 0};
        state.camera.bound();
        state.changeYear(year);
        frame();
    };
    auto index = [](Str key) {
        int id = directory.find(key);
        ensure(id >= 0, "Test feature missing");
        return id;
    };
    auto summary = [&]() {
        log << "Trace " << ui.traceId << " seed " << ui.traceSeed << " spans " << ui.traceOrder.size()
            << " contacts " << ui.traceContacts[0].size() << " / " << ui.traceContacts[1].size()
            << " period systems " << ui.traceDates.size() << endl;
    };
    ui.changeLanguage(false, false);
    log << "Contacts " << ui.contacts.size() << " nodes " << ui.spans.size() << endl;
    test(gfx.hasIceSupport && gfx.hasFloe, "Seasonal extension present");
    test(ui.contacts.size() > 400 && ui.spans.size() > 11000, "Global graph loaded");
    place(6.52, 46.43, 118000, 1);
    click(UI::TraceTool);
    snap(L"picker");
    pick(6.52, 46.43);
    frame();
    if (ui.traceId < 0)
        for (int i = 0; i < int(ui.traceItems.size()); i++)
            if (ui.traceItems[i].id == index(L"lake-535")) {
                click(UI::TraceRow + i + 1);
                break;
            }
    snap(L"geneva");
    summary();
    test(ui.traceId == index(L"lake-535"), "Select lake by globe");
    click(UI::BookEntry + ui.traceId);
    frame();
    test(ui.bookOpen && ui.pageState.id == ui.traceId, "Reference drawer from trace");
    click(UI::BookClose);
    frame();
    test(!ui.traceContacts[0].empty() && !ui.traceContacts[1].empty(), "Lake has separate feeder and outlet");
    if (!fs::exists(root / L"outlets-map.png"))
        exportPng(root / L"outlets-map.png");
    int out = ui.traceContacts[1].front();
    test(abs(ui.contacts[out].x - 6.1333) < .001, "Outlet at western end");
    click(UI::TraceRow + 1);
    snap(L"outlet");
    test(ui.traceFocus == out, "Locate actual contact without joining across lake");
    ui.changeLanguage(true, false);
    place(5.51, 45.07, 685000, -300);
    snap(L"rhone-zh");
    ui.action(UI::TraceClear);
    ui.changeLanguage(false, false);
    place(-89.12383, 36.97956, 182000, -80);
    pick(-89.12383, 36.97956);
    snap(L"join");
    if (ui.traceId < 0)
        for (int i = 0; i < int(ui.traceItems.size()); i++)
            if (ui.traceItems[i].id == index(L"river-92")) {
                click(UI::TraceRow + i + 1);
                break;
            }
    snap(L"ohio");
    summary();
    test(ui.traceId >= 0 && ui.traceOrder.size() > 2, "Pick a named confluence");
    ui.focusNetwork(index(L"marine-19"), false);
    place(51.65, 46.84, 175000, -51);
    snap(L"ural-before");
    summary();
    auto contact = [&]() {
        for (int k : ui.traceContacts[0])
            if (ui.contacts[k].up == index(L"river-111"))
                return true;
        return false;
    };
    test(!contact(), "No contact claim outside highstand");
    ui.step(1);
    snap(L"ural-high");
    summary();
    test(contact(), "Model shoreline reaches Ural endpoint");
    state.changeYear(51);
    frame();
    test(!contact(), "Contact expires without moving the globe");
    ui.changeLanguage(true, false);
    ui.focusNetwork(index(L"river-66"), false);
    place(116.08, 36.5, 627000, -50);
    snap(L"yellow-before");
    summary();
    test(!ui.traceDates.empty(), "Yellow River earlier system");
    auto before = ui.traceDates;
    state.changeYear(50);
    snap(L"yellow-possible");
    state.changeYear(120);
    snap(L"yellow-after");
    test(!ui.traceDates.empty() && before != ui.traceDates, "Switch to later channel system");
    ui.focusNetwork(index(L"basin-lop"), false);
    place(90.55, 40.25, 235000, -700);
    snap(L"lop-possible");
    state.changeYear(500);
    snap(L"lop-unknown");
    test(ui.traceSeed == -1 && ui.traceOrder.empty(), "No outlet inferred for unknown stage");
    ui.changeLanguage(false, false);
    ui.key('T');
    place(13.55, 42.005, 50500, -100);
    test(ui.panel == UI::Transect, "T enters section");
    pick(13.424, 42.005);
    snap(L"choose-b");
    test(ui.cut.size() == 1, "Anchor A");
    pick(13.676, 42.005);
    snap(L"fucino-high");
    test(ui.cut.size() > 96 && ui.cutLength > 19500 && ui.cutLength < 22500, "Explicit two-endpoint section");
    auto a = ui.cut.front(), b = ui.cut.back();
    auto waterCount = [&]() {
        return count_if(ui.cut.begin(), ui.cut.end(), [](auto& p) { return p.value.known && p.value.water; });
    };
    auto high = waterCount();
    auto mid = [&]() {
        auto s = ui.cut[ui.cut.size() / 2].value;
        log << "Section " << state.year << " m " << s.z << " bed " << s.bed << " site " << s.site << " wet "
            << waterCount() << endl;
        return s;
    };
    auto h = mid();
    test(h.water && h.z == 663, "Earlier model surface");
    click(UI::CutInspect);
    click(UI::CutRange);
    snap(L"fucino-detail");
    test(ui.cutDatum == 663, "Section scale locked to fixed station");
    ui.changeLanguage(true, false);
    state.changeYear(300);
    snap(L"fucino-late-zh");
    if (!fs::exists(root / L"profile-map.png"))
        exportPng(root / L"profile-map.png");
    auto low = mid();
    test(ui.cutDatum == 663, "Scale held across date change");
    click(UI::CutRange);
    frame();
    test(low.water && abs(low.z - 651.6) < .01 && waterCount() < high, "Later exposed margins");
    test(ui.cut.front().x == a.x && ui.cut.back().y == b.y,
         "Fixed coordinates when changing year and language");
    click(UI::CutFlip);
    frame();
    test(ui.cut.front().x == b.x, "Reverse");
    ui.key('3');
    ui.action(UI::MonthMarch);
    ui.bookArticle(index(L"water-fucino"));
    frame();
    ui.pageState.scroll = min(70.f, ui.bookMax);
    float scroll = ui.pageState.scroll;
    state.playing = true;
    state.changeYear(1);
    snap(L"two-panels");
    test(ui.pageState.id == index(L"water-fucino") && ui.pageState.scroll == scroll && state.march &&
             state.playing && state.material == 2,
         "Reading stays fixed with section");
    state.playing = false;
    ui.action(UI::BookClose);
    ui.key('1');
    ui.down(gfx.width / 2, gfx.height / 2, false);
    ui.move(gfx.width / 2 + 34, gfx.height / 2 + 19);
    ui.up(gfx.width / 2 + 34, gfx.height / 2 + 19);
    ui.zoom(1);
    frame();
    test(ui.cut.front().x == b.x && ui.cut.back().y == a.y, "Pan and zoom retain anchors");
    click(UI::CutReset);
    test(ui.cut.empty() && ui.cutArmed, "Clear both endpoints");
    auto draw = [&](double x, double y, double span, double dist, int yr, Str name) {
        ui.clearCut();
        ui.placeCut(x - span, y);
        ui.placeCut(x + span, y);
        place(x, y, dist, yr);
        snap(name);
        return mid();
    };
    draw(-69.00875, -16.50042, .12, 57500, -800, L"menor-early");
    state.changeYear(500);
    snap(L"menor-late");
    auto t = mid();
    test(t.water && t.known && isfinite(t.bed) && t.bed < t.z, "Surveyed bed visible below model lake");
    ui.changeLanguage(false, false);
    draw(80.46, 34.61, .09, 44500, -267, L"longmu");
    auto m = gfx.sectionSample(80.46, 34.61);
    test(m.water && !isfinite(m.bed), "Flat lake DEM is not a lake bed");
    draw(90.55, 40.25, .44, 173000, -700, L"lop-cut");
    state.changeYear(500);
    snap(L"lop-cut-gap");
    test(!mid().known, "Unsupported lake stage is a gap");
    draw(14.99, 37.75, .18, 70000, 1, L"volcano");
    ui.clearCut();
    ui.placeCut(179.9, 66.4);
    ui.placeCut(-179.9, 66.4);
    test(ui.cutLength < 10000, "Short path across dateline");
    ui.key(VK_ESCAPE);
    test(ui.panel == UI::Closed, "Exit drawing");
    ui.bookArticle(index(L"river-66"));
    frame();
    click(UI::TraceRow);
    test(ui.panel == UI::Trace && ui.traceId == index(L"river-66"), "Open from directory");
    log << "Flow checks complete" << endl;
}
