#pragma once
// Use the complete local edition. This test does not add synthetic named geometry.
void verifyWorldIndex(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto checkCase = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto capture = [&](Str file = L"") {
        if (file.empty())
            frame();
        else
            frame(root / (file + (chinese ? L"-zh.png" : L"-en.png")));
    };
    auto visible = [&](int id) {
        return any_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) { return b.action == id && b.h > 6; });
    };
    auto click = [&](int id, Str file = L"") {
        for (auto b : ui.buttons)
            if (b.action == id && b.h > 6) {
                int x = int((b.x + b.w * .5) * ui.scale), y = int((b.y + b.h * .5) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                capture(file);
                return;
            }
        log << "Missing action " << id << endl;
        throw runtime_error("Unreachable indexed subject");
    };
    auto contains = [](const vector<int>& list, int id) {
        return find(list.begin(), list.end(), id) != list.end();
    };
    capture();
    auto initial = state;
    vector<int> mainlands, passages, oceans, worlds;
    for (int i : ui.alphabet) {
        auto& e = directory.all[i];
        if (e.category == Gazetteer::WorldRegion)
            worlds.push_back(i);
        if (e.category == 30)
            mainlands.push_back(i);
        if (e.key.starts_with(L"strait-"))
            passages.push_back(i);
        if (ui.facets[i] == UI::Oceans)
            oceans.push_back(i);
    }
    checkCase(worlds.size() == 7, "Seven conventional regions in their own branch");
    checkCase(mainlands.size() == 6 && oceans.size() == 5 && passages.size() >= 9,
              "Six mainlands, five oceans and added passage anchors");
    checkCase(ui.facetTotals[UI::Waterfalls] == 4 && ui.facetTotals[UI::Isthmuses] >= 3,
              "Separate waterfalls and isthmuses");
    log << directory.all.size() << " total, " << directory.readings.size() << " physical summaries, "
        << ui.facetTotals[UI::Straits] << " straits and passages" << endl;
    for (auto& [index, reading] : directory.readings) {
        auto zh = Gazetteer::translatedKey(reading.prose);
        auto& subject = directory.all[index];
        bool portReference = subject.category == 15 && !directory.ports.at(subject.sourceRow)[15].empty() &&
                             directory.ports.at(subject.sourceRow)[16].starts_with(L"http");
        if ((reading.references.empty() && !portReference) || zh.empty() || !Gazetteer::hasHan(zh))
            log << "Missing data at row " << index << endl;
        ensure((!reading.references.empty() || portReference) && !zh.empty() && Gazetteer::hasHan(zh),
               "Missing reading or citation");
        auto targets = [&](const Str& text) {
            vector<int> ids;
            size_t first = 0;
            while ((first = text.find(L"[[", first)) != Str::npos) {
                auto sep = text.find(L':', first + 2), last = text.find(L"]]", first + 2);
                ensure(last != Str::npos && sep < last, "Reading syntax");
                int i = directory.find(text.substr(first + 2, sep - first - 2));
                if(i<0 || i==index || !contains(directory.all[index].related,i) || !contains(directory.all[i].related,index))
                    log<<"Unresolved reference: "<<index<<" -> "<<i<<endl;
                ensure(i >= 0 && i != index && contains(directory.all[index].related, i) &&
                           contains(directory.all[i].related, index),
                       "Invalid or one-way geographic reference");
                ids.push_back(i);
                first = last + 2;
            }
            sort(ids.begin(), ids.end());
            return ids;
        };
        ensure(targets(zh) == targets(reading.prose), "Bilingual references disagree");
    }
    for (auto key : {L"lake-9", L"lake-10", L"lake-465", L"lake-466", L"lake-467", L"point-104", L"point-163",
                     L"point-177", L"point-178"})
        ensure(directory.readings.contains(directory.find(key)), "Missing lake or falls reading");
    checkCase(true, "Bilingual physical relationships and sources");
    log << "Authored introductions " << directory.readings.size() << endl;
    for (bool zh : {false, true}) {
        state = initial;
        ui.pageState = {};
        ui.previousPages.clear();
        ui.nextPages.clear();
        ui.bookOpen = true;
        ui.changeLanguage(zh, false);
        ui.action(UI::NamesNone);
        capture();
        auto reviewList = [&](int category, const vector<int>& expected) {
            checkCase(ui.bookRows.size() == expected.size(), "All expected directory-only records");
            auto rows = ui.bookRows;
            for (int i : rows) {
                auto& entry = directory.all[i];
                ensure(contains(expected, i) && directory.readings.contains(i) && Gazetteer::hasHan(entry.zh),
                       "Missing subject or translation");
                if (!visible(UI::BookEntry + i)) {
                    ui.pageState.scroll = ui.bookMax;
                    capture();
                }
                float saved = ui.pageState.scroll;
                click(UI::BookEntry + i, entry.key);
                checkCase(ui.pageState.id == i && !visible(UI::BookLocate) && !visible(UI::BookProfile) &&
                              !entry.shapes,
                          "Reading without a coordinate or map action");
                auto& text = directory.readings.at(i).prose;
                auto begin = text.find(L"[[") + 2;
                int n = directory.find(text.substr(begin, text.find(L':', begin) - begin));
                auto prior = state;
                click(UI::BookEntry + n);
                log << "Body destination " << ui.pageState.id << " expected " << n << " year " << state.year
                    << " vs " << prior.year << " distance " << state.camera.dist << " vs " << prior.camera.dist
                    << endl;
                checkCase(ui.pageState.id == n && state.camera.x == prior.camera.x &&
                              state.camera.y == prior.camera.y && state.camera.dist == prior.camera.dist &&
                              state.year == prior.year,
                          "Body link reached a real geographic object without moving the globe");
                click(UI::BookBack);
                click(UI::BookBack);
                ensure(ui.pageState.scroll == saved && ui.pageState.category == category,
                       "Restore original folder and scroll");
            }
        };
        click(UI::BookGroup + UI::Regional, L"regional");
        click(UI::BookCategory + UI::WorldRegions, L"world-regions");
        reviewList(UI::WorldRegions, worlds);
        click(UI::BookParent);
        click(UI::BookParent);
        click(UI::BookGroup + UI::Physical);
        click(UI::BookGroup + UI::TerrainForms, L"landforms");
        click(UI::BookCategory + 30, L"mainlands");
        reviewList(30, mainlands);
        click(UI::BookParent);
        click(UI::BookParent);
        click(UI::BookGroup + UI::Marine, L"marine");
        click(UI::BookCategory + UI::Oceans, L"oceans");
        checkCase(ui.bookRows.size() == 5, "Five distinct oceans");
        for (int i : ui.bookRows)
            ensure(contains(oceans, i) && directory.readings.contains(i), "Expected named ocean");
        click(UI::BookParent);
        click(UI::BookCategory + UI::Estuaries, L"estuaries");
        checkCase(ui.bookRows.size() >= 6, "Estuaries and coastal lagoon entries");
        const int estuary = directory.find(L"marine-203");
        ensure(contains(ui.bookRows, estuary), "Estuary missing from the folder");
        // The localized sort can put this item below the fold.
        while (!visible(UI::BookEntry + estuary) && ui.pageState.scroll < ui.bookMax) {
            float prior = ui.pageState.scroll;
            ui.wheel(int((ui.bookX() + 40) * ui.scale), int((ui.panelY + 280) * ui.scale), -1.);
            capture();
            ensure(ui.pageState.scroll > prior, "Estuary list did not scroll");
        }
        click(UI::BookEntry + estuary, L"estuary");
        click(UI::BookEntry + directory.find(L"river-23"));
        ensure(ui.pageState.id == directory.find(L"river-23"), "Distinct downstream and upstream records");
        click(UI::BookBack);
        click(UI::BookBack);
        click(UI::BookParent);
        click(UI::BookCategory + UI::Straits, L"passages");
        for (int i : passages)
            ensure(contains(ui.bookRows, i), "Passage not in folder");
        click(UI::BookAll);
        for (auto ids : {mainlands, oceans, passages, worlds})
            for (int i : ids) {
                auto& e = directory.all[i];
                for (auto& q : {e.en, e.zh}) {
                    ensure(!q.empty(), "Missing bilingual title");
                    ui.bookAction(UI::BookClear);
                    for (auto c : q)
                        ui.character(c);
                    if (count(ui.bookRows.begin(), ui.bookRows.end(), i) != 1)
                        log << "Failed search row " << i << endl;
                    ensure(count(ui.bookRows.begin(), ui.bookRows.end(), i) == 1,
                           "Global bilingual search missing target");
                }
            }
        checkCase(true, "All reviewed mainlands, regions, oceans and straits found by both names");
        for (const auto& [key, target] : {pair{L"river-75", L"river-942"}, pair{L"region-656", L"seabed-1990"},
                                          pair{L"marine-54", L"marine-20"}}) {
            const int from = directory.find(key), to = directory.find(target);
            ensure(from >= 0 && to >= 0, "Unknown reading subject");
            ui.bookArticle(from);
            capture();
            auto pose = state.camera;
            int year = state.year;
            click(UI::BookEntry + to);
            ensure(ui.pageState.id == to, "Incorrect geographic destination");
            click(UI::BookBack);
            ensure(ui.pageState.id == from && ui.pageState.scroll == 0, "Restore revised paragraph");
            click(UI::BookForward);
            ensure(ui.pageState.id == to && state.year == year && state.camera.x == pose.x &&
                       state.camera.y == pose.y && state.camera.dist == pose.dist,
                   "Follow reading history without affecting the globe");
        }
        checkCase(true, "Revised river, island and strait links with history");
        ui.bookAction(UI::BookClose);
        ui.action(UI::NamesAll);
        auto catalogueOnly = mainlands;
        catalogueOnly.insert(catalogueOnly.end(), worlds.begin(), worlds.end());
        catalogueOnly.push_back(directory.find(L"region-725"));
        for (int i : ui.alphabet)
            if (directory.all[i].category == Gazetteer::GeographicReference)
                catalogueOnly.push_back(i);
        for (int i : catalogueOnly)
            ensure(i >= 0 && directory.all[i].directoryOnly(), "Catalogue-only physical regions");
        for (double distance : {NearDistance, 76000., 320000., 3600000., 15000000.}) {
            state.camera = {30., 36., distance, 0, 0};
            state.camera.bound();
            capture();
            for (int id : catalogueOnly) {
                ensure(!contains(ui.eligible, id) && !contains(ui.labelled, id),
                       "Unexpected mainland on globe");
                ensure(
                    none_of(ui.namedRows.begin(), ui.namedRows.end(), [&](auto& row) { return row.id == id; }),
                    "Mainland is a name candidate");
            }
        }
        checkCase(true,
                  "All names, near through whole globe, no mainland, world region or subcontinent candidates");
        ui.action(UI::NamesNone);
        ui.nameBits = 2;
        for (int i : passages) {
            auto& e = directory.all[i];
            state.camera = {e.x, e.y, 128000., 0, 0};
            for (int year : {-1000, -300, 1, 500}) {
                state.changeYear(year);
                capture(year == 1 ? e.key : L"");
                int wet = 0;
                gfx.heightAt(e.x, e.y, -1, &wet);
                vector<int> picked;
                ui.bookPick(e.x, e.y, -1, &picked);
                log << "Anchor " << e.x << " " << e.y << " year " << year << " water " << wet << " labelled "
                    << contains(ui.labelled, i) << " picked " << contains(picked, i) << endl;
                ensure(wet == 1 && contains(picked, i) && contains(ui.labelled, i),
                       "Check sea mask, label placement and picking");
            }
            click(UI::BookEntry + i);
            ensure(ui.pageState.id == i, "Label destination");
            click(UI::BookClose);
            ui.action(UI::NamesNone);
            capture();
            ensure(!contains(ui.labelled, i), "Passage label remains after disabling names");
            ui.nameBits = 2;
        }
        checkCase(true, "Passage water class, map names and actual label clicks");
    }
}
