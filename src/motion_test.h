// Replay actual input handlers on the hidden Direct3D window. Queries
// are collected after each run, never by waiting inside the frame loop.
void verifyMotion(fs::path root) {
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
    for (auto path : vector<Run>{{"shelf", {48.56, 46.06, 76000, 16, 0}, 0, false, 60, 405, 98, 0},
                                 {"shelf-names", {48.56, 46.06, 76000, 16, 0}, 0, true, 60, 405, 98, 0},
                                 {"water", {48.56, 46.06, 76000, 16, 0}, 2, true, 60, 405, 98, 0},
                                 {"globe", {29.4, 35.2, 15300000, 0, 0}, 0, true, 60, 480, 145, 0},
                                 {"wheel", {48.56, 46.06, 15300000, 0, 0}, 0, false, 72, 0, 0, 1},
                                 {"wheel-names", {48.56, 46.06, 15300000, 0, 0}, 0, true, 72, 0, 0, 1},
                                 {"survey", {30.48, 31.17, 190000, 8, 0}, 0, false, 60, 485, 60, 0},
                                 {"terrain", {22.48, 38.1, 410000, 30, 0}, 1, true, 60, 470, 170, 0},
                                 {"delta", {4.92, 52.01, 62000, 12, 0}, 0, false, 60, 405, 115, 0},
                                 {"margin", {142.3, 11.3, 1100000, 12, 0}, 8, true, 60, 410, 108, 0},
                                 {"dateline", {179.89, 66.5, 440000, 0, 0}, 0, true, 60, 476, 130, 0}}) {
        state = State{};
        state.camera = path.pose;
        state.material = path.style;
        ui.nameBits = path.names ? 1023 : 0;
        ui.oceanBits = path.names ? UI::allOcean : 0;
        ui.platesOn = path.style == 8;
        ui.portNames = ui.evidenceNames = path.names;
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
            gfx.draw(ui.shift());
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
            log << path.id << '\t' << i++ << '\t'
                << 1000 * (s.input + s.region + s.rivers + s.submit + s.ui + s.present) << '\t'
                << 1000 * s.input << '\t' << 1000 * s.region << '\t' << 1000 * s.rivers << '\t'
                << 1000 * s.submit << '\t' << 1000 * s.ui << '\t' << 1000 * s.present << '\t' << gpu << '\t'
                << s.names << '\t' << setprecision(13) << s.p.x << '\t' << s.p.y << '\t' << s.p.dist
                << setprecision(7) << '\n';
        }
        log.flush();
        auto p = state.camera;
        frame(root / (string(path.id) + ".png"));
        auto first = gfx.readback(true);
        frame();
        double x, y;
        ensure(gfx.pick(cx, cy, x, y), "No settled centre point");
        ensure(state.camera.x == p.x && state.camera.y == p.y && state.camera.dist == p.dist &&
                   first == gfx.readback(true),
               "Unstable final view");
        info << path.id << " settled " << setprecision(13) << p.x << ' ' << p.y << ' ' << p.dist << " picked "
             << x << ' ' << y << endl;
    }
}
