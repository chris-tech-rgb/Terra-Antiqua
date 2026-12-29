// Replay actual input handlers on the hidden Direct3D window. Queries
// are collected after each run, never by waiting inside the frame loop.
void verifyMotion(fs::path root, bool transport = false, int comparison = 0) {
    fs::create_directories(root);
    gfx.resize();
    ofstream log(root / "samples.tsv");
    ofstream info(root / "device.txt");
    char name[512]{};
    WideCharToMultiByte(CP_UTF8, 0, gfx.adapter.c_str(), -1, name, sizeof(name), nullptr, nullptr);
    info << name << "\n"
         << gfx.width << " x " << gfx.height << " hardware " << !gfx.warp << " dpi "
         << GetDpiForWindow(gfx.hwnd) << "\n";
    info.flush();
    log << "path\tstep\ttotal\tinput\tregion\tdrainage\tsubmit\toverlay\tpresent\tgpu\tlabels\tlon\tlat\tdist"
           "\n";
    auto query = [](D3D11_QUERY kind) {
        D3D11_QUERY_DESC d{kind, 0};
        ComPtr<ID3D11Query> q;
        check(gfx.device->CreateQuery(&d, &q));
        return q;
    };
    auto readQuery = [](auto& q, auto& result) {
        HRESULT hr;
        while ((hr = gfx.ctx->GetData(q.Get(), &result, sizeof(result), 0)) == S_FALSE)
            Sleep(1);
        check(hr);
    };
    struct Sample {
        double input, region, rivers, submit, ui, present;
        int names;
        Pose p;
        ComPtr<ID3D11Query> start, stop;
    };
    struct Run {
        const char* id;
        Pose pose;
        int style;
        bool names;
        int steps;
        double dx, dy, wheel;
    };
    vector<Run> paths{{"shelf", {48.56, 46.06, 76000, 16, 0}, 0, false, 60, 405, 98, 0},
                                 {"shelf-names", {48.56, 46.06, 76000, 16, 0}, 0, true, 60, 405, 98, 0},
                                 {"water", {48.56, 46.06, 76000, 16, 0}, 2, true, 60, 405, 98, 0},
                                 {"globe", {29.4, 35.2, 15300000, 0, 0}, 0, true, 60, 480, 145, 0},
                                 {"wheel", {48.56, 46.06, 15300000, 0, 0}, 0, false, 72, 0, 0, 1},
                                 {"wheel-names", {48.56, 46.06, 15300000, 0, 0}, 0, true, 72, 0, 0, 1},
                                 {"survey", {30.48, 31.17, 190000, 8, 0}, 0, false, 60, 485, 60, 0},
                                 {"terrain", {22.48, 38.1, 410000, 30, 0}, 1, true, 60, 470, 170, 0},
                                 {"delta", {4.92, 52.01, 62000, 12, 0}, 0, false, 60, 405, 115, 0},
                                 {"margin", {142.3, 11.3, 1100000, 12, 0}, 8, true, 60, 410, 108, 0},
                                 {"dateline", {179.89, 66.5, 440000, 0, 0}, 0, true, 60, 476, 130, 0}};
    if (transport) {
        roadDisplay = seaTravel = networkReference = networkHypotheses = singleDateRoads = true;
        paths = {{"roads-drag", {20.4, 40., 2080000, 0, 0}, 0, false, 60, 368, 103, 0},
                 {"roads-wheel", {12.5, 41.9, 6000000, 0, 0}, 0, false, 72, 0, 0, 1},
                 {"italy", {13.1, 41.4, 525000, 12, 0}, State::Roads, true, 60, 450, 122, 0},
                 {"people-drag", {24.7, 37.1, 2400000, 0, 0}, 0, true, 60, 365, 100, 0},
                 {"people-wheel", {23.7, 38., 7200000, 0, 0}, 0, true, 72, 0, 0, 1},
                 {"reader", {24.7, 37.1, 2400000, 0, 0}, 0, true, 60, 365, 100, 0}};
    }
    // Hold the camera, labels and settlement set fixed while changing only
    // the roads and people. Replay the original fifteen for release comparisons.
    if (comparison) {
        paths.clear();
        for (auto id : {"roads", "people", "together"}) {
            paths.push_back({id, {24.7, 37.1, 2400000, 0, 0}, 0, true, 60, 365, 100, 0});
            paths.push_back({id, {23.7, 38., 7200000, 0, 0}, 0, true, 72, 0, 0, 1});
        }
    }
    for (const auto& path : paths) {
        string label = path.id;
        if (comparison)
            label += path.wheel ? "-wheel" : "-drag";
        state = State{};
        state.camera = path.pose;
        state.material = path.style;
        if (transport) {
            state.changeYear(60);
            settlementDisplay = path.names;
            if (comparison)
                roadDisplay = string(path.id) != "people";
            if (string(path.id) == "people-drag" ||
                (comparison && string(path.id) == "people" && !path.wheel)) {
                const int count = int(directory.people.size());
                for (int i = 0; i < (comparison ? min(count, comparison) : count); ++i) {
                    ui.addPerson(i);
                    ui.tripChoice[i] = -1;
                }
            }
            if (string(path.id) == "reader") {
                UI::PageState page;
                page.id = directory.find(L"person-paul");
                ui.navigate(page);
            }
        }
        ui.nameBits = path.names ? 1023 : 0;
        ui.oceanBits = path.names ? UI::allOcean : 0;
        ui.platesOn = path.style == 8;
        ui.portNames = path.names;
        ui.hot = -1;
        ui.hint.clear();
        int cx = gfx.width / 2, cy = gfx.height / 2;
        for (int i = 0; i < 5; ++i)
            frame();
        vector<Sample> samples(path.steps);
        for (auto& s : samples) {
            s.start = query(D3D11_QUERY_TIMESTAMP);
            s.stop = query(D3D11_QUERY_TIMESTAMP);
        }
        auto clock = query(D3D11_QUERY_TIMESTAMP_DISJOINT);
        int dx = cx, dy = cy;
        if (!path.wheel) {
            for (int n = 0; n < 50; n++) {
                dx = cx + (n % 5) * 62;
                dy = cy + (n / 5) * 24;
                ui.mx = dx / ui.scale;
                ui.my = dy / ui.scale;
                if (ui.under() < 0)
                    break;
            }
            ui.down(dx, dy, false);
            ensure(ui.drag == 1, "Replay missed the globe");
        }
        gfx.ctx->Begin(clock.Get());
        for (int i = 0; i < path.steps; ++i) {
            auto& s = samples[i];
            double t = timeNow();
            double d = sin(2 * PI * (i + 1) / path.steps);
            if (path.wheel)
                ui.wheel(cx, cy, i < path.steps / 2 ? path.wheel : -path.wheel);
            else
                ui.move(dx + int(round(path.dx * d)), dy + int(round(path.dy * d)));
            s.input = timeNow() - t;
            gfx.resize();
            gfx.beginGPU = s.start.Get();
            gfx.endGPU = s.stop.Get();
            gfx.allowStreaming = true;
            gfx.draw(ui.shift());
            gfx.allowStreaming = false;
            double issued = timeNow();
            s.region = gfx.regionElapsed;
            s.rivers = gfx.riverElapsed;
            s.submit = issued - t - s.input - s.region - s.rivers;
            ui.paint();
            check(gfx.canvas->EndDraw());
            double painted = timeNow();
            s.ui = painted - issued;
            check(gfx.chain->Present(1, 0));
            s.present = timeNow() - painted;
            s.names = ui.labelsDrawn;
            s.p = state.camera;
        }
        gfx.beginGPU = gfx.endGPU = nullptr;
        gfx.ctx->End(clock.Get());
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT ticks{};
        readQuery(clock, ticks);
        if (!path.wheel)
            ui.up(dx, dy);
        int i = 0;
        for (auto& s : samples) {
            UINT64 a = 0, b = 0;
            readQuery(s.start, a);
            readQuery(s.stop, b);
            double gpu = ticks.Disjoint ? -1. : 1000. * double(b - a) / ticks.Frequency;
            log << label << '\t' << i++ << '\t'
                << 1000 * (s.input + s.region + s.rivers + s.submit + s.ui + s.present) << '\t'
                << 1000 * s.input << '\t' << 1000 * s.region << '\t' << 1000 * s.rivers << '\t'
                << 1000 * s.submit << '\t' << 1000 * s.ui << '\t' << 1000 * s.present << '\t' << gpu << '\t'
                << s.names << '\t' << setprecision(13) << s.p.x << '\t' << s.p.y << '\t' << s.p.dist
                << setprecision(7) << '\n';
        }
        log.flush();
        if (path.wheel)
            ensure(ui.advance(timeNow() + .2, .2), "No redraw after wheel input");
        ensure(!ui.inMotion(), "Gesture did not settle");
        auto p = state.camera;
        frame(root / (label + ".png"));
        auto first = gfx.readback(true);
        frame();
        double x, y;
        ensure(gfx.pick(cx, cy, x, y) && isfinite(x) && isfinite(y) &&
                   abs(remainder(x - p.x, 360.)) < 1 && abs(y - p.y) < 1,
               "Missing or displaced settled centre point");
        ensure(state.camera.x == p.x && state.camera.y == p.y && state.camera.dist == p.dist &&
                   first == gfx.readback(true),
               "Unstable final view");
        info << label << " people " << ui.footprints.size() << " roads " << ui.showRoads()
             << " settled " << setprecision(13) << p.x << ' ' << p.y << ' ' << p.dist << " picked "
             << x << ' ' << y << endl;
    }
    if (comparison) {
        // Outside the timed replay, exercise overlapping pages, a return pan,
        // an epoch change and the zoom that drops the relief mosaic entirely.
        int pass = 0;
        for (double lon : {24.7, 21., 24.7, 24.7, 24.7}) {
            if (pass == 3) state.changeYear(-401);
            state.camera = {lon, 37.1, pass == 4 ? 3850000. : 2400000., 0, 0};
            frame();
            ui.noteMotion();
            gfx.draw(ui.shift());
            ui.paint();
            check(gfx.canvas->EndDraw());
            if (!pass) gfx.capture(root / "moving.png");
            ensure(ui.trailDashes && ui.footprintCount && !ui.visibleBearings.empty() &&
                   !gfx.strokes.empty() && !ui.networkPicks.empty(), "Missing moving layer");
            size_t checked = 0;
            for (const auto& [key, samples] : ui.routeWater)
                for (const auto& sample : samples) {
                    if (sample.wet < 0) continue;
                    int wet = 0;
                    auto z = gfx.heightAt(sample.lon, sample.lat, 0, &wet);
                    ensure(z == sample.level && wet == sample.wet, "Stale route surface after moving");
                    ++checked;
                }
            ensure(checked != 0, "No moving samples checked");
            info << "PASS moving " << pass++ << " samples " << checked << " pins " << ui.footprintCount
                 << " dashes " << ui.trailDashes << " bearings " << ui.visibleBearings.size() << endl;
            check(gfx.chain->Present(1, 0));
            ui.endMotion();
        }
    }
}

// Send wheel deltas through the window procedure, including fractional inputs,
// reversal, idle completion and a click before refinement. No settings writes.
void verifyGestures(fs::path root) {
    fs::create_directories(root);
    ofstream info(root / "gestures.txt");
    int cx = gfx.width / 2, cy = gfx.height / 2;
    POINT where{cx, cy};
    ClientToScreen(gfx.hwnd, &where);
    auto spin = [&](int delta) {
        SendMessage(gfx.hwnd, WM_MOUSEWHEEL, MAKEWPARAM(0, delta), MAKELPARAM(where.x, where.y));
    };
    state = State{};
    state.camera = {23.7, 38., 1290000, 0, 0};
    ui.nameBits = ui.oceanBits = 0;
    frame();
    auto idle = [&](const char* title) {
        const double start = timeNow();
        double longest = 0;
        int passes = 0;
        do {
            double t = timeNow();
            frame({}, true);
            longest = max(longest, timeNow() - t);
            ++passes;
            ensure(timeNow() - start < 40, "Background refinement did not finish");
            if (gfx.studiesLoading)
                Sleep(50);
        } while (gfx.studiesLoading);
        info << title << " passes " << passes << " elapsed_ms " << 1000 * (timeNow() - start)
             << " longest_render_ms " << longest * 1000 << endl;
        ensure(!gfx.previewDepth && !gfx.cameraInMotion, "Unresolved camera or pages");
        auto exact = gfx.readback(true);
        frame();
        ensure(exact == gfx.readback(true), "Background terrain differs from synchronous draw");
    };
    Pose goal = state.camera;
    for (int delta : {120, 120, -60, 30}) {
        spin(delta);
        goal.dist *= exp(-.215 * (delta / 120.));
        goal.bound();
        ensure(ui.inMotion() && ui.zoomTo == goal.dist, "Dropped wheel detent");
        double start = ui.zoomStart;
        double before = state.camera.dist;
        for (double t : {.012, .028, .045}) {
            ensure(ui.advance(start + t, .016), "Wheel did not animate");
            ensure(state.camera.dist >= min(before, goal.dist) && state.camera.dist <= max(before, goal.dist),
                   "Wheel overshoot");
            before = state.camera.dist;
            frame({}, true);
        }
    }
    ensure(ui.advance(ui.settleAt + .01, .16) && !ui.inMotion() && !ui.zoomTo &&
               state.camera.dist == goal.dist, "Final wheel distance");
    idle("Athens");
    spin(720);
    ui.advance(ui.settleAt + .01, .16);
    idle("Survey");
    // Slide across a local tile and back. Compare the asynchronous field to
    // the same final coordinates with synchronous paging.
    for (double x : {24.7, 23.7}) {
        state.camera.x = x;
        ui.noteMotion();
        frame({}, true);
        ui.endMotion();
        idle("Seam");
    }
    spin(-120);
    ui.advance(ui.zoomStart + .022, .016);
    frame({}, true);
    ensure(gfx.previewDepth, "Missing moving preview");
    ui.down(cx, cy, true);
    ensure(!ui.zoomTo, "Wheel continues under drag");
    ui.move(cx + 50, cy - 20);
    frame({}, true);
    ui.up(cx + 50, cy - 20);
    double x, y, a, b;
    ensure(gfx.pick(cx, cy, x, y) && !gfx.previewDepth, "Immediate pick failed");
    frame();
    ensure(gfx.pick(cx, cy, a, b) && abs(a - x) < 1.e-8 && abs(b - y) < 1.e-8,
           "Immediate pick moved after refinement");
    info << "PASS wheel accumulation, reversal, refinement, orbit and immediate pick" << endl;
}
