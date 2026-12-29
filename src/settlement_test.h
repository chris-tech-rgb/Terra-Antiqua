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
    ui.checkDisplay = [](const Str& s) {
        ensure(s.find(L"settlement-") == Str::npos && s.find(L"Site code") == Str::npos,
               "Visible settlement key");
        for (size_t i = 0; i + 2 < s.size(); ++i)
            if ((s[i] == L'S' || s[i] == L'P') && iswdigit(s[i + 1]) && iswdigit(s[i + 2]) &&
                (!i || iswspace(s[i - 1])) && (i + 3 == s.size() || iswdigit(s[i + 3]) || iswspace(s[i + 3])))
                ensure(false, "Visible settlement code");
    };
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
                     int(ui.H * .45f * ui.scale), side < 0 && !j ? 16 : -1);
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
        for (const auto& s : directory.settlements) {
            if (s.imported)
                continue;
            auto& e = directory.all[s.entry];
            ui.bookArticle(s.entry);
            ui.open(UI::Names);
            state.camera = {12, 46, 4300000, 0, 0};
            bool capture = s.code == L"S06" || s.code == L"S09" || s.code == L"E01" || s.code == L"E02";
            auto snap = [&](Str suffix) { shot(capture ? e.key + suffix : Str{}); };
            state.changeYear(57);
            settlementDisplay = true;
            settlementMask = 15;
            shot();
            click(UI::BookLocate, 1);
            snap(L"-57");
            test(ui.locatorDrawn == !s.at(57) && state.year == 57, "Only a located site gets a search marker");
            state.changeYear(150);
            settlementDisplay = false;
            shot();
            click(UI::BookLocate, 1);
            snap(L"-off");
            test(ui.locatorDrawn && !settlementDisplay && state.year == 150 && !active(s.entry),
                 "Locate keeps display off");
            settlementDisplay = true;
            settlementMask = 15u ^ (1u << s.phases.front().type);
            state.changeYear(s.phases.front().sample);
            snap(L"-filtered");
            test(ui.locatorDrawn && !active(s.entry), "Category filtered remains locatable");
            ui.pageState.scroll = 0;
            shot();
            state.play();
            click(UI::BookPhase, 1);
            snap(L"-phase");
            test(active(s.entry) && !ui.locatorDrawn && !state.playing && state.year == s.phases.front().sample,
                 "View phase from locator");
            for (const auto& p : s.phases) {
                state.changeYear(p.sample);
                settlementMask = 15;
                shot();
                test(!ui.locatorDrawn && active(s.entry), "One marker at the selected phase");
            }
            ui.bookAction(UI::BookClose);
            shot();
            test(!ui.locatorDrawn && ui.locatedSite < 0, "Transient locator cleared");
        }
        ui.open(UI::Closed);
        settlementDisplay = false;
        settlementMask = 15;
        shot();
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
        click(UI::OverlayTab);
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
        test(state.year == 79 && settlementDisplay && active(byz), "In-period view enables the overlay without changing year");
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
            if (s.imported)
                continue;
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
        ui.open(UI::Closed);
        settlementDisplay = false;
        state.changeYear(79);
        ui.nameBits = 1u << 6;
        auto v = directory.find(L"feature-vesuvius");
        for (auto key : {L"feature-vesuvius", L"feature-etna"}) {
            int id = directory.find(key);
            auto& e = directory.all.at(id);
            state.camera = {e.x, e.y, 160000, 0, 0};
            shot(e.key);
            test(find(ui.labelled.begin(), ui.labelled.end(), id) != ui.labelled.end(), "Volcano label");
            test(!e.en.empty() && !e.zh.empty(), "Volcano titles");
            click(UI::BookEntry + id);
            test(ui.pageState.id == id, "Volcano click");
            ui.bookOpen = false;
        }
        ui.bookArticle(pom);
        shot(L"pompeii");
        click(UI::BookEntry + v, 1);
        test(ui.pageState.id == v, "Eruption links to mountain");
        click(UI::BookLocate, 1);
        shot(L"cone");
        click(UI::BookEntry + pom, 1);
        test(ui.pageState.id == pom, "Mountain links to city");
        ui.action(UI::NamesNone);
        ui.bookOpen = false;
        state.changeYear(57);
        int imported = 0, windows = 0, gaps = 0, adjacent = 0, yearCount = 0;
        for (const auto& site : directory.settlements) {
            for (const auto& p : site.phases) {
                const auto label = UI::siteCaption(site, p);
                ensure(label.find(site.code) == Str::npos && label.find(L"settlement-") == Str::npos,
                       "Visible site ID");
                if (site.imported)
                    ensure(p.name.empty() && label == tr(L"Settlement site") && !p.area && p.type == 3,
                           "Imported name fallback");
            }
            if (!site.imported)
                continue;
            imported++;
            if (site.neighbour)
                adjacent++;
            if (site.at(57))
                yearCount++;
            windows += int(site.phases.size());
            gaps += site.phases.size() > 1;
        }
        log << "Source places " << imported << " windows " << windows << " discontinuous " << gaps
            << " neighbouring " << adjacent << " active at 57 " << yearCount << endl;
        test(imported == 4437 && windows == 4524 && gaps == 86 && yearCount == 3599 && adjacent > 0,
             "Settlement inventory and dates");
        state.camera = {18., 40., 2500000, 0, 0};
        shot(L"places-off");
        test(ui.shownSites.empty(), "No site symbols or hits");
        settlementDisplay = true;
        shot(L"places");
        test(ui.shownSites.size() > 20, "Source distribution at regional scale");
        auto ref = [&](Str id) { return directory.find(L"settlement-pleiades-" + id); };
        const int town = ref(L"629040"), mound = ref(L"25078867");
        test(town >= 0 && mound >= 0 && town != mound, "Melitene and the mound are separate records");
        const auto& m = directory.settlements.at(directory.all.at(town).sourceRow);
        const auto& a = directory.settlements.at(directory.all.at(mound).sourceRow);
        test(!m.imported && !a.imported && !m.at(70) && m.at(71) && m.at(150) && m.at(500) &&
             a.at(-712) && !a.at(-711) && !a.at(150) && directory.all[town].y-directory.all[mound].y > .039,
             "Town to the north preserves the old key without projecting a Roman fort into the Iron Age");
        for (auto [key,date] : {pair{town,150},pair{mound,-712}}) {
            state.changeYear(date);
            ui.bookArticle(key);
            shot();
            click(UI::BookLocate,1);
            shot(key == town ? L"melitene" : L"arslantepe");
            test(state.year == date && ui.pageState.id == key, "Settlement locator keeps era and detail");
        }
        ui.bookArticle(town);
        state.changeYear(150);
        settlementDisplay = false;
        shot();
        click(UI::BookPhase,1);
        test(state.year == 150 && active(town), "Main action keeps the current year in the later town");
        shot(L"melitene-city");
        click(UI::BookPhase+1,1);
        test(state.year == m.phases[0].sample && active(town), "First phase remains accessible");
        click(UI::BookPhase+2,1);
        test(state.year == m.phases[1].sample && active(town), "Later phase accessible");
        state.changeYear(57);
        int ora = ref(L"59954");
        ui.pageState = {};
        ui.pageState.id = -2;
        ui.pageState.query = L"Hora";
        ui.bookOpen = true;
        ui.rebuildBook();
        shot();
        test(find(ui.bookRows.begin(), ui.bookRows.end(), ora) != ui.bookRows.end(), "Alias search");
        ui.pageState.query = L"Biskupin";
        ui.rebuildBook();
        shot(L"lookup");
        click(UI::BookEntry + ref(L"20410"), 1);
        test(ui.pageState.id == ref(L"20410"), "Reference entry");
        ui.bookArticle(ora);
        state.changeYear(100);
        shot();
        click(UI::BookLocate, 1);
        shot(L"site-gap");
        test(!active(ora) && ui.locatorDrawn && state.year == 100, "Gap remains unfilled");
        const auto& past = directory.settlements.at(directory.all.at(ora).sourceRow);
        test(&past.preferred(100) == &past.phases.front() && &past.preferred(280) == &past.phases.back(),
             "Gap picks the nearer documented window without extending either one");
        state.changeYear(280);
        ui.pageState.scroll = 0;
        shot();
        click(UI::BookPhase,1);
        test(active(ora) && state.year == past.phases.back().sample,"Off-period view selects displayed sample");
        for (auto y : {-330, -30, 300, 500}) {
            state.changeYear(y);
            shot();
            test(active(ora) && !ui.locatorDrawn, "Two supported windows");
        }
        settlementMask = 7;
        shot();
        test(!active(ora), "Unclassified filter");
        settlementMask = 15;
        for (auto key : {L"511240", L"511307"}) {
            int row = ref(key);
            ui.bookArticle(row);
            shot();
            click(UI::BookPhase, 1);
            shot(L"close-" + Str(key));
            test(active(row) && hit(UI::BookEntry + row, 0).first >= 0,
                 "Selected adjacent-coincident marker accessible");
            for (auto& b : ui.buttons) {
                if (b.action != UI::BookEntry + row)
                    continue;
                ui.mx = b.x + b.w * .5f;
                ui.my = b.y + b.h * .5f;
                test(ui.under() == UI::BookEntry + row, "Close marker direct hit");
                break;
            }
        }
        ui.bookOpen = false;
        settlementDisplay = false;
        for (auto key : {L"894015", L"894016", L"894017", L"894171", L"894172", L"894173", L"912975"}) {
            auto& e = directory.all.at(ref(key));
            test(e.en == L"Settlement site", "No survey serial in the heading");
        }
        ui.bookArticle(ref(L"894015"));
        shot(L"untitled");
        ui.bookOpen = false;

        // Use the real article, controls and projected sample markers at both scales.
        ui.open(UI::Closed);
        state.changeYear(79);
        state.material = 0;
        int plain = directory.find(sarnoStudy);
        test(plain >= 0 && directory.find(L"feature-sarno-river") >= 0 &&
             directory.find(L"feature-sarno-river") != ref(L"433101"),
             "Sarno floodplain and river separate from settlement");
        ui.bookArticle(pom);
        shot();
        click(UI::BookEntry + plain, 1);
        test(ui.pageState.id == plain && state.material == 0 && state.year == 79, "Study from Pompeii");
        click(UI::BookSoilMap, 1);
        shot(L"sarno-burial");
        test(state.material == 3 && ui.bookOpen && state.year == 79, "Core comparison on Evidence");
        for (const auto& soil : sarnoSoils) {
            int id = directory.find(Str(L"site-") + soil.id);
            test(any_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
                     return b.action == UI::BookEntry + id && b.x < ui.bookX();
                 }) &&
                 find(ui.labelled.begin(), ui.labelled.end(), id) != ui.labelled.end(),
                 "Five separate map captions beside the sample points");
        }
        auto poseBefore = state.camera;
        click(UI::BookSoilHeight, 1);
        shot(L"sarno-height");
        test(ui.pageState.soilHeight && state.camera.x == poseBefore.x && state.camera.y == poseBefore.y &&
             state.camera.dist == poseBefore.dist, "Vertical reference changes only the chart");
        const int elevations[] = {160, 280, 210, -30, 10};
        int i = 0;
        for (const auto& s : sarnoSoils) {
            auto row = directory.find(Str(L"site-") + s.id);
            int site = byId.at(s.id);
            auto& r = records[site];
            const auto results = directory.search(s.survey);
            test(row >= 0 && find(results.begin(), results.end(), row) != results.end() &&
                 !directory.all[row].zh.empty(), "Survey alias, article and translation");
            test(s.top() == elevations[i++] && r.covers(79) && !r.covers(78) && !r.covers(80),
                 "Height above present datum and burial event");
            click(UI::BookEntry + row, 1);
            test(ui.pageState.id == row, "Chart opens matching soil");
            click(UI::BookLocate, 1);
            test(state.selected == site && hit(UI::Marker + site, 0).first >= 0, "Highlight selected sample");
            if (s.top() < 0) shot(L"sarno-soil");
            click(UI::BookBack, 1);
            test(ui.pageState.id == plain && ui.pageState.soilHeight, "Restore chart mode with article");
        }
        ui.pageState.scroll = 0;
        shot();
        click(UI::BookSoilDepth, 1);
        test(!ui.pageState.soilHeight, "Return to local depth");
        click(UI::BookSoilMap, 1);
        ui.filter = true;
        state.changeYear(80);
        shot();
        test(hit(UI::Marker + byId.at(sarnoSoils[0].id), 0).first < 0, "No invented post-burial sample");
        ui.filter = false;
        state.changeYear(79);
        for (auto key : {L"feature-sarno-river", L"feature-pompeii-hill", L"feature-bottaro", L"feature-curati"}) {
            int id = directory.find(key);
            test(id >= 0 && !directory.readings.at(id).references.empty(), "Linked Sarno study with source");
            ui.bookArticle(id);
            shot(key);
        }
        state.material = 0;
        ui.bookOpen = false;
        shot();
        for (const auto& s : sarnoSoils)
            test(hit(UI::Marker + byId.at(s.id), 0).first < 0, "Evidence only on its own map");
    }
    ui.checkDisplay = nullptr;
}
