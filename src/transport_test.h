// Replay pointer input against the real hit table, without touching user settings.
void verifyTransport(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* msg) {
        log << (ok ? "PASS " : "FAIL ") << msg << endl;
        ensure(ok, msg);
    };

    test(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Isolated renderer");
    transportPreference = root / L"transport-test.txt";
    readTransport(root / L"no-settings");
    test(!roadDisplay && !roadReference && !seaTravel, "Opt-in default");
    test(directory.roadParts.size() == 27 && directory.appia >= 0 && directory.desertRoad >= 0 &&
             directory.voyage >= 0,
         "Inventory");
    auto shot = [&](Str s = L"") {
        frame(s.empty() ? fs::path{} : root / (s + (chinese ? L"-zh.png" : L"-en.png")));
        ensure(!ui.cueOverflow, "Shortcuts clipped");
    };
    auto hit = [&](int id, int side) {
        for (auto b : ui.buttons)
            if (b.action == id && b.h >= 9 &&
                (side == 0 || (side > 0 ? b.x >= ui.bookX() : b.x < ui.panelX + ui.panelW))) {
                int x = int((b.x + .5f * b.w) * ui.scale), y = int((b.y + .5f * b.h) * ui.scale);
                ui.mx = x / ui.scale;
                ui.my = y / ui.scale;
                if (ui.under() == id)
                    return pair{x, y};
            }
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
        ensure(false, "Missing transport action");
    };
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

        state.material = 0;
        state.mapValues[State::Roads][0] = 0;
        state.camera = {33.53, 26.02, 245000., 0, 0};
        state.changeYear(-100);
        roadDisplay = seaTravel = roadReference = settlementDisplay = false;
        ui.action(UI::NamesAll);
        ui.action(UI::NaturalMenu);
        ui.action(UI::NaturalAll);
        ui.action(UI::NaturalNone);
        shot();
        test(!roadDisplay && !seaTravel && !roadReference && ui.visibleRoads.empty() && !ui.shownCalls,
             "Independent of names");
        ui.action(UI::NamesNone);
        ui.open(UI::Names);
        shot();
        click(UI::RoadSwitch, -1);
        test(roadDisplay && !settlementDisplay && !seaTravel, "Road switch");
        click(UI::UndatedSwitch, -1);
        click(UI::SeaTravelSwitch, -1);
        shot(L"layers");
        roadDisplay = seaTravel = roadReference = false;
        readTransport(transportPreference);
        test(roadDisplay && seaTravel && roadReference, "Separate saved choices");
        click(UI::UndatedSwitch, -1);
        click(UI::SeaTravelSwitch, -1);
        click(UI::RoadSwitch, -1);
        ui.open(UI::Closed);
        shot();
        test(ui.visibleRoads.empty() && !roadReference && !seaTravel && !roadDisplay, "All three off");
        click(UI::MapPicker);
        shot(L"families");
        click(UI::MapSearch);
        for (auto c : tr(L"Roads"))
            ui.character(c);
        shot(L"picker");
        click(UI::Layer + State::Roads);
        test(!ui.mapOpen && state.material == State::Roads && state.year == -100 &&
                 abs(state.camera.x - 33.53) < .001 && !roadDisplay,
             "Dedicated road mode");
        auto parts = [&](int y, int want, Str file = L"") {
            state.changeYear(y);
            shot(file);
            log << y << " CE  visible " << ui.visibleRoads.size() << ":";
            for (int n : ui.visibleRoads)
                log << " " << n;
            log << endl;
            test(int(ui.visibleRoads.size()) == want, "Road time filter");
        };
        ui.hidden = true;
        shot(L"plain");
        test(ui.visibleRoads.size() == 11 && hit(UI::BookEntry + directory.desertRoad, 0).first < 0,
             "Hidden controls preserve the road map");
        ui.hidden = false;
        parts(-201, 0);
        parts(-100, 11, L"early");
        parts(10, 9, L"gap");
        parts(150, 12, L"late");
        parts(251, 0);
        parts(150, 12);
        click(UI::DialUp);
        shot(L"secure");
        test(state.documentedRoadsOnly() && ui.visibleRoads == vector<int>{1813}, "Location filter");
        click(UI::DialDown);
        test(!state.documentedRoadsOnly() && ui.visibleRoads.size() == 12, "Restore all grades");
        ui.open(UI::Key);
        shot(L"key");
        ui.open(UI::Closed);
        shot();
        click(UI::BookEntry + directory.desertRoad);
        test(ui.pageState.id == directory.desertRoad && ui.bookOpen, "Road article");
        shot(L"article");
        state.play();
        click(UI::BookTravel, 1);
        test(!state.playing && state.year == -100, "Earlier action");
        Pose start = state.camera;
        click(UI::BookTravelLater, 1);
        test(state.year == 150 && state.camera.x == start.x && state.camera.y == start.y &&
                 state.camera.dist == start.dist,
             "Same view later");
        shot(L"action");
        ui.bookOpen = false;
        state.camera = {33.06, 25.954, 43000., 0, 0};
        state.changeYear(-100);
        shot(L"west-before");
        state.changeYear(150);
        shot(L"west-after");
        state.camera = start;
        ui.action(UI::Layer);
        shot();
        test(ui.visibleRoads.empty() && !roadDisplay, "Other maps keep saved choice");
        ui.bookArticle(directory.appia);
        shot();
        click(UI::BookTravelLater, 1);
        test(state.year == 334 && roadReference && roadDisplay, "Itinerary witness");
        ui.bookOpen = false;
        parts(-313, 0);
        parts(333, 13);
        parts(334, 13, L"appia");
        settlementDisplay = true;
        shot(L"witness");
        settlementDisplay = false;
        exportPng(root / (zh ? L"export-appia-zh.png" : L"export-appia-en.png"));
        ui.action(UI::UndatedSwitch);
        parts(334, 4, L"dated");
        settlementDisplay = true;
        auto seen = [&](Str key) {
            int i = directory.find(key);
            return find(ui.shownSites.begin(), ui.shownSites.end(), i) != ui.shownSites.end();
        };
        shot(L"towns");
        test(seen(L"settlement-rome") && seen(L"settlement-tarracina") && seen(L"settlement-capua"),
             "City witnesses after 300 CE");
        state.changeYear(500);
        shot();
        test(seen(L"settlement-rome"), "Continued occupation");
        state.camera = start;
        state.changeYear(350);
        shot();
        test(seen(L"settlement-coptos") && ui.visibleRoads.empty(), "Town independent of itinerary window");
        settlementDisplay = false;
        ui.action(UI::RoadSwitch);
        ui.bookArticle(directory.voyage);
        shot();
        click(UI::BookTravel, 1);
        test(seaTravel && !roadDisplay && !settlementDisplay && state.year == 57, "Only the voyage activated");
        shot(L"calls");
        int readable = 0;
        for (auto& control : ui.buttons)
            if (control.action == UI::BookEntry + directory.voyage && control.w == 22 &&
                control.x + 22 < ui.bookX() - 110)
                ++readable;
        test(readable == 5, "Calls clear the open book");
        ui.bookOpen = false;
        shot(L"sea");
        test(ui.shownCalls == 5 && ui.visibleRoads.empty(), "Five calls");
        click(UI::BookEntry + directory.voyage);
        test(ui.bookOpen && ui.pageState.id == directory.voyage, "Call opens source");
        const float at = ui.pageState.scroll;
        for (int y : {49, 50, 60, 61}) {
            state.changeYear(y);
            shot();
            test(ui.shownCalls == ((y == 50 || y == 60) ? 5 : 0) && ui.pageState.id == directory.voyage &&
                     ui.pageState.scroll == at,
                 "Window and static article");
        }
        ui.bookOpen = false;
        state.changeYear(57);
        shot();
        exportPng(root / (zh ? L"voyage-zh.png" : L"voyage-en.png"));
        ui.action(UI::SeaTravelSwitch);
        shot();
        test(!ui.shownCalls && hit(UI::BookEntry + directory.voyage, 0).first < 0, "Hidden calls have no hit");
    }
}
