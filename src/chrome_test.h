// Exercise the rendered controls in a hidden desktop instance. Route clicks
// through the normal hit tester, without taking mouse capture or OS focus.
void verifyChrome(fs::path root) {
    fs::create_directories(root);
    if (!fs::is_empty(root)) {
        auto parent = root;
        for (int n = 2; !fs::create_directory(root = parent / (L"run-" + to_wstring(n))); ++n) {
        }
    }
    ofstream log(root / L"checks.txt");
    int checks = 0, frames = 0, clicks = 0, samples = 0, captures = 0, extra = 0;
    auto test = [&](bool ok, const char* message) {
        log << (ok ? "PASS " : "FAIL ") << message << endl;
        ensure(ok, message);
        ++checks;
    };
    test(!IsWindowVisible(gfx.hwnd) && windowMode.full && !chinese && gfx.hasFloe && !localeText.empty(),
         "Hidden full-edition start, English default and local language available");
    auto initial = state;
    const float dpi = ui.testDpi;
    Str prefix;
    auto draw = [&](Str name = {}) {
        fs::path capture;
        if (!name.empty()) {
            capture = root / (prefix + name + (chinese ? L"-zh.png" : L"-en.png"));
            ++captures;
        }
        frame(capture);
        ++frames;
        if (ui.cueOverflow)
            log << "Cue overflow on frame " << frames << " panel " << ui.panel << " edit " << ui.edit << endl;
        ensure(!ui.cueOverflow && !IsWindowVisible(gfx.hwnd), "Shortcut layout or window visibility");
    };
    auto target = [&](int id) -> UI::Button {
        for (auto b : ui.buttons)
            if (b.action == id && b.h > 0)
                return b;
        log << "Missing action " << id << " on frame " << frames << endl;
        throw runtime_error("Missing chrome control");
    };
    auto checkHit = [&](int id, int x, int y) {
        ui.mx = x / ui.scale;
        ui.my = y / ui.scale;
        int actual = ui.under();
        ui.hint.clear();
        if (actual != id)
            log << "At pixel " << x << " " << y << " expected " << id << " got " << actual << " on frame "
                << frames << endl;
        ensure(actual == id, "A control is covered or incorrectly routed");
        ++samples;
    };
    auto inspect = [&](int id) {
        auto b = target(id);
        ensure(b.x >= 0 && b.y >= 0 && b.x + b.w <= ui.W + .1f && b.y + b.h <= ui.H + .1f && b.w >= 20 &&
                   b.h >= 20,
               "Clipped or undersized control");
        for (float x : {b.x + 2, b.x + b.w - 2})
            for (float y : {b.y + 2, b.y + b.h - 2})
                checkHit(id, int(round(x * ui.scale)), int(round(y * ui.scale)));
        checkHit(id, int((b.x + b.w / 2) * ui.scale), int((b.y + b.h / 2) * ui.scale));
        return b;
    };
    auto click = [&](int id, Str name = {}) {
        auto b = target(id);
        int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
        checkHit(id, x, y);
        ensure(id != UI::ExitApp && id != UI::Language, "Never close or persist a preference");
        ui.down(x, y, false);
        ui.up(x, y);
        ++clicks;
        draw(name);
    };
    auto typeText = [&](Str s) {
        for (auto c : s) {
            ui.key(c >= L'a' && c <= L'z' ? c - L'a' + 'A' : int(c));
            ui.character(c);
        }
    };
    auto focus = [&](int kind) {
        test(ui.edit == kind && ui.hintShown(VK_RETURN) && ui.hintShown(VK_ESCAPE) && !ui.hintShown('T') &&
                 !ui.hintShown('F') && !ui.hintShown('M'),
             "Editing commands replace globe commands");
    };
    auto layout = [&]() {
        vector<UI::Button> controls;
        auto include = [&](int id) {
            auto b = inspect(id);
            for (auto& a : controls)
                ensure(a.x + a.w <= b.x + .1f || b.x + b.w <= a.x + .1f || a.y + a.h <= b.y + .1f ||
                           b.y + b.h <= a.y + .1f,
                       "Overlapping chrome targets");
            controls.push_back(b);
        };
        for (int id : vector<int>{UI::TraceTool, UI::CutTool, UI::MapPicker, UI::BookToggle, UI::Explore,
                                  UI::Library, UI::Legend, UI::Settings, UI::Screen, UI::NameMenu, UI::Home,
                                  UI::In, UI::Out, UI::TiltUp, UI::TiltDown, UI::North, UI::ExportMap})
            include(id);
        if (windowMode.full)
            include(UI::ExitApp);
        auto gear = target(UI::Settings);
        int count = 0;
        for (auto& b : ui.buttons)
            if (b.action != UI::None && b.x >= gear.x + gear.w && b.y < gear.y + gear.h && b.y + b.h > gear.y &&
                b.action != UI::Screen && !(windowMode.full && b.action == UI::ExitApp))
                ++count;
        extra += count;
        for (int id : {UI::Start, UI::Rate, UI::Prev, UI::Era, UI::Year, UI::Next, UI::MonthMarch,
                       UI::MonthSeptember, UI::Slider, UI::Compare}) {
            include(id);
            auto& b = controls.back();
            ensure(b.y + b.h <= ui.H - ui.keyStripHeight() + .1f, "Timeline collides with shortcut strip");
        }
        log << "Logical " << ui.W << "x" << ui.H << " scale " << ui.scale << " rail width "
            << target(UI::NameMenu).w << " upper tools height " << target(UI::CutTool).h
            << " extra window controls " << count << endl;
        for (int k :
             vector<int>{'T',         'F',          'M',     'R',         'L',     'H',      'C',   '1',
                         '2',         '3',          VK_HOME, VK_SPACE,    VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN,
                         VK_OEM_PLUS, VK_OEM_MINUS, VK_ADD,  VK_SUBTRACT, VK_F11,  VK_F4})
            ensure(ui.hintShown(k), "Missing keyboard cue on the idle globe");
        ensure(!ui.hintShown('4'), "Unexpected shortcut on the idle globe");
        test(ui.hintShown('E', true) && ui.hintShown('F', true), "Visible command targets and key hints");
    };
    struct View {
        int width, height, percent;
    };
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        test(chinese == zh, "Language switched in memory");
        for (auto view : {View{1920, 1080, 100}, View{1366, 768, 100}, View{1000, 670, 100},
                          View{1920, 1080, 150}, View{2560, 1440, 200}}) {
            state = initial;
            ui.pageState = {};
            ui.previousPages.clear();
            ui.nextPages.clear();
            ui.rebuildBook();
            ui.open(UI::Closed);
            ui.testDpi = view.percent / 100.f;
            bool detail = view.width == 1366;
            prefix = to_wstring(view.width) + L"x" + to_wstring(view.height) + L"-" + to_wstring(view.percent) +
                     L"-";
            log << (zh ? "Chinese " : "English ") << view.width << "x" << view.height << " at " << view.percent
                << endl;
            ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, view.width, view.height,
                                SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
                   "Resize the hidden client");
            draw(L"first");
            test(windowMode.full && gfx.width == view.width && gfx.height == view.height && !ui.edit &&
                     !ui.bookOpen && !ui.mapOpen && !ui.hidden,
                 "Requested hidden client and idle globe");
            layout();

            click(UI::MapPicker, L"maps");
            test(ui.mapOpen && ui.matchedMaps.size() == State::MapCount && ui.hintShown('M'),
                 "All maps immediately accessible");
            for (int i = 0; i < State::MapCount; ++i)
                inspect(UI::Layer + i);
            click(UI::MapSearch);
            typeText(L"precip");
            draw(detail ? L"filter" : L"");
            focus(3);
            test(ui.matchedMaps == vector<int>{13}, "Search filters without changing maps");
            click(UI::MapClear);
            click(UI::Layer + 4);
            test(!ui.mapOpen && state.material == 4, "Map cell applies the selected mode");
            click(UI::DialEdit);
            typeText(L"50");
            draw(detail ? L"interval" : L"");
            focus(4);
            ui.key(VK_RETURN);
            draw();
            test(state.contourMetres == 50, "Interval edit accepted");
            click(UI::MapAuto);
            for (int i = detail ? 17 : 0; i >= 0; --i) {
                click(UI::MapPicker);
                click(UI::Layer + i);
                ensure(state.material == i && !ui.mapOpen && !ui.edit && state.year == initial.year,
                       "Map picker dispatched a different action");
            }

            click(UI::BookToggle, L"directory");
            click(UI::BookSearch);
            typeText(L"nile");
            draw(detail ? L"search" : L"");
            focus(UI::BookEdit);
            test(ui.bookOpen && ui.pageState.query == L"nile" && !ui.bookRows.empty(), "Directory input");
            int first = ui.bookRows.front();
            click(UI::BookEntry + first);
            test(ui.pageState.id == first && !ui.edit, "Result opens its article");
            click(UI::BookBack);
            test(ui.pageState.query == L"nile", "Back restores results");
            click(UI::BookForward);
            click(UI::NameMenu, L"both-panels");
            test(ui.panel == UI::Names && ui.bookOpen && ui.pageState.id == first,
                 "Labels and article coexist");
            auto rail = inspect(UI::NameMenu);
            test(rail.x > ui.panelX + ui.panelW && rail.x + rail.w <= ui.bookX() &&
                     ui.panelX + ui.panelW < ui.W / 2 && rail.x > ui.W / 2,
                 "Centrally visible globe with a reachable right rail");
            inspect(UI::ExportMap);
            click(UI::Close);
            click(UI::BookClose);
            click(UI::Explore);
            test(ui.panel == UI::Tours && !ui.bookOpen, "Explore opens");
            click(UI::Library);
            click(UI::Find);
            typeText(L"tfm");
            draw(detail ? L"sources" : L"");
            focus(2);
            test(ui.panel == UI::Sources && ui.query == L"tfm", "Source editor owns shortcut letters");
            click(UI::Clear);
            click(UI::Legend, detail ? L"key" : L"");
            test(ui.panel == UI::Key, "Key opens");
            click(UI::Settings, detail ? L"settings" : L"");
            test(ui.panel == UI::Options && inspect(UI::Language).h >= 24,
                 "Session language control reachable");
            click(UI::Close);

            click(UI::TraceTool, detail ? L"flow" : L"");
            test(ui.panel == UI::Trace && ui.hintShown(VK_ESCAPE), "Water tool");
            click(UI::CutTool, detail ? L"section" : L"");
            test(ui.panel == UI::Transect && ui.cutArmed && ui.hintShown(VK_ESCAPE), "Section tool");
            ui.key(VK_ESCAPE);
            draw();
            click(UI::In);
            test(state.camera.dist < initial.camera.dist, "Zoom in");
            click(UI::Out);
            test(abs(state.camera.dist - initial.camera.dist) < 1.e-5, "Zoom out");
            click(UI::TiltUp);
            test(state.camera.tilt > 0, "Tilt up");
            click(UI::TiltDown);
            test(state.camera.tilt == 0, "Tilt down");
            click(UI::TiltUp);
            click(UI::North);
            test(state.camera.tilt == 0 && state.camera.heading == 0, "North up");
            click(UI::Home);
            click(UI::ExportMap);
            test(ui.exportRequested && state.camera.dist == initial.camera.dist,
                 "PNG requested without a dialog");
            ui.exportRequested = false;

            click(UI::Start);
            test(state.playing, "Play");
            click(UI::Rate);
            click(UI::Start);
            test(!state.playing && state.rate() != initial.rate(), "Rate change and pause");
            click(UI::MonthMarch);
            test(state.march && state.year == initial.year, "March only changes the typical month");
            click(UI::MonthSeptember);
            click(UI::Year);
            typeText(L"1000b");
            draw(L"year");
            focus(1);
            test(!state.march && ui.typed == L"1000" && !ui.ce && ui.hintShown('B') && ui.hintShown('C'),
                 "Four-digit year and era cues");
            ui.key(VK_RETURN);
            draw();
            test(state.year == -1000, "BCE endpoint");
            click(UI::Year);
            typeText(L"1");
            ui.key(VK_RETURN);
            draw();
            click(UI::Next);
            test(state.year == 1, "Step across the era boundary");
            click(UI::Prev);
            test(state.year == -1, "Step back without a year zero");
            click(UI::Era);
            test(state.year == 1, "Clickable era control");
            click(UI::Compare);
            test(state.bookmark == 1 && state.year == initial.bookmark, "Date comparison");
            auto slider = inspect(UI::Slider);
            int y = int((slider.y + slider.h / 2) * ui.scale);
            ui.down(int((slider.x + slider.w / 2) * ui.scale), y, false);
            ensure(ui.drag == 3, "Slider captures drag");
            ui.move(int((ui.trackX - 2) * ui.scale), y);
            test(state.year == -1000, "Drag to first year");
            int end = int((ui.trackX + ui.trackW + 2) * ui.scale);
            ui.move(end, y);
            ui.up(end, y);
            draw(detail ? L"end" : L"");
            test(state.year == 500 && !ui.drag && !state.playing, "Drag to last year");
            ui.key('H');
            draw(detail ? L"hidden" : L"");
            test(ui.hidden && ui.buttons.empty(), "Controls hidden");
            ui.key(VK_ESCAPE);
            draw();
            test(!ui.hidden && ui.panel == UI::Closed && !ui.bookOpen && !ui.mapOpen && !ui.edit,
                 "Return to globe");
        }
        // Exercise the actual style change on this process's hidden window.
        // Windows determines the restored client area from the monitor work area.
        ui.testDpi = dpi;
        prefix = L"native-";
        state = initial;
        draw();
        click(UI::Screen, L"windowed");
        test(!windowMode.full && (GetWindowLongW(gfx.hwnd, GWL_STYLE) & WS_CAPTION) == WS_CAPTION &&
                 (GetWindowLongW(gfx.hwnd, GWL_STYLE) & WS_MINIMIZEBOX) != 0 &&
                 none_of(ui.buttons.begin(), ui.buttons.end(), [](auto& b) { return b.action == UI::ExitApp; }),
             "Windowed frame uses native minimize and close controls");
        layout();
        click(UI::Screen, L"fullscreen");
        test(windowMode.full && !IsWindowVisible(gfx.hwnd), "Hidden full screen restored");
        layout();
    }
    ui.changeLanguage(false, false);
    log << "Checks " << checks << " frames " << frames << " captures " << captures << " clicks " << clicks
        << " hit samples " << samples << " extra window controls " << extra << endl;
    test(!extra, "Only screen and close follow settings in full screen, only screen when windowed");
    log << "Chrome verification complete" << endl;
}
