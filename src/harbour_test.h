void verifyHarbours(fs::path root) {
    fs::create_directories(root);
    ofstream out(root / L"checks.txt");
    auto test = [&](bool ok, const char* message) {
        out << (ok ? "PASS " : "FAIL ") << message << endl;
        ensure(ok, message);
    };
    auto click = [&](int id) {
        for (auto& b : ui.buttons)
            if (b.action == id) {
                int x = int((b.x + b.w * .5) * ui.scale), y = int((b.y + b.h * .5) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                return;
            }
        out << "Missing button " << id << endl;
        ensure(false, "Missing harbour button");
    };
    int i = directory.find(L"port-portus");
    auto shown = [&](int n) {
        return find(ui.visiblePorts.begin(), ui.visiblePorts.end(), n) != ui.visiblePorts.end();
    };
    auto named = [&](int n) { return find(ui.labelled.begin(), ui.labelled.end(), n) != ui.labelled.end(); };
    frame();
    test(!ui.portNames && ui.visiblePorts.empty() && ui.labelsDrawn == 0, "Plain globe");
    test(i >= 0 && directory.portIds.size() >= 10, "Harbour inventory");
    click(UI::BookToggle);
    ui.bookAction(UI::BookCategory + 15);
    frame(root / L"catalogue.png");
    set<int> expected(directory.portIds.begin(), directory.portIds.end());
    for (int id = 0; id < int(directory.all.size()); ++id) {
        const auto& e = directory.all[id];
        if (e.category == Gazetteer::GeographicReference && e.subject == Gazetteer::ReferenceType::Harbours)
            expected.insert(id);
    }
    test(ui.bookRows.size() == expected.size() && set<int>(ui.bookRows.begin(), ui.bookRows.end()) == expected,
         "All mapped harbours and directory-only references, each once");
    for (auto key : {L"Portus Romae", L"Haru-no-Tsuji", L"Berenice Troglodytica", L"\u539f\u306e\u8fbb",
                     L"\u516d\u89d2\u6e2f"}) {
        auto ids = directory.search(key);
        test(any_of(ids.begin(), ids.end(), [](int id) { return directory.all[id].category == 15; }),
             "Port alias");
    }
    ui.bookArticle(i);
    frame(root / L"entry.png");
    click(UI::BookHarbour);
    frame(root / L"harbour.png");
    test(ui.portNames && shown(i), "Show during period");
    ui.action(UI::NamesAll);
    frame();
    ui.action(UI::NamesNone);
    frame();
    test(ui.portNames && shown(i), "Hiding labels leaves the active harbour visible");
    ui.bookOpen = false;
    frame();
    click(UI::BookEntry + i);
    frame();
    test(ui.bookOpen && ui.pageState.id == i, "Hit marker");
    ui.changeLanguage(true, false);
    frame(root / L"harbour-zh.png");
    ui.pageState.scroll = min(95.f, ui.bookMax);
    auto position = ui.pageState.scroll;
    state.changeYear(1);
    frame(root / L"earlier-zh.png");
    test(!shown(i) && ui.pageState.id == i && ui.pageState.scroll == position,
         "Static page while marker absent");
    ui.bookOpen = false;
    for (int n : directory.portIds) {
        auto& e = directory.all[n];
        auto& a = directory.ports[e.sourceRow];
        ui.bookArticle(n);
        ui.bookAction(UI::BookHarbour);
        ui.bookOpen = false;
        frame();
        test(shown(n), "Active marker");
        state.changeYear(stoi(a[3]) > -1000 ? -1000 : 500);
        frame();
        test(!shown(n) || directory.portVisible(e, state.year), "Filter period");
    }
    ui.changeLanguage(false, false);
    ui.portNames = false;
    ui.bookArticle(directory.find(L"change-portus"));
    for (int phase = 0; phase < 2; phase++) {
        ui.bookAction(phase ? UI::BookLater : UI::BookEarlier);
        ui.bookOpen = false;
        frame(root / (phase ? L"portus-200.png" : L"portus-1.png"));
        int wet = 0;
        double h = gfx.heightAt(state.camera.x, state.camera.y, -1, &wet);
        test(phase ? wet == 2 && abs(h + .8) < .01 : wet == 0, "Surface at basin centre");
        auto depth = gfx.readback(true);
        for (int m : {1, 2, 3, 9, 17}) {
            state.material = m;
            frame();
            test(gfx.readback(true) == depth, "Shared basin geometry");
        }
        state.material = 0;
    }
    // The river mouth, the canal and the harbour basins have separate evidence.
    {
        int river = directory.find(L"feature-tiber-mouth");
        test(river >= 0, "Tiber study available");
        int canal = directory.find(deltaStudy);
        int south = directory.find(L"site-tiber-isn1");
        const auto& s = records.at(byId.at(L"tiber-isn1"));
        test(canal >= 0 && south >= 0 && s.dates.size() == 6 && s.covers(-780) &&
             !s.covers(-200) && s.covers(75) && s.covers(245) && !s.covers(246),
             "Canal dates preserve the gap and omit rejected shells");
        auto& wood = records.at(byId.at(L"tiber-cpo2"));
        test(wood.covers(-1) && wood.covers(1) && !wood.covers(16), "Sample spans the era boundary");
        auto beforeStudy = state;
        auto present = [&](int id) {
            return any_of(ui.buttons.begin(), ui.buttons.end(),
                          [&](const auto& b) { return b.action == id && b.h > 6; });
        };
        for (bool local : {false, true}) {
            ui.changeLanguage(local, false);
            auto capture = [&](Str file) { frame(root / (file + (local ? L"-zh.png" : L"-en.png"))); };
            ui.open(UI::Closed);
            state.material = 0;
            state.changeYear(100);
            ui.bookArticle(river);
            ui.pageState.scroll = 0;
            frame();
            test(state.material == 0 && state.year == 100, "Reading preserves map and date");
            click(UI::BookDeltaMap);
            capture(L"delta-mouth");
            test(state.material == 3 && state.year == 100 && ui.pageState.id == river && ui.bookOpen,
                 "Evidence comparison keeps the reader and year");
            click(UI::BookEntry + south);
            capture(L"delta-south");
            test(ui.pageState.id == south, "Chart row opens core");
            click(UI::BookLocate);
            capture(L"delta-selected");
            test(state.selected == byId.at(L"tiber-isn1") && present(UI::Marker + state.selected),
                 "Locate highlights the requested core");
            click(UI::BookEntry + canal);
            capture(L"delta-canal");
            test(ui.pageState.id == canal && state.year == 100, "Core returns to comparison");
            click(UI::BookDeltaMap);
            capture(L"delta-chart");
            int samples = 0;
            for (auto& core : deltaCores) {
                auto key = Str(L"site-") + core.id;
                int t = directory.find(key), index = byId.at(core.id);
                auto result = directory.search(core.code);
                test(t >= 0 && find(result.begin(), result.end(), t) != result.end() &&
                     !directory.all[t].zh.empty(), "Published core alias and bilingual title");
                samples += int(records[index].dates.size());
                test(any_of(ui.buttons.begin(), ui.buttons.end(), [&](const auto& b) {
                         return b.action == UI::BookEntry + t && b.x >= ui.bookX() && b.h > 12;
                     }), "Visible chart entry for each core in the reading pane");
            }
            test(samples == 14, "Included radiocarbon intervals");
            auto pose = state.camera;
            ui.filter = true;
            state.changeYear(-200);
            capture(L"delta-before");
            test(!present(UI::Marker + byId.at(L"tiber-isn1")) && present(UI::Marker + byId.at(L"tiber-isf1")),
                 "Only former mouth dated at 200 BCE");
            state.changeYear(150);
            capture(L"delta-later");
            test(present(UI::Marker + byId.at(L"tiber-isn1")) && !present(UI::Marker + byId.at(L"tiber-isf1")) &&
                 state.camera.x == pose.x && state.camera.y == pose.y && state.camera.dist == pose.dist,
                 "Southern fill dated at 150 CE with unchanged view");
            ui.filter = false;
            state.material = 0;
            frame();
            test(!present(UI::Marker + byId.at(L"tiber-isn1")), "No core markers outside Evidence");
            ui.bookArticle(directory.find(L"feature-portus-outer"));
            capture(L"outer-basin");
        }
        ui.bookOpen = false;
        ui.changeLanguage(false, false);
        state = beforeStudy;
    }
    state.camera = {90.55, 40.25, 213000, 0, 0};
    state.changeYear(-203);
    ui.action(UI::NamesAll);
    int lake = directory.find(L"basin-lop");
    frame(root / L"names-all.png");
    test(named(lake) && !ui.portNames, "All names include inferred basin without enabling harbours");
    ui.action(UI::NamesNone);
    frame();
    test(ui.labelsDrawn == 0 && !ui.portNames, "Names off");
    ui.action(UI::GroupName + 2);
    for (int year : {-1000, -451, -450, -203, -202, -1, 1, 149, 150, 359, 360, 470, 471, 500}) {
        state.changeYear(year);
        frame();
        test(named(lake) == (year < 360), "Dated name matches water");
    }
    for (int y : {-200, 200}) {
        state.camera = {13.55, 41.99, 25500, 0, 0};
        state.changeYear(y);
        frame();
        test(named(directory.find(L"water-fucino")), "Fucino wet anchor");
    }
    state.camera = {50, 43, 375000, 0, 0};
    for (int y : {-300, 1, 200}) {
        state.changeYear(y);
        frame();
        test(named(directory.find(L"marine-19")), "Caspian water name");
    }
    for (auto [key, x, y] : vector<tuple<Str, double, double>>{{L"lake-32", -108.3730933, 56.0773629},
                                                               {L"hydro-14029", 7.0761267, 46.9278742},
                                                               {L"hydro-1153", 10.3549619, 60.523157}}) {
        int idx = directory.find(key);
        if (idx < 0)
            continue;
        state.camera = {x, y, 16400, 0, 0};
        frame(root / (key + L".png"));
        test(named(idx), "Visible smaller lake or alternate anchor");
    }
    state.camera = {17.95, 17, 175000, 0, 0};
    state.changeYear(-450);
    frame(root / L"bodele-early.png");
    test(named(directory.find(L"basin-bodele")), "Dated northern lake");
    state.changeYear(300);
    frame(root / L"bodele-late.png");
    test(named(directory.find(L"basin-bodele")), "Later inferred northern lake");
    state.camera = {50, 43, 375000, 0, 0};
    ui.changeLanguage(true, false);
    ui.action(UI::NamesAll);
    ui.open(UI::Names);
    frame(root / L"options-zh.png");
    out << "Inventory " << directory.ports.size() << endl;
}
