// Exercise the local water mask at the Baltic overview scale and at bay scale.
void verifyBaltic(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    if (!gfx.hasBaltic) {
        log << "SKIP optional Baltic pack unavailable" << endl;
        return;
    }
    ui.testDpi = 1.f;
    if (!localeText.empty()) ui.changeLanguage(true, false);
    auto resize = [](int w, int h) {
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE) != FALSE,
               "Resize for Baltic comparison");
        gfx.resize();
    };
    resize(1920, 1080);
    state = State{};
    state.camera = {16.111, 58.6563, 869474., 0, 0};
    state.changeYear(-648);
    state.material = 2;
    ui.open(UI::Key);
    frame();
    frame(root / L"water-648.png");
    ensure(gfx.seaAge == 2600, "Swedish mask at 648 BCE");
    ui.open(UI::Closed);
    ui.hidden = true;
    auto capture = [&](Str name) {
        gfx.draw(ui.shift());
        gfx.capture(root / (name + L".png"));
    };
    capture(L"overview");
    const auto local = gfx.readback(false);
    gfx.hasBaltic = false;
    capture(L"global");
    const auto global = gfx.readback(false);
    gfx.hasBaltic = true;
    // Compare short runs on like surfaces, away from inlets. A genuine
    // shoreline may move between the two models. The regional tint must
    // not switch off on either continuous land or continuous open sea.
    auto probe = [&](double lon, double lat) {
        float x, y;
        ensure(gfx.camera.project(lon, lat, 0., x, y), "Projected Baltic reference");
        vector<int> differences;
        for (int dy = -6; dy <= 6; ++dy)
            for (int dx = -6; dx <= 6; ++dx) {
                size_t i = (int(y) + dy) * gfx.width + int(x) + dx;
                int d = 0;
                for (int k : {0, 8, 16})
                    d = max(d, abs(int(local.at(i) >> k & 255) - int(global.at(i) >> k & 255)));
                differences.push_back(d);
            }
        sort(differences.begin(), differences.end());
        int median = differences[differences.size() / 2];
        log << lon << " E " << lat << " N median colour delta " << median << endl;
        ensure(median < 16, "Sea-level tint lost at the Baltic study boundary");
    };
    probe(14.62, 59.396);
    probe(15.285, 60.44);
    probe(19.38, 59.09);
    probe(18.50, 58.06);
    resize(1280, 720);
    for (int mode = 0; mode <= State::Roads; ++mode) {
        state.material = mode;
        capture(L"map-" + to_wstring(mode));
    }
    state.material = 2;
    for (int year : {-1000, -648, 1, 500}) {
        state.changeYear(year);
        state.camera = {17, 59.25, 1500000, 0, 0};
        capture(L"regional-" + to_wstring(year));
        state.camera = {19.5, 58.8, 142000, 0, 0};
        capture(L"sea-" + to_wstring(year));
        state.camera = {14.5, 59.45, 142000, 0, 0};
        capture(L"land-" + to_wstring(year));
        log << "Atlas year " << year << ", SGU " << gfx.seaAge << " BP" << endl;
    }
    state.camera = {18.78, 59.78, NearDistance, 42, 0};
    for (int age = 2900; age >= 1500; age -= 100) {
        state.changeYear(age >= 1950 ? 1949 - age : 1950 - age);
        gfx.draw(ui.shift());
        ensure(gfx.seaAge == age, "Baltic date changed");
        if (age == 2500 || age == 2400) {
            int water = 0;
            gfx.heightAt(18.78, 59.78, -1, &water);
            ensure((age == 2500) == (water == 1), "Local bay regression");
            gfx.capture(root / (L"bay-" + to_wstring(age) + L".png"));
        }
    }
    log << "PASS 15 local ages and dated shoreline retreat" << endl;
}
