// Compare all maps with the same coast, dates and camera. Pixel deltas
// describe the composite image, not the temporal resolution of each source.
void verifyMapTime(fs::path root) {
    ensure(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Isolated map time check");
    fs::create_directories(root);
    ofstream log(root / L"checks.tsv");
    log << "map\tyear\tgrey_pixels\tchanged_from_previous\tpixels\n";
    ui.testDpi = 1.f;
    ui.open(UI::Closed);
    ui.hidden = true;
    ui.bookOpen = false;
    roadDisplay = networkReference = networkHypotheses = singleDateRoads = roadReference = seaTravel = false;
    ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1040, 700, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE) != FALSE,
           "Resize for coast comparison");
    gfx.resize();
    auto render = [&](Str file = L"") {
        gfx.draw(ui.shift());
        ui.setup();
        ui.paintRoads();
        check(gfx.canvas->EndDraw(), "Time comparison");
        if (!file.empty())
            gfx.capture(root / (file + L".png"));
        auto pixels = gfx.readback(false);
        for (auto& p : pixels)
            p |= 0xff000000u;
        return pixels;
    };
    state.camera = {23.4, 37.45, 780000., 0, 0};
    render();
    for (int mode = 0; mode <= State::Roads; ++mode) {
        state.material = mode;
        vector<unsigned> prev;
        for (int year : {-1000, 1, 500}) {
            state.changeYear(year);
            auto pixels = render(year == 1 || mode == 14 || mode == 15
                                     ? L"coast-" + to_wstring(mode) + L"-" + to_wstring(year)
                                     : L"");
            ensure(!pixels.empty(), "Map image available");
            size_t diff = 0;
            if (!prev.empty()) {
                ensure(prev.size() == pixels.size(), "Same view dimensions");
                for (size_t i = 0; i < pixels.size(); ++i)
                    for (int k : {0, 8, 16})
                        if (abs(int(pixels[i] >> k & 255) - int(prev[i] >> k & 255)) > 2) {
                            ++diff;
                            break;
                        }
            }
            log << mode << '\t' << year << '\t' << count(pixels.begin(), pixels.end(), 0xff717a80u)
                << '\t' << diff << '\t' << pixels.size() << endl;
            prev = std::move(pixels);
        }
    }
    for (int mode : {14, 15}) {
        state.material = mode;
        state.changeYear(1);
        for (auto pos : {Pose{22.3, 38.2, 152000., 0, 0}, Pose{12.25, 45.45, 196000., 0, 0},
                         Pose{12.3, 41.95, 196000., 0, 0}, Pose{24., 35.5, 240000., 0, 0}}) {
            state.camera = pos;
            render();
            render(L"detail-" + to_wstring(mode) + L"-" + to_wstring(int(pos.y)));
        }
    }
    // The same road filter applies to a dedicated map and every overlay.
    state.camera = {33.53, 26.02, 245000., 0, 0};
    roadDisplay = true;
    for (int mode = 0; mode <= State::Roads; ++mode) {
        state.material = mode;
        for (auto [year, expected] : array<pair<int, size_t>, 5>{{{-201, 0}, {-100, 11}, {10, 9},
                                                                 {150, 12}, {251, 0}}}) {
            state.changeYear(year);
            networkReference = false;
            auto filtered = render();
            ensure(ui.visibleRoads.size() == expected, "Desert evidence period");
            networkReference = true;
            auto comparison = render();
            ensure(ui.visibleRoads.size() == 14 && comparison != filtered, "Desert cross-period context");
            ensure(ui.networkPicks.empty() && ui.roadFocus.empty(), "No hidden hits or stale focus");
        }
    }
    ofstream(root / L"result.txt") << "PASS all maps, period and comparison views\n";
}
