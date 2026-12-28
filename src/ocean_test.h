#pragma once

// Exercise the installed reference edition on the test swap chain. Language
// changes here are in memory only, and no external source link is activated.
void verifyOcean(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto snap = [&](Str name) { frame(root / (name + L".png")); };
    auto click = [&](int action) {
        for (auto b : ui.buttons)
            if (b.action == action) {
                int x = int((b.x + b.w * .5) * ui.scale), y = int((b.y + b.h * .5) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                return;
            }
        log << "Missing control " << action << endl;
        ensure(false, "Ocean control outside viewport");
    };
    auto index = [](const Str& key) {
        int i = directory.find(key);
        ensure(i >= 0, "Ocean test entry missing");
        return i;
    };
    auto has = [](const vector<int>& rows, int i) { return find(rows.begin(), rows.end(), i) != rows.end(); };
    auto picks = [&](int i, double x, double y) {
        vector<int> rows;
        ui.bookPick(x, y, -1, &rows);
        return has(rows, i);
    };
    auto atAnchor = [&](int i) {
        auto& e = directory.all[i];
        return picks(i, e.x, e.y);
    };
    auto query = [&](const Str& word) {
        ui.bookAction(UI::BookClear);
        for (auto c : word)
            ui.character(c);
    };
    const bool language = chinese;
    ui.changeLanguage(false, false);
    test(directory.marineCount == 5358 && directory.trenchCount == 39 && directory.offshore.size() == 5501,
         "Complete approved catalogue and tectonic inventory");
    int n = 0;
    for (int k = 17; k < 28; ++k)
        n += ui.totals[k];
    test(n == directory.marineCount && ui.totals[28] == 70 && ui.totals[29] == 73,
         "Seabed, plate and diffuse groups are separate");
    map<Str, int> kinds;
    for (auto& path : directory.margins) {
        ensure(path.nodes.size() >= 2, "Empty boundary");
        ++kinds[path.kind];
    }
    test(kinds.size() == 8 && directory.margins.size() == 571 && kinds[L"inferred"] == 17 &&
             kinds[L"conflicting"] == 3,
         "Eight structural boundary types including uncertain segments");
    const int mariana = index(L"seabed-1870"), pacific = index(L"plate-pacific");
    const int kermadec = index(L"seabed-1567"), zone = index(L"plate-zone-mariana");
    const int mainland = index(L"reading-eurasia");
    state.camera = {147.8342, 16.9797, 1550000, 0, 0};
    state.changeYear(-350);
    state.material = 0;
    frame();
    test(!ui.oceanBits && !ui.platesOn && !atAnchor(mariana) && !atAnchor(pacific),
         "Optional reference layers start disabled on the natural globe");
    auto surface = gfx.readback(true);
    ui.action(UI::NameMenu);
    frame();
    click(UI::OceanMenu);
    snap(L"controls");
    click(UI::OceanGroup);
    test(ui.oceanBits == 1 && atAnchor(mariana) && !atAnchor(pacific), "Trenches only");
    click(UI::OceanMap);
    snap(L"controls-depth");
    test(state.material == 8 && state.year == -350 && state.camera.dist == 1550000 &&
             gfx.readback(true) == surface,
         "Depth view keeps the camera, date and surface geometry");
    click(UI::OceanAll);
    test(ui.oceanBits == UI::allOcean && !ui.platesOn, "All seabed groups without structural overlays");
    click(UI::OceanAll);
    for (int i = 0; i < 11; ++i) {
        ui.action(UI::OceanGroup + i);
        ensure(ui.oceanBits == (1u << i) && ui.oceanEnabled(17 + i), "Individual seabed filter");
        ui.action(UI::OceanGroup + i);
    }
    const int paneX = int((ui.panelX + 40) * ui.scale), paneY = int((ui.panelY + 145) * ui.scale);
    auto lastVisible = [&] {
        return any_of(ui.buttons.begin(), ui.buttons.end(),
                      [](auto& b) { return b.action == UI::OceanGroup + 10 && b.h >= 12; });
    };
    for (int step = 0; step < 16 && !lastVisible() && ui.scroll < ui.maxScroll; ++step) {
        ui.wheel(paneX, paneY, -1);
        frame();
    }
    ensure(lastVisible(), "Final seabed class outside scroll range");
    click(UI::OceanGroup + 10);
    test(ui.oceanBits == (1u << 10), "The final seabed class is reachable in the scrolling panel");
    ui.wheel(paneX, paneY, 16);
    frame();
    click(UI::OceanMenu);
    frame();
    test(!ui.oceanMenu && ui.oceanBits == (1u << 10) && ui.scroll == 0,
         "Closing the seabed section keeps its selection and top position");
    click(UI::NaturalNone);
    ui.open(UI::Closed);
    snap(L"mariana-depth");
    test(!ui.oceanBits && ui.labelled.empty() && atAnchor(mariana),
         "Unlabelled reference geometry remains selectable in Ocean depth");
    // Click on the globe, away from the catalogue anchor, with no label hit targets.
    state.camera = {142.2408, 11.31, 640000, 0, 0};
    frame();
    ui.down(gfx.width / 2, gfx.height / 2, false);
    ui.up(gfx.width / 2, gfx.height / 2);
    snap(L"geometry-pick");
    test(ui.bookOpen && (ui.pageState.id == mariana || has(ui.pageState.candidates, mariana)),
         "A real globe hit on the southern trench identifies the same record");
    ui.bookAction(UI::BookCategory + 17);
    snap(L"trenches");
    test(ui.bookRows.size() == 39, "Complete trench directory");
    int points = 0, lines = 0, areas = 0, translated = 0;
    for (int key : {69,   114,  373,  534,  541,  592,  638,  1295, 1336, 1445, 1463, 1567, 1668,
                    1870, 1994, 2132, 2162, 2166, 2229, 2343, 2411, 2412, 2431, 2457, 2518, 2520,
                    2527, 2925, 2929, 2933, 2991, 3017, 3140, 3249, 3278, 3333, 3390, 5380, 889166}) {
        int i = index(L"seabed-" + to_wstring(key));
        auto& e = directory.all[i];
        auto& obj = directory.offshore.at(e.sourceRow);
        log << "Trench " << key << " " << e.x << " " << e.y << " parts " << obj.paths.size() << endl;
        ensure(has(ui.bookRows, i) && obj.id == i && obj.type == L"Trench" && !obj.url.empty() &&
                   !e.source.empty() && atAnchor(i),
               "Missing trench article, source or position");
        translated += Gazetteer::hasHan(e.zh);
        if (obj.paths.empty())
            ++points;
        else if (obj.paths.front().kind == L"area")
            ++areas;
        else {
            ++lines;
            for (auto& path : obj.paths) {
                auto [x, y] = path.nodes[path.nodes.size() / 2];
                ensure(path.kind == L"line" && picks(i, x, y), "Unselectable trench line part");
            }
        }
    }
    log << "Translated trench titles " << translated << endl;
    test(points == 10 && lines == 28 && areas == 1 && translated >= 30,
         "All trench keys, source representations and supported translations");
    query(L"Ryukyu Trench");
    test(has(ui.bookRows, index(L"seabed-2132")), "Alternate form resolves inside Trench");
    query(L"Mariana Trench");
    frame();
    click(UI::BookEntry + mariana);
    frame();
    click(UI::BookLocate);
    snap(L"mariana-entry");
    test(ui.pageState.id == mariana && ui.oceanBits == 1 && state.year == -350,
         "Locate enables only the selected seabed family");
    ui.changeLanguage(true, false);
    snap(L"mariana-entry-zh");
    test(chinese && ui.pageState.id == mariana && Gazetteer::hasHan(ui.entryTitle(mariana)) &&
             Gazetteer::hasHan(Gazetteer::kind(17)),
         "Translated name and group on the same page");
    ui.bookAction(UI::BookBack);
    query(directory.all[mariana].zh);
    snap(L"search-zh");
    test(ui.pageState.category == 17 && has(ui.bookRows, mariana), "Chinese query returns the original key");
    ui.bookAction(UI::BookClose);
    frame();
    test(has(ui.labelled, mariana), "Trench label painted");
    click(UI::BookEntry + mariana);
    test(ui.bookOpen && ui.pageState.id == mariana, "Map label opens the right article");
    ui.bookAction(UI::BookClose);
    ui.key('L');
    frame();
    test(!ui.oceanBits && ui.labelled.empty(), "Keyboard hides seabed labels");
    ui.key('L');
    frame();
    test(ui.oceanBits == 1 && has(ui.labelled, mariana), "Keyboard restores the exact family");
    ui.action(UI::NameMenu);
    frame();
    click(UI::OverlayTab);
    frame();
    click(UI::PlateSwitch);
    snap(L"controls-zh");
    ui.open(UI::Closed);
    state.camera = {146.7, 16.9, 1850000, 0, 0};
    snap(L"mariana-plates-zh");
    test(ui.platesOn && atAnchor(zone) && atAnchor(pacific) && !ui.oceanEnabled(30),
         "Plate and diffuse zones are pickable, mainland reading has no map layer");
    test(picks(pacific, -179.99, 0) && picks(pacific, 179.99, 0) && !picks(pacific, 0, 0),
         "Pacific footprint on both sides of the date line without an antipodal hit");
    state.camera = {179.98, -37.53, 850000, 0, 0};
    snap(L"date-line-zh");
    test(picks(kermadec, 179.99999, -37.53215) && picks(kermadec, -179.99999, -37.53215) &&
             !picks(kermadec, 0, -37.53215) && has(ui.labelled, kermadec),
         "Separate Kermadec parts are selectable and share a label");
    const bool drainage = gfx.showDrainage;
    ui.action(UI::NamesNone);
    test(ui.showingPlateText() && !ui.oceanBits && atAnchor(pacific) && gfx.showDrainage == drainage,
         "Hiding labels preserves plate text, plate queries and river lines");
    ui.action(UI::PlateSwitch);
    test(!ui.platesOn && !atAnchor(pacific), "Only the independent plate switch disables plate queries");
    ui.bookArticle(pacific);
    frame();
    click(UI::BookLocate);
    snap(L"pacific-zh");
    test(ui.platesOn && !ui.oceanBits && Gazetteer::hasHan(ui.entryTitle(pacific)), "Locate a plate");
    ui.bookAction(UI::BookClose);
    frame();
    test(has(ui.labelled, pacific), "Plate label painted over its footprint");
    ui.changeLanguage(false, false);
    ui.bookArticle(zone);
    snap(L"diffuse-zone");
    ui.bookArticle(mainland);
    snap(L"mainland");
    test(none_of(ui.buttons.begin(), ui.buttons.end(),
                 [](auto& b) { return b.action == UI::BookLocate || b.action == UI::BookProfile; }),
         "Reading-only mainland has no location or profile command");
    ui.bookAction(UI::BookClose);
    state.camera = {142.3, 11.3, 860000, 0, 0};
    ui.action(UI::NamesNone);
    if (ui.platesOn)
        ui.action(UI::PlateSwitch);
    ui.open(UI::Transect);
    ui.placeCut(142.24, 10.1);
    ui.placeCut(142.24, 12.5);
    snap(L"trench-section");
    double low = 0;
    for (auto& p : ui.cut)
        if (p.value.water && isfinite(p.value.bed))
            low = min(low, p.value.bed);
    log << "Section minimum sampled bed, metres " << low << endl;
    test(low < -7000 && low > -12000, "Deep ocean section samples the bed independently of its name");
    ui.open(UI::Closed);
    ui.oceanBits = 1;
    ui.bookOpen = false;
    int painted = 0;
    for (auto& obj : directory.offshore) {
        const auto& e = directory.all[obj.id];
        if (e.category != 17)
            continue;
        state.camera = {e.x, e.y, 590000, 0, 0};
        frame();
        if (has(ui.labelled, obj.id))
            ++painted;
        else
            log << "Not painted at source anchor " << obj.id << " " << e.x << " " << e.y << endl;
    }
    log << "Trench labels in individual views " << painted << endl;
    test(painted == directory.trenchCount, "Each trench label can appear without a selected article");
    ui.platesOn = true;
    ui.open(UI::Key);
    state.camera = {142.3, 11.3, 3100000, 0, 0};
    snap(L"structural-key");
    exportPng(root / L"plate-export.png");
    ui.changeLanguage(language, false);
}
