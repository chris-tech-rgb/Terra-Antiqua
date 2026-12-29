// Exercise the rendered controls in a hidden verification process. All saved
// preferences here are private fixtures, including the legacy type filter.
void verifyGroups(const fs::path& root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool condition, const char* message) {
        log << (condition ? "PASS " : "FAIL ") << message << endl;
        ensure(condition, message);
    };
    groupPreference = root / L"groups.txt";
    transportPreference = root / L"roads.txt";
    settlementPreference = root / L"sites.txt";
    overlayPreference = root / L"display.txt";
    seaIcePreference = root / L"ice.txt";
    ofstream(settlementPreference) << "v2 1 0 0" << endl;
    readSettlements(settlementPreference);
    test(!settlementDisplay && settlementMask == 15,
         "Empty old category selection recovers with a usable type mask");
    ofstream(groupPreference) << "v1 0 0 1 0 1 0 1" << endl;
    ui.readGroupChoices(groupPreference);
    test(visibility.shown == BothGroups && gfx.showDrainage && !ui.anyHumanChoice(),
         "Malformed saved group has safe defaults");
    auto capture = [&](Str name) { return root / (name + (chinese ? L"-zh.png" : L"-en.png")); };
    auto draw = [&](Str label = L"") {
        frame(label.empty() ? fs::path() : capture(label));
        ensure(!IsWindowVisible(gfx.hwnd) && !ui.cueOverflow, "Unobstructed shortcut strip in hidden harness");
    };
    auto visible = [&](int id) -> const UI::Button* {
        for (const auto& b : ui.buttons)
            if (b.action == id && b.h >= 16)
                return &b;
        return nullptr;
    };
    auto click = [&](int id) {
        auto wheel = [&](int d) {
            ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale), int((ui.panelY + ui.panelH / 2) * ui.scale),
                     d);
            draw();
        };
        if (!visible(id) && ui.panel == UI::Names) {
            wheel(20);
            for (int i = 0; i < 22 && !visible(id) && ui.scroll < ui.maxScroll; ++i)
                wheel(-1);
        }
        auto b = visible(id);
        if (!b)
            log << "Missing " << id << " at " << ui.scroll << endl;
        ensure(b != nullptr, "Visible group control");
        int x = int((b->x + b->w / 2) * ui.scale), y = int((b->y + b->h / 2) * ui.scale);
        ui.mx = x / ui.scale;
        ui.my = y / ui.scale;
        ensure(ui.under() == id, "Button maps to the displayed action");
        ui.down(x, y, false);
        ui.up(x, y);
        draw();
    };
    int port = directory.find(L"port-portus");
    auto portCheck = [&](bool show) {
        auto& p = directory.all.at(port);
        vector<int> around;
        ui.bookPick(p.x, p.y, -1, &around);
        test((find(ui.visiblePorts.begin(), ui.visiblePorts.end(), port) != ui.visiblePorts.end()) == show &&
                 (find(around.begin(), around.end(), port) != around.end()) == show,
             "Portus marker and pick follow the same group and date");
    };
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        ui.testDpi = zh ? 1.5f : 1.f;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, zh ? 1100 : 1366, zh ? 710 : 768,
                            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Set size");
        ui.readGroupChoices({});
        readTransport({});
        readSettlements({});
        gfx.layers = {};
        gfx.showSeaIce = true;
        ui.bookOpen = false;
        ui.nameBits = ui.oceanBits = 0;
        state.material = 0;
        state.direct = false;
        state.changeYear(200);
        state.camera = {12.262623, 41.779965, 90000, 0, 0};
        ui.open(UI::Names);
        draw();
        click(UI::OverlayTab);
        draw(L"rivers-on");
        test(ui.hintShown('R') && ui.legendChannels(), "River cue with live local channels");
        ui.key('R');
        draw(L"rivers-off");
        test(!gfx.drainageVisible() && !ui.legendChannels(), "R hides the effective overlay");
        click(UI::RiverVisibility);
        test(ui.legendChannels(), "Row restores R");
        click(UI::HumanToggle);
        test(roadDisplay && seaTravel && settlementDisplay && ui.portNames && ui.waterworkNames &&
                 !networkReference && !singleDateRoads && !networkHypotheses,
             "Human starter selection leaves research road filters off");
        portCheck(true);
        click(UI::PlateSwitch);
        ui.key('L');
        draw();
        ui.key('L');
        draw();
        test(!ui.nameBits && !ui.oceanBits && !ui.evidenceNames() && ui.showingPlateText() && ui.waterworkNames,
             "L excludes both overlay groups");
        portCheck(true);
        click(UI::OverlaySpacing);
        click(UI::ContourSwitch);
        click(UI::SettlementFilter + 1);
        click(UI::SettlementPlanSwitch);
        auto saved = gfx.layers;
        test(settlementMask == 13 && settlementPlans && saved.contours && saved.spacing,
             "Nondefault independent settings");
        click(UI::PhysicalToggle);
        draw(L"physical-hidden");
        test(!ui.legendChannels() && gfx.showDrainage && !ui.showingPlateText() && humanVisible(),
             "Physical pause suppresses R and plates only");
        portCheck(true);
        click(UI::OverlayMaster);
        draw(L"paused");
        test(!visibility.shown && !ui.showRoads() && ui.shownSites.empty() && ui.networkPicks.empty() &&
                 !ui.shownCalls,
             "No residual sites, sea calls or roads");
        portCheck(false);
        ui.readGroupChoices(groupPreference);
        readSettlements(settlementPreference);
        readTransport(transportPreference);
        loadOverlays();
        test(!visibility.shown && visibility.previous == HumanGroup && ui.portNames && ui.waterworkNames &&
                 ui.platesOn && ui.plateText && settlementDisplay && settlementMask == 13 && settlementPlans &&
                 roadDisplay && seaTravel && saved == gfx.layers,
             "Reload saved masks, subgroup, individual choices and spacing");
        click(UI::OverlayMaster);
        test(!physicalVisible() && humanVisible(), "Restore respects previous subgroup pause");
        portCheck(true);
        click(UI::HumanToggle);
        ui.key('R');
        draw();
        test(physicalVisible() && !humanVisible() && ui.legendChannels() && ui.showingPlateText(),
             "R restores its physical group only");
        click(UI::HumanToggle);
        draw(L"restored");
        portCheck(true);
        ui.hidden = true;
        draw();
        exportPng(capture(L"clean-export"));
        ui.hidden = false;
        ui.action(UI::OverlayMaster);
        draw();
        ui.open(UI::Key);
        draw(L"key-paused");
        exportPng(capture(L"paused-export"));
        state.material = State::Roads;
        draw();
        test(ui.showRoads() && !humanVisible(), "Roads map retains its own content");
        state.material = 4;
        draw();
        test(state.material == 4 && !physicalVisible() && saved == gfx.layers,
             "Dedicated contour mode and stored interval preserved");
        state.material = 0;
        ui.open(UI::Closed);
        int site = directory.find(L"settlement-pompeii");
        ui.bookArticle(site);
        ui.bookAction(UI::BookLocate);
        draw();
        test(!visibility.shown && state.year == 200 && ui.locatorDrawn,
             "Explicit locate uses neutral crosshair while hidden");
        ui.bookAction(UI::BookPlan);
        draw(L"plan");
        test(ui.drawnBlocks > 0 && state.year == 79 && humanVisible() && !physicalVisible(),
             "Plan restores human group and selects a dated scene");
        ui.bookOpen = false;
        ui.open(UI::Names);
        draw();
        click(UI::AllSiteTypes);
        test(settlementMask == 15 && settlementDisplay, "Restore all types");
        for (int j = 0; j < 4; ++j)
            click(UI::SettlementFilter + j);
        test(!settlementDisplay && settlementMask == 8,
             "Last deselection pauses sites, keeps last useful choice");
        click(UI::SettlementSwitch);
        test(settlementDisplay && settlementMask == 8, "Switch resumes with at least one selected type");
        click(UI::AllSiteTypes);
        click(UI::HumanToggle);
        ui.bookArticle(port);
        ui.bookAction(UI::BookHarbour);
        draw();
        test(humanVisible() && ui.portNames, "Explicit harbour action restores required group");
        ui.bookOpen = false;
        ui.open(UI::Closed);
        int work = directory.find(L"work-lingqu");
        const auto& feature = directory.all.at(work);
        auto workCheck = [&](bool shown) {
            vector<int> hits;
            ui.bookPick(feature.x, feature.y, -1, &hits);
            test((find(hits.begin(), hits.end(), work) != hits.end()) == shown &&
                     (find(ui.labelled.begin(), ui.labelled.end(), work) != ui.labelled.end()) == shown,
                 "Waterwork text and pick follow year and human overlay, independently of L");
        };
        state.changeYear(-214);
        state.camera = {feature.x, feature.y, 54000., 0, 0};
        draw(L"waterwork");
        workCheck(true);
        state.changeYear(-213);
        draw(L"lingqu-next");
        workCheck(true);
        state.changeYear(150);
        draw(L"lingqu-later");
        workCheck(true);
        ui.action(UI::WaterworkNames);
        draw();
        workCheck(false);
        ui.action(UI::WaterworkNames);
        ui.open(UI::Names);
        draw();
        click(UI::OverlayTab);
        draw(L"work-browse");
        click(UI::BookWorkList);
        test(ui.bookOpen && ui.pageState.category == 12 && ui.pageState.query.empty(), "Unfiltered work list");
        ui.open(UI::Closed);
        draw(L"waterwork-catalogue");
        ui.bookOpen = false;
        state.material = State::Roads;
        ui.open(UI::Names);
        draw();
        click(UI::OverlayTab);
        click(UI::BookEntry + directory.easternIndex);
        test(ui.bookOpen && ui.pageState.id == directory.easternIndex && state.year == 150, "Browse regions in place");
        draw(L"browse-east");
        ui.open(UI::Closed);
        state.material = 0;
        for (int n = 0; n < int(directory.all.size()); ++n)
            if (ui.facets[n] == 12) {
                const auto& item = directory.all[n];
                if (item.key == L"feature-royal-canal")
                    test(!item.hasLocator() && !directory.waterworkSites.contains(n) && item.x == 0 && item.y == 0,
                         "Unlocated canal has no map position or dated marker");
                else
                    test(directory.waterworkSites.contains(n), "Each mapped waterworks article has a dated locator");
            }
        for (const auto& [i, dates] : directory.waterworkSites) {
            auto marked = [&] {
                return any_of(ui.portMarks.begin(), ui.portMarks.end(), [&](auto& m) { return m.article == i; });
            };
            ui.bookArticle(i);
            draw();
            for (int k = 0; k < int(dates.phases.size()); ++k) {
                const auto& phase = dates.phases[k];
                test(dates.active(phase.first) == &phase && dates.active(phase.last) == &phase, "Inclusive evidence dates");
                if (k) {
                    int between = dates.phases[k-1].last + 1;
                    if (!between) ++between;
                    if (between < phase.first) {
                        state.changeYear(between);
                        draw();
                        test(!dates.covers(between) && marked(), "Between phases only a site remains");
                        if (i == directory.find(L"work-tumilat")) draw(L"tumilat-gap");
                        if (i == directory.find(L"work-petra-jarra")) draw(L"jarra-gap");
                    }
                }
                int action = UI::BookWaterwork + k;
                for (int j = 0; j < 20 && !visible(action) && ui.pageState.scroll < ui.bookMax; ++j) {
                    ui.pageState.scroll = min(ui.pageState.scroll + 80.f, ui.bookMax);
                    draw();
                }
                click(action);
                test(state.year == phase.first && !state.playing && marked(), "The source action reveals the matching work");
                if (i == work) draw(L"lingqu-record");
                if (i == directory.find(L"work-jerwan")) draw(L"jerwan");
                if (i == directory.find(L"work-petra-jarra")) draw(k ? L"jarra-damage" : L"jarra-early");
                if (i == directory.find(L"work-aqua-claudia") && k == 1) draw(L"aqua-claudia");
                if (i == directory.find(L"work-sudarshana-dam") && k == 1) draw(L"sudarshana-repair");
            }
        }
        ui.bookOpen = false;
        state.changeYear(-214);
        state.camera = {feature.x, feature.y, 54000., 0, 0};
        draw();
        ui.action(UI::HumanToggle);
        draw();
        workCheck(false);
        ui.action(UI::HumanToggle);
        state.changeYear(-215);
        draw();
        workCheck(false);
        ui.selectVoyage(directory.voyage, false);
        state.changeYear(57);
        state.camera = {33.35, 36.35, 1550000., 0, 0};
        draw();
        test(ui.shownCalls == 5, "Voyage in its time window");
        ui.action(UI::HumanToggle);
        draw();
        test(!ui.shownCalls && !ui.showRoads(), "Trip hidden without changing date or settings");
        ui.action(UI::HumanToggle);
        state.changeYear(79);
        draw();
        test(!ui.shownCalls && seaTravel, "Out-of-window voyage stays absent after restore");
    }
    log << "Overlay groups complete" << endl;
}