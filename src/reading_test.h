#pragma once
// Windowless replay uses the same article layout, inputs and data as the desktop view.
void verifyReadings(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto expect = [&](bool ok, const char* msg) {
        log << (ok ? "PASS " : "FAIL ") << msg << endl;
        ensure(ok, msg);
    };
    auto render = [&](Str name = L"") {
        if (name.empty())
            frame();
        else
            frame(root / (name + (chinese ? L"-zh.png" : L"-en.png")));
        ensure(!ui.cueOverflow, "Reading cues exceeded the view");
    };
    auto window = [&](int w, int h, float dpi) {
        ui.testDpi = dpi;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, w, h, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Reading viewport");
    };
    vector<Str> keys = {L"reading-eurasia",
                        L"reading-africa",
                        L"reading-antarctica",
                        L"reading-north-america",
                        L"reading-south-america",
                        L"reading-australia",
                        L"region-725",
                        L"region-689",
                        L"region-693",
                        L"region-716",
                        L"marine-3",
                        L"strait-bering",
                        L"lake-465",
                        L"hydro-61",
                        L"river-3",
                        L"river-24",
                        L"region-718",
                        L"region-633",
                        L"ice-agassiz",
                        L"seabed-69",
                        L"seabed-1",
                        L"plate-indian",
                        L"port-ostia",
                        L"work-lingqu",
                        L"site-miletus",
                        L"site-lakes51",
                        L"site-hydro73",
                        L"study-117.5-38.3--345",
                        L"change-lop",
                        L"basin-lop",
                        L"region-840",
                        L"region-705",
                        L"region-848",
                        L"region-508",
                        L"region-643",
                        L"region-466",
                        L"region-802",
                        L"river-111",
                        L"region-714",
                        L"region-614",
                        L"site-chilika",
                        L"region-704",
                        L"region-504",
                        L"region-88",
                        L"region-682",
                        L"region-656",
                        L"region-987",
                        L"river-75",
                        L"river-219",
                        L"marine-294",
                        L"marine-54",
                        L"region-661",
                        L"region-662",
                        L"region-507",
                        L"region-636",
                        L"region-712",
                        L"region-713",
                        L"region-645",
                        L"region-641",
                        L"marine-23",
                        L"marine-53",
                        L"marine-111",
                        L"lake-483"};
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        window(1366, 768, 1);
        for (auto& k : keys) {
            int i = directory.find(k);
            ensure(i >= 0, "Missing reading sample");
            ui.bookArticle(i);
            ui.pageState.scroll = 0;
            render(k);
            ensure(ui.pageState.id == i, "Wrong article");
        }
        window(1000, 670, 1.5f);
        for (auto k : {L"reading-antarctica", L"region-725", L"reading-eurasia", L"hydro-61", L"change-lop",
                       L"world-asia", L"world-oceania", L"marine-294"}) {
            ui.bookArticle(directory.find(k));
            ui.pageState.scroll = 0;
            render(Str(L"small-") + k);
        }
        expect(true, "Compact and regular article samples");
    }

    // Leave the earlier article captures intact. These paths use the drawer's real hit regions.
    const auto initial = state;
    const int india = directory.find(L"region-725"), eurasia = directory.find(L"reading-eurasia"),
              himalayas = directory.find(L"region-716"), deccan = directory.find(L"region-693"),
              plain = directory.find(L"region-689");
    expect(min({india, eurasia, himalayas, deccan, plain}) >= 0, "Subcontinent and adjacent relief IDs");
    const auto inDrawer = [&](int action) {
        return find_if(ui.buttons.begin(), ui.buttons.end(), [&](const auto& b) {
            return b.action == action && b.x >= ui.bookX() && b.w >= 4 && b.h >= 6;
        });
    };
    auto scroll = [&](double steps) {
        ui.wheel(int((ui.bookX() + ui.panelW / 2) * ui.scale), int((ui.bookY + ui.bookView / 2) * ui.scale),
                 steps);
        render();
    };
    auto click = [&](int action, Str file = L"") {
        while (inDrawer(action) == ui.buttons.end() && ui.pageState.scroll < ui.bookMax) {
            float before = ui.pageState.scroll;
            scroll(-1);
            ensure(ui.pageState.scroll > before, "Reading drawer did not scroll");
        }
        auto hit = inDrawer(action);
        if (hit == ui.buttons.end()) {
            log << "Missing drawer action " << action << " on page " << ui.pageState.id << endl;
            throw runtime_error("Unreachable reading control");
        }
        int x = int((hit->x + hit->w / 2) * ui.scale), y = int((hit->y + hit->h / 2) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
        render(file);
    };
    for (bool zh : {false, true}) {
        log << (zh ? "zh-CN" : "English") << endl;
        state = initial;
        state.playing = false;
        state.changeYear(-1);
        window(1366, 768, 1);
        ui.pageState = {};
        ui.previousPages.clear();
        ui.nextPages.clear();
        ui.bookOpen = true;
        ui.changeLanguage(zh, false);
        render();
        const auto pose = state.camera;
        auto stable = [&] {
            const auto& p = state.camera;
            return p.x == pose.x && p.y == pose.y && p.dist == pose.dist && p.tilt == pose.tilt &&
                   p.heading == pose.heading && state.material == initial.material &&
                   state.march == initial.march;
        };
        click(UI::BookGroup + UI::Physical);
        click(UI::BookGroup + UI::TerrainForms, L"landforms-folder");
        expect(chinese == zh && ui.currentBranch() == UI::TerrainForms &&
                   UI::branchParent(UI::TerrainForms) == UI::Physical &&
                   (zh ? Gazetteer::hasHan(UI::facetName(UI::PhysicalRegions))
                       : UI::facetName(UI::PhysicalRegions) == L"Physical regions"),
               "Localized Physical geography / Landforms / Physical regions path");
        click(UI::BookCategory + UI::PhysicalRegions, L"regions-list");
        expect(ui.pageState.category == UI::PhysicalRegions && ui.currentBranch() == UI::TerrainForms &&
                   ui.bookRows.size() == size_t(ui.facetTotals[UI::PhysicalRegions]) &&
                   count(ui.bookRows.begin(), ui.bookRows.end(), india) == 1 &&
                   all_of(ui.bookRows.begin(), ui.bookRows.end(),
                          [&](int id) { return ui.facets[id] == UI::PhysicalRegions; }),
               "Indian subcontinent appears once in the shared regional list");
        const auto regionList = ui.bookRows;
        for (auto key : {L"region-736", L"region-706", L"region-319"}) {
            int id = directory.find(key);
            ensure(id >= 0 && !directory.all[id].directoryOnly() &&
                       count(regionList.begin(), regionList.end(), id) == 1,
                   "Expected a mapped region exactly once in the same category");
        }
        log << "Regional entries " << regionList.size() << endl;
        expect(ui.facetTotals[30] == 6 && ui.facetTotals[UI::PhysicalRegions] >= 4,
               "The six mainland records stay separate from the shared regional list");
        click(UI::BookEntry + india, L"regional-entry");
        expect(ui.currentFacet() == UI::PhysicalRegions && ui.pageState.id == india && stable(),
               "Unfiltered list opens the regional article in place");
        ui.changeLanguage(!zh, false);
        render();
        ensure(ui.currentFacet() == UI::PhysicalRegions && ui.pageState.id == india && stable(),
               "Localized breadcrumb");
        ui.changeLanguage(zh, false);
        render();
        click(UI::BookBack);
        expect(ui.bookRows == regionList && ui.currentFacet() == UI::PhysicalRegions && stable(),
               "Language round trip preserves order and regional navigation");
        click(UI::BookSearch);
        const Str term = zh ? directory.all[india].zh : directory.all[india].en;
        for (auto c : term)
            ui.character(c);
        render();
        expect(ui.pageState.query == term && ui.bookRows == vector<int>{india},
               "Title filters the regions folder to the intended entry");
        click(UI::BookEntry + india, L"subcontinent-open");
        expect(ui.pageState.id == india && ui.currentFacet() == UI::PhysicalRegions &&
                   directory.all[india].directoryOnly() && inDrawer(UI::BookLocate) == ui.buttons.end() &&
                   inDrawer(UI::BookProfile) == ui.buttons.end(),
               "No point or profile button for the directory-only subcontinent");
        click(UI::BookBack);
        expect(ui.pageState.query == term && ui.pageState.category == UI::PhysicalRegions &&
                   ui.bookRows == vector<int>{india},
               "Back restores the localized query and filtered folder");
        click(UI::BookForward);
        click(UI::BookEntry + eurasia, L"subcontinent-to-eurasia");
        expect(ui.pageState.id == eurasia && state.year == -1 && stable(),
               "The subcontinent links to Eurasia without moving the globe");
        click(UI::BookEntry + india, L"eurasia-to-subcontinent");
        expect(ui.pageState.id == india && ui.currentFacet() == UI::PhysicalRegions && state.year == -1 &&
                   stable(),
               "Eurasia links back to the same subcontinent");
        for (int id : {himalayas, plain, deccan}) {
            click(UI::BookEntry + id);
            ensure(ui.pageState.id == id && ui.currentBranch() == UI::TerrainForms &&
                       ui.facets[id] != UI::PhysicalRegions && stable(),
                   "Expected a separate mountain, plain or plateau entry");
            click(UI::BookBack);
            ensure(ui.pageState.id == india, "Return to subcontinent after each linked landform");
        }
        expect(true, "Himalayas, Indo-Gangetic Plain and Deccan Plateau links");

        // Tall narrow windows can fit the entire subcontinent text. Use
        // the longer parent article to test a genuine scroll on a short viewport.
        click(UI::BookBack);
        ensure(ui.pageState.id == eurasia, "Return to the longer parent article");
        window(1366, 768, 1.5f);
        render();
        scroll(-1);
        float saved = ui.pageState.scroll;
        log << "Parent scroll " << saved << " / " << ui.bookMax << ", forward pages " << ui.nextPages.size()
            << endl;
        size_t back = ui.previousPages.size(), forward = ui.nextPages.size();
        expect(saved > 0 && forward > 0, "A scrolled compact reading with forward history");
        state.play();
        state.tick(2.1 / state.rate());
        render(L"subcontinent-playback");
        expect(state.playing && state.year == 2 && stable() && ui.pageState.id == eurasia &&
                   ui.pageState.scroll == saved && ui.previousPages.size() == back &&
                   ui.nextPages.size() == forward,
               "Playback across the era preserves the article, scroll and history");
        click(UI::BookForward);
        ensure(ui.pageState.id == india, "Forward reopens the linked subcontinent");
        click(UI::BookBack);
        expect(ui.pageState.id == eurasia && ui.pageState.scroll == saved && state.year == 2 && state.playing &&
                   stable(),
               "History restores a scrolled article at the new year with playback active");
        state.play();
        click(UI::BookForward);
        click(UI::BookParent);
        expect(ui.pageState.category == UI::PhysicalRegions && ui.nextPages.empty(),
               "Up returns to the regional list and starts a new history branch");
        click(UI::BookAll);
        auto lookup = [&](int id, const Str& q) {
            ensure(!q.empty(), "Missing search term");
            ui.bookAction(UI::BookClear);
            for (auto c : q)
                ui.character(c);
            if(ui.pageState.category!=-1 || ui.pageState.query!=q || count(ui.bookRows.begin(),ui.bookRows.end(),id)!=1)
                log<<"Lookup "<<id<<" rows "<<ui.bookRows.size()<<" category "<<ui.pageState.category<<" expected "<<q.size()<<" actual "<<ui.pageState.query.size()<<" edit "<<ui.edit<<endl;
            ensure(ui.pageState.category == -1 && ui.pageState.query == q &&
                       count(ui.bookRows.begin(), ui.bookRows.end(), id) == 1,
                   "A bilingual title or source alias failed to retrieve the indexed subject once");
        };
        for (int id : {india, himalayas, plain, deccan}) {
            const auto& entry = directory.all[id];
            ensure(Gazetteer::hasHan(entry.zh) && directory.readings.contains(id),
                   "Missing Chinese relief title or reading");
            lookup(id, entry.en);
            lookup(id, entry.zh);
        }
        lookup(india, L"South Asian subcontinent");
        auto alias = Gazetteer::translatedKey(L"South Asian subcontinent");
        lookup(india, alias);
        render(L"regional-global-alias");
        click(UI::BookEntry + india, L"regional-alias-open");
        expect(ui.pageState.id == india && ui.currentFacet() == UI::PhysicalRegions && stable(),
               "Global alias opens the correct breadcrumb");
        click(UI::BookBack);
        expect(ui.pageState.category == -1 && ui.pageState.query == alias && stable(),
               "Back restores the global alias results");
        if (zh)
            expect(directory.paired(directory.all[india], L"South Asian subcontinent") ==
                       L"South Asian subcontinent · " + alias,
                   "Subcontinent alias pairing");

        // Follow real body hit areas from old articles into the new pages.
        // Verify both link directions without relying on title-only search.
        int references = 0;
        for (int i : ui.alphabet) {
            const auto& entry = directory.all[i];
            if (entry.category != Gazetteer::GeographicReference)
                continue;
            ++references;
            ensure(entry.directoryOnly() && !entry.shapes && directory.readings.contains(i) &&
                       !directory.readings.at(i).references.empty() && !entry.related.empty(),
                   "A reference lacks evidence or escaped onto the map");
            if (entry.subject == Gazetteer::ReferenceType::Region)
                ensure(count(regionList.begin(), regionList.end(), i) == 1, "Missing physical region");
        }
        log << "New directory references " << references << endl;
        expect(references > 0, "Regional pages are sourced, connected and catalogue-only");
        lookup(directory.find(L"river-113"), L"Yenisei");
        lookup(directory.find(L"feature-nz"), L"New Zealand");
        lookup(directory.find(L"feature-fossa-traiana"), L"Fiumicino channel");
        lookup(directory.find(L"phys-altai-sayan"), directory.all[directory.find(L"phys-altai-sayan")].zh);
        window(1366, 768, 1);
        for (auto [article, target] :
             {pair{L"region-713", L"phys-central-asia"}, pair{L"region-736", L"region-691"},
              pair{L"lake-474", L"region-736"}, pair{L"reading-antarctica", L"phys-east-antarctica"},
              pair{L"marine-53", L"feature-pine-island"}, pair{L"marine-212", L"feature-tiran-strait"},
              pair{L"marine-212", L"feature-tiran-island"}, pair{L"region-672", L"feature-shigar-valley"},
              pair{L"site-syr-darya-delta", L"feature-janadarya"},
              pair{L"marine-294", L"feature-gulf-stream"}}) {
            int from = directory.find(article), to = directory.find(target);
            ensure(from >= 0 && to >= 0, "Unknown geographic reference");
            ui.bookArticle(from);
            ui.pageState.scroll = 0;
            render(Str(L"link-") + article);
            click(UI::BookEntry + to, Str(L"linked-") + target);
            ensure(ui.pageState.id == to && stable() && state.year == 2, "Wrong linked article");
            click(UI::BookBack);
            ensure(ui.pageState.id == from && ui.pageState.scroll == 0, "Did not recover old reading");
            click(UI::BookForward);
            ensure(ui.pageState.id == to && stable(), "Did not restore the new article");
            if (Str(article) == L"region-713" || Str(article) == L"region-736") {
                click(UI::BookEntry + from);
                ensure(ui.pageState.id == from && stable(), "Expected a real link in the reverse direction");
            }
        }
        expect(true, "Physical geography links, homonyms, history, source study and return");
        for (const auto& [article, target, alias] :
             {array<Str, 3>{L"port-apollonia-pontica", L"feature-st-kirik", L"Island of Sts. Kirik and Julita"},
              array<Str, 3>{L"port-apollonia-pontica", L"feature-skamni", L"Skamni"},
              array<Str, 3>{L"port-sumhuram", L"feature-wadi-darbat", L"Wadi Darbat"}}) {
            int from = directory.find(article), to = directory.find(target);
            ensure(from >= 0 && to >= 0, "Missing harbour setting");
            ui.bookAction(UI::BookAll);
            lookup(to, alias);
            ui.bookArticle(from);
            ui.pageState.scroll = 0;
            render();
            scroll(-2);
            float saved = ui.pageState.scroll;
            render(L"passage-" + article);
            ensure(saved > 0 && inDrawer(UI::BookEntry + to) != ui.buttons.end(),
                   "Expected a link in the harbour text");
            click(UI::BookEntry + to, L"linked-" + target);
            ensure(ui.pageState.id == to && stable(), "Incorrect harbour setting");
            click(UI::BookBack);
            ensure(ui.pageState.id == from && ui.pageState.scroll == saved, "Restore the harbour paragraph");
            click(UI::BookForward);
            click(UI::BookEntry + from);
            ensure(ui.pageState.id == from && stable() && state.year == 2, "Backlink into the harbour");
        }
        expect(true, "Island, peninsula and wadi references in later harbour paragraphs");
        ui.bookAction(UI::BookAll);
        lookup(plain, L"Indo-Gangetic Plain");
        expect(state.year == 2 && stable(), "Bilingual title and alias search left the map unchanged");
    }
    size_t revisions = 0;
    for (const auto& [table, byRow] : readingEdits)
        for (const auto& [id, edits] : byRow)
            for (const auto& edit : edits) {
                ensure(edit.matches > 0, "Unmatched local revision. Check the source edition and field text.");
                ++revisions;
            }
    log << revisions << " editorial fields matched" << endl;
    if (fs::exists(readingRoot / L"reading-edits.tsv"))
        expect(revisions > 0, "Local narrative changes were applied");
    if (fs::exists(readingRoot / L"reading-lakes.tsv")) {
        size_t lakes = 0;
        for (auto& entry : directory.all)
            if (entry.source == L"HL" && entry.key.starts_with(L"hydro-") && entry.category == 2) {
                ensure(entry.lakeArea > 0 && entry.waterKind >= 1 && entry.waterKind <= 3,
                       "Missing reference lake dimensions");
                ++lakes;
            }
        log << lakes << " matched lake references" << endl;
    }
    state = initial;
}
