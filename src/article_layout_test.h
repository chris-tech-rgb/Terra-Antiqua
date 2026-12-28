#pragma once
// Check the visible drawer, including the lists and the real inline hit regions.
// The user-entered lookup string is rendered separately in the search editor.
void verifyArticleLayout(const fs::path& root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* msg) {
        log << (ok ? "PASS " : "FAIL ") << msg << endl;
        ensure(ok, msg);
    };
    test(!IsWindowVisible(gfx.hwnd) && !localeText.empty(), "Hidden bilingual renderer");
    auto index = [](const Str& key) {
        int i = directory.find(key);
        ensure(i >= 0, "Missing article layout fixture");
        return i;
    };
    auto safe = [](const Str& s) {
        // Inspect rendered strings, never serialized [[id:label]] markup.
        for (size_t i = 0; i < s.size();) {
            auto start = i;
            while (i < s.size() && ((s[i] >= L'a' && s[i] <= L'z') ||
                                    (s[i] >= L'0' && s[i] <= L'9') || s[i] == L'-'))
                ++i;
            if (i > start + 3 && s.find(L'-', start) < i)
                ensure(directory.find(s.substr(start, i - start)) < 0, "Internal identifier on screen");
            if (i < s.size())
                ++i;
        }
    };
    ui.checkDisplay = safe;
    Str suffix;
    auto draw = [&](Str file = {}) {
        frame(file.empty() ? fs::path{} : root / (file + suffix + L".png"));
        ensure(!ui.cueOverflow, "Article cues clipped");
        for (auto& b : ui.buttons)
            safe(b.hint);
    };
    auto click = [&](int action, Str file = {}) {
        for (int attempt = 0; attempt < 8; ++attempt) {
            for (auto b : ui.buttons) {
                if (b.action != action || b.x < ui.bookX() || b.w < 3 || b.h < 6)
                    continue;
                int x = int((b.x + .5f * b.w) * ui.scale), y = int((b.y + .5f * b.h) * ui.scale);
                ui.mx = x / ui.scale;
                ui.my = y / ui.scale;
                if (ui.under() != action)
                    continue;
                float pos = ui.pageState.scroll;
                ui.down(x, y, false);
                ui.up(x, y);
                draw(file);
                return pos;
            }
            if (ui.pageState.scroll >= ui.bookMax)
                break;
            ui.wheel(int((ui.bookX() + 90) * ui.scale), int((ui.bookY + 82) * ui.scale), -1);
            draw();
        }
        log << "Missing action " << action << " on page " << ui.pageState.id << endl;
        throw runtime_error("Unreachable article control");
    };
    ui.open(UI::Closed);
    state.playing = false;
    const auto initial = state;
    auto stable = [&] {
        auto& a = initial.camera;
        auto& b = state.camera;
        return a.x == b.x && a.y == b.y && a.tilt == b.tilt && a.heading == b.heading && a.dist == b.dist &&
               state.year == initial.year && state.march == initial.march && state.material == initial.material;
    };
    struct Page {
        Str key, area;
        vector<Str> targets;
    };
    const Page pages[] = {
        {L"region-716", L"world-asia", {L"region-733", L"plate-indian", L"plate-eurasian", L"region-689"}},
        {L"region-683", L"world-europe", {L"marine-7", L"marine-19", L"river-116", L"river-277"}},
        {L"hydro-157", L"world-africa", {}}};
    int jumps = 0;
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, zh ? "Chinese session" : "English session");
        for (bool narrow : {false, true}) {
            suffix = Str(narrow ? L"-small" : L"-regular") + (zh ? L"-zh" : L"-en");
            ui.testDpi = narrow ? 1.5f : 1.f;
            ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, narrow ? 1000 : 1366, narrow ? 670 : 768,
                                SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
                   "Article viewport resize");
            for (auto& page : pages) {
                log << "Article " << index(page.key) << " small=" << narrow << endl;
                int subject = index(page.key), guide = index(page.area);
                const auto& e = directory.all[subject];
                ui.bookArticle(subject);
                ui.pageState.scroll = 0;
                draw(page.key);
                struct Fragment {
                    Str text;
                    int size;
                    vector<int> links;
                    bool has(int id) const { return find(links.begin(), links.end(), id) != links.end(); }
                };
                vector<Fragment> lines;
                ui.inspectParagraph = [&](const Str& text, const vector<UI::BookRun>& runs, int size, int, bool) {
                    if (lines.size() >= 3)
                        return;
                    lines.push_back({text, size, {}});
                    for (auto run : runs)
                        lines.back().links.push_back(run.target);
                };
                ui.articleTop = 1;
                ui.renderArticle(subject);
                ui.inspectParagraph = {};
                auto position = coordinate(e.x, e.y);
                test(lines.size() == 3 && lines[0].text == ui.entryTitle(subject) && !lines[1].text.empty() &&
                         (!zh || Gazetteer::hasHan(lines[1].text)) && lines[1].text.find(position) == Str::npos &&
                         lines[2].size == 12 && lines[2].text.find(position) != Str::npos && lines[2].has(guide),
                     "Localized lead precedes linked region and coordinate metadata");
                if (page.targets.empty())
                    test(e.lakeArea > 0 && lines[1].text.find(decimal(e.lakeArea, 0)) != Str::npos &&
                             lines[1].text.find(to_wstring(e.lakeHeight)) != Str::npos,
                         "Sparse lake opening preserves reference area and elevation");
                for (auto& key : page.targets)
                    ensure(lines[1].has(index(key)), "Missing or incorrect opening link");
                draw();
                auto visit = [&](int target) {
                    float scroll = click(UI::BookEntry + target);
                    ensure(ui.pageState.id == target && stable(), "Link selected wrong entry or moved map");
                    click(UI::BookBack);
                    ensure(ui.pageState.id == subject && ui.pageState.scroll == scroll && stable(),
                           "Article and reading position restored");
                    ++jumps;
                };
                for (auto& key : page.targets)
                    visit(index(key));
                visit(guide);
                test(true, "Clicked opening and metadata links and returned without changing the map");
            }
        }
        ui.bookAction(UI::BookClear);
        const Str lookup = L"region-716";
        for (auto c : lookup)
            ui.character(c);
        draw(L"search");
        int subject = index(lookup);
        test(ui.pageState.query == lookup && count(ui.bookRows.begin(), ui.bookRows.end(), subject) == 1,
             "Internal lookup remains available without an identifier in the results");
        click(UI::BookEntry + subject);
        ensure(ui.pageState.id == subject, "Open search result");
        click(UI::BookBack);
        test(ui.pageState.id == -2 && ui.pageState.query == lookup && stable(), "Restore query and camera");
        auto sparse = find_if(directory.all.begin(), directory.all.end(), [](const auto& e) {
            return e.category == 2 && e.en.starts_with(L"Unnamed ") && e.lakeArea > 0;
        });
        ensure(sparse != directory.all.end(), "Missing unnamed lake fixture");
        ui.bookArticle(int(sparse - directory.all.begin()));
        draw(L"unnamed-lake");
        test(!ui.entryTitle(ui.pageState.id).empty(), "Unnamed water body has a readable, ID-free title");
    }
    ui.checkDisplay = nullptr;
    log << jumps << " inline links and returns" << endl;
}
