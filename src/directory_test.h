#pragma once
// Run against the real swap chain. No year state is stored in a reading page.
void verifyDirectory(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto click = [&](int id) {
        for (auto& b : ui.buttons)
            if (b.action == id) {
                int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                return;
            }
        log << "missing control " << id << endl;
        ensure(false, "Control outside viewport");
    };
    log << directory.all.size() << " records, " << directory.physical << " mapped, " << directory.names.size()
        << " names, " << directory.works.size() << " hydraulic records, " << directory.changes.size()
        << " changes" << endl;
    if (!directory.polarNotes.empty()) {
        int index = directory.find(directory.polarNotes.begin()->first);
        ui.bookArticle(index);
        frame(root / L"ice-note.png");
        ui.changeLanguage(true, false);
        frame(root / L"ice-note-zh.png");
        test(ui.pageState.id == index, "Bilingual static ice note");
        ui.changeLanguage(false, false);
        ui.action(UI::BookBack);
        ui.action(UI::BookToggle);
        frame();
    }
    test(directory.physical > 0 && ui.alphabet.size() == directory.all.size(), "Complete catalogue");
    int n = 0, t = 0;
    for (auto& e : directory.all)
        if (!e.testimony.empty())
            n++;
    log << n << " subjects with witnesses" << endl;
    for (int k : ui.categories) {
        log << k << " " << ui.totals[k] << endl;
        t += ui.totals[k];
    }
    test(size_t(t) == directory.all.size(), "Category partition");
    test(directory.labels.size() == ui.labels.size() &&
             all_of(ui.labels.begin(), ui.labels.end(), [](auto& p) { return p.feature >= 0; }),
         "Label crosswalk");
    test(directory.river.size() == gfx.axisIds.size() &&
             all_of(directory.river.begin(), directory.river.end(), [](int i) { return i >= 0; }),
         "Reach crosswalk");
    frame();
    click(UI::BookToggle);
    frame(root / L"index.png");
    test(ui.bookOpen, "Direct open");
    click(UI::BookAll);
    frame();
    auto count = ui.bookRows.size();
    test(count == directory.all.size(), "Unfiltered list");
    for (auto f : {0., .5, 1.}) {
        ui.pageState.scroll = float(ui.bookMax * f);
        frame();
        auto i = ui.bookRows[f == 1. ? count - 1 : int(ui.pageState.scroll / 79) + 1];
        float start = ui.pageState.scroll;
        click(UI::BookEntry + i);
        frame();
        test(ui.pageState.id == i, "Open virtual list row");
        click(UI::BookBack);
        frame();
        test(ui.pageState.id == -2 && abs(ui.pageState.scroll - start) < 1, "Restore scroll and list");
    }
    ui.bookAction(UI::BookCategory + 3);
    frame();
    auto query = [&](const Str& s) {
        ui.bookAction(UI::BookClear);
        for (auto c : s)
            ui.character(c);
    };
    query(L"xyz0123never");
    test(ui.bookRows.empty(), "Empty filter result");
    query(L"rhOne");
    frame(root / L"search.png");
    test(!ui.bookRows.empty() && ui.pageState.category == 3, "Case and accent folding");
    int target = ui.bookRows.front();
    click(UI::BookEntry + target);
    frame();
    click(UI::BookBack);
    frame();
    test(ui.pageState.category == 3 && ui.pageState.query == L"rhOne", "Restore category and filter");
    click(UI::BookAll);
    for (auto name : {L"Fucinus", L"Bodele", L"Yellow River", L"Condah", L"Tikal", L"\u7f85\u5e03\u6cca",
                      L"\u6e58\u6c34", L"\u039a\u03ac\u03c1\u03b1\u03bb\u03b9\u03c2"}) {
        query(name);
        test(!ui.bookRows.empty(), "Cross-region alias or script");
    }
    frame(root / L"greek.png");
    int a = directory.find(L"change-water-fucino"), b = directory.find(L"water-fucino");
    test(a >= 0 && b >= 0, "Lake resource");
    ui.bookArticle(a);
    frame(root / L"fucino.png");
    auto pose = state.camera;
    int year = state.year;
    click(UI::BookEntry + b);
    frame();
    test(ui.pageState.id == b && state.year == year && state.camera.x == pose.x,
         "Inline link opens article only");
    click(UI::BookBack);
    frame();
    click(UI::BookForward);
    frame();
    test(ui.pageState.id == b, "Forward path");
    click(UI::BookBack);
    ui.bookArticle(directory.find(L"river-4"));
    frame();
    test(ui.nextPages.empty() && ui.bookMax > 0, "New history branch and long article");
    ui.pageState.scroll = floor(ui.bookMax * .47f);
    state.changeYear(-2);
    state.play();
    state.camera = {13.55, 41.99, 30800, 0, 0};
    frame(root / L"scroll-before.png");
    auto pages = ui.previousPages.size();
    auto id = ui.pageState.id;
    float pos = ui.pageState.scroll;
    if (gfx.hasFloe) {
        auto cam = state.camera;
        int mode = state.material;
        test(!state.march, "September is the seasonal default");
        click(UI::MonthMarch);
        frame(root / L"month-in-playback.png");
        test(state.march && state.year == -2 && state.playing && state.material == mode &&
                 state.camera.x == cam.x && state.camera.y == cam.y && state.camera.dist == cam.dist &&
                 ui.pageState.id == id && ui.pageState.scroll == pos && pages == ui.previousPages.size(),
             "Month switch keeps view, year, play state and reader");
    }
    state.tick(.12);
    frame(root / L"scroll-after.png");
    test(state.playing && state.year > 0 && ui.pageState.id == id && ui.pageState.scroll == pos &&
             pages == ui.previousPages.size(),
         "Article unchanged during playback across the era");
    if (gfx.hasFloe) {
        test(state.march, "Playback holds the selected month");
        click(UI::MonthSeptember);
        frame();
        test(!state.march && state.playing && ui.pageState.scroll == pos,
             "September restores without resetting text");
    }
    state.play();
    click(UI::Slider);
    frame();
    int y = int((ui.H - 50) * ui.scale);
    int x = int((ui.trackX + ui.trackW * .5f) * ui.scale);
    ui.down(x, y, false);
    int end = int((ui.trackX + ui.trackW * .895f) * ui.scale);
    ui.move(end, y);
    ui.up(end, y);
    frame();
    test(state.year > 300, "Drag to a later period");
    click(UI::Year);
    ui.character('B');
    ui.character('2');
    ui.character('5');
    ui.character('0');
    ui.key(VK_RETURN);
    frame();
    test(state.year == -250, "Direct year entry with article open");
    test(ui.pageState.id == id && ui.pageState.scroll == pos && pages == ui.previousPages.size(),
         "Slider independent of reading");
    state.material = 14;
    frame();
    test(ui.pageState.id == id && ui.pageState.scroll == pos, "Map-independent article");
    ui.changeLanguage(true, false);
    ui.open(UI::Point);
    ui.gx = 13.55;
    ui.gy = 41.99;
    ui.bookArticle(a);
    frame(root / L"both-zh.png");
    test(ui.pageState.id == a && ui.bookX() > ui.panelW + 125, "Both drawers leave the centre free");
    ui.bookAction(UI::BookIndex);
    frame(root / L"categories-zh.png");
    ui.bookAction(UI::BookAll);
    query(L"\u6cb3");
    frame(root / L"search-zh.png");
    test(!ui.bookRows.empty(), "CJK input");
    Str last;
    for (int j : ui.bookRows) {
        if (directory.all[j].en.starts_with(L"Unnamed "))
            continue;
        auto key = ui.sortText(ui.entryTitle(j));
        ensure(last <= key, "Category order");
        last = key;
    }
    test(ui.sortText(L"\u963f") < ui.sortText(L"\u5df4") && ui.sortText(L"\u5b89") < ui.sortText(L"\u5df4"),
         "Pronunciation order");
    auto cx = gfx.width / 2, cy = gfx.height / 2;
    pose = state.camera;
    ui.down(cx, cy, false);
    ui.move(cx + 35, cy);
    ui.up(cx + 35, cy);
    frame();
    test(state.camera.x != pose.x && ui.bookOpen, "Drag in centre with both drawers");
    ui.open(UI::Closed);
    ui.bookAction(UI::BookClose);
    state.material = 0;
    state.camera = {13.55, 41.99, 30800, 0, 0};
    state.changeYear(-200);
    frame();
    ui.down(cx, cy, false);
    ui.up(cx, cy);
    frame(root / L"nearby.png");
    test(ui.pageState.id == -3 && ui.bookRows.size() >= 2, "Disambiguate the lake basin and its change");
    test(ui.bookOpen &&
             (ui.pageState.id == a || find(ui.pageState.candidates.begin(), ui.pageState.candidates.end(), a) !=
                                          ui.pageState.candidates.end()),
         "Pick reconstructed water");
    click(UI::BookEntry + b);
    frame();
    test(ui.pageState.id == b, "Select overlapping feature by ID");
    click(UI::BookBack);
    frame();
    test(ui.pageState.id == -3, "Return to candidate list");
    ui.bookAction(UI::BookClose);
    state.camera = {29, 35, 2700000, 0, 0};
    ui.nameBits = 1023;
    frame();
    int label = -1;
    for (auto& btn : ui.buttons)
        if (btn.action >= UI::BookEntry) {
            label = btn.action;
            break;
        }
    test(label >= 0, "Clickable geographical label");
    click(label);
    frame(root / L"label-zh.png");
    test(ui.bookOpen && ui.pageState.id == label - UI::BookEntry, "Label ID");
    ui.nameBits = 0;
    ui.open(UI::Point);
    ui.bookArticle(directory.find(L"change-rhine"));
    SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1000, 670, SWP_NOACTIVATE | SWP_NOZORDER);
    frame(root / L"small.png");
    test(ui.bookX() > ui.panelW + 125 && ui.bookView > 100, "Narrow viewport");
    ui.changeLanguage(false, false);
    frame(root / L"small-en.png");
    ui.bookAction(UI::BookClose);
    test(!ui.bookOpen, "Dismiss");
    ui.open(UI::Closed);
    ui.bookArticle(directory.find(L"change-yellow"));
    state.camera = {115.42, 35.95, 174000, 0, 0};
    state.changeYear(9);
    frame(root / L"yellow-reading-before.png");
    auto stay = ui.pageState.id;
    auto historyCount = ui.previousPages.size();
    state.play();
    state.tick(1.5);
    frame(root / L"yellow-reading-after.png");
    test(state.year > 70 && ui.pageState.id == stay && ui.previousPages.size() == historyCount,
         "Water changes with static reading");
    ui.changeLanguage(true, false);
    frame(root / L"yellow-reading-zh.png");
    test(state.playing && ui.pageState.id == stay && ui.previousPages.size() == historyCount,
         "Language change preserves history and playback");
}

void verifyHistory(fs::path root, bool simple) {
    fs::create_directories(root);
    ofstream log(root / L"stages.txt");
    auto colour = [&]() {
        gfx.draw(0);
        auto a = gfx.readback(false);
        check(gfx.canvas->EndDraw());
        return a;
    };
    auto diff = [](auto& a, const auto& b) {
        size_t n = 0;
        for (size_t i = 0; i < a.size(); ++i)
            n += a[i] != b[i];
        return n;
    };
    auto utf8 = [](const Str& value) {
        string str(value.size() * 4, 0);
        int n = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), int(value.size()), str.data(), int(str.size()),
                                    nullptr, nullptr);
        str.resize(n);
        return str;
    };
    for (Str id : {L"water-fucino", L"rhine", L"yellow", L"lop", L"bodele"}) {
        int i = directory.find(L"change-" + id);
        ensure(i >= 0, "Missing change record");
        auto& e = directory.all[i];
        log << utf8(id) << " title " << utf8(e.en) << endl;
        ui.bookArticle(i);
        ui.bookAction(UI::BookEarlier);
        frame(root / (id + L"-article.png"));
        ui.bookOpen = false;
        auto p = state.camera;
        vector<unsigned> before;
        bool river = id == L"rhine" || id == L"yellow";
        for (int t : {0, 1}) {
            if (t && id == L"bodele")
                break;
            if (t)
                ui.bookAction(UI::BookLater);
            ensure(state.camera.x == p.x && state.camera.y == p.y && state.camera.dist == p.dist,
                   "Different comparison poses");
            auto tag = root / (id + (t ? L"-late.png" : L"-early.png"));
            frame(tag);
            auto depth = gfx.readback(true);
            auto after = colour();
            log << state.year << " active phases " << gfx.currentPhases.size() << " lake slot "
                << gfx.lakeSlots[0] << endl;
            if (river) {
                gfx.showDrainage = false;
                auto off = colour();
                gfx.showDrainage = true;
                vector<unsigned> coverage(after.size());
                for (size_t j = 0; j < after.size(); ++j)
                    coverage[j] = after[j] != off[j];
                size_t n = diff(after, off);
                log << "channel pixels " << n << endl;
                ensure(n > 100, "No channel geometry");
                if (t) {
                    n = diff(before, coverage);
                    log << "channel footprint changes " << n << endl;
                    ensure(n > 100, "No route change");
                }
                before = std::move(coverage);
            } else {
                if (t) {
                    auto n = diff(before, depth);
                    log << "depth changes " << n << endl;
                    ensure(n > 100, "Lake depth unchanged");
                }
                before = depth;
            }
            for (int m : {1, 2, 3, 9}) {
                state.material = m;
                frame();
                auto d = gfx.readback(true);
                ensure(depth == d, "Mismatched phase map depth");
            }
            state.material = 0;
        }
        if (simple)
            return;
    }
    for (auto row :
         {pair{L"rhine", Pose{4.92, 52.01, 43500, 0, 0}}, pair{L"yellow", Pose{115.42, 35.95, 175000, 0, 0}}}) {
        state.camera = row.second;
        state.material = 2;
        for (int date : {-300, 300}) {
            state.changeYear(date);
            frame(root / (Str(row.first) + (date < 0 ? L"-detail-a.png" : L"-detail-b.png")));
        }
    }
    state.material = 0;
    state.camera = {13.55, 41.99, 30800, 0, 0};
    state.changeYear(50);
    frame();
    auto depth = gfx.readback(true);
    state.play();
    state.tick(.04);
    frame();
    ensure(state.year > 50 && depth != gfx.readback(true), "Playback did not change geometry");
    log << "Playback crossed lake stages. All depth comparisons passed." << endl;
    state.playing = false;
    for (auto q : {pair{L"north", Pose{115.114, 36.125, 45500, 18, 0}},
                   pair{L"east", Pose{115.758, 35.968, 45500, 18, 0}},
                   pair{L"lek", Pose{4.936094, 51.959491, 23800, 20, 0}},
                   pair{L"linschoten", Pose{4.900124, 52.057354, 23800, 20, 0}}}) {
        state.camera = q.second;
        for (int date : {-300, 300}) {
            state.changeYear(date);
            frame(root / (Str(q.first) + (date < 0 ? L"-old.png" : L"-new.png")));
            size_t wet = 0;
            for (size_t k = 0; k < gfx.datedWater.size(); k += 2)
                wet += gfx.datedWater[k] > 16384;
            log << utf8(q.first) << " " << date << " resolved channel cells " << wet << endl;
            ensure(wet > 0, "No resolved stream field in a dated region");
        }
    }
    for (auto& p : gfx.phases)
        ensure(directory.find(L"change-" + p.id) >= 0, "Phase lacks an article");
    for (auto& lake : gfx.historicalLakes)
        ensure(directory.find(L"change-" + lake.id) >= 0, "Basin lacks an article");
    for (auto& row : directory.changes) {
        ensure(row[15].find_first_not_of(L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-") ==
                   Str::npos,
               "Invalid scene key");
        if (row[5].empty() || row[15] == L"bodele" || row[15] == L"lop" || row[15] == L"water-fucino" ||
            row[15] == L"rhine" || row[15] == L"yellow")
            continue;
        state = State{};
        ui.bookArticle(directory.find(row[0]));
        ui.bookAction(UI::BookEarlier);
        ui.bookOpen = false;
        frame(root / (row[15] + L"-a.png"));
        auto d = gfx.readback(true);
        if (!row[6].empty()) {
            ui.bookAction(UI::BookLater);
            frame(root / (row[15] + L"-b.png"));
            log << utf8(row[15]) << " depth differences " << diff(d, gfx.readback(true)) << endl;
        }
    }
}

// Same right drawer, language switch and live renderer as the installed application.
void verifyNames(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    const int id = directory.find(L"region-705");
    test(id >= 0 && !chinese, "English startup with physical index");
    state.camera = {34, 39, 2180000, 0, 0};
    ui.nameBits = 1 << 5;
    ui.bookArticle(id);
    frame(root / L"anatolia.png");
    auto cam = state.camera;
    auto year = state.year;
    ui.changeLanguage(true, false);
    frame(root / L"anatolia-zh.png");
    test(ui.pageState.id == id && state.camera.x == cam.x && state.camera.y == cam.y &&
             state.camera.dist == cam.dist && state.year == year,
         "Same entry, place and year");
    ui.bookArticle(directory.find(L"river-120"));
    frame(root / L"tigris-zh.png");
    ui.bookArticle(directory.find(L"lake-535"));
    frame(root / L"geneva-zh.png");
    ui.bookArticle(directory.find(L"marine-19"));
    frame(root / L"caspian-zh.png");
    ui.bookArticle(directory.find(L"basin-lop"));
    frame(root / L"lop-zh.png");
    ui.bookArticle(directory.find(L"marine-100"));
    frame(root / L"aegean-zh.png");
    size_t entries = 0, rows = 0, missing = 0, translated = 0;
    for (auto& e : directory.all) {
        auto check = [&](const Str& s) {
            if (s.empty())
                return;
            ++rows;
            if (e.words.find(Gazetteer::fold(s)) == Str::npos) {
                ++missing;
                log << "unindexed row " << entries << endl;
            }
        };
        ++entries;
        check(e.en);
        check(e.zh);
        if (Gazetteer::hasHan(e.zh))
            ++translated;
        wistringstream aliases(e.aliases);
        for (Str word; getline(aliases, word, L'|');)
            check(word);
        for (int a : e.testimony) {
            auto& v = directory.names[a];
            check(v[1]);
            check(v[2]);
        }
        for (int a : e.indexNames) {
            auto& v = directory.indexNames[a];
            check(v[2]);
            check(v[3]);
        }
    }
    log << entries << " entries, " << rows << " searchable forms, " << missing << " missing, " << translated
        << " titles with Han script" << endl;
    test(!missing, "Search tokens for titles, aliases, testimony and paired forms");
    auto& target = directory.all[id];
    vector<Str> terms{target.en, target.zh};
    for (int k : target.indexNames) {
        auto& a = directory.indexNames[k];
        if (a[1] == L"alias" && a[2] == L"Asia Minor") {
            terms.push_back(a[2]);
            terms.push_back(a[3]);
        }
    }
    test(terms.size() == 4, "Paired title and alias");
    for (bool lang : {false, true}) {
        ui.changeLanguage(lang, false);
        ui.bookAction(UI::BookAll);
        for (auto& s : terms) {
            ui.bookAction(UI::BookClear);
            for (auto c : s)
                ui.character(c);
            test(!s.empty() && count(ui.bookRows.begin(), ui.bookRows.end(), id) == 1,
                 "One matching article in language-independent search");
        }
        frame(root / (lang ? L"find-zh.png" : L"find.png"));
    }
    test(directory.all[directory.find(L"hydro-117")].referenceName,
         "Present-day lake name indexed without old map label");
}
