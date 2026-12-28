#pragma once
// Exercise the real renderer and PNG writer without opening a modal file picker.
void verifyExport(fs::path root) {
    fs::create_directories(root);
    if (!fs::is_empty(root)) {
        auto base = root;
        for (int run = 2; !fs::create_directory(root = base / (L"run-" + to_wstring(run))); ++run) {
        }
    }
    ofstream log(root / L"checks.txt");
    ensure(bool(log), "Cannot start PNG export report");
    auto test = [&](bool ok, const char* label) {
        log << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto snapshot = [&]() {
        auto& c = state.camera;
        auto& p = ui.pageState;
        return make_tuple(make_tuple(c.x, c.y, c.dist, c.tilt, c.heading, state.gain, gfx.width, gfx.height),
                          make_tuple(state.year, state.playing, state.fractions, state.speed, state.bookmark,
                                     state.march, state.ridgeChoice, state.variant, state.selected),
                          make_tuple(state.material, state.direct, state.contourMetres, state.mapValues,
                                     gfx.showDrainage, ui.nameBits, ui.evidenceNames(), ui.portNames, chinese),
                          make_tuple(ui.panel, ui.scroll, ui.mapOpen, ui.hidden, ui.filter, ui.reading,
                                     ui.printing, ui.exportRequested, ui.bookOpen),
                          make_tuple(p.id, p.category, p.scroll, p.query, p.candidates, ui.previousPages.size(),
                                     ui.nextPages.size()));
    };
    auto bytes = [](const fs::path& file) {
        ifstream in(file, ios::binary);
        vector<char> result(size_t(fs::file_size(file)));
        in.read(result.data(), streamsize(result.size()));
        ensure(in && !result.empty(), "Cannot read exported PNG");
        return result;
    };
    auto reject = [&](const fs::path& file, const char* reason) {
        auto before = snapshot();
        bool refused = false;
        try {
            exportPng(file);
        } catch (const std::exception&) {
            refused = true;
        }
        test(refused, reason);
        test(snapshot() == before, "Failure preserves map, playback and reader");
    };
    auto decode = [&](const fs::path& file) {
        ComPtr<IWICBitmapDecoder> decoder;
        check(gfx.imaging->CreateDecoderFromFilename(file.c_str(), nullptr, GENERIC_READ,
                                                     WICDecodeMetadataCacheOnLoad, &decoder));
        GUID format{};
        UINT count = 0, w = 0, h = 0;
        check(decoder->GetContainerFormat(&format));
        check(decoder->GetFrameCount(&count));
        test(IsEqualGUID(format, GUID_ContainerFormatPng) && count == 1, "Single PNG frame");
        ComPtr<IWICBitmapFrameDecode> image;
        check(decoder->GetFrame(0, &image));
        check(image->GetSize(&w, &h));
        UINT mw = UINT(gfx.width), mh = UINT(gfx.height);
        log << "Image " << w << " x " << h << ", map " << mw << " x " << mh << endl;
        test(w > mw && h >= mh && mw && mh, "Native viewport with additional key column");
        ComPtr<IWICFormatConverter> converter;
        check(gfx.imaging->CreateFormatConverter(&converter));
        check(converter->Initialize(image.Get(), GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr,
                                    0., WICBitmapPaletteTypeCustom));
        vector<unsigned> pixels(size_t(w) * h);
        check(converter->CopyPixels(nullptr, 4 * w, UINT(pixels.size() * 4),
                                    reinterpret_cast<BYTE*>(pixels.data())));
        // Keep sparse interior RGB samples for matched comparisons, excluding the key and margins.
        vector<unsigned> surface;
        for (UINT y = mh / 8; y < mh * 7 / 8; y += 5)
            for (UINT x = mw / 8; x < mw * 7 / 8; x += 5)
                surface.push_back(pixels[size_t(y) * w + x] & 0xffffff);
        test(!surface.empty() &&
                 any_of(surface.begin(), surface.end(), [&](unsigned rgb) { return rgb != surface.front(); }),
             "Map interior has visible contrast");
        size_t marks = 0;
        for (UINT y = 0; y < h; ++y)
            for (UINT x = mw; x < w; ++x)
                marks += ((pixels[size_t(y) * w + x] ^ pixels[w - 1]) & 0xffffff) != 0;
        test(marks > 100, "Right column contains visible content");
        return surface;
    };

    state = State{};
    state.changeYear(-2);
    state.play();
    state.tick(.025);
    ui.open(UI::Key);
    int nile = directory.find(L"river-4"), caspian = directory.find(L"marine-19");
    test(nile >= 0 && caspian >= 0, "Directory articles available");
    ui.bookArticle(caspian);
    ui.bookArticle(nile);
    frame();
    ui.pageState.scroll = floor(ui.bookMax * .47f);
    frame();
    test(ui.bookOpen && ui.panel == UI::Key && state.playing, "Reader and key open during playback");
    auto click = [&]() {
        for (auto& b : ui.buttons)
            if (b.action == UI::ExportMap) {
                int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
                ui.down(x, y, false);
                ui.up(x, y);
                return;
            }
        ensure(false, "PNG button missing");
    };
    auto beforeClick = snapshot();
    click();
    bool requested = ui.exportRequested;
    ui.exportRequested = false;
    test(requested && snapshot() == beforeClick, "PNG button requests export without moving the map");

    auto save = [&](const fs::path& file) {
        frame();
        auto before = snapshot();
        log << file.filename().string() << " mode=" << state.material << " year=" << state.year
            << " locale=" << (chinese ? "zh" : "en") << " month=" << (state.march ? 3 : 9)
            << " names=" << ui.nameBits << endl;
        test(!fs::exists(file), "Fresh destination");
        exportPng(file);
        test(snapshot() == before, "Success preserves map, playback and reader");
        auto result = decode(file);
        frame();
        test(snapshot() == before, "Normal drawing resumes with unchanged state");
        return result;
    };
    state.contourMetres = 200;
    state.mapValues[1] = {180, 70};
    state.mapValues[6] = {5, 40};
    state.mapValues[14] = {4, 0};
    test(ui.themes().size() == State::MapCount, "All map modes accounted for");
    for (int mode = 0; mode < State::MapCount; ++mode) {
        bool zh = mode % 2 != 0 && !localeText.empty();
        if (chinese != zh)
            ui.changeLanguage(zh, false);
        ui.action(UI::Layer + mode);
        ui.action(mode % 4 == 1 || mode % 4 == 2 ? UI::NamesAll : UI::NamesNone);
        state.march = gfx.hasFloe && mode % 2 == 0;
        state.camera = {31., 35., 3500000., 12., 25.};
        if (mode == 0)
            state.camera = {16., 78., 3900000., 0., 0.};
        if (mode == 1 || mode == 9)
            state.camera = {49.7, 43., 1650000., 0., 0.};
        if (mode == 15)
            state.camera = {15., 46., 3200000., 0., 0.};
        state.camera.bound();
        test(state.material == mode && chinese == zh && state.playing && ui.pageState.id == nile,
             "Mode and language selected while reading");
        auto file = root / (Str(L"map-") + (mode < 10 ? L"0" : L"") + to_wstring(mode) + L".png");
        auto original = save(file);
        if (!mode) {
            auto first = bytes(file);
            auto stamp = fs::last_write_time(file);
            reject(file, "Existing file rejected");
            test(fs::last_write_time(file) == stamp && first == bytes(file), "Original file untouched");
            auto unicode = root / L"\u5730\u56fe\u56fe\u4f8b.png";
            exportPng(unicode);
            test(bytes(unicode) == bytes(file), "Wide path export matches original");
            fs::rename(unicode, root / L"unicode-path.png");
            auto missing = root / L"missing";
            reject(missing / L"invalid.png", "Missing parent rejected");
            reject(missing / L"invalid-\u03a9.png", "Unicode path with missing parent rejected");
            test(!fs::exists(missing), "No parent created on failure");
            state.march = false;
            auto september = save(root / L"arctic-september.png");
            if (gfx.hasFloe)
                test(original != september, "March and September differ inside the Arctic map");
            else
                log << "SKIP Seasonal ice data unavailable" << endl;
            state.mapValues[0] = {0, 0};
            auto adjusted = save(root / L"arctic-adjusted.png");
            test(adjusted != september, "Natural display controls change map pixels");
            state.mapValues[0] = State::defaults(0);
            ui.action(UI::BookBack);
            test(ui.pageState.id == caspian, "Back after export");
            ui.action(UI::BookForward);
            test(ui.pageState.id == nile, "Forward after export");
        }
        state.tick(.1);
    }
    test(state.year > 0 && state.playing && ui.pageState.id == nile, "Playback crosses the era boundary");
    auto distance = state.camera.dist;
    ui.zoom(1.);
    frame();
    test(state.camera.dist < distance && ui.bookOpen && ui.panel == UI::Key, "Navigation after export");
    size_t files = 0;
    for (const auto& entry : fs::directory_iterator(root))
        if (entry.path().filename() != L"checks.txt") {
            ensure(entry.is_regular_file() && entry.path().extension() == L".png", "Unexpected output file");
            ++files;
        }
    test(files == 22, "19 map modes, two matched natural exports and a wide path");
}
