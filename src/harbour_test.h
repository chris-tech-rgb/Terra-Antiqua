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
    test(count_if(ui.bookRows.begin(),ui.bookRows.end(),[](int row){return directory.all[row].category==15;})==directory.portIds.size() && ui.bookRows.size()==directory.portIds.size()+1, "No missed records in group");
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
