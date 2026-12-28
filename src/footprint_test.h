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
    test(paul >= 0 && directory.people.at(1).row == paul && directory.people[1].stops.size() == 6,
         "Acts 28 has six Italian places");
    test(row >= 0 && directory.people.size() == 2 && directory.people.front().row == row,
         "Each reviewed person is in the directory");
    auto& person = directory.people.front();
    test(person.stops.size() == 19 && person.stops[12].kind == 3 && person.stops[13].kind == 3,
         "All passages retained, two locations unresolved");
    for (auto& p : person.stops)
        ensure(p.row >= 0 && p.row != row && !p.note.empty() && !p.lines.empty(), "Missing evidence page");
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
                test(tr(a.view) != a.view && tr(directory.readings.at(a.row).prose) != directory.readings.at(a.row).prose,
                     "Localized journey and opening");
                for (const auto& p : a.stops)
                    ensure(!p.activity.empty() && tr(p.activity) != p.activity && tr(p.note) != p.note,
                           "Missing localized activity or location note");
            }
        }
        Str suffix = zh ? L"-zh.png" : L"-en.png";
        auto shot = [&](const Str& name) { frame(root / (name + suffix)); };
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
        test(ui.currentBranch() == UI::Human && (ui.bookRows == vector<int>{row, paul} || ui.bookRows == vector<int>{paul, row}), "Human geography and People");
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
        test(ui.trailDashes && ui.personPaths.size() == 2 && ui.personPaths[0].size() == 27,
             "The Appian segment is split at the water transfer");
        roadDisplay = networkReference = singleDateRoads = true;
        ui.move(0, 0);
        shot(L"roads");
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
        visitMark(0, 9, L"hover");
        click(UI::PeopleRoutes);
        test(!ui.trailDashes && ui.footprintCount == 17 && !ui.visibleRoads.empty(),
             "Hide inferred routes without hiding stops or roads");
        shot(L"points");
        click(UI::PeopleRoutes);
        roadDisplay = networkReference = singleDateRoads = false;
        ui.move(1, 1);
        exportPng(root / (L"export" + suffix));
        frame();
        click(UI::BookEntry + person.stops[2].row);
        shot(L"forum");
        test(ui.pageState.id == person.stops[2].row, "Marker opens the place");
        click(UI::PersonLocality);
        test(ui.footprintCount && state.camera.dist < 50000. && state.year == -37,
             "The place itself offers an accurate locator");
        click(UI::PersonFocus);
        scrollTo(UI::PersonPin + 2);
        click(UI::PersonPin + 2);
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
            ui.bookArticle(person.stops[i].row);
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
        click(UI::PersonView);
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
            if (path.fid)
                continue;
            for (auto [lon, lat] : path.points) {
                int wet = 0;
                gfx.heightAt(lon, lat, -1, &wet);
                ++oceanSamples;
                if (wet != 1 && dry++ < 5)
                    log << "Dry at " << lon << ", " << lat << endl;
            }
        }
        log << oceanSamples << " sea samples, " << dry << " dry" << endl;
        test(oceanSamples > 2000 && !dry && !ui.seaGaps, "Paul's illustrative passage stays at sea");
        test(state.year == 60 && ui.footprintCount == 6 && ui.trailDashes > 0, "Italian journey in Acts");
        visitMark(1, 2, L"puteoli");
        ui.bookArticle(row);
        frame();
        click(UI::PersonMember);
        click(UI::PersonFocus + 1);
        ui.move(0, 0);
        shot(L"together");
        test(ui.footprints.size() == 2 && ui.footprintCount == 23 && state.year == 60,
             "Two dated accounts without losing a shared stop");
        click(UI::PeopleFit);
        ui.move(1, 1);
        shot(L"fit");
        test(state.year == 60 && ui.footprintCount == 23, "Fit both journeys without changing the date");
        visitMark(0, 0, L"rome-horace");
        visitMark(1, 5, L"rome-paul");
        click(UI::BookEntry + person.stops[0].row);
        shot(L"rome-activities");
        test(ui.pageState.id == person.stops[0].row, "Open shared location");
        click(UI::PersonFocus + 1);
        click(UI::PeopleFit);
        click(UI::PeopleTime);
        test(ui.footprintCount == 6, "Time filter leaves only Paul");
        click(UI::PeopleTime);
        click(UI::PersonRemove);
        test(ui.footprintCount == 6 && ui.footprints[0].person == 1 && ui.footprints[0].colour == 1,
             "Paul keeps his own colour after removing Horace");
        click(UI::PeopleClear);
        click(UI::VoyageClear);
        test(ui.voyages.empty(), "Separate voyage clear");
    }
}
