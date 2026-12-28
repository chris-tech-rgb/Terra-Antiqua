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
            click(UI::MapPicker);
            frame();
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
    pass(!ui.cueOverflow && ui.hintShown(VK_F11) && ui.hintShown(VK_F4) && ui.hintShown('T') &&
             ui.hintShown('F'),
         "Windowed shortcuts fit alongside both geography tools");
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
        if (ui.bookOpen) {
            ui.bookAction(UI::BookClose);
            ui.open(UI::Point);
        }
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
        click(UI::Compare);
        frame(root / L"gulf-alternate-date.png");
        pass(diff(a) > 300, "Latmian Gulf snapshot and alternate period change geometry");
        click(UI::Compare);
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
        pass(gfx.maskIndex() == 0 && state.direct, "Sample-only mode suppresses local coast");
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
        pass(abs(gfx.heightAt(11.95025, 44.39975, 1) - 14.55) < .01, "Ravenna numeric control");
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
    for (int i = 6; i < 13; i++)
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
    ui.open(UI::Closed);
    state = State{};
    // All navigation paths use the same inclusive camera interval.
    for (auto location :
         vector<Pose>{{33.63, 34.9}, {-21.65, 80.35}, {-88, 30.2}, {116.75, 43.43}, {-68.92, -16.33}}) {
        for (int k = 0; k < int(ui.themes().size()); k++) {
            state.material = k;
            state.camera = location;
            for (int year : {-1000, -1, 1, 500}) {
                state.changeYear(year);
                ui.zoom(200);
                ensure(state.camera.dist == NearDistance, "Nonuniform near limit");
                ui.key(VK_ADD);
                ensure(state.camera.dist == NearDistance, "Keyboard near limit");
                ui.zoom(-200);
                ensure(state.camera.dist == FarDistance, "Nonuniform far limit");
            }
        }
    }
    for (int i = 0; i < (int)tours.size(); ++i)
        if (ui.enabled(i)) {
            ui.visit(i);
            ensure(state.camera.dist >= NearDistance && state.camera.dist <= FarDistance, "Tour limit");
        }
    for (int i = 0; i < (int)records.size(); ++i) {
        ui.showSite(i);
        ensure(state.camera.dist >= NearDistance && state.camera.dist <= FarDistance, "Site limit");
    }
    pass(true, "Uniform 8500 m to 22000000 m camera bounds across modes, places, tours and years");
    ui.open(UI::Closed);
    state = State{};
    for (int k = 0; k < 4; k++) {
        state.material = k;
        state.camera = {33.63, 34.90, NearDistance, 28, 350};
        frame(root / (L"cyprus-" + to_wstring(k) + L".png"));
        state.camera = {25.426, 36.408, 16500, 42, 15};
        frame(root / (L"caldera-" + to_wstring(k) + L".png"));
    }
    if (ui.enabled(11)) {
        int water = 0;
        auto dry = [&](double x, double y) {
            gfx.heightAt(x, y, -1, &water);
            return !water;
        };
        auto before = depth();
        state.material = 0;
        state.changeYear(47);
        frame();
        before = depth();
        for (int yr : {-300, -197, 46, 47, 48}) {
            state.changeYear(yr);
            state.material = 0;
            frame();
            ensure(!dry(25.397, 36.404), "Younger Nea Kameni visible");
            ensure(dry(25.382, 36.3967) == (yr > 47), "Wrong stage at Palea Kameni");
            if (yr == 48) {
                frame();
                pass(diff(before) > 75, "Kameni remnant changes mesh and transect after the 46-47 CE window");
                synchronized();
            }
        }
    }
    if (ui.enabled(11)) {
        state.changeYear(500);
        frame(root / L"caldera-late.png");
    }
    for (int t = 13; t <= 16; t++)
        if (ui.enabled(t)) {
            state = State{};
            ui.visit(t);
            frame();
            ui.open(UI::Closed);
            Str stem = t == 13 ? L"titicaca" : t == 14 ? L"baltic" : t == 15 ? L"cataract" : L"longmu";
            frame(root / (stem + L"-early.png"));
            auto first = depth();
            int low = 0, high = 0;
            auto x = state.camera.x, y = state.camera.y;
            double h = gfx.heightAt(x, y, -1, &low);
            synchronized();
            if (t == 16) {
                pass(count(gfx.flooded.begin(), gfx.flooded.end(), 1) == 195675,
                     "Longmu high connected component");
                state.changeYear(-142);
            } else
                state.changeYear(500);
            frame(root / (stem + L"-late.png"));
            double z = gfx.heightAt(x, y, -1, &high);
            out << "Regional terrain " << t << " from " << h << " to " << z << " water " << low << " to "
                << high << endl;
            if (t == 13)
                pass(low == 0 && high == 2 && abs(h - 3800.58) < .1 && abs(z - 3805.22) < .1 &&
                         diff(first) > 500,
                     "Lago Menor shelf exposed then submerged");
            if (t == 14)
                pass(low == 1 && high == 0 && diff(first) > 100, "SGU local sea retreats from the bay");
            if (t == 15)
                pass(low == 2 && abs(h - 117) < .3, "Nubia channel elevation from corrected survey");
            if (t == 16)
                pass(count(gfx.flooded.begin(), gfx.flooded.end(), 1) == 172670 && abs(h - 5043) < .1 &&
                         abs(z - 5030) < .1 && diff(first) > 100,
                     "Two Longmu shoreline scenarios");
            synchronized();
            ui.open(UI::Case);
            ui.currentTour = t;
            frame();
            if (t == 16) {
                int j = gfx.ridge;
                ui.action(UI::Variant);
                frame();
                pass(state.year == -142 && gfx.ridge != j, "Longmu alternative at a fixed cursor date");
            }
            ui.action(UI::Section);
            frame(root / (stem + L"-profile.png"));
            ui.open(UI::Closed);
        }
    if (gfx.hasBaltic) {
        state = State{};
        state.camera = {18.78, 59.78, NearDistance, 42, 0};
        for (int age = 2900; age >= 1500; age -= 100) {
            state.changeYear(age >= 1950 ? 1949 - age : 1950 - age);
            frame();
            ensure(gfx.seaAge == age, "SGU interval mismatch");
            int w = 0;
            gfx.heightAt(18.78, 59.78, -1, &w);
            if (age == 2500 || age == 2400) {
                ensure((age == 2500) == (w == 1), "Unexpected SGU local transition");
                frame(root / (L"sgu-" + to_wstring(age) + L".png"));
            }
        }
        pass(true, "15 SGU fields and nearest-scale bay crossing");
    }
    if (!gfx.levels.empty()) {
        state = State{};
        state.camera = {-69.00875, -16.5004167, NearDistance, 27, 20};
        for (int i = 0; i < int(gfx.levels.size()); ++i) {
            auto v = gfx.levels[i];
            state.changeYear(v.label ? v.label : 1);
            gfx.updateWater();
            ensure(gfx.lakeRow == i, "Lake bin mismatch");
        }
        pass(true, "All 30 lake-level bins including the era boundary");
    }
    if (!gfx.survey.empty()) {
        state = State{};
        state.camera = {31.30625, 21.91264, NearDistance, 35, 0};
        frame(root / L"cataract-near.png");
        synchronized();
    }
    if (!gfx.plateau.empty()) {
        state = State{};
        state.camera = {80.36, 34.617, NearDistance, 44, 0};
        int expected[] = {188949, 195675, 185226, 172670, 178465, 180209};
        for (int j = 0; j < 6; j++) {
            int age = ridges[j].age;
            state.changeYear(age >= 1950 ? 1949 - age : 1950 - age);
            frame();
            ensure(gfx.ridge == j && count(gfx.flooded.begin(), gfx.flooded.end(), 1) == expected[j],
                   "Lake connectivity");
            if (j == 1 || j == 3)
                frame(root / (L"longmu-" + Str(ridges[j].id) + L".png"));
        }
        pass(true, "All six shoreline levels use basin-connected water");
        if (!gfx.surround.empty()) {
            for (auto p :
                 vector<Pose>{{80.24, 34.61, NearDistance, 0, 0}, {80.445, 34.50, NearDistance, 0, 0}}) {
                state.camera = p;
                frame();
                int w = 0;
                double sample = gfx.heightAt(p.x, p.y, -1, &w);
                auto db = depth();
                double z = gfx.camera.eye.z -
                           gfx.args.eye.w / bit_cast<float>(db[(gfx.height / 2) * gfx.width + gfx.width / 2]);
                out << "Neighbouring basin " << p.x << " E, " << p.y << " N, CPU " << sample << " m, GPU " << z
                    << " m" << endl;
                pass(w == 2 && sample > 5000 && abs(z - sample) < 1,
                     "High-altitude neighbour retains its own datum");
                state.camera.tilt = 49;
                frame(root / (p.x < 80.3 ? L"sumxi-near.png" : L"south-near.png"));
                synchronized();
            }
            state.camera = {80.30, 34.55, NearDistance, 57, 20};
            frame(root / L"longmu-seam.png");
        }
    }
    for (auto site : vector<Pose>{{32.75, 23.1}, {108.085, 30.353}}) {
        int wet = gfx.wet[globalBox.index(site.x, site.y, 14400, 7200)];
        ensure(wet == 3 || wet == 5, "Reservoir check");
    }
    pass(true, "Nasser and Three Gorges checkpoints retain no reservoir surface");
    state = State{};
    state.camera = {31.15, 29.95, 660000, 23, 0};
    frame(root / L"nile.png");
    state = State{};
    state.camera = {25.428, 36.413, NearDistance, 41, 15};
    frame(root / L"island.png");
    synchronized();
    state = State{};
    state.camera = {30, 35, 1900000, 0, 0};
    frame(root / L"region.png");
    state = State{};
    vector<unsigned> earlier;
    double prevAge = 9999;
    for (int i = 0; i < 1500; i++) {
        state.changeYear(fromIndex(i));
        ensure(state.bp() == prevAge - 1 || i == 0, "BP year gap");
        prevAge = state.bp();
    }
    pass(true, "All 1500 cursor positions map to consecutive model ages");
    for (int label : {-1000, -550, -1, 1, 250, 500}) {
        state.changeYear(label);
        frame(root / (L"world-" + to_wstring(label) + L".png"));
        out << "Year " << label << ", age " << state.bp() << " BP, sea " << state.epoch() * 500
            << " BP, climate position " << state.climateFrame() << ", forest position " << state.forestFrame()
            << endl;
        if (label == -1000) {
            gfx.draw(0);
            earlier = gfx.readback(false);
            gfx.canvas->EndDraw();
        }
        if (label == 500) {
            gfx.draw(0);
            auto late = gfx.readback(false);
            gfx.canvas->EndDraw();
            size_t changed = 0;
            for (size_t i = 0; i < late.size(); i++)
                changed += late[i] != earlier[i];
            out << "Different surface pixels without UI: " << changed << endl;
            pass(changed > 1000, "Ancient period changes the globe itself");
        }
    }
    state = State{};
    state.camera = {27.32, 37.565, 47500, 47, 325};
    ui.gx = 27.32;
    ui.gy = 37.565;
    ui.open(UI::Point);
    frame(root / L"field.png");
    if (!localeText.empty()) {
        ui.changeLanguage(true, false);
        frame(root / L"field-zh.png");
        if (ui.enabled(16)) {
            ui.visit(16);
            frame(root / L"longmu-zh.png");
            ui.action(UI::Section);
            frame(root / L"longmu-profile-zh.png");
        }
        ui.changeLanguage(false, false);
    }
    ui.open(UI::Sources);
    frame();
    if (!sources.empty()) {
        click(UI::Paper);
        frame();
    }
    ui.open(UI::Closed);
    if (!ui.labels.empty()) {
        state.material = 0;
        state.direct = false;
        state.camera = {25., 36., 3900000, 0, 0};
        ui.action(UI::NamesNone);
        const bool riversBefore = gfx.showDrainage, platesBefore = ui.platesOn;
        const bool hasPorts = !directory.ports.empty(), hasWorks = ui.totals[12] != 0;
        const unsigned seabed = directory.marineCount ? UI::allOcean : 0;
        frame();
        auto unlabelled = depth();
        click(UI::NameMenu);
        frame();
        auto chooseNameControl = [&](int id) {
            auto visible = [&] {
                return any_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
                    return b.action == id && b.h >= 12;
                });
            };
            auto scrollPane = [&](int steps) {
                ui.wheel(int((ui.panelX + ui.panelW / 2) * ui.scale),
                         int((ui.panelY + ui.panelH / 2) * ui.scale), steps);
                frame();
            };
            if (!visible()) {
                scrollPane(16);
                for (int i = 0; i < 16 && ui.scroll < ui.maxScroll && !visible(); ++i)
                    scrollPane(-1);
            }
            ensure(visible(), "Menu control unreachable");
            click(id);
            frame();
        };
        chooseNameControl(UI::NaturalAll);
        pass(ui.nameBits == 1023 && ui.oceanBits == seabed && !ui.evidenceNames && !ui.portNames &&
                 !ui.waterworkNames && gfx.showDrainage == riversBefore && ui.platesOn == platesBefore,
             "Natural names select only physical geography");
        chooseNameControl(UI::NaturalNone);
        chooseNameControl(UI::NaturalGroup);
        chooseNameControl(UI::NaturalGroup + 1);
        pass(ui.nameBits == 0x3cc && !ui.oceanBits, "Landforms and inland waters combine independently");
        chooseNameControl(UI::NaturalGroup);
        pass(ui.nameBits == 12, "Clearing landforms preserves rivers and lakes");
        chooseNameControl(UI::NaturalMenu + 1);
        chooseNameControl(UI::GroupName + 2);
        pass(ui.nameBits == 8, "River names can remain visible without lake names");
        chooseNameControl(UI::NaturalMenu + 2);
        chooseNameControl(UI::GroupName + 4);
        pass(ui.nameBits == 24 && none_of(ui.buttons.begin(), ui.buttons.end(),
                                          [](auto& b) { return b.action == UI::GroupName + 2; }),
             "Opening coasts closes the inland list and preserves rivers alongside islands");
        chooseNameControl(UI::NaturalMenu + 2);
        chooseNameControl(UI::NaturalNone);
        chooseNameControl(UI::StudyNames);
        chooseNameControl(UI::OverlayTab);
        if (hasPorts)
            chooseNameControl(UI::HarbourNames);
        if (hasWorks)
            chooseNameControl(UI::WaterworkNames);
        chooseNameControl(UI::LabelTab);
        chooseNameControl(UI::NaturalAll);
        chooseNameControl(UI::NaturalNone);
        pass(!ui.nameBits && !ui.oceanBits && ui.evidenceNames && ui.portNames == hasPorts &&
                 ui.waterworkNames == hasWorks,
             "Natural controls preserve human overlays and evidence annotations");
        chooseNameControl(UI::NamesNone);
        pass(!ui.evidenceNames && ui.portNames == hasPorts && ui.waterworkNames == hasWorks &&
                 gfx.showDrainage == riversBefore && ui.platesOn == platesBefore,
             "Hide all labels leaves thematic overlays untouched");
        chooseNameControl(UI::NamesAll);
        frame(root / L"name-controls.png");
        pass(ui.panel == UI::Names && ui.nameBits == 1023 && ui.labelsDrawn > 0 && ui.oceanBits == seabed &&
                 ui.evidenceNames && ui.portNames == hasPorts && ui.waterworkNames == hasWorks &&
                 gfx.showDrainage == riversBefore && ui.platesOn == platesBefore,
             "All labels enable visible names while preserving overlays");
        ui.open(UI::Closed);
        frame(root / L"all-names.png");
        if (!localeText.empty()) {
            ui.changeLanguage(true, false);
            frame(root / L"all-names-zh.png");
            ui.changeLanguage(false, false);
        }
        ui.open(UI::Names);
        frame();
        chooseNameControl(UI::NaturalMenu + 2);
        chooseNameControl(UI::GroupName);
        pass(ui.nameBits == 1022, "A category toggles independently");
        chooseNameControl(UI::NaturalMenu + 2);
        ui.open(UI::Closed);
        frame(root / L"names.png");
        pass(depth() == unlabelled, "Labels preserve physical terrain");
        ui.key('L');
        pass(!ui.nameBits && !ui.oceanBits && !ui.evidenceNames && ui.portNames == hasPorts &&
                 ui.waterworkNames == hasWorks,
             "L hides natural and evidence names without touching human overlays");
        ui.key('L');
        pass(ui.nameBits == 1022 && ui.oceanBits == seabed && ui.portNames == hasPorts &&
                 ui.waterworkNames == hasWorks && ui.evidenceNames,
             "The shortcut restores the complete selection");
        if (!localeText.empty()) {
            ui.changeLanguage(true, false);
            frame(root / L"names-zh.png");
            ui.changeLanguage(false, false);
        }
        ui.action(UI::NamesNone);
        if (hasPorts)
            ui.action(UI::HarbourNames);
        if (hasWorks)
            ui.action(UI::WaterworkNames);
    }
    if (!gfx.drainage.empty()) {
        state.direct = false;
        state.material = 0;
        state.camera = {31.1, 27.1, 126000, 17, 0};
        frame(root / L"river.png");
        pass(gfx.args.channels.z > gfx.args.channels.x, "Drainage is paged onto near terrain");
        synchronized();
        state.direct = true;
        frame();
        pass(gfx.args.channels.z == 0, "Direct evidence mode suppresses indicative drainage");
        state.direct = false;
    }
    if (!ui.readings.empty()) {
        auto& r = ui.readings.front();
        state.year = r.start;
        ui.gx = r.x;
        ui.gy = r.y;
        state.camera = {r.x, r.y, 325000, 17, 0};
        ui.open(UI::Point);
        frame(root / L"reading.png");
        pass(ui.readingLink == r.link, "A local water study opens at its anchor and date");
        if (!localeText.empty()) {
            ui.changeLanguage(true, false);
            frame(root / L"reading-zh.png");
            pass(ui.readingLink == r.link, "A localized study keeps its published source");
            ui.changeLanguage(false, false);
        }
    }
    out << "Native verification completed." << endl;
}
void verifyZoom(fs::path root) {
    fs::create_directories(root);
    ofstream out(root / L"zoom.tsv");
    out << "Longitude\tLatitude\tDistance\tTilt\tMilliseconds\tMean luma\tLuma deviation\tWhite pixels\n";
    auto scan = [&](Pose target, Str name) {
        state.camera = target;
        double start = timeNow();
        gfx.resize();
        gfx.draw(ui.shift());
        ui.paint();
        check(gfx.canvas->EndDraw());
        auto pixels = gfx.readback(false);
        gfx.capture(root / (name + L".png"));
        check(gfx.chain->Present(1, 0));
        double lum = 0, sum = 0, n = 0, whites = 0;
        for (int j = gfx.height / 5; j < gfx.height * 4 / 5; ++j)
            for (int i = gfx.width / 5; i < gfx.width * 4 / 5; ++i) {
                auto c = pixels[j * gfx.width + i];
                int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
                double l = .2126 * r + .7152 * g + .0722 * b;
                lum += l;
                sum += l * l;
                whites += min({r, g, b}) > 223;
                n++;
            }
        double dev = sqrt(max(0., sum / n - lum * lum / n / n));
        out << target.x << '\t' << target.y << '\t' << target.dist << '\t' << target.tilt << '\t'
            << int((timeNow() - start) * 1000) << '\t' << lum / n << '\t' << dev << '\t' << whites << endl;
        ensure(whites < n * .9, "Pale frame on non-polar test transect");
    };
    scan({31.1, 27.1, 126000, 17, 0}, L"river");
    scan({-135, 57.45, 2700000, 0, 0}, L"pacific");
    scan({-132, 56.5, 730000, 0, 0}, L"icefields");
    scan({-118.8, 51.5, 1100000, 0, 0}, L"mountains");
    for (int m : {8400000, 4500000, 3300000, 3100000, 2300000, 1850000, 1750000, 1200000, 900000, 450000,
                  290000, 270000, 90000, 35000, 8500})
        scan({32.315, 30.8995, double(m), 0, 0}, L"range-" + to_wstring(m));
    scan({32.572, 30.0595, 17000, 37, 327}, L"southern-cut");
    scan({139.83, 35.55, 90000, 21, 0}, L"bay");
    scan({139.85, 35.62, 16000, 23, 0}, L"port");
    scan({4.02, 51.96, 50000, 30, 312}, L"estuary");
    scan({-112.15, 40.525, 16000, 47, 0}, L"basin");
    scan({-79.71, 9.1, 150000, 20, 0}, L"divide");
    scan({151.18, -33.97, 32000, 22, 0}, L"inlet");
    scan({54.99, 25.01, 55000, 18, 350}, L"gulf");
    scan({103.72, 1.24, 58000, 22, 0}, L"strait");
}

// Oblique, near-field controls expose discontinuities hidden in top-down views.
void verifyLakes(fs::path root) {
    fs::create_directories(root);
    ofstream(root / L"marine.u8", ios::binary).write((const char*)gfx.marine.data(), gfx.marine.size());
    ofstream out(root / L"shores.tsv");
    out << "View\tLongitude\tLatitude\tDistance\tTilt\tElevation\tMaterial\n";
    auto inspect = [&](string name, Pose target, bool all = false) {
        state = State{};
        state.camera = target;
        vector<unsigned> depth;
        for (int m = 0; m < (all ? 4 : 1); ++m) {
            state.material = m;
            frame(root / (name + "-" + to_string(m) + ".png"));
            if (all) {
                if (m == 0)
                    depth = gfx.readback(true);
                else
                    ensure(depth == gfx.readback(true), "Lake geometry changed on material switch");
            }
            out << name << '\t' << target.x << '\t' << target.y << '\t' << target.dist << '\t' << target.tilt
                << '\t' << gfx.heightAt(target.x, target.y) << '\t' << m << endl;
        }
    };
    inspect("upland-edge", {45.013, 38.226, 8500, 59, 0}, true);
    inspect("edge-side", {45.013, 38.226, 14100, 59, 90});
    inspect("edge-east", {45.013, 38.226, 14100, 59, 270});
    inspect("edge-north", {45.013, 38.226, 14100, 59, 180});
    inspect("valley-centre", {7.217, 45.702, 8500, 5, 0});
    inspect("upland-wide", {45.573, 37.673, 133000, 20, 0});
    inspect("east-mouth", {6.861, 46.395, 8500, 2, 0}, true);
    inspect("west-outlet", {6.158, 46.212, 13500, 18, 0});
    inspect("rift", {35.587, 32.844, 39000, 0, 0});
    inspect("rift-mouth", {35.59, 32.892, 9400, 47, 0});
    inspect("salt", {35.48, 31.34, 49000, 55, 0});
    inspect("jordan-wide", {35.555, 31.757, 72000, 0, 0});
    inspect("jordan", {35.558, 31.762, 8500, 0, 0}, true);
    inspect("valley", {7.217, 45.721, 8500, 5, 0});
    inspect("alpine", {7.265, 45.728, 42000, 42, 317});
    inspect("confluence", {19.068, 47.470, 8500, 19, 0}, true);
    inspect("delta", {12.32, 44.91, 105000, 8, 0});
    inspect("plateau", {82.6125, 35.5375, 14000, 56, 0});
    inspect("andes", {-69.6, -15.9, 65000, 53, 0});
    inspect("superior", {-92.07, 46.76, 38000, 49, 0});
    inspect("east-africa", {33.18, .4, 64000, 52, 0});
    inspect("volcanic", {175.99, -38.745, 47000, 54, 0});
    inspect("coast", {-123.122, 49.305, 52000, 46, 0});
    inspect("fjord", {6.02, 61.1, 75000, 53, 0});
    inspect("mixed-coast", {6.1625, 60.4625, 28000, 50, 0});
    ofstream audit(root / L"checks.txt");
    audit << "Lake contacts " << gfx.lakeCount << "\nCoastal contacts " << gfx.outletCount << endl;
    for (Pose p : vector<Pose>{{45.013, 38.226},
                               {6.861, 46.395},
                               {35.587, 32.89},
                               {82.6125, 35.5375},
                               {79.9125, 34.3125},
                               {-69.6, -15.9},
                               {33.18, .4},
                               {175.99, -38.745}}) {
        ensure(gfx.marineAt(p.x, p.y) == 0, "Marine datum found at an inland control");
    }
    audit << "PASS  Inland datum controls" << endl;
    for (int y : {-1000, -300, -1, 1, 500}) {
        state.year = y;
        state.camera = {45.013, 38.226, 14100, 59, 90};
        frame();
        double a = gfx.heightAt(45.013, 38.226), b = gfx.heightAt(45.013, 38.224);
        ensure(a > 1150 && b > 1150 && abs(a - b) < 25, "Upland shore step");
        audit << "PASS  Shore heights at " << y << "   " << a << " / " << b << " m" << endl;
    }
    audit << "PASS  Material depth agreement" << endl;
}

void verifyMaps(fs::path root) {
    fs::create_directories(root);
    ofstream report(root / L"checks.txt");
    auto click = [&](int id) {
        auto it = find_if(ui.buttons.begin(), ui.buttons.end(), [&](auto b) { return b.action == id; });
        ensure(it != ui.buttons.end(), "Map button not drawn");
        int x = int((it->x + .5 * it->w) * ui.scale), y = int((it->y + .5 * it->h) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
    };
    state = State{};
    state.camera = {22.89, 39.22, 2050000, 22, 335};
    state.selected = 1;
    state.fractions = .625;
    state.playing = true;
    auto start = state;
    frame();
    auto original = gfx.readback(true);
    click(UI::MapPicker);
    frame(root / L"menu.png");
    ensure(ui.mapOpen && ui.matchedMaps.size() == ui.themes().size(), "Menu coverage");
    if (!localeText.empty()) {
        ui.changeLanguage(true, false);
        frame(root / L"menu-zh.png");
        ui.changeLanguage(false, false);
        frame();
    }
    click(UI::MapSearch);
    for (auto c : Str(L"precip"))
        ui.character(c);
    frame(root / L"search.png");
    ensure(ui.matchedMaps.size() == 1 && ui.matchedMaps[0] == 13, "Search result");
    ui.key(VK_RETURN);
    ensure(!ui.mapOpen && state.material == 13, "Search selection");
    frame();
    ui.key('M');
    ui.key(VK_ESCAPE);
    ensure(!ui.mapOpen && state.material == 13, "Dismiss maps");
    report << "PASS  Map picker, search, Enter, M and Escape" << endl;
    for (int i = 0; i < int(ui.themes().size()); ++i) {
        click(UI::MapPicker);
        frame();
        click(UI::Layer + i);
        frame(root / (L"map-" + to_wstring(i) + L".png"));
        auto p = state.camera, q = start.camera;
        ensure(!ui.mapOpen && state.material == i && state.selected == start.selected &&
                   state.year == start.year && state.playing && state.fractions == start.fractions &&
                   p.x == q.x && p.y == q.y && p.dist == q.dist && p.tilt == q.tilt && p.heading == q.heading &&
                   gfx.readback(true) == original,
               "Map switch changed view, date, playback or geometry");
        report << "PASS  Shared depth and state for map " << i << endl;
    }
    click(UI::Legend);
    frame();
    auto keyDepth = gfx.readback(true);
    for (int i = 0; i < int(ui.themes().size()); ++i) {
        if (!localeText.empty())
            ui.changeLanguage(i % 2 != 0, false);
        ui.action(UI::Layer + i);
        frame();
        if (gfx.hasFloe)
            click(i % 2 ? UI::MonthMarch : UI::MonthSeptember);
        frame();
        ensure(ui.panel == UI::Key && state.material == i && state.playing && state.year == start.year &&
                   start.fractions == state.fractions && (!gfx.hasFloe || state.march == bool(i % 2)) &&
                   gfx.readback(true) == keyDepth,
               "Open legend, month or shared depth mismatch");
        report << "PASS  Live legend and month " << i << endl;
    }
    ui.changeLanguage(false, false);
    if (gfx.hasFloe)
        click(UI::MonthSeptember);
    ui.open(UI::Closed);
    state.playing = false;
    state.material = 4;
    state.camera = {23.44, 38.828, 114000, 32, 296};
    frame(root / L"contours.png");
    if (!localeText.empty()) {
        ui.changeLanguage(true, false);
        state.material = 14;
        state.camera = {15, 46, 4200000, 0, 0};
        frame(root / L"biome-zh.png");
        click(UI::Legend);
        frame(root / L"key-zh.png");
        ui.open(UI::Closed);
        ui.changeLanguage(false, false);
    }
    state.camera = {22, 43, 5600000, 0, 0};
    for (int id : {11, 12, 13, 14, 15, 16}) {
        if ((id == 12 || id == 16) && !gfx.hasWarm)
            continue;
        if (id != 14 && id != 15 && !gfx.climateReady)
            continue;
        state.material = id;
        state.changeYear(-1000);
        frame();
        auto early = gfx.readback(false);
        state.changeYear(500);
        frame();
        auto later = gfx.readback(false);
        int changed = 0;
        for (int j = gfx.height / 4; j < gfx.height * 3 / 4; ++j)
            for (int i = gfx.width / 3; i < gfx.width * 2 / 3; ++i)
                if (early[j * gfx.width + i] != later[j * gfx.width + i])
                    ++changed;
        report << "Changed centre pixels for map " << id << "   " << changed << endl;
        ensure(changed > 200, "Time field did not change");
    }
    report << "PASS  Thematic map verification completed." << endl;
}

// Capture river mouths, shared junctions, clipped reaches and the same
// ground on either side of local atlas paging boundaries.
void verifyRivers(fs::path root) {
    fs::create_directories(root);
    ofstream report(root / L"views.tsv");
    report << "View\tLongitude\tLatitude\tDistance\tYear\tPatch\n";
    auto capture = [&](string name, Pose p, int year = -300, int material = 0) {
        state = State{};
        state.camera = p;
        state.year = year;
        state.material = material;
        frame(root / (name + ".png"));
        report << name << '\t' << p.x << '\t' << p.y << '\t' << p.dist << '\t' << year << '\t' << gfx.active
               << endl;
    };
    capture("po", {12.414, 44.98, 81000, 0, 0});
    capture("po-mouth", {12.53, 44.972, 16500, 0, 0});
    capture("adige", {12.29, 45.159, 18800, 0, 0});
    capture("rhone", {4.62, 43.572, 94000, 0, 0});
    capture("grand", {4.74, 43.48, 45000, 0, 0});
    capture("petit", {4.39, 43.47, 21500, 0, 0});
    capture("rhone-inland", {4.86, 45.036, 19900, 0, 0});
    capture("durance", {6.24, 44.47, 47000, 0, 0});
    capture("avignon", {4.7627, 43.93225, 8500, 0, 0});
    capture("ticino", {9.22412, 45.14057, 8500, 12, 0});
    capture("dora", {8.03628, 45.2134, 8500, 0, 0});
    capture("confluence", {20.45508, 44.84028, 12400, 18, 0});
    capture("ohio", {-89.12383, 36.97956, 19500, 0, 0});
    capture("yamuna", {79.24487, 26.50207, 8500, 0, 0});
    capture("moawhango", {175.92467, -39.70839, 8500, 0, 0});
    capture("nile-upper", {31.23, 30.08, 18500, 0, 0});
    capture("nile-delta", {31.2, 30.97, 296000, 10, 0});
    capture("nile-before", {31.22, 29.9999, 198000, 0, 0});
    capture("nile-after", {31.22, 30.0001, 198000, 0, 0});
    capture("nile-overlap", {30.5499, 31.20, 130000, 0, 0}, -100);
    capture("nile-adjacent", {30.5501, 31.20, 130000, 0, 0}, -100);
    capture("nile-historical", {31.23, 30.12, 82000, 7, 0}, -100, 3);
    capture("jordan", {35.558, 31.762, 8500, 0, 0});
    capture("crossing", {-60.04, -3.16, 98000, 20, 0});
}
