// Native acceptance tests. Run against a real HWND, shader pipeline and swap chain.
void verify(fs::path root) {
    ofstream out(root / L"verification.txt");
    auto pass = [&](bool test, const char* description) {
        out << (test ? "PASS  " : "FAIL  ") << description << endl;
        ensure(test, description);
    };
    out << gfx.width << " x " << gfx.height << "  " << (gfx.warp ? "WARP" : "hardware") << endl;
    out << records.size() << " records  " << sources.size() << " sources" << endl;
    frame(root / L"globe.png");
    auto click = [&](int id) {
        auto it = find_if(ui.buttons.begin(), ui.buttons.end(), [&](auto b) { return b.action == id; });
        ensure(it != ui.buttons.end(), "Requested control is not visible");
        LPARAM pos = MAKELPARAM(int((it->x + it->w * .5) * ui.scale), int((it->y + it->h * .5) * ui.scale));
        SendMessage(gfx.hwnd, WM_LBUTTONDOWN, 0, pos);
        SendMessage(gfx.hwnd, WM_LBUTTONUP, 0, pos);
    };
    auto enter = [&](Str digits) {
        click(UI::Year);
        for (auto c : digits)
            SendMessage(gfx.hwnd, WM_CHAR, c, 0);
        SendMessage(gfx.hwnd, WM_KEYDOWN, VK_RETURN, 0);
    };
    auto depth = []() { return gfx.readback(true); };
    auto diff = [&](const vector<unsigned>& a) {
        auto b = depth();
        int n = 0;
        for (size_t i = 0; i < b.size(); i++)
            n += a[i] != b[i];
        out << "Changed depth pixels: " << n << endl;
        return n;
    };
    auto synchronized = [&]() {
        auto a = depth();
        auto s = state;
        for (int i = 1; i <= 4; i++) {
            click(UI::Layer + i % 4);
            frame();
            ensure(depth() == a, "Different geometry across map materials");
            auto t = state.camera, p = s.camera;
            ensure(t.x == p.x && t.y == p.y && t.dist == p.dist && t.tilt == p.tilt && t.heading == p.heading &&
                       state.selected == s.selected && state.year == s.year && state.fractions == s.fractions &&
                       state.playing == s.playing && state.gain == s.gain && state.material == i % 4,
                   "Layer switch changed atlas state");
        }
        pass(true, "Four materials have bit-identical depth, same camera, selection and playback");
    };
    pass(!chinese && state.material == 0 && !state.playing && ui.panel == UI::Closed,
         "Initial natural view in English");
    auto fullscreen = [&]() {
        RECT window{}, client{};
        GetWindowRect(gfx.hwnd, &window);
        GetClientRect(gfx.hwnd, &client);
        auto bounds = WindowMode::info(MonitorFromWindow(gfx.hwnd, MONITOR_DEFAULTTONEAREST)).rcMonitor;
        DWORD style = GetWindowLongW(gfx.hwnd, GWL_STYLE);
        out << "Monitor (" << bounds.left << "," << bounds.top << ") to (" << bounds.right << ","
            << bounds.bottom << ")"
            << ", client " << client.right << " x " << client.bottom << ", DPI " << GetDpiForWindow(gfx.hwnd)
            << endl;
        return windowMode.full && EqualRect(&window, &bounds) && (style & WS_POPUP) &&
               !(style & (WS_CAPTION | WS_THICKFRAME)) && client.right == bounds.right - bounds.left &&
               client.bottom == bounds.bottom - bounds.top && gfx.width == client.right &&
               gfx.height == client.bottom;
    };
    pass(fullscreen(), "Borderless client and D3D viewport fill the selected monitor");
    auto initialDepth = depth();
    SendMessageW(gfx.hwnd, WM_KEYDOWN, VK_F11, 0);
    SendMessageW(gfx.hwnd, WM_KEYDOWN, VK_F11, 1L << 30);
    frame(root / L"windowed.png");
    RECT first{}, again{};
    GetWindowRect(gfx.hwnd, &first);
    pass(!windowMode.full && (GetWindowLongW(gfx.hwnd, GWL_STYLE) & WS_CAPTION) == WS_CAPTION &&
             gfx.width == gfx.camera.width && gfx.height == gfx.camera.height,
         "F11 restores window frame and ignores key repeat");
    click(UI::Screen);
    frame();
    pass(fullscreen() && depth() == initialDepth, "Toolbar restores full monitor and identical depth");
    click(UI::Screen);
    frame();
    GetWindowRect(gfx.hwnd, &again);
    pass(EqualRect(&first, &again), "Window placement survives repeated mode switches");
    SendMessageW(gfx.hwnd, WM_KEYDOWN, VK_F11, 0);
    SendMessageW(gfx.hwnd, WM_DPICHANGED, 0, reinterpret_cast<LPARAM>(&first));
    SendMessageW(gfx.hwnd, WM_DISPLAYCHANGE, 0, 0);
    frame();
    pass(fullscreen() && depth() == initialDepth && !IsWindowVisible(gfx.hwnd),
         "Hidden test stays isolated through DPI and display notifications");
    double x, y;
    pass(gfx.pick(gfx.width / 2, gfx.height / 2, x, y) && abs(x - 29.4) < .5 && abs(y - 35.2) < .5,
         "Eastern Mediterranean depth pick");
    float u, v;
    pass(!gfx.camera.project(-150, -35, 0, u, v), "Opposite hemisphere hidden");
    int cx = gfx.width / 2, cy = gfx.height / 2;
    ui.down(cx, cy, false);
    ui.move(cx + gfx.height / 5, cy - 10);
    ui.up(cx + gfx.height / 5, cy - 10);
    ui.down(cx, cy, true);
    ui.move(cx + 50, cy - 50);
    ui.up(cx + 50, cy - 50);
    ui.wheel(cx, cy, 1);
    pass(state.camera.x < 15 && state.camera.dist < Pose{}.dist && state.camera.tilt > 0 &&
             state.camera.heading > 0,
         "Pan, orbit, tilt and zoom");
    click(UI::Home);
    frame();
    for (int i = 0; i < 1500; i++)
        ensure(fromIndex(i) != 0 && yearIndex(fromIndex(i)) == i, "Invalid calendar year");
    enter(L"1b");
    click(UI::Next);
    pass(state.year == 1, "1 BCE to 1 CE");
    click(UI::Prev);
    pass(state.year == -1, "1 CE to 1 BCE");
    enter(L"0");
    pass(ui.invalid && state.year == -1, "Reject year zero");
    enter(L"1001b");
    pass(ui.invalid && state.year == -1, "Reject date before start");
    enter(L"501c");
    pass(ui.invalid && state.year == -1, "Reject date after end");
    enter(L"365c");
    pass(state.year == 365, "Manual date entry");
    int sy = int((ui.H - 55) * ui.scale);
    ui.down(int(ui.trackX * ui.scale), sy, false);
    ui.move(0, sy);
    ui.up(0, sy);
    click(UI::Prev);
    pass(state.year == -1000, "Drag to start and clamp");
    ui.down(int(ui.trackX * ui.scale), sy, false);
    ui.move(gfx.width, sy);
    ui.up(gfx.width, sy);
    click(UI::Next);
    pass(state.year == 500 && !state.playing, "Drag to end and clamp");
    click(UI::Start);
    state.tick(.25);
    click(UI::Start);
    state.tick(10);
    pass(state.year == -988 && !state.playing, "Replay from start then pause");
    click(UI::Start);
    state.tick(.25);
    pass(state.year == -975 && state.playing, "Resume with fractional progress");
    state.tick(60);
    pass(!state.playing && state.year == 500, "Automatic stop at 500 CE");
    ui.sampleDate(-300);
    click(UI::Explore);
    frame();
    pass(ui.panel == UI::Tours, "Open landscape index");
    if (ui.enabled(0)) {
        click(UI::Tour0);
        ui.open(UI::Closed);
        frame(root / L"etna.png");
        double z = gfx.heightAt(14.996, 37.749);
        out << "Etna sample " << z << " m" << endl;
        pass(z > 2800 && z < 3400, "Etna near-summit terrain");
        ui.down(cx, cy, false);
        ui.up(cx, cy);
        frame(root / L"section.png");
        pass(ui.panel == UI::Point && abs(ui.gx - 14.996) < .02 && abs(ui.gy - 37.749) < .02,
             "Click terrain and render DEM profile");
        ui.open(UI::Closed);
        state.play();
        state.tick(.013);
        synchronized();
        state.play();
    } else {
        ui.open(UI::Closed);
        frame();
        synchronized();
    }
    if (ui.enabled(1)) {
        ui.visit(1);
        ui.open(UI::Closed);
        frame(root / L"gulf.png");
        auto a = depth();
        click(UI::Modern);
        frame(root / L"gulf-reference.png");
        pass(diff(a) > 300, "Latmian Gulf model and modern reference change geometry");
        click(UI::Modern);
        frame();
        synchronized();
        ui.action(UI::Layer + 3);
        ui.open(UI::Site);
        frame(root / L"evidence.png");
        ui.action(UI::Section);
        frame();
        pass(ui.panel == UI::Point && abs(ui.gx - 27.322) < .001, "Site-linked terrain profile");
        ui.action(UI::Only);
        frame();
        pass(gfx.maskIndex() == 0 && state.reference(), "Sample-only mode suppresses local coast");
        ui.action(UI::Only);
        ui.action(UI::Layer);
    }
    if (ui.enabled(2)) {
        ui.visit(2);
        ui.open(UI::Closed);
        frame(root / L"ice-early.png");
        auto a = depth();
        double first = gfx.heightAt(-21.65, 80.35);
        click(UI::Start);
        for (int j = 0; j < 30; j++) {
            state.tick(1);
            frame();
            ensure(gfx.iceIdx == 59 - j, "Ice model cadence");
        }
        frame(root / L"ice-late.png");
        double last = gfx.heightAt(-21.65, 80.35);
        out << "Greenland " << first << " to " << last << " m" << endl;
        pass(abs(first - last - 759.1) < .15 && diff(a) > 1000, "31 Greenland surface grids through playback");
        synchronized();
    }
    if (ui.enabled(3)) {
        ui.visit(3);
        frame();
        auto sample = []() { return gfx.heightAt(11.95025, 44.39975); };
        double first = sample();
        auto a = depth();
        ui.action(UI::Younger);
        frame();
        double second = sample();
        out << "Ravenna " << first << ", " << second << " m" << endl;
        pass(abs(first - 4.27) < .01 && abs(second - 10.53) < .01 && diff(a) > 1000,
             "Ravenna two buried horizons");
        ui.action(UI::Modern);
        frame();
        pass(abs(sample() - 14.55) < .01, "Ravenna matched reference");
    }
    if (ui.enabled(4)) {
        ui.visit(4);
        frame();
        auto a = depth();
        double level = gfx.heightAt(-87.863, 30.23);
        ui.action(UI::Variant);
        frame();
        pass(level == 0 && abs(gfx.heightAt(-87.863, 30.23) - 2.65) < .01 && diff(a) > 100,
             "Mobile Bay alternative channel geometry");
        ui.action(UI::Variant);
        frame();
        pass(gfx.scenario == 3, "Mobile Bay combined experiment");
    }
    if (ui.enabled(5)) {
        ui.visit(5);
        frame();
        auto a = depth();
        ui.action(UI::Variant);
        frame();
        pass(gfx.maskIndex() == 2 && diff(a) > 0 && state.year == -332,
             "Tyre interpretations at the same date");
    }
    for (int i = 6; i < (int)tours.size(); i++)
        if (ui.enabled(i)) {
            ui.visit(i);
            frame();
            ensure(gfx.active >= 0, "Missing regional grid");
        }
    for (auto& id :
         {L"dali-r10", L"dead-zeelim-1640", L"taupo", L"coral-bob-52", L"chad-ng29", L"titicaca", L"bafa"}) {
        if (!byId.contains(id))
            continue;
        ui.showSite(byId.at(id));
        ui.action(UI::GoDate);
        ui.action(UI::Layer + 3);
        frame();
        pass(records[state.selected].covers(state.year), "Geographic record and chronology");
    }
    if (!localeText.empty() && state.selected >= 0) {
        auto p = state.camera;
        auto year = state.year;
        auto id = records[state.selected].id;
        preferences = root / (L"verification-locale-" + to_wstring(GetCurrentProcessId()) + L".txt");
        ui.changeLanguage(true);
        frame(root / L"localized.png");
        string saved;
        ifstream(preferences) >> saved;
        pass(saved == "zh", "Language selection persists");
        pass(chinese && records[state.selected].id == id && state.year == year && state.camera.x == p.x &&
                 state.camera.y == p.y && tr(L"Settings") != L"Settings",
             "External language pack retains date, camera and selection");
        ui.changeLanguage(false);
        frame();
        fs::remove(preferences);
    }
    ui.open(UI::Sources);
    frame();
    if (!sources.empty()) {
        click(UI::Paper);
        frame();
    }
    out << "Native verification completed." << endl;
}
