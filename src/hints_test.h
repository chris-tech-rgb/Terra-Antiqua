// Exercise the desktop handlers on the verification swap chain. Language
// changes below are session-only. No clipboard or system input is used.
void verifyHints(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* message) {
        log << (ok ? "PASS " : "FAIL ") << message << endl;
        ensure(ok, message);
    };
    auto mouse = [&](int x, int y) {
        ui.down(x, y, false);
        ui.up(x, y);
    };
    auto click = [&](int action) {
        for (auto b : ui.buttons)
            if (b.action == action) {
                mouse(int((b.x + b.w * .5f) * ui.scale), int((b.y + b.h * .5f) * ui.scale));
                return;
            }
        log << "Control " << action << endl;
        test(false, "Expected a visible control");
    };
    auto typeText = [&](const Str& word) {
        for (wchar_t c : word) {
            // Printable keys arrive as a keydown followed by a character.
            ui.key(c >= L'a' && c <= L'z' ? int(c - L'a' + 'A') : int(c));
            ui.character(c);
        }
    };
    auto digit = [&](int key) {
        SendMessageW(gfx.hwnd, WM_KEYDOWN, key, 0);
        SendMessageW(gfx.hwnd, WM_CHAR, key, 0);
        SendMessageW(gfx.hwnd, WM_KEYUP, key, 0);
    };
    auto globe = [&]() {
        for (int k :
             vector<int>{'T',    'F',         'M',         'L',          'R',      'C',   'H',     '1',
                         '2',    '3',         VK_SPACE,    VK_LEFT,      VK_RIGHT, VK_UP, VK_DOWN, VK_HOME,
                         VK_ADD, VK_SUBTRACT, VK_OEM_PLUS, VK_OEM_MINUS, VK_F11,   VK_F4})
            ensure(ui.hintShown(k), "Missing globe shortcut");
        test(!ui.cueOverflow && ui.hintShown('E', true), "Globe modifiers and key badges fit");
        test(ui.panel == UI::Closed && !ui.mapOpen && !ui.bookOpen && !ui.edit && !ui.hidden,
             "Ordinary globe input context");
        test(ui.hintShown('T') && ui.hintShown('F') && ui.hintShown('M') && ui.hintShown('F', true) &&
                 ui.hintShown('R'),
             "Globe hints distinguish F from Ctrl+F");
    };
    auto typing = [&]() {
        test(ui.edit && !ui.hintShown('T') && !ui.hintShown('F') && !ui.hintShown('M'),
             "Text input suppresses globe shortcuts");
    };
    auto labels = [&]() { return make_tuple(ui.nameBits, ui.oceanBits, ui.portNames, ui.evidenceNames()); };
    const auto pose = state.camera;
    const int initialYear = state.year, initialLayer = state.material;
    const bool initialRivers = gfx.showDrainage;
    const auto initialLabels = labels();
    auto unchanged = [&]() {
        const auto& c = state.camera;
        test(abs(c.x - pose.x) < 1e-10 && abs(c.y - pose.y) < 1e-10 && c.tilt == pose.tilt &&
                 abs(c.heading - pose.heading) < 1e-10 && c.dist == pose.dist &&
                 state.material == initialLayer && state.year == initialYear &&
                 gfx.showDrainage == initialRivers && labels() == initialLabels && !state.playing,
             "Input context preserves camera, map, visibility and date");
    };
    const UINT dpi = GetDpiForWindow(gfx.hwnd);
    for (UINT level : {96u, 120u, 144u, 192u, dpi}) {
        applicationMark.apply(gfx.hwnd, level);
        for (int type : {ICON_SMALL, ICON_BIG}) {
            auto metric = type == ICON_BIG ? SM_CXICON : SM_CXSMICON;
            auto icon = HICON(SendMessageW(gfx.hwnd, WM_GETICON, type, level));
            ICONINFO info{};
            BITMAP bitmap{};
            ensure(icon && icon == applicationMark.image(metric, level) && GetIconInfo(icon, &info),
                   "Missing application icon");
            GetObjectW(info.hbmColor, sizeof(bitmap), &bitmap);
            DeleteObject(info.hbmMask);
            DeleteObject(info.hbmColor);
            log << "Window icon " << level << " dpi " << bitmap.bmWidth << " px" << endl;
            test(bitmap.bmWidth == GetSystemMetricsForDpi(metric, level) && bitmap.bmHeight == bitmap.bmWidth,
                 "Window icon matches monitor metrics");
        }
    }
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, "Requested language available");
        log << (zh ? "Chinese" : "English") << endl;
        auto snap = [&](Str name) {
            frame(root / (name + (zh ? L"-zh.png" : L"-en.png")));
            ensure(!ui.cueOverflow, "Visible cue exceeded its available width");
            ensure(!ui.hintShown('4'), "Unexpected number cue");
        };
        snap(L"01-globe");
        ui.key('E', true);
        test(ui.exportRequested, "Ctrl+E requests export");
        ui.exportRequested = false;
        ui.key('C', true);
        ui.key('R', true);
        ui.key('H', true);
        unchanged();
        ui.key(VK_OEM_PLUS);
        double closer = state.camera.dist;
        ui.key(VK_OEM_MINUS);
        ui.key(VK_ADD);
        test(closer < pose.dist && abs(state.camera.dist - closer) < 1e-6, "Both zoom-in bindings");
        ui.key(VK_SUBTRACT);
        test(abs(state.camera.dist - pose.dist) < 1e-6, "Both zoom-out bindings");
        ui.key(VK_HOME);
        ui.key(VK_LEFT);
        ui.key(VK_RIGHT);
        for (int i : {1, 2, 0}) {
            digit('1' + i);
            ensure(state.material == i, "Number shortcut selects correct material");
            digit('4');
            ensure(state.material == i, "Fourth digit changed the map");
        }
        test(!ui.hintShown('4'), "Only the first three maps have direct number keys");
        ui.key(VK_UP);
        test(state.camera.tilt > 0, "Tilt up");
        ui.key(VK_DOWN);
        ui.key(VK_HOME);
        frame();
        unchanged();
        globe();
        ui.key('T');
        frame();
        test(ui.panel == UI::Transect, "T enters section selection");
        if (!ui.cut.empty()) {
            click(UI::CutReset);
            frame();
        }
        snap(L"02-choose-a");
        auto pick = [&](int offset) {
            int x = gfx.width / 2 + offset, y = gfx.height / 2;
            double lon, lat;
            test(gfx.pick(x, y, lon, lat), "Section click falls on the globe");
            mouse(x, y);
        };
        pick(0);
        snap(L"03-choose-b");
        test(ui.cut.size() == 1 && ui.cutArmed, "First click keeps B armed");
        double ax = ui.cut.front().x, ay = ui.cut.front().y;
        pick(gfx.height / 10);
        snap(L"04-profile");
        test(ui.cut.size() > 1 && !ui.cutArmed && ui.cutLength > 0 && ui.cut.front().x == ax &&
                 ui.cut.front().y == ay,
             "Second click samples the section from the original A");
        ui.key(VK_ESCAPE);
        frame();
        globe();
        ui.key('F');
        snap(L"05-flow");
        test(ui.panel == UI::Trace && !ui.bookOpen, "F opens waterway tracing");
        ui.key(VK_ESCAPE);
        frame();
        globe();
        unchanged();

        ui.key('F', true);
        snap(L"06-directory");
        test(ui.bookOpen && ui.edit == UI::BookEdit && ui.panel == UI::Closed, "Ctrl+F enters search");
        typing();
        test(ui.hintShown(VK_ESCAPE) && ui.hintShown('V', true), "Search edit commands");
        SendMessageW(gfx.hwnd, WM_IME_STARTCOMPOSITION, 0, 0);
        SendMessageW(gfx.hwnd, WM_KEYDOWN, VK_ESCAPE, 0);
        SendMessageW(gfx.hwnd, WM_IME_ENDCOMPOSITION, 0, 0);
        test(ui.edit == UI::BookEdit, "Composition escape leaves focus in editor");
        typeText(L"tfmrlch");
        digit('4');
        test(ui.pageState.query == L"tfmrlch4" && !ui.mapOpen && ui.panel == UI::Closed,
             "Shortcut letters reach the directory editor");
        unchanged();
        ui.key('A', true);
        typeText(L"nile");
        snap(L"07-query");
        typing();
        test(ui.pageState.query == L"nile" && !ui.bookRows.empty(), "Ctrl+A replaces the previous search");
        test(ui.hintShown('A', true) && ui.hintShown(VK_BACK) && ui.hintShown(VK_DELETE) &&
                 ui.hintShown(VK_RETURN),
             "Query edit cues");
        if (ui.bookMax > 0) {
            ui.key(VK_NEXT);
            frame();
            test(ui.pageState.scroll > 0 && ui.hintShown(VK_PRIOR) && ui.hintShown(VK_HOME, true),
                 "Page down and top controls");
            ui.key(VK_HOME, true);
            ui.key(VK_END, true);
            frame();
            test(ui.pageState.scroll > 0 && !ui.hintShown(VK_NEXT), "Jump to end");
            ui.key(VK_PRIOR);
            ui.key(VK_HOME, true);
        }
        int first = ui.bookRows.front();
        ui.key(VK_RETURN);
        snap(L"08-article");
        test(ui.pageState.id == first && !ui.edit, "Enter opens the first match");
        ui.key(VK_BACK);
        frame();
        test(ui.pageState.query == L"nile" && !ui.bookRows.empty() && ui.bookRows.front() == first,
             "Backspace restores the search and its results");
        click(UI::BookForward);
        frame();
        test(ui.pageState.id == first, "Forward reopens the article");
        click(UI::BookSearch);
        frame();
        typing();
        ui.key(VK_ESCAPE);
        frame();
        test(ui.bookOpen && !ui.edit, "Escape first leaves the directory editor");
        ui.key(VK_ESCAPE);
        frame();
        globe();
        unchanged();

        ui.key('M');
        snap(L"09-maps");
        test(ui.mapOpen && ui.hintShown('M') && ui.hintShown(VK_ESCAPE) && ui.hintShown(VK_RETURN) &&
                 !ui.hintShown('F', true),
             "M opens the map menu");
        for (int key = '1'; key <= '4'; ++key) {
            digit(key);
            ensure(ui.mapOpen && ui.mapQuery.empty() && state.material == initialLayer && !ui.hintShown(key),
                   "Menu intercepted a map digit");
        }
        click(UI::Layer + 3);
        snap(L"09-evidence");
        test(!ui.mapOpen && state.material == 3, "Evidence is available by mouse in Maps");
        digit('1');
        unchanged();
        ui.key('M');
        frame();
        if (ui.mapPages > 1) {
            test(ui.hintShown(VK_NEXT) && !ui.hintShown(VK_PRIOR), "Available next map page");
            ui.key(VK_NEXT);
            frame();
            test(ui.hintShown(VK_PRIOR), "Available previous map page");
            ui.key(VK_PRIOR);
            frame();
        }
        click(UI::MapSearch);
        typeText(L"tfm");
        frame();
        typing();
        digit('4');
        test(ui.mapQuery == L"tfm4" && ui.mapOpen && ui.panel == UI::Closed, "Map search owns letter keys");
        click(UI::MapClear);
        typeText(L"precipitation");
        snap(L"10-map-search");
        typing();
        test(!ui.matchedMaps.empty(), "Map query finds the precipitation layer");
        int layer = ui.matchedMaps.front();
        ui.key(VK_RETURN);
        frame();
        test(!ui.mapOpen && state.material == layer, "Enter chooses the visible map result");
        digit('1');
        frame();
        globe();
        unchanged();

        click(UI::Year);
        typeText(L"1b");
        snap(L"11-year-bce");
        test(ui.hintShown('B') && ui.hintShown('C') && ui.hintShown(VK_BACK) && ui.hintShown(VK_RETURN) &&
                 ui.hintShown(VK_ESCAPE),
             "Year commands and era selectors");
        typing();
        test(!ui.ce && ui.typed == L"1" && state.year == initialYear, "B selects BCE without committing");
        ui.key(VK_RETURN);
        test(state.year == -1, "Commit 1 BCE");
        ui.key(VK_RIGHT);
        test(state.year == 1, "Right crosses directly to 1 CE");
        ui.key(VK_LEFT);
        test(state.year == -1, "Left skips year zero");
        frame();
        click(UI::Year);
        digit('4');
        typeText(L"0c");
        snap(L"12-year-ce");
        typing();
        test(ui.ce && ui.typed == L"40" && state.year == -1, "C selects CE instead of comparing");
        ui.key(VK_RETURN);
        test(state.year == 40, "Commit 40 CE");
        frame();
        click(UI::Year);
        typeText(to_wstring(abs(initialYear)) + (initialYear < 0 ? L"b" : L"c"));
        ui.key(VK_RETURN);
        frame();
        globe();
        unchanged();
    }
    ui.changeLanguage(false, false);
    ui.key('M');
    frame();
    click(UI::MapSearch);
    typeText(L"contours");
    ui.key(VK_RETURN);
    frame();
    test(state.material == 4, "Immediate map submission uses the new query");
    click(UI::DialEdit);
    typeText(L"1");
    digit('4');
    typeText(L"5");
    frame(root / L"14-contour-edit.png");
    typing();
    test(ui.hintShown(VK_BACK) && ui.hintShown(VK_RETURN) && ui.hintShown(VK_ESCAPE), "Map value edit cues");
    ui.key(VK_BACK);
    ui.key(VK_RETURN);
    test(state.contourMetres == 14, "Apply edited contour spacing");
    ui.key('1');
    frame();
    click(UI::CutTool);
    frame();
    test(ui.panel == UI::Transect && ui.hintShown(VK_ESCAPE), "Terrain tool button and Escape");
    click(UI::TraceTool);
    frame();
    test(ui.panel == UI::Trace && ui.hintShown(VK_ESCAPE), "Flow tool button and Escape");
    ui.key(VK_ESCAPE);
    frame();
    ui.key('R');
    test(gfx.showDrainage != initialRivers && labels() == initialLabels, "R toggles only river visibility");
    ui.key('R');
    ui.key('L');
    test(labels() != initialLabels && gfx.showDrainage == initialRivers, "L toggles labels independently");
    ui.key('L');
    ui.key('C');
    test(state.year != initialYear && state.bookmark == initialYear, "C exchanges the comparison date");
    ui.key('C');
    ui.key(VK_SPACE);
    test(state.playing, "Space starts playback");
    ui.key(VK_SPACE);
    unchanged();
    ui.key('H');
    frame(root / L"13-hidden.png");
    test(!ui.cueOverflow && ui.hidden && ui.buttons.empty() && !ui.hintShown('4'), "H hides the overlay");
    digit('4');
    unchanged();
    ui.key('H');
    frame();
    globe();
    unchanged();
    log << "Shortcut checks complete" << endl;
}
