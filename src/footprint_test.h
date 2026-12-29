// Exercise the catalogue, map and the lower-left list through their public controls.
void verifyFootprints(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    test(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Private verification window");
    transportPreference = root / L"transport-test.txt";
    groupPreference = root / L"group-test.txt";
    const int row = directory.find(L"person-horace");
    const int paul = directory.find(L"person-paul");
    test(paul >= 0 && directory.people.at(1).row == paul && directory.people[1].trips.size() == 6,
         "Paul has six groups including the journey to Rome");
    test(row >= 0 && directory.people.size() == 21 && directory.people.front().row == row,
         "Each reviewed person is in the directory");
    auto& person = directory.people.front();
    int h = person.trips[person.primary].start;
    int italy = int(directory.people[1].stops.size()) - 6;
    const int elder = directory.find(L"person-pliny-elder");
    test(person.trips.size() == 3 && person.stops[h+12].kind == 3 && person.stops[h+13].kind == 3,
         "All passages retained, two locations unresolved");
    for (auto& p : person.stops)
        ensure(p.row >= 0 && p.row != row && !p.activity.empty() && !p.lines.empty(), "Missing evidence page");
    ui.testDpi = 1.f;
    auto click = [&](int id) {
        for (auto b : ui.buttons) {
            if (b.action != id || b.h < 12)
                continue;
            int x = int((b.x + b.w * .5f) * ui.scale), y = int((b.y + b.h * .5f) * ui.scale);
            ui.mx = x / ui.scale;
            ui.my = y / ui.scale;
            if (ui.under() != id)
                continue;
            ui.down(x, y, false);
            ui.up(x, y);
            frame();
            return;
        }
        log << "Unavailable control " << id << endl;
        ensure(false, "Missing footprint control");
    };
    auto scrollTo = [&](int id) {
        int attempts = 0;
        while (none_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
            return b.action == id && b.x >= ui.bookX() && b.h >= 20;
        }) && ui.pageState.scroll < ui.bookMax && attempts++ < 80) {
            ui.pageState.scroll = min(ui.pageState.scroll + 150, ui.bookMax);
            frame();
        }
    };
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        if (zh) {
            for (const auto& a : directory.people) {
                test(tr(a.trips.front().label) != a.trips.front().label && tr(directory.readings.at(a.row).prose) != directory.readings.at(a.row).prose,
                     "Localized journey and opening");
                for (const auto& p : a.stops)
                    ensure(!p.activity.empty() && tr(p.activity) != p.activity && (p.note.empty() || tr(p.note) != p.note),
                           "Missing localized activity or location note");
            }
        }
        Str suffix = zh ? L"-zh.png" : L"-en.png";
        auto shot = [&](const Str& name) { frame(root / (name + suffix)); };
        ui.tripChoice.clear();
        ui.open(UI::Closed);
        ui.bookOpen = false;
        ui.pageState = {};
        state.changeYear(57);
        state.march = zh;
        state.camera = {32.7, 35., 135000., 0, 0};
        ui.selectVoyage(directory.voyage, false);
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1536, 864,
                            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE, "Resize");
        frame();
        ui.action(UI::PeoplePicker);
        shot(L"people");
        test(ui.currentBranch() == UI::Human && ui.bookRows.size() == directory.people.size() && elder >= 0, "Human geography and People");
        scrollTo(UI::BookEntry + row);
        click(UI::BookEntry + row);
        shot(L"reading");
        test(ui.footprints.empty() && !ui.footprintCount && state.year == 57, "Reading has no map side effects");
        for (const auto& query : {Str(L"Horace"), Str(L"Horatius"), directory.all[row].zh}) {
            const auto& words = directory.all[row].words;
            test(!query.empty() && words.find(Gazetteer::fold(query)) != Str::npos, "Indexed name and alias");
        }
        click(UI::PersonMember);
        test(state.year == 57 && state.camera.x == 32.7 && state.march == zh && ui.voyages.size() == 1,
             "Compare in place without changing sea journeys");
        click(UI::BookClose);
        click(UI::PersonFocus);
        shot(L"comparison");
        log << "Visible stops " << ui.footprintCount << endl;
        test(ui.bookOpen && ui.pageState.id == row && state.year == 57 && ui.footprintCount == 17,
             "Name opens and locates the itinerary with both comparison lists active");
        click(UI::PeopleTime);
        test(ui.footprintCount == 0 && ui.footprints.size() == 1, "Other periods hidden on request");
        click(UI::PersonView);
        shot(L"journey");
        test(ui.footprintCount == 17 && state.year == -37 && state.march == zh &&
             ui.footprints.size() == 1, "One representative year and 17 mapped passages");
        ui.bookOpen = false;
        shot(L"map");
        test(ui.trailDashes && ui.personPaths.size() == directory.people.size() && count_if(ui.personPaths[0].begin(), ui.personPaths[0].end(), [](auto& r){return r.trip == 1;}) == 27,
             "The Appian segment is split at the water transfer");
        roadDisplay = networkReference = singleDateRoads = true;
        ui.move(0, 0);
        shot(L"roads");
        test(!ui.visibleBearings.empty(), "Arrows visible with the background road network");
        const auto fullItinerary = state.camera;
        state.camera = {13.9, 41.37, 326000., 0, 0};
        shot(L"road-detail");
        state.camera = fullItinerary;
        frame();
        auto visitMark = [&](int n, int k, Str file) {
            for (int j = 0; j < int(ui.personMarks.size()); ++j) {
                auto m = ui.personMarks[j];
                if (m.person != n || m.index != k)
                    continue;
                ui.move(int(m.x * ui.scale + .5f), int(m.y * ui.scale + .5f));
                shot(file);
                test(ui.enlarged == j && ui.under() == UI::BookEntry + ui.markStop(m).row,
                     "Hover expands only the selected location and preserves the link");
                ui.move(1, 1);
                frame();
                test(ui.enlarged < 0, "Pointer leave restores the small marker");
                return;
            }
            ensure(false, "Expected footprint was not drawn");
        };
        visitMark(0, h + 9, L"hover");
        click(UI::PeopleRoutes);
        test(!ui.trailDashes && ui.visibleBearings.empty() && ui.footprintCount == 17 && !ui.visibleRoads.empty(),
             "Hide inferred routes without hiding stops or roads");
        shot(L"points");
        click(UI::PeopleRoutes);
        roadDisplay = networkReference = singleDateRoads = false;
        ui.move(1, 1);
        exportPng(root / (L"export" + suffix));
        frame();
        click(UI::BookEntry + person.stops[h + 2].row);
        shot(L"forum");
        test(ui.pageState.id == person.stops[h + 2].row, "Marker opens the place");
        click(UI::PersonLocality);
        test(ui.footprintCount && state.camera.dist < 50000. && state.year == -37,
             "The place itself offers an accurate locator");
        click(UI::PersonFocus);
        scrollTo(UI::PersonPin + h + 2);
        click(UI::PersonPin + h + 2);
        shot(L"passage");
        test(ui.footprintCount > 0 && state.camera.dist < 50000. && state.year == -37,
             "Individual passage frames the location");
        ui.pageState.scroll = 0;
        frame();
        click(UI::PersonFocus);
        const auto pose = state.camera;
        click(UI::PersonHide);
        test(!ui.footprintCount && ui.footprints.size() == 1, "Individual visibility off");
        click(UI::PersonHide);
        ui.action(UI::HumanToggle);
        frame();
        test(!ui.footprintCount && !ui.voyages.empty(), "Group hides both lists without clearing them");
        ui.action(UI::HumanToggle);
        frame();
        test(ui.footprintCount == 17 && ui.voyages.size() == 1, "Return after group restore");
        click(UI::PersonRemove);
        test(!ui.footprintCount && ui.footprints.empty() && ui.voyages.size() == 1 && state.year == -37 &&
             state.camera.x == pose.x && state.camera.dist == pose.dist, "Removal preserves camera, date and voyage");
        click(UI::PersonMember);
        click(UI::PersonMember);
        test(!ui.footprintCount && ui.footprints.empty(), "Remove from reading without a residual marker");
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1190, 730,
                            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE, "Compact view");
        frame();
        click(UI::PersonView);
        shot(L"compact");
        test(ui.footprintCount == 17, "Compact view retains 17 marks");
        for (int i : {12, 13}) {
            ui.bookArticle(person.stops[h + i].row);
            shot(i == 12 ? L"trivicum" : L"unnamed");
            test(none_of(ui.buttons.begin(), ui.buttons.end(), [](auto& b) {
                    return b.action == UI::PersonLocality || b.action == UI::BookLocate;
                 }), "No geographic locator for unresolved places");
        }
        click(UI::PeopleFold);
        click(UI::PeopleClear);
        test(ui.footprints.empty() && !ui.footprintCount && ui.voyages.size() == 1, "Clear folded footprints only");
        ui.bookArticle(paul);
        shot(L"paul-reading");
        click(UI::PersonTrip + 5);
        ui.move(0, 0);
        shot(L"paul");
        const auto fullPaul = state.camera;
        state.camera = {15.78, 38.23, 46000., 0, 0};
        shot(L"strait");
        state.camera = fullPaul;
        frame();
        log << "Paul " << state.year << " marks " << ui.footprintCount << " gaps " << ui.seaGaps
            << " strokes " << ui.trailDashes << endl;
        int oceanSamples = 0, dry = 0;
        for (const auto& path : ui.personPaths.at(1)) {
            if (path.fid || path.trip != 5)
                continue;
            for (auto [lon, lat] : path.points) {
                int wet = 0;
                gfx.heightAt(lon, lat, -1, &wet);
                ++oceanSamples;
                if (wet != 1 && dry++ < 8)
                    log << "Dry at " << lon << ", " << lat << endl;
            }
        }
        log << oceanSamples << " sea samples, " << dry << " dry" << endl;
        test(oceanSamples > 2000 && !dry && !ui.seaGaps, "Paul's illustrative passage stays at sea");
        test(state.year == 60 && ui.footprintCount == 17 && ui.trailDashes > 0, "Journey to Rome in Acts");
        visitMark(1, italy + 2, L"puteoli");
        ui.bookArticle(row);
        frame();
        click(UI::PersonMember);
        click(UI::PersonFocus + 1);
        ui.move(0, 0);
        shot(L"together");
        test(ui.footprints.size() == 2 && ui.footprintCount == 34 && state.year == 60,
             "Two dated accounts without losing a shared stop");
        click(UI::PeopleFit);
        ui.move(1, 1);
        shot(L"fit");
        test(state.year == 60 && ui.footprintCount == 34, "Fit both journeys without changing the date");
        visitMark(0, h, L"rome-horace");
        visitMark(1, italy + 5, L"rome-paul");
        click(UI::BookEntry + person.stops[h].row);
        shot(L"rome-activities");
        test(ui.pageState.id == person.stops[h].row, "Open shared location");
        click(UI::PersonFocus + 1);
        click(UI::PeopleFit);
        click(UI::PeopleTime);
        test(ui.footprintCount == 17, "Time filter leaves only Paul");
        click(UI::PeopleTime);
        click(UI::PersonRemove);
        test(ui.footprintCount == 17 && ui.footprints[0].person == 1 && ui.footprints[0].colour == 1,
             "Paul keeps his own colour after removing Horace");
        click(UI::PeopleClear);
        click(UI::VoyageClear);
        for (int n : {19, 20, 15, 16, 17, 18, 10, 11, 12, 13, 14, 6, 7, 8, 9, 5, 4, 1, 0, 2, 3}) {
            const auto& rec = directory.people[n];
            ui.bookArticle(rec.row);
            ui.pageState.scroll = 0;
            frame();
            for (int t = 0; t < int(rec.trips.size()); ++t) {
                const int priorYear = state.year;
                scrollTo(rec.trips.size() == 1 ? UI::PersonView : UI::PersonTrip + t);
                click(rec.trips.size() == 1 ? UI::PersonView : UI::PersonTrip + t);
                ui.move(0, 0);
                shot(L"person-" + to_wstring(n) + L"-" + to_wstring(t));
                set<int> expected;
                for (auto& p : rec.stops)
                    if (p.kind < 3 && p.trip == t) expected.insert(p.row);
                log << "Trip " << n << " " << t << ": " << ui.footprintCount << " of " << expected.size()
                    << ", gaps " << ui.seaGaps << endl;
                for (auto& path : ui.personPaths[n]) {
                    if (path.trip != t || path.fid) continue;
                    int gaps = 0;
                    for (auto [x,y] : path.points) {
                        int wet = 0;
                        gfx.heightAt(x, y, -1, &wet);
                        if (wet != 1 && !gaps++) log << "First dry " << x << ", " << y << endl;
                    }
                    test(!gaps, "Sea guides stay offshore at every sample");
                    if (n == 5) {
                        log << "Rutilius " << t << " water samples " << path.points.size() << ", dry " << gaps << endl;
                        test(!gaps, "Northbound passage stays at sea");
                        for (auto [lon, lat] : path.points) {
                            float x, y;
                            ensure(gfx.camera.project(lon, lat, 0, x, y) && x / ui.scale < ui.bookX() - 110,
                                   "Course runs behind the right toolbar");
                        }
                    }
                    if (gaps) log << "Dry " << gaps << " / " << path.points.size() << " from " << path.points.front().first << endl;
                }
                test(ui.footprintCount == int(expected.size()), "All mapped places fit the selected journey");
                test(!ui.seaGaps, "Sea legs stay over model water");
                log << "Ends " << n << " " << t << ": " << ui.endpointLabels << endl;
                log << "Directions " << n << " " << t << ": " << ui.visibleBearings.size() << endl;
                for (auto& a : ui.visibleBearings) {
                    ensure(a.person == n && a.trip == t, "An arrow from another itinerary survived");
                    for (auto& m : ui.personMarks)
                        ensure(hypotf(m.x - a.x, m.y - a.y) >= 12.99f, "Direction obscures a place");
                }
                // Check geometry and rendered cues independently. A route can exist in
                // the data but be too short to survive clipping or marker exclusion.
                const bool pointOnly = (n == 3 && t == 1) || (n == 9 && t < 2) ||
                    (n == 11 && t == 0) || (n == 12 && t == 2) ||
                    (n == 13 && t != 1) || (n == 14 && t > 0) || (n == 20 && t > 0);
                log << "Coverage " << n << " " << t << " " << ui.trailDashes << " " << ui.visibleBearings.size() << endl;
                test(ui.routesInComparison() != pointOnly && (ui.trailDashes > 0) != pointOnly,
                     "Visible passages follow the coverage register");
                test(ui.visibleBearings.empty() == pointOnly, "Arrow coverage at the framed scale");
                if (pointOnly) {
                    test(ui.placeOnlyReason() != tr(L"Places only"), "Give the reason for place-only records");
                }
                if (n == 8 && t < 4) {
                    int roads = 0, sea = 0;
                    for (const auto& path : ui.personPaths[n])
                        if (path.trip == t) path.fid ? ++roads : ++sea;
                    constexpr int legs[]{30, 28, 21, 23};
                    test(roads == legs[t] && sea == int(t == 2), "Augustine route set by episode");
                }
                if (n == 8 && t == 2) {
                    click(UI::PeopleRoutes);
                    test(!ui.trailDashes && ui.visibleBearings.empty() && ui.footprintCount == 3,
                         "Hide the sea and land guides, keep Augustine's places");
                    click(UI::PeopleRoutes);
                    test(ui.trailDashes && !ui.visibleBearings.empty(), "Restore the guides");
                }
                if (n >= 15) {
                    constexpr int mapped[][9] = {{3, 6, 8, 8, 5, 4, 4}, {4, 3, 5}, {5, 4, 6}, {3}, {5, 6, 4, 9, 7, 5, 5, 4, 9}, {4, 3, 2}};
                    test(t < 9 && ui.footprintCount == mapped[n-15][t], "Greek travel locations by section");
                    test(!directory.all[rec.row].zh.empty() && all_of(rec.stops.begin(), rec.stops.end(), [](const auto& p) {
                        return p.row >= 0 && !p.activity.empty() && p.passageUrl.starts_with(L"https://") &&
                               ((p.kind == 3) == (p.x == 0 && p.y == 0));
                    }), "Greek traveller, place activities and primary passages");
                    if (n == 17)
                        test(!ui.endpointLabels && !rec.trips[t].dated(), "Described roads have no personal departure date");
                    if (n == 20)
                        test(!ui.endpointLabels && !rec.trips[t].dated() && all_of(ui.personPaths[n].begin(),
                             ui.personPaths[n].end(), [](const auto& a) { return !a.trip &&
                                 a.points.front().second >= a.points.back().second; }),
                             "Herodotus has only an upstream guide, no link between the separate enquiries");
                    if (n == 18) {
                        test(state.year == -490 && rec.stops.size() == 3 && ui.personPaths[n].size() == 11,
                             "Herald has only two partial road approaches and a mountain reference");
                        exportPng(root / (L"new-export-" + to_wstring(n) + suffix));
                        frame();
                    }
                }
                if (n >= 10) {
                    if (expected.size() == 1)
                        test(ui.endpointLabels == 1 && state.camera.dist >= 89000.,
                             "One named locality in its regional setting, without a circuit");
                    if (n == 14 && t == 0)
                        test(ui.personPaths[n].size() == 2 && ui.personPaths[n].back().points.front().first <
                             ui.personPaths[n].back().points.back().first, "Separate eastbound tunnel axis");
                }
                if (n == 6 || n == 7)
                    test(!ui.visibleBearings.empty(), "Directions on the plotted inspection and pilgrimage stages");
                if (n == 3 && t == 1)
                    test(ui.visibleBearings.empty(), "Unconnected places have no direction arrows");
                if (n == 5) {
                    constexpr int counts[] = {8, 8, 6, 5};
                    test(t < 4 && int(expected.size()) == counts[t] && state.year == 417,
                         "Each Rutilius section fits its dated view");
                    if (t == 0) {
                        visitMark(n, 3, L"rutilius-pyrgi");
                        visitMark(n, 6, L"rutilius-mooring");
                    }
                    if (t == 1) {
                        visitMark(n, 15, L"rutilius-umbro");
                        scrollTo(UI::PersonPin + 15);
                        shot(L"rutilius-beach");
                        ui.pageState.scroll = 0;
                        frame();
                    }
                    if (t == 2) visitMark(n, 20, L"rutilius-corsica");
                    if (t == 3) visitMark(n, 28, L"rutilius-pisa");
                }
                if (n == 4) {
                    constexpr int counts[] = {14, 10, 13, 3, 15};
                    test(t < 5 && int(expected.size()) == counts[t] &&
                         state.year == (t < 3 ? -51 : -50), "Cicero stop and date filter");
                    test(ui.routesInComparison(), "Cicero has a corridor in each group");
                    if (t == 1 || t == 4)
                        test(ui.endpointLabels == 2, "Far view retains both ends of the crossing");
                    if (t == 1) {
                        test(any_of(ui.visibleBearings.begin(), ui.visibleBearings.end(),
                                    [](auto c) { return c.dx > .7f; }), "Eastbound across the Aegean");
                        visitMark(n, rec.trips[t].end - 2, L"cicero-ephesus");
                        scrollTo(UI::PersonPin + rec.trips[t].end - 1);
                        shot(L"cicero-tralles");
                        click(UI::PersonPin + rec.trips[t].end - 1);
                        test(state.year == -51, "Tralles retains the letter year");
                        ui.pageState.scroll = 0;
                        frame();
                    }
                }
                test(state.year == (rec.trips[t].dated() ? rec.trips[t].sample : priorYear) && ui.chosenTrip(n) == t &&
                     all_of(ui.personMarks.begin(), ui.personMarks.end(), [&](auto& m){ return m.person == n && ui.markStop(m).trip == t; }),
                     "Only the selected trip is active");
            }
            if (rec.trips.size() > 1) {
                int year = state.year;
                click(UI::PersonLifetime);
                ui.move(1, 1);
                shot(L"lifetime-" + to_wstring(n));
                set<int> expected;
                for (auto& p : rec.stops)
                    if (p.kind < 3) expected.insert(p.row);
                log << "Lifetime " << n << ": " << ui.footprintCount << " of " << expected.size() << endl;
                test(ui.footprintCount == int(expected.size()), "All mapped places fit the lifetime view");
                test(state.year == year && ui.chosenTrip(n) == -1, "Lifetime keeps the year");
                log << "Overview " << n << " " << ui.trailDashes << " " << ui.visibleBearings.size() << endl;
                if (n == 8 || n == 15 || n == 19)
                    test(ui.trailDashes > 0 && !ui.visibleBearings.empty(), "Direction cues survive lifetime framing");
                if (n == 3) {
                    test(rec.row == directory.find(L"person-strabo") && rec.stops.size() == 14 &&
                         rec.trips.size() == 2 && rec.trips[0].dated() && !rec.trips[1].dated() &&
                         rec.stops[10].kind == 3 && ui.footprintCount == 13 && !ui.personPaths[n].empty() &&
                         all_of(ui.personPaths[n].begin(), ui.personPaths[n].end(), [](auto& a){ return a.trip == 0 &&
                             a.points.front().second >= a.points.back().second; }), "Only a southbound Nile guide");
                    test(rec.stops.back().row == directory.find(L"feature-journey-599612") &&
                         all_of(rec.stops.begin(), rec.stops.end(), [](auto& p) {
                             return p.row >= 0 && p.passageUrl.ends_with(p.lines + L"/");
                         }), "Shared Ephesus and source links for all passages");
                    click(UI::PeopleTime);
                    test(state.year == -26 && ui.footprintCount == 8, "Only Egypt passes the period filter");
                    click(UI::PeopleTime);
                    click(UI::PersonTrip + 1);
                    click(UI::PeopleTime);
                    test(!ui.footprintCount, "Undated observations never acquire an inferred year");
                    click(UI::PeopleTime);
                    test(ui.footprintCount == 5, "Restore undated Asia Minor places");
                    ui.bookArticle(directory.find(L"feature-philae-original"));
                    ui.pageState.scroll = 0;
                    shot(L"philae");
                    scrollTo(UI::PersonPlace + n);
                    click(UI::PersonPlace + n);
                    test(ui.chosenTrip(n) == 0 && state.year == year, "Philae opens the Nile group without changing time");
                    ui.bookArticle(directory.find(L"feature-agilkia"));
                    ui.pageState.scroll = 0;
                    frame();
                    scrollTo(UI::BookLocate);
                    click(UI::BookLocate);
                    shot(L"agilkia");
                    test(ui.locatorDrawn && state.year == year, "Separate modern reference, no time change");
                } else if (n == 10)
                    test(ui.footprintCount == 17, "Separate locations on the eastern tour and Nile");
                else if (n >= 15) {
                    constexpr int records[] = {43, 14, 16, 3, 60, 9};
                    constexpr int stages[] = {7, 3, 3, 1, 9, 3};
                    test(rec.trips.size() == stages[n - 15] && int(rec.stops.size()) == records[n - 15] &&
                         (n != 17 || expected.size() == 14), "Greek accounts retain repeated and unplaced records");
                    exportPng(root / (L"new-export-" + to_wstring(n) + suffix));
                    frame();
                } else
                    test(any_of(ui.personMarks.begin(), ui.personMarks.end(), [](auto& m){return m.visits > 1;}),
                         "Repeated visits share their pin");
                if (n >= 6 && n < 15) {
                    constexpr int groups[] = {2, 3, 6, 3, 3, 3, 3, 3, 3};
                    constexpr int counts[] = {13, 22, 19, 7, 18, 9, 11, 10, 7};
                    constexpr int missing[] = {1, 0, 1, 2, 1, 2, 1, 1, 1};
                    if (n >= 10) {
                        constexpr int pinned[] = {17, 6, 8, 6, 5};
                        test(ui.footprintCount == pinned[n - 10], "Unique mapped places by account");
                    }
                    int i = n - 6;
                    test(int(rec.trips.size()) == groups[i] && int(rec.stops.size()) == counts[i] &&
                         count_if(rec.stops.begin(), rec.stops.end(), [](auto& p){ return p.kind == 3; }) == missing[i],
                         "Stages and unplaced passages retained");
                    test(all_of(rec.stops.begin(), rec.stops.end(), [](auto& p){
                        return p.row >= 0 && !p.activity.empty() && p.passageUrl.starts_with(L"https://") &&
                               ((p.kind == 3) == (p.x == 0 && p.y == 0));
                    }), "Passages, coordinates and source links");
                    if (n == 9) test(ui.routesInComparison() && all_of(ui.personPaths[n].begin(),
                         ui.personPaths[n].end(), [](auto& r){ return r.trip == 2 && r.fid; }),
                         "Monica shares the southbound road but no assumed sea passage");
                    if (n == 7) {
                        test(rec.stops[15].row == rec.stops[21].row && rec.stops[15].trip != rec.stops[21].trip,
                             "First stay and return at Bethlehem share one entry");
                        test(rec.stops[5].offshoreLandmark() && !rec.stops[6].offshoreLandmark(),
                             "Rhodes is a landmark, Cyprus a visit");
                    }
                    exportPng(root / (L"new-export-" + to_wstring(n) + suffix));
                    frame();
                }
                if (n == 5) {
                    using Role = Gazetteer::PersonStop::Contact;
                    test(rec.row == directory.find(L"person-rutilius") && rec.stops.size() == 32 &&
                         rec.trips.size() == 4 && ui.personPaths[n].size() == 8 && ui.footprintCount == 25,
                         "One northbound voyage with 25 mapped places");
                    test(count_if(rec.stops.begin(), rec.stops.end(), [](auto& s) { return s.kind == 3; }) == 3 &&
                         rec.stops[16].kind == 3 && rec.stops[26].kind == 3 && rec.stops[29].row == rec.stops[26].row &&
                         rec.stops[26].row != rec.stops[28].row, "No pin on the unnamed beach or the villa");
                    test(rec.stops[3].offshoreLandmark() && rec.stops[6].contact == Role::Moored &&
                         rec.stops[6].row == directory.find(L"settlement-pleiades-413076") &&
                         rec.stops[1].row == directory.find(L"port-portus") &&
                         rec.stops[15].contact == Role::Passing && rec.stops.back().contact == Role::Approach,
                         "Coastal landmarks are distinct from landings");
                    test(count_if(ui.personMarks.begin(), ui.personMarks.end(), [&](auto& m){
                        return ui.markStop(m).offshoreLandmark();
                    }) == 15, "15 offshore landmarks and 10 other sites");
                    for (auto& p : rec.stops)
                        ensure(!p.activity.empty() && p.passageUrl.starts_with(L"https://topostext.org/work/723#"),
                               "Missing source paragraph");
                    click(UI::BookEntry + rec.stops[22].row);
                    test(ui.pageState.id == rec.stops[22].row, "Repeated Vada mentions open together");
                    ui.move(2, 2);
                    shot(L"rutilius-vada");
                    click(UI::PersonFocus + n);
                    if (ui.peopleCrossTime) click(UI::PeopleTime);
                    state.changeYear(416);
                    frame();
                    test(!ui.footprintCount && ui.visibleBearings.empty(), "Earlier edition year stays out of period");
                    state.changeYear(417);
                    frame();
                    test(ui.footprintCount == 25, "Restore year of voyage");
                    click(UI::PeopleTime);
                    exportPng(root / (L"rutilius-export" + suffix));
                    frame();
                }
                if (n == 4) {
                    test(rec.row == directory.find(L"person-cicero") && rec.stops.size() == 59 &&
                         rec.trips.size() == 5 && ui.footprintCount == 46 && ui.personPaths[n].size() == 77,
                         "Cicero complete lifetime and reconstructed sections");
                    int unresolved = 0;
                    for (auto& p : rec.stops) {
                        if (p.kind == 3) ++unresolved;
                        ensure(p.row >= 0 && !p.passageUrl.empty() && !p.activity.empty() &&
                               (p.kind != 3 || (!p.x && !p.y)), "Missing Cicero passage or spurious point");
                    }
                    test(unresolved == 2 && rec.stops[22].row == directory.find(L"feature-journey-599612") &&
                         rec.stops[23].row == directory.find(L"settlement-pleiades-599987") &&
                         rec.stops[23].parallel.second.ends_with(L"adfam3.html#5"),
                         "Cicero readings distinguish arrival from writing, two gaps retained");
                    test(any_of(ui.personMarks.begin(), ui.personMarks.end(), [&](auto& p) {
                        return ui.markStop(p).row == directory.find(L"feature-journey-648789") && p.visits == 4;
                    }), "Four mentions at Tarsus, one marker");
                    int k = rec.trips[2].start + 8;
                    visitMark(n, k, L"cicero-tarsus-hover");
                    click(UI::BookEntry + rec.stops[k].row);
                    test(ui.pageState.id == directory.find(L"feature-journey-648789"), "Open the four Tarsus passages");
                    shot(L"cicero-tarsus");
                    click(UI::PersonFocus + n);
                    click(UI::PeopleTime);
                    test(ui.footprintCount == 18 && state.year == -50, "Cicero in 50 BCE");
                    state.changeYear(-51);
                    frame();
                    test(ui.footprintCount == 37, "Cicero in 51 BCE");
                    click(UI::PeopleTime);
                    click(UI::PersonTrip + 3);
                    test(ui.routesInComparison() && ui.footprintCount == 3, "One possible corridor, three hearing locations");
                    click(UI::PersonTrip + 4);
                    shot(L"cicero-home");
                    const auto overview = state.camera;
                    state.camera = {19.12, 39.98, 345000., 0, 0};
                    shot(L"cicero-westbound");
                    test(any_of(ui.visibleBearings.begin(), ui.visibleBearings.end(),
                                [](auto a){ return a.dx < -.7f; }), "Westbound return to Italy");
                    state.camera = overview;
                    frame();
                    exportPng(root / (L"cicero-return-export" + suffix));
                    frame();
                }
                if (n == 1) {
                    click(UI::BookClose);
                    ui.focusPerson(n);
                    frame();
                    shot(L"paul-all");
                    exportPng(root / (L"paul-export" + suffix));
                    frame();
                    const auto repeated = find_if(ui.personMarks.begin(), ui.personMarks.end(), [&](auto& m){
                        return m.visits > 1 && ui.markStop(m).name == L"Antioch on the Orontes";
                    });
                    test(repeated != ui.personMarks.end(), "Syrian Antioch has multiple passages");
                    const int k = repeated->index;
                    const int dest = ui.markStop(*repeated).row;
                    visitMark(n, k, L"paul-return");
                    click(UI::BookEntry + dest);
                    test(ui.pageState.id == dest, "Click repeated stop for all visits");
                    shot(L"paul-visits");
                    click(UI::PersonFocus + 1);
                    click(UI::PersonTrip + 1);
                    test(ui.footprintCount == 10 && state.year == 47, "Return from lifetime to first journey");
                    click(UI::PersonLifetime);
                    click(UI::PeopleTime);
                    test(ui.footprintCount == 10, "Period filter shows the journey matching the working date");
                    click(UI::PeopleTime);
                    test(ui.footprintCount == int(expected.size()), "Restore lifetime after period filter");
                    frame();
                }
            }
            click(UI::PeopleClear);
        }
        test(ui.voyages.empty(), "Separate voyage clear");
        ui.bookOpen = false;
        state.changeYear(387);
        ui.viewTrip(8, -1);
        ui.viewTrip(9, -1);
        ui.focusPerson(-1);
        shot(L"shared-ostia");
        auto& a = directory.people[8].stops;
        auto& b = directory.people[9].stops;
        test(a[11].row == b.back().row && a[5].row == b.front().row && a[7].row == b[2].row,
             "Shared Ostia, Carthage and Milan");
        test(ui.footprintCount == 11 && all_of(ui.personMarks.begin(), ui.personMarks.end(),
            [&](auto& m){ return m.colour == UI::personColours[m.person]; }),
            "Comparison pins correspond to the list colours");
        test(any_of(ui.visibleBearings.begin(), ui.visibleBearings.end(), [](auto& c){return c.person == 8;}) &&
             any_of(ui.visibleBearings.begin(), ui.visibleBearings.end(), [](auto& c){return c.person == 9;}),
             "Both sets of direction cues survive the shared journey");
        visitMark(8, 11, L"ostia-augustine");
        visitMark(9, 5, L"ostia-monica");
        click(UI::BookEntry + b.back().row);
        test(ui.pageState.id == b.back().row, "Open both travellers at Ostia");
        test(b.back().row == directory.find(L"feature-journey-422995") &&
             b.back().row != directory.find(L"port-ostia"), "The lodging is located at town scale, away from the core record");
        ui.move(1, 1);
        shot(L"ostia-town");
        ui.pageState.scroll = min(240.f, float(ui.bookMax));
        shot(L"ostia-passages");
        click(UI::BookClose);
        click(UI::PeopleTime);
        test(ui.footprintCount == 4 && state.year == 387, "Milan and Ostia only for both accounts in 387");
        click(UI::PeopleTime);
        click(UI::PersonRemove + 8);
        test(ui.footprints.size() == 1 && ui.footprintIndex(9) >= 0 &&
             ui.tripColour(9, 2) == UI::personColours[9], "Removing one account preserves the other");
        click(UI::PeopleClear);
        state.changeYear(79);
        ui.viewTrip(2, 0);
        ui.viewTrip(13, 0);
        ui.focusPerson(-1);
        ui.move(1, 1);
        shot(L"two-plinys");
        test(directory.people[2].stops[0].row == directory.people[13].stops[0].row &&
             ui.footprints.size() == 2, "Both accounts open on the same Misenum entry");
        click(UI::PeopleClear);
        state.changeYear(18);
        ui.viewTrip(10, 0);
        ui.viewTrip(11, 0);
        ui.focusPerson(-1);
        shot(L"lesbos");
        test(directory.people[10].stops[4].row == directory.people[11].stops[0].row &&
             ui.footprints.size() == 2, "Common island, independent accounts");
        click(UI::PeopleClear);
        // The legend and one sea passage stay reachable on a small screen.
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1190, 730, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE, "Resize");
        ui.selectVoyage(directory.voyage, true);
        for (int n = 0; n < int(directory.people.size()); ++n) ui.addPerson(n);
        frame();
        shot(L"comparison-list");
        test(ui.peoplePage > 0 && ui.peoplePage == (int(ui.footprints.size()) - 1) / ui.peoplePageSize(),
             "New member visible on the final page");
        click(UI::PeoplePrev);
        click(UI::PeopleNext);
        click(UI::PersonRemove + int(directory.people.size()) - 1);
        test(ui.footprints.size() + 1 == directory.people.size() && ui.voyages.size() == 1, "Remove from a later page");
        click(UI::PeopleClear);
        click(UI::VoyageClear);
    }
}
