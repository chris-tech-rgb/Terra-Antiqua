#pragma once
// Hidden replay on the real desktop renderer, hit table and reading history.
void verifyKeyLinks(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt"), targets(root / L"targets.tsv");
    targets << "locale\tview\tmap\tdate\tkey\tx\ty\twidth\theight\n";
    auto checkCase = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto token = [](const Str& s) {
        string a;
        for (auto c : s)
            a.push_back(char(c));
        return a;
    };
    auto draw = [&](Str file = L"") {
        if (file.empty())
            frame();
        else
            frame(root / (file + (chinese ? L"-zh.png" : L"-en.png")));
    };
    auto resize = [&](int w, int h, float dpi) {
        ui.testDpi = dpi;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, w, h, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Key viewport");
    };
    auto snapshot = [&]() {
        const auto& c = state.camera;
        return make_tuple(make_tuple(c.x, c.y, c.dist, c.tilt, c.heading, state.gain),
                          make_tuple(state.year, state.march, state.fractions, state.playing, state.material,
                                     state.selected, state.direct, state.contourMetres, state.mapValues),
                          make_tuple(gfx.showDrainage, gfx.showSeaIce, ui.nameBits, ui.oceanBits, ui.platesOn,
                                     ui.plateText, ui.portNames, ui.waterworkNames, ui.evidenceNames(), chinese));
    };
    auto findButton = [&](int action, bool inBook) {
        return find_if(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
            return b.action == action &&
                   (action == UI::Legend ? b.y < 70
                    : inBook             ? b.x >= ui.bookX()
                                         : b.x < ui.panelX + ui.panelW) &&
                   b.h >= 7;
        });
    };
    auto nudge = [&]() {
        float prev = ui.scroll;
        ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale), int((ui.panelY + ui.panelH / 2) * ui.scale), -3);
        draw();
        ensure(ui.scroll > prev, "Legend scroll");
    };
    auto press = [&](int action, bool inBook = false, Str file = L"") {
        auto it = findButton(action, inBook);
        if (it == ui.buttons.end()) {
            log << "Missing action " << action << ", mode " << state.material << ", year " << state.year
                << endl;
            throw runtime_error("Unreachable key action");
        }
        int x = int((it->x + .5f * it->w) * ui.scale), y = int((it->y + .5f * it->h) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
        draw(file);
    };
    auto has = [&](const wchar_t* id) { return findButton(ui.keyTarget(id), false) != ui.buttons.end(); };
    auto follow = [&](const wchar_t* id, Str file = L"") {
        while (!has(id) && ui.panel == UI::Key && ui.scroll < ui.maxScroll)
            nudge();
        if (ui.panel == UI::Key && has(id) && findButton(ui.keyTarget(id), false)->h < 18 &&
            ui.scroll < ui.maxScroll)
            nudge();
        auto before = snapshot();
        auto layers = gfx.layers;
        int action = ui.keyTarget(id);
        log << "Opening " << token(id) << ", mode " << state.material << ", year " << state.year << endl;
        ensure(action >= UI::BookEntry, "Missing concept");
        press(action, false, file);
        ensure(before == snapshot() && layers == gfx.layers && ui.bookOpen &&
                   ui.pageState.id == action - UI::BookEntry,
               "Open reading without side effects");
    };
    auto start = state;
    const auto layers = gfx.layers;
    checkCase(!IsWindowVisible(gfx.hwnd) && gfx.hasFloe && gfx.hasIceSupport,
              "Offline test window and local edition");
    for (bool zh : {false, true}) {
        log << (zh ? "zh-CN" : "English") << endl;
        state = start;
        state.playing = false;
        state.direct = false;
        state.camera = {142, 39.7, 528000, 0, 0};
        state.changeYear(-1);
        gfx.layers = layers;
        gfx.showSeaIce = gfx.showDrainage = true;
        ui.previousPages.clear();
        ui.nextPages.clear();
        ui.pageState = {};
        ui.bookOpen = false;
        ui.action(UI::NamesNone);
        ui.platesOn = false;
        ui.filter = false;
        ui.changeLanguage(zh, false);
        resize(1366, 768, 1);
        int subjects = 0;
        for (int n : ui.alphabet) {
            auto& e = directory.all[n];
            if (e.category < Gazetteer::KeyRelief || e.category > Gazetteer::KeyEvidence)
                continue;
            ++subjects;
            ensure(e.directoryOnly() && !e.shapes && !e.zh.empty() &&
                       UI::parentOfFacet(ui.facets[n]) == UI::MapConcepts,
                   "Misplaced legend reference");
            for (auto& search : {e.en, e.zh}) {
                ui.pageState.id = -2;
                ui.pageState.query = search;
                ui.rebuildBook();
                ensure(count(ui.bookRows.begin(), ui.bookRows.end(), n) == 1, "Bilingual index lookup");
            }
        }
        log << subjects << " searchable map concepts" << endl;
        ui.pageState = {};
        ui.bookOpen = true;
        draw();
        press(UI::BookGroup + UI::MapConcepts, true, L"guide");
        checkCase(ui.branchTotals[UI::MapConcepts] == subjects && subjects > 0,
                  "Each guide reachable in both languages");
        press(UI::BookClose, true);
        map<Str, int> seen;
        int checks = 0;
        auto audit = [&](Str name) {
            const auto before = snapshot();
            const auto display = gfx.layers;
            for (auto b : ui.buttons) {
                if (b.action < UI::BookEntry || b.action >= UI::BookEntry + int(directory.all.size()) ||
                    b.x >= ui.panelX + ui.panelW || b.h < 7)
                    continue;
                int n = b.action - UI::BookEntry;
                auto& e = directory.all[n];
                if ((e.category < Gazetteer::KeyRelief || e.category > Gazetteer::KeyEvidence) &&
                    !e.key.starts_with(L"change-"))
                    continue;
                targets << (zh ? "zh" : "en") << '\t' << token(name) << '\t' << state.material << '\t'
                        << state.year << '\t' << token(e.key) << '\t' << b.x << '\t' << b.y << '\t' << b.w
                        << '\t' << b.h << endl;
                int x = int((b.x + b.w * .5f) * ui.scale), y = int((b.y + b.h * .5f) * ui.scale);
                ui.mx = x / ui.scale;
                ui.my = y / ui.scale;
                ensure(ui.under() == b.action, "Overlap in visible legend");
                // Use all actual hit rectangles, including the swatch and last text line.
                for (float dx : {.05f, .94f}) {
                    ui.mx = b.x + b.w * dx;
                    ui.my = b.y + b.h - 2;
                    ensure(ui.under() == b.action, "Clipped or overlapping symbol");
                }
                ui.down(x, y, false);
                ui.up(x, y);
                ensure(ui.bookOpen && ui.pageState.id == n && before == snapshot() && display == gfx.layers,
                       "Wrong legend destination");
                ++seen[e.key];
                ++checks;
            }
            ui.hint.clear();
            ui.hot = 0;
        };
        auto page = [&](Str label) {
            ui.open(UI::Key);
            draw(label);
            audit(label);
            draw();
            int count = 0;
            while (ui.scroll < ui.maxScroll && count < 15) {
                nudge();
                audit(label + L"-scroll");
                ++count;
            }
            ensure(count < 15, "Unbounded key scroll");
        };
        for (int i = 0; i < State::MapCount; ++i) {
            ui.open(UI::Closed);
            ui.bookOpen = false;
            ui.action(UI::Layer + i);
            auto name = to_wstring(i);
            draw(L"compact-" + name);
            ensure(state.material == i, "Map choice");
            if (i >= 4)
                ensure(has(ui.scaleConcept(i)), "Missing compact scale");
            audit(L"compact-" + name);
            draw();
            press(UI::Legend);
            ensure(ui.panel == UI::Key && has(ui.mapConcept(i)), "Expanded key title");
            follow(ui.mapConcept(i), L"map-" + name);
            audit(L"expanded-" + name);
            draw();
            if (i == 14) {
                follow(L"tundra", L"biome-class");
                ensure(has(L"tropical-forest") && has(L"ice-class"), "Individual biome labels");
            }
            if (i == 1) {
                follow(L"marine-depth", L"depth");
                follow(L"elevation", L"height");
            }
            if (i == 3) {
                follow(L"study-area");
                state.direct = true;
                ui.filter = true;
                draw(L"sites-only");
                ensure(has(L"sample-site") && !has(L"study-area") && has(L"dating"), "Direct evidence state");
                state.direct = false;
                ui.filter = false;
            }
            if (i == 4) {
                state.contourMetres = 100;
                draw(L"contours-100");
                follow(L"contours");
            }
            if (i == 7 || i == 9 || i == 14) {
                state.mapValues[i][0] = 2;
                draw();
                audit(L"class-filter");
            }
            if (i == 10 || i == 11 || i == 13 || i == 15) {
                state.mapValues[i][0] = 1;
                draw(L"limit-" + name);
                audit(L"filtered");
            }
        }
        checkCase(true, "All 19 map keys, compact and full, discrete labels, scales, filters and history");
        state.camera = {90.55, 40.25, 235000, 0, 0};
        ui.platesOn = false;
        ui.oceanBits = 0;
        ui.action(UI::Layer);
        ui.open(UI::Closed);
        for (auto [year, id] : {pair{-700, L"inferred-water"}, pair{359, L"inferred-water"},
                                pair{360, L"exposed-bed"}, pair{471, L"unknown-water"}}) {
            state.changeYear(year);
            draw();
            if (!has(id))
                draw(L"check-lop-" + to_wstring(year));
            follow(id, L"lop-" + to_wstring(year));
            for (auto alt : {L"inferred-water", L"exposed-bed", L"unknown-water"})
                if (Str(alt) != id)
                    ensure(!has(alt), "Stale lake link");
            audit(L"lop");
        }
        checkCase(true, "Lop Nur lake scenarios change without stale click targets");
        for (auto id : {L"@change-ravenna", L"@change-titicaca", L"@change-baltic", L"@change-longmu",
                        L"@change-kameni", L"@change-place-mobile", L"@change-greenland"})
            ensure(ui.keyTarget(id) >= UI::BookEntry, "Missing regional reading");
        state.camera = {11.95025, 44.39975, 138000, 0, 0};
        state.changeYear(1);
        draw();
        follow(L"@change-ravenna", L"regional");
        checkCase(ui.pageState.id == directory.find(L"change-ravenna"), "Existing change in a compact key");
        state.camera = {-47, -73, 2450000, 0, 0};
        state.changeYear(1);
        for (bool march : {true, false}) {
            state.march = march;
            gfx.showSeaIce = true;
            gfx.layers.snow = true;
            gfx.layers.vegetation = true;
            ui.open(UI::Key);
            draw();
            follow(L"sea-ice", march ? L"march" : L"september");
            follow(L"ice-shelf", march ? L"shelf-march" : L"shelf-september");
            page(L"ice-on");
            gfx.showSeaIce = false;
            gfx.layers.snow = false;
            gfx.layers.vegetation = false;
            ui.scroll = 0;
            draw();
            ensure(!has(L"ice-supplement") && !has(L"no-marine") && !has(L"woodland"),
                   "Removed stale visibility links");
            follow(L"land-ice", L"ice-off");
            page(L"hidden-layers");
        }
        checkCase(true, "Seasonal, supplemental, land ice and shelf keys");
        gfx.showSeaIce = true;
        gfx.layers = layers;
        gfx.layers.isobaths = gfx.layers.contours = gfx.layers.highlight = true;
        ui.oceanBits = 1;
        ui.platesOn = true;
        state.camera = {179.8, 55, 595000, 0, 0};
        resize(1000, 670, 1.5f);
        ui.open(UI::Key);
        draw();
        follow(L"contours");
        follow(L"isobaths", L"both-lines");
        follow(L"highlight");
        follow(L"dextral", L"plate-right");
        follow(L"sinistral", L"plate-left");
        page(L"layered");
        checkCase(true, "Narrow scrolling overlay symbols and independent transform senses");
        ui.platesOn = false;
        ui.oceanBits = 0;
        gfx.layers = layers;
        state.changeYear(-1);
        state.camera = {30.2, 31.2, 350000, 0, 0};
        ui.action(UI::Layer + 3);
        page(L"coast");
        state.camera = {35.195, 33.272, 53000, 0, 0};
        state.changeYear(-332);
        page(L"tyre");
        state.camera = {27.18, 37.53, 112000, 0, 0};
        state.changeYear(-300);
        page(L"study");
        ui.scroll = 0;
        draw();
        follow(L"lagoon", L"lagoon");
        ui.action(UI::Layer + 2);
        state.camera = {11.95025, 44.39975, 138000, 0, 0};
        page(L"water");
        state.camera = {117.47, 38.51, 218000, 0, 0};
        page(L"tidal");
        state.camera = {90.55, 40.25, 235000, 0, 0};
        state.changeYear(1);
        ui.open(UI::Closed);
        draw();
        follow(L"lake-stage", L"stage");
        audit(L"stage");
        ui.open(UI::Key);
        state.camera = {142, 39.7, 528000, 0, 0};
        ui.action(UI::Layer + 12);
        bool warm = gfx.hasWarm;
        gfx.hasWarm = false;
        draw(L"missing-field");
        ensure(has(L"missing") && !has(L"marine-depth"), "Unavailable climate grid");
        gfx.hasWarm = warm;
        draw();
        follow(L"warm-quarter");
        ui.action(UI::Layer);
        state.camera = {-82.21, 38.79, 180000, 0, 0};
        ui.focusNetwork(directory.find(L"river-92"), true);
        draw();
        for (int n = 0; n < 8; ++n) {
            audit(L"trace");
            if (has(L"upstream"))
                draw(L"trace");
            if (ui.scroll >= ui.maxScroll)
                break;
            nudge();
        }
        checkCase(true, "Regional and seasonal terms use the active context");
        ui.action(UI::Layer);
        ui.portNames = true;
        for (auto [x, y, yr] : {tuple{12.28, 41.75, -200}, tuple{12.26, 41.78, 180}, tuple{29.89, 31.21, -260},
                                tuple{35.47, 23.91, 120}}) {
            state.camera = {x, y, 56000, 0, 0};
            state.changeYear(yr);
            page(L"harbour-" + to_wstring(yr));
        }
        ui.portNames = false;
        ui.waterworkNames = true;
        state.camera = {110.68611, 25.60278, 85000., 0, 0};
        state.changeYear(150);
        page(L"waterworks");
        ui.waterworkNames = false;
        state.camera = {50., 42., 252000, 0, 0};
        state.changeYear(-1);
        ui.open(UI::Key);
        ui.bookArticle(directory.find(L"reading-eurasia"));
        draw();
        ui.wheel(int((ui.bookX() + ui.panelW / 2) * ui.scale), int((ui.bookY + ui.bookView / 2) * ui.scale),
                 -1);
        draw();
        float saved = ui.pageState.scroll;
        ensure(saved > 0, "Need scrolled article");
        state.play();
        follow(L"open-water");
        auto back = ui.previousPages.size();
        state.tick(2.1 / state.rate());
        state.march = !state.march;
        draw(L"playback");
        ensure(ui.pageState.id == directory.find(L"legend-open-water") && state.year > 0 &&
                   ui.previousPages.size() == back,
               "Article drift during playback");
        press(UI::BookBack, true);
        ensure(ui.pageState.id == directory.find(L"reading-eurasia") && ui.pageState.scroll == saved,
               "Lost article position");
        press(UI::BookForward, true);
        checkCase(ui.pageState.id == directory.find(L"legend-open-water") && state.playing,
                  "History and reading position across era and month");
        state.playing = false;
        state.camera = {14.4848,40.7493,46000.,0,0};
        state.changeYear(79);
        settlementDisplay=true;
        ui.bookOpen=false;
        page(L"settlement");
        settlementDisplay=false;
        ui.printing = true;
        ensure(ui.keyTarget(L"open-water") == -1, "Printed legend registered a link");
        ui.printing = false;
        exportPng(root / (zh ? L"export-zh.png" : L"export-en.png"));
        log << checks << " hit rectangles, " << seen.size() << " destinations" << endl;
        int linked = 0;
        for (auto& record : directory.all)
            if (record.category >= Gazetteer::KeyRelief && record.category <= Gazetteer::KeyEvidence) {
                if (seen.contains(record.key))
                    ++linked;
                else
                    log << "Not hit " << token(record.key) << endl;
            }
        checkCase(linked == subjects, "Every map key article reached through a displayed mark or caption");
        for (auto& [k, n] : seen)
            log << token(k) << " " << n << endl;
    }
}
