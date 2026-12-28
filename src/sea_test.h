// Run in a hidden renderer with a private preferences directory.
void verifySeaRecords(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto check = [&](bool ok, const char* title) {
        log << (ok ? "PASS " : "FAIL ") << title << endl;
        ensure(ok, title);
    };
    check(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Isolated renderer");
    transportPreference = root / L"sea-test.txt";
    check(directory.seaRecords.size() == 11 && ui.voyages.empty(), "Additional episodes and empty initial list");
    ui.testDpi = 1.f;
    ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1536, 864, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
           "Resize");
    ui.open(UI::Closed);
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        ui.pageState = {};
        for (const auto& [row, s] : directory.seaRecords) {
            const Str stem = directory.all[row].key + (zh ? L"-zh" : L"-en");
            log << fs::path(stem).string() << endl;
            check(s.calls.size() == s.legs.size() + 1 && s.year >= s.first && s.year <= s.last,
                  "Sequence and date");
            for (const auto& call : s.calls) {
                int target = directory.find(call.ref);
                ensure(target >= 0 && find(directory.all[target].related.begin(), directory.all[target].related.end(), row)
                                      != directory.all[target].related.end(), "Missing call or return link");
            }
            state.march = zh;
            ui.bookArticle(row);
            check(ui.voyages.empty(), "Opening an article keeps the current selection");
            frame(root / (stem + L"-entry.png"));
            bool found = false;
            for (auto& b : ui.buttons)
                if (b.action == UI::BookTravel && b.h >= 9)
                    found = true;
            check(found, "Article action available");
            ui.action(UI::BookTravel);
            check(ui.voyageIndex(row) >= 0 && ui.sailingPeriod(row) && seaTravel && state.year == s.year && state.march == zh,
                  "Only explicit viewing activates the episode");
            frame(root / (stem + L"-view.png"));
            for (auto call : s.calls) {
                float u = 0, v = 0;
                ensure(gfx.camera.project(call.x, call.y, gfx.heightAt(call.x, call.y) * state.gain, u, v)
                        && u / ui.scale > 350 && u / ui.scale < ui.bookX() - 107 &&
                        v / ui.scale > 81 && v / ui.scale < ui.H - 110, "Stop behind a panel");
            }
            ui.bookOpen = false;
            frame(root / (stem + L".png"));
            log << "calls " << ui.shownCalls << " edges " << ui.courseEdges << endl;
            check(ui.shownCalls == int(s.calls.size()) && ui.courseEdges > 0, "All numbered places and course");
            bool link = false;
            for (auto& b : ui.buttons)
                if (b.action == UI::BookEntry + row)
                    link = true;
            check(link, "Link to selected voyage");
            if (!zh) {
                int total = 0, land = 0;
                for (auto& leg : s.legs)
                    for (auto [x, y] : UI::courseSamples(leg, 80.)) {
                        ++total;
                        int wet = 0;
                        gfx.heightAt(x, y, -1, &wet);
                        if (wet != 1 && ++land == 1)
                            log << "land near " << x << "," << y << endl;
                    }
                log << "offshore samples " << total << " exceptions " << land << endl;
                check(total > 0 && !land, "Marine course at viewing date");
            }
            seaTravel = false;
            frame();
            check(!ui.shownCalls && !ui.courseEdges, "Layer gate");
            seaTravel = true;
            visibility.toggle(HumanGroup);
            frame();
            check(!ui.shownCalls && !ui.courseEdges, "Human geography gate");
            visibility.toggle(HumanGroup);
            state.changeYear(s.last + 1);
            frame();
            check(!ui.courseEdges && !ui.shownCalls && !ui.sailingPeriod(row), "Hidden after window");
            state.changeYear(s.first - 1);
            check(!ui.sailingPeriod(row), "Hidden before window");
            ui.action(UI::VoyageClear);
            ui.bookArticle(directory.voyage);
            ui.action(UI::BookTravel);
            ui.bookOpen = false;
            check(ui.voyageIndex(directory.voyage) >= 0 && ui.sailingPeriod(directory.voyage) && state.year == 57,
                  "Return to Miletus");
            ui.action(UI::VoyageClear);
        }
        // Choose two trips in different periods and exercise the real pointer targets.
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
            log << "Missing click " << id << endl;
            ensure(false, "Voyage control unreachable");
        };
        const auto suffix = zh ? L"-zh.png" : L"-en.png";
        int africa = directory.find(L"voyage-africa"), utica = directory.find(L"voyage-utica");
        ui.bookArticle(africa);
        frame();
        click(UI::BookTravel);
        state.camera = {10.45, 37.64, 760000., 0, 0};
        const auto saved = state.camera;
        const int year = state.year;
        auto stable = [&]() {
            return state.year == year && state.camera.x == saved.x && state.camera.y == saved.y &&
                   state.camera.dist == saved.dist && state.march == zh;
        };
        ui.bookArticle(utica);
        frame();
        click(UI::VoyageMember);
        frame(root / (L"comparison" + Str(suffix)));
        check(ui.voyages.size() == 2 && ui.voyageCrossTime && stable(), "Add a second voyage in place");
        const int other = ui.voyages[1].colour;
        check(other != ui.voyages[0].colour && ui.shownCalls == 6, "Both courses and their places drawn");
        click(UI::VoyageTime);
        check(!ui.voyageCrossTime && ui.shownCalls == 4 && stable(), "Use the timeline without erasing the list");
        click(UI::VoyageTime);
        ui.bookOpen = false;
        frame(root / (L"together" + Str(suffix)));
        exportPng(root / (L"paired-export" + Str(suffix)));
        frame();
        state.camera = {113., 33., 140000., 0, 0};
        frame();
        click(UI::VoyageFocus + other);
        frame(root / (L"row-focus" + Str(suffix)));
        check(ui.bookOpen && ui.pageState.id == utica && ui.voyages.size() == 2 && ui.voyageCrossTime &&
              state.year == year && state.march == zh && state.camera.x < 20 && state.camera.x > 0,
              "Row opens and frames another period without changing the year");
        int stops = 0;
        for (auto& b : ui.buttons)
            if (b.action == UI::BookEntry + utica && b.w == 22 && b.x > 350 && b.x + b.w < ui.bookX() - 107)
                ++stops;
        check(stops == 2, "Both Utica voyage markers fit beside the article");
        ui.bookOpen = false;
        state.camera = saved;
        frame();
        click(UI::VoyageRemove + ui.voyages[0].colour);
        check(ui.voyages.size() == 1 && ui.voyages.front().row == utica && ui.voyages.front().colour == other &&
              ui.shownCalls == 2 && stable(), "Remove one without moving or recolouring the other");
        ui.action(UI::SeaTravelSwitch);
        frame();
        ui.action(UI::SeaTravelSwitch);
        frame();
        check(ui.shownCalls == 2 && ui.voyageIndex(africa) < 0, "Layer toggle does not resurrect a removal");
        UI::PageState previous;
        previous.id = -2;
        previous.query = L"Via Appia";
        ui.navigate(previous);
        ui.bookOpen = false;
        frame();
        click(UI::VoyagePicker);
        check(ui.bookOpen && ui.pageState.category == Gazetteer::Voyage && ui.pageState.query.empty() &&
              ui.bookRows.size() == 12 && stable(), "Plus opens all voyages after a road search");
        click(UI::BookBack);
        check(ui.pageState.query == previous.query, "Back preserves the original query");
        ui.bookOpen = false;
        frame();
        click(UI::BookEntry + utica);
        click(UI::VoyageMember);
        check(ui.voyages.empty() && !ui.shownCalls && !ui.courseEdges && ui.bookOpen && stable(),
              "Remove the final voyage in the article");
        ui.bookOpen = false;
        ui.action(UI::SeaTravelSwitch);
        ui.action(UI::SeaTravelSwitch);
        state.changeYear(57);
        frame(root / (L"empty" + Str(suffix)));
        check(seaTravel && !ui.shownCalls && !ui.courseEdges && ui.voyages.empty() &&
              none_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
                  return b.action == UI::BookEntry + directory.voyage || b.action == UI::BookEntry + utica ||
                         b.action == UI::BookEntry + africa;
              }), "Even at 57 CE no unselected course or click remains");
        ui.bookArticle(directory.voyage);
        frame();
        click(UI::VoyageMember);
        ui.bookOpen = false;
        frame();
        click(UI::VoyageRemove + ui.voyages[0].colour);
        check(ui.voyages.empty() && !ui.courseEdges, "Original Miletus course also removable");
        ui.selectVoyage(directory.voyage, false);
        ui.selectVoyage(utica, false);
        check(!ui.voyageCrossTime && !ui.showsVoyage(utica), "View respects the timeline mode");
        for (auto& [row, s] : directory.seaRecords)
            ui.selectVoyage(row, true);
        ui.selectVoyage(africa, true);
        state.camera = {20.7, 38.2, 3000000., 0, 0};
        frame(root / (L"all-trips" + Str(suffix)));
        check(ui.voyages.size() == 12 && ui.voyagePages() > 1, "Full list without duplicate additions");
        exportPng(root / (L"all-export" + Str(suffix)));
        click(UI::VoyageNext);
        click(UI::VoyagePrev);
        click(UI::VoyageFold);
        check(ui.voyagesFolded && ui.courseEdges, "Collapsed list leaves courses in place");
        click(UI::VoyageClear);
        check(ui.voyages.empty() && !ui.shownCalls && !ui.courseEdges && seaTravel, "Clear folded list only");

        // The original eastern passage used to frame the whole window,
        // including the space occupied by the key and the reading panel.
        auto resize = [&](int width, int height) {
            ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, width, height,
                                SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE, "Resize");
            frame();
        };
        resize(1190, 730);
        ui.bookArticle(directory.voyage);
        frame();
        ui.action(UI::BookTravel);
        frame(root / (L"narrow" + Str(suffix)));
        int available = 0;
        for (auto& b : ui.buttons) {
            if (b.action != UI::BookEntry + directory.voyage || b.w != 22)
                continue;
            ui.mx = b.x + 11;
            ui.my = b.y + 11;
            if (ui.mx > 350 && ui.mx < ui.bookX() - 107 && ui.under() == b.action)
                ++available;
        }
        check(available == 5, "All five Miletus call centres clear the narrow window controls");
        click(UI::VoyageRemove + ui.voyages.front().colour);
        ui.bookOpen = false;
        resize(1536, 864);
    }
}
