// Replay pointer input against the real hit table, without touching user settings.
void verifySettlements(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* msg) {
        log << (ok ? "PASS " : "FAIL ") << msg << endl;
        ensure(ok, msg);
    };
    test(!IsWindowVisible(gfx.hwnd) && settlementPreference.empty(), "Isolated renderer");
    settlementPreference = root / L"test-setting.txt";
    readSettlements(root / L"absent-setting");
    test(!settlementDisplay && !settlementPlans && settlementMask == 15, "Upgrade default");
    test(directory.settlements.size() >= 8 && directory.blocks.size() >= 30, "Phases and local plan available");
    auto shot = [&](Str s = L"") {
        frame(s.empty() ? fs::path{} : root / (s + (chinese ? L"-zh.png" : L"-en.png")));
        ensure(!ui.cueOverflow, "Shortcuts clipped");
    };
    auto hit = [&](int id, int side) {
        for (auto b : ui.buttons)
            if (b.action == id && b.h >= 9 &&
                (side == 0 || (side > 0 ? b.x >= ui.bookX() : b.x < ui.panelX + ui.panelW)))
                return pair{int((b.x + b.w * .5f) * ui.scale), int((b.y + b.h * .5f) * ui.scale)};
        return pair{-1, -1};
    };
    auto click = [&](int id, int side = 0) {
        for (int j = 0; j < 24; ++j) {
            auto [x, y] = hit(id, side);
            if (x >= 0) {
                ui.down(x, y, false);
                ui.up(x, y);
                shot();
                return;
            }
            if (side == 0)
                break;
            ui.wheel(int(((side > 0 ? ui.bookX() : ui.panelX) + ui.panelW / 2) * ui.scale),
                     int(ui.H * .45f * ui.scale), -1);
            shot();
        }
        log << "No action " << id << " on article " << ui.pageState.id << " scroll " << ui.scroll << endl;
        ensure(false, "Missing settlement action");
    };
    auto active = [&](int i) {
        return find(ui.shownSites.begin(), ui.shownSites.end(), i) != ui.shownSites.end();
    };
    auto pom = directory.find(L"settlement-pompeii"), byz = directory.find(L"settlement-byzantion");
    for (bool zh : {false, true}) {
        ui.testDpi = zh ? 1.5f : 1.f;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, zh ? 1280 : 1536, zh ? 720 : 864,
                            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Resize");
        ui.changeLanguage(zh, false);
        ui.open(UI::Closed);
        ui.bookOpen = false;
        ui.pageState = {};
        state.playing = false;
        state.camera = {14.4848, 40.7493, NearDistance, 0, 0};
        state.changeYear(79);
        settlementMask = 15;
        settlementDisplay = settlementPlans = false;
        ui.action(UI::NamesAll);
        shot(L"all-off");
        test(!active(pom) && !ui.drawnBlocks && hit(UI::BookEntry + pom, 0).first < 0,
             "All labels cannot reveal a settlement");
        auto search = directory.search(L"Istanbul");
        test(count(search.begin(), search.end(), byz) == 1, "Modern locator search while off");
        ui.action(UI::NamesNone);
        ui.open(UI::Names);
        shot();
        click(UI::SettlementSwitch, -1);
        test(settlementDisplay && !settlementPlans, "Enabled independently");
        click(UI::SettlementFilter + 2, -1);
        test(!active(pom), "City filter");
        click(UI::SettlementFilter + 2, -1);
        click(UI::SettlementPlanSwitch, -1);
        shot(L"menu");
        readSettlements(settlementPreference);
        test(settlementDisplay && settlementPlans && settlementMask == 15, "Persisted explicit choice");
        ui.open(UI::Closed);
        shot(L"blocks");
        test(active(pom) && ui.drawnBlocks == int(directory.blocks.size()), "Mapped blocks on the globe");
        click(UI::BookEntry + pom);
        test(ui.pageState.id == pom && ui.bookOpen, "Site marker selects article");
        shot(L"article");
        ui.wheel(int((ui.bookX() + 100) * ui.scale), int((ui.bookY + 65) * ui.scale), -2);
        shot(L"detail");
        ui.pageState.scroll = 0;
        shot();
        click(UI::BookPlan, 1);
        test(!ui.drawnBlocks && active(pom), "Hide blocks without hiding city");
        state.changeYear(80);
        shot(L"after");
        test(!active(pom) && !ui.drawnBlocks && ui.pageState.id == pom, "Buried city no longer shown");
        state.play();
        click(UI::BookPlan, 1);
        test(state.year == 79 && !state.playing && ui.drawnBlocks && ui.pageState.id == pom, "Plan shortcut");
        exportPng(root / (zh ? L"export-zh.png" : L"export-en.png"));
        ui.action(UI::SettlementSwitch);
        shot();
        test(!active(pom) && !ui.drawnBlocks && settlementPlans, "Master suppresses dependent plan");
        ui.action(UI::NamesAll);
        ui.action(UI::NamesNone);
        shot();
        test(!settlementDisplay && !ui.drawnBlocks, "Independent from label actions");
        ui.bookArticle(byz);
        shot();
        click(UI::BookPhase, 1);
        test(state.year == 100 && settlementDisplay && active(byz), "View phase enables overlay");
        auto& site = directory.settlements.at(directory.all[byz].sourceRow);
        state.changeYear(329);
        shot(L"old-name");
        auto scroll = ui.pageState.scroll;
        state.play();
        state.tick(1.1 / state.rate());
        shot(L"new-name");
        test(state.year == 330 && site.at(329)->name == L"Byzantion" &&
                 site.at(330)->name == L"Constantinople" && ui.pageState.id == byz &&
                 ui.pageState.scroll == scroll && active(byz),
             "Name switch during playback, stable reading");
        state.playing = false;
        ui.bookOpen = false;
        int phases = 0;
        for (auto& s : directory.settlements) {
            auto& e = directory.all[s.entry];
            state.camera = {e.x, e.y, 55000, 0, 0};
            for (auto& p : s.phases) {
                ++phases;
                state.changeYear(p.sample);
                shot((p.area > 0 || s.code == L"S05" || s.code == L"S03" || s.code == L"S07")
                         ? s.code + L"-" + to_wstring(p.sample)
                         : L"");
                if (!active(s.entry))
                    log << "Invisible " << s.entry << " year " << p.sample << endl;
                ensure(active(s.entry), "A phase sample missing from globe");
                if (p.name.empty())
                    ensure(UI::siteCaption(s, p).find(e.en) == Str::npos, "Modern name leaked");
            }
            if (s.phases.front().start > -1000) {
                state.changeYear(s.phases.front().start - 1);
                shot();
                ensure(!active(s.entry), "Early marker");
            }
        }
        log << phases << " sample scenes checked" << endl;
        for (auto [from, to] :
             {pair{L"river-219", L"settlement-ravenna"}, pair{L"site-tibet-uic3518", L"hydro-1457"},
              pair{L"feature-marius-canal", L"feature-fos"}, pair{L"site-pharos", L"settlement-alexandria"},
              pair{L"river-beiluo", L"feature-luoyang-locality"}}) {
            int i = directory.find(from), j = directory.find(to);
            auto pose = state.camera;
            ui.bookArticle(i);
            shot();
            click(UI::BookEntry + j, 1);
            test(ui.pageState.id == j && state.camera.x == pose.x && state.camera.y == pose.y,
                 "Body link without recentering");
            shot(to);
            click(UI::BookBack, 1);
            test(ui.pageState.id == i, "Article return");
        }
        ui.bookOpen = false;
    }
}
