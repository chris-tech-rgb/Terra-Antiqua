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
    check(directory.seaRecords.size() == 11 && ui.selectedSea < 0, "Additional episodes and default choice");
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
            check(ui.selectedSea < 0, "Opening an article keeps the current selection");
            frame(root / (stem + L"-entry.png"));
            bool found = false;
            for (auto& b : ui.buttons)
                if (b.action == UI::BookTravel && b.h >= 9)
                    found = true;
            check(found, "Article action available");
            ui.action(UI::BookTravel);
            check(ui.selectedSea == row && ui.sailingPeriod() && seaTravel && state.year == s.year && state.march == zh,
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
            check(!ui.courseEdges && !ui.shownCalls && !ui.sailingPeriod(), "Hidden after window");
            state.changeYear(s.first - 1);
            check(!ui.sailingPeriod(), "Hidden before window");
            ui.bookArticle(directory.voyage);
            ui.action(UI::BookTravel);
            ui.bookOpen = false;
            check(ui.selectedSea < 0 && ui.sailingPeriod() && state.year == 57, "Return to Miletus");
        }
    }
}
