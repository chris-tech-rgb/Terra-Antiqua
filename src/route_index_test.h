void verifyRouteIndex(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* m) {
        log << (ok ? "PASS " : "FAIL ") << m << endl;
        ensure(ok, m);
    };
    test(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Isolated renderer");
    transportPreference = root / L"roads-test.txt";
    set<int> seen;
    set<Str> labels;
    int grouped = 0, links = 0;
    set<int> corridors;
    int featured = 0, dated = 0, missing = 0, limit = -1, reference = -1, hypothesis = -1;
    for (const auto& [index, s] : directory.roadStudies) {
        const auto& e = directory.all[index];
        ensure(e.category == Gazetteer::Road && !s.ids.empty() && !directory.readings.at(index).references.empty(),
               "Invalid study");
        if (s.byTitle) {
            ++grouped;
            ensure(!e.related.empty() && ui.facets[index] == UI::NamedRoads, "Named route children");
            for (int id : s.ids) {
                ensure(directory.inNamedRoad(index, id), "Heading membership");
                corridors.insert(id);
                ++links;
            }
            continue;
        }
        if (s.earlier) {
            ++featured;
            ensure(s.later != 0 && s.dated() > 0 && !e.zh.empty(), "Comparison window or title");
            const auto& en = directory.readings.at(index).prose;
            const auto zh = Gazetteer::translatedKey(en);
            ensure(!zh.empty(), "Missing localized road comparison");
            for (const auto& text : {en, zh})
                for (size_t pos = 0; (pos = text.find(L"[[", pos)) != Str::npos; pos += 2) {
                    auto key = text.substr(pos + 2, text.find(L':', pos) - pos - 2);
                    if (directory.find(key) < 0) {
                        log << "Missing " << fs::path(key).string() << endl;
                        ++missing;
                    }
                }
        } else if (s.showHypotheses())
            hypothesis = index;
        else if (s.open)
            limit = index;
        else
            reference = index;
        for (int id : s.ids) {
            auto& r = directory.network.at(id);
            ensure(seen.insert(id).second && directory.roadPage(id) == index, "Segment association");
            labels.insert(r.name);
            if (r.first && r.last) {
                ++dated;
                ensure(s.earlier, "Missing comparison");
            }
        }
    }
    for (auto& [id, r] : directory.network) {
        ensure(seen.contains(id) == Gazetteer::roadHeading(r.name), "Index and literal label");
        ensure(Gazetteer::roadCredit(r.credit).find(L"imitsID") == Str::npos, "Source ID exposed");
    }
    for (auto& r : directory.roadParts)
        dated += r.start && r.end;
    log << featured << " comparisons / " << seen.size() << " segments / " << labels.size()
        << " headings / " << dated << " two-limit segments / " << directory.roadStudies.size()
        << " pages" << endl;
    log << grouped << " named pages / " << links << " memberships / " << corridors.size() << " distinct segments" << endl;
    test(grouped == 67 && links == 1022 && corridors.size() == 961, "All named memberships");
    test(featured == 15 && dated == 188 && labels.size() == 5874 && seen.size() == 14388,
         "Full source accounting");
    test(missing == 0, "Comparison place links resolve");
    test(limit >= 0 && reference >= 0 && hypothesis >= 0, "Source index examples");
    const int desert = directory.find(L"road-coptos-berenike");
    test(desert >= 0 && directory.roadStudies.at(desert).stationNotes.size() == 3, "Desert station notes");
    // A change in a shared segment's evidence must suppress the published result.
    // Exercise the uncached audit and restore the in-memory row before rendering.
    auto& grade = directory.network.at(1842).grade;
    const int originalGrade = grade;
    grade = 0;
    const bool rejected = !UI::auditDesert(directory).valid;
    grade = originalGrade;
    const auto restored = UI::auditDesert(directory);
    test(originalGrade == 1 && rejected && restored.valid && restored.paths[yearIndex(100)] == 4 &&
             count(restored.paths.begin(), restored.paths.end(), 0) == 1499,
         "Changed grade rejected, four conjectured paths in 100 CE only after restoration");
    ui.testDpi = 1;
    ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1536, 864, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER),
           "Resize");
    ui.open(UI::Closed);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        ui.bookOpen = false;
        state.material = State::Roads;
        state.playing = false;
        state.changeYear(-100);
        state.camera = {33.4, 25.65, 630000., 0, 0};
        networkReference = networkHypotheses = singleDateRoads = false;
        Str suffix = zh ? L"-zh.png" : L"-en.png";
        frame(root / (L"road-key" + suffix));
        bool reached = false;
        for (auto b : ui.buttons)
            if (b.action == UI::BookCategory + Gazetteer::Road) {
                int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                reached = true;
                break;
            }
        frame(root / (L"road-list" + suffix));
        test(reached && ui.bookOpen && ui.pageState.category == Gazetteer::Road, "Compact key opens directory");
        ui.action(UI::BookCategory + UI::NamedRoads);
        frame(root / (L"road-by-name" + suffix));
        test(ui.pageState.category == UI::NamedRoads && ui.bookRows.size() == 67, "Road name browser");
        for (auto& [row, s] : directory.roadStudies) {
            if (s.byTitle) {
                int y = state.year;
                ui.bookArticle(row);
                ui.action(UI::BookTravel);
                auto& key = directory.all[row].key;
                bool save = key == L"road-named-via-egnatia" || key == L"road-named-watling-street" ||
                            key == L"road-named-via-appia" || key == L"road-named-via-hadriana";
                if (save)
                    frame(root / (key + suffix));
                else
                    frame();
                if (ui.roadFocus.empty())
                    log << "No focus " << fs::path(key).string() << endl;
                ensure(!ui.roadFocus.empty() && state.year == y, "Named route preserves year and highlights traces");
                continue;
            }
            if (!s.earlier && row != limit && row != reference && row != hypothesis)
                continue;
            Str key = directory.all[row].key;
            log << fs::path(key).string() << endl;
            const int year = state.year;
            ui.bookArticle(row);
            frame({});
            ensure(state.year == year, "Reading changed year");
            ui.action(UI::BookTravel);
            frame(root / (key + suffix));
            ensure(!ui.cueOverflow && networkReference && !ui.roadFocus.empty(), "Selected geometry visible");
            if (!s.earlier) {
                ensure(state.year == year, "Reference jumped year");
                continue;
            }
            ensure(state.year == s.earlier, "Earlier comparison");
            auto view = state.camera;
            ui.action(UI::BookTravelLater);
            frame(root / (key + L"-late" + suffix));
            ensure(state.year == s.later && !ui.roadFocus.empty() && state.camera.x == view.x &&
                       state.camera.y == view.y && state.camera.dist == view.dist,
                   "Later comparison moved camera or lost geometry");
        }
        test(true, "Full comparison set, both times and three reference kinds");

        // Exercise the rendered controls, including links that require scrolling.
        auto clickInArticle = [&](int action, float height) {
            for (int attempt = 0; attempt < 20; ++attempt) {
                for (auto b : ui.buttons)
                    if (b.action == action && b.h >= height && b.w >= 4) {
                        int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
                        ui.down(x, y, false);
                        ui.up(x, y);
                        return true;
                    }
                if (ui.pageState.scroll >= ui.bookMax)
                    break;
                ui.pageState.scroll = min(ui.bookMax, ui.pageState.scroll + 180.f);
                frame();
            }
            return false;
        };
        ui.bookArticle(desert);
        ui.action(UI::BookTravelLater);
        frame();
        const auto view = state.camera;
        const auto& ids = directory.roadStudies.at(desert).ids;
        constexpr int counts[] = {17, 22, 21};
        for (int year = 99; year <= 101; ++year) {
            test(clickInArticle(UI::BookDesert99 + year - 99, 26), "Click date comparison");
            frame(root / (L"desert-" + to_wstring(year) + suffix));
            test(ui.pageState.id == desert && state.year == year && !state.playing && !networkReference &&
                     !ui.roadFocus.empty() && state.camera.x == view.x && state.camera.y == view.y &&
                     state.camera.dist == view.dist && ui.desertCheck.valid &&
                     ui.desertCheck.paths[yearIndex(year)] == (year == 100 ? 4 : 0) &&
                     count_if(ids.begin(), ids.end(), [&](int id) {
                         return directory.network.at(id).overlaps(year);
                     }) == counts[year - 99],
                 "Desert date, filtered segments, path count and unchanged camera");
        }
        ui.action(UI::BookTravelLater);
        frame();
        test(networkReference && state.year == directory.roadStudies.at(desert).later,
             "Original comparison restores cross-period references");

        const Str source = L"https://books.openedition.org/cdf/5231?lang=en#para-";
        auto checkSource = [&](const Str& url) {
            for (int attempt = 0; attempt < 20; ++attempt) {
                if (find(ui.bookActions.begin(), ui.bookActions.end(), url) != ui.bookActions.end())
                    return true;
                if (ui.pageState.scroll >= ui.bookMax)
                    break;
                ui.pageState.scroll = min(ui.bookMax, ui.pageState.scroll + 260.f);
                frame();
            }
            return false;
        };
        test(checkSource(source + L"121"), "Road overview links to station catalogue");
        struct StationCheck {
            const wchar_t* key;
            int section;
        };
        constexpr StationCheck stations[] = {
            {L"phoinikon", 122}, {L"didymoi", 123}, {L"aphrodite", 125}, {L"kompasi", 127}, {L"dios", 128},
            {L"xeron", 130}, {L"duwayj", 133}, {L"apollonos", 136}, {L"novum", 140}, {L"trogodyticum", 143}};
        for (auto [key, section] : stations) {
            const int row = directory.find(Str(L"feature-desert-") + key);
            const bool located = section < 140;
            log << "Catalogue section " << section << endl;
            ui.pageState.scroll = 0;
            frame();
            test(row >= 0 && clickInArticle(UI::BookEntry + row, 7) && ui.pageState.id == row,
                 "Station link opens intended article");
            frame();
            const auto before = state.camera;
            test(directory.all[row].hasLocator() == located, "Only placed stations have a locator");
            if (located)
                test(clickInArticle(UI::BookLocate, 24), "Locate button for surveyed station");
            else {
                test(none_of(ui.buttons.begin(), ui.buttons.end(), [](const auto& b) {
                    return b.action == UI::BookLocate;
                }), "No locate button for unplaced well");
                ui.action(UI::BookLocate);
            }
            if (section == 123 || section == 140)
                frame(root / (Str(L"desert-") + key + suffix));
            else
                frame();
            test(ui.locatorDrawn == located && (located ? ui.locatedSite == row :
                     ui.locatedSite < 0 && state.camera.x == before.x && state.camera.y == before.y &&
                     state.camera.dist == before.dist), "Only a located station draws a pin and changes the view");
            test(checkSource(source + to_wstring(section)), "Station source links to the right section");
            if (section >= 136)
                test(checkSource(L"https://www.attalus.org/pliny/hn6b.html#102"), "Pliny source link");
            ui.action(UI::BookBack);
            frame();
            test(ui.pageState.id == desert && !ui.locatorDrawn && ui.locatedSite < 0,
                 "Return to road clears transient station locator");
        }
    }
}
