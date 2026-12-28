// Render the atlas itself, without reading a desktop, cursor, window title,
// search query or path. The reference column lives outside the map pixels.
struct ExportTarget {
    ComPtr<ID2D1RenderTarget> original = gfx.canvas;
    ComPtr<ID2D1SolidColorBrush> originalBrush = gfx.brush;
    ~ExportTarget() {
        gfx.canvas = original;
        gfx.brush = originalBrush;
    }
};
Str mapCredits() {
    int m = state.material;
    Str result = L"NOAA ETOPO 2022";
    if (gfx.basin.side)
        result += L"  ·  Copernicus DEM GLO-90";
    if (m == 0 || m == 2 || m == 9 || m == 10)
        result += L"  ·  De Groeve et al.  10.21942/uva.20029991";
    if ((m == 0 || m == 11 || m == 12 || m == 13 || m == 16) && gfx.climateReady)
        result += L"  ·  CHELSA-TraCE21k  10.16904/envidat.211";
    if ((m == 0 && gfx.surfaceLayers().vegetation) || m == 14)
        result += L"  ·  Beyer et al.  10.6084/m9.figshare.12293345";
    if ((m == 0 && gfx.surfaceLayers().vegetation) || m == 15)
        result += L"  ·  Zanon et al.  10.1594/PANGAEA.886656";
    if (m == 0 && gfx.hasFloe)
        result += L"  ·  TraCE-21K-II  10.1038/s41558-022-01328-2  ·  NCAR  10.5065/CXB5-TV56";
    if (gfx.drainageVisible() && !state.direct && state.camera.dist < 5200000 && !gfx.drainage.empty())
        result += L"  ·  Natural Earth / GRWL";
    return result;
}
void writeNewPng(const fs::path& path, UINT width, UINT height, vector<unsigned>& pixels) {
    // Finish encoding before creating a file. CREATE_NEW is the final
    // collision guard, even if another application saves at the same time.
    ComPtr<IStream> bytes;
    check(CreateStreamOnHGlobal(nullptr, TRUE, &bytes));
    ComPtr<IWICBitmapEncoder> enc;
    check(gfx.imaging->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc));
    check(enc->Initialize(bytes.Get(), WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;
    check(enc->CreateNewFrame(&frame, nullptr));
    check(frame->Initialize(nullptr));
    check(frame->SetSize(width, height));
    auto fmt = GUID_WICPixelFormat32bppBGRA;
    check(frame->SetPixelFormat(&fmt));
    ensure(fmt == GUID_WICPixelFormat32bppBGRA, "Export pixel format");
    check(frame->WritePixels(height, 4 * width, 4 * width * height, reinterpret_cast<BYTE*>(pixels.data())));
    check(frame->Commit());
    check(enc->Commit());
    STATSTG stat{};
    check(bytes->Stat(&stat, STATFLAG_NONAME));
    ensure(!stat.cbSize.HighPart && stat.cbSize.LowPart > 0, "Export size");
    HGLOBAL handle = nullptr;
    check(GetHGlobalFromStream(bytes.Get(), &handle));
    auto p = GlobalLock(handle);
    ensure(p != nullptr, "Export stream");
    HANDLE file =
        CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD error = GetLastError();
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        error = 0;
        if (!WriteFile(file, p, stat.cbSize.LowPart, &written, nullptr))
            error = GetLastError();
        else if (written != stat.cbSize.LowPart)
            error = ERROR_DISK_FULL;
        if (!CloseHandle(file) && !error)
            error = GetLastError();
    }
    GlobalUnlock(handle);
    if (error)
        throw system_error(int(error), system_category());
}
void exportPng(const fs::path& file) {
    ensure(!file.empty() && _wcsicmp(file.extension().c_str(), L".png") == 0, "PNG file required");
    if (fs::exists(file))
        throw system_error(ERROR_FILE_EXISTS, system_category());
    ui.endMotion();
    UI sheet = ui;
    sheet.printing = true;
    sheet.buttons.clear();
    sheet.hot = sheet.edit = sheet.drag = 0;
    sheet.clipTop = sheet.clipBottom = 0;
    sheet.setup();
    gfx.draw(ui.shift());
    try {
        if (ui.hidden) {
            sheet.paintRoads();
            sheet.paintVoyage();
        } else {
            if (sheet.panel == UI::Transect)
                sheet.paintCut();
            if (sheet.panel == UI::Trace)
                sheet.paintTrace();
            sheet.paintRoads();
            sheet.paintPersonRoutes();
            sheet.paintNames();
            sheet.pins();
            sheet.paintPorts();
            sheet.paintSettlements();
            sheet.paintVoyage();
            sheet.paintFootprints();
        }
    } catch (...) {
        gfx.canvas->EndDraw();
        throw;
    }
    check(gfx.canvas->EndDraw(), "Export draw");
    auto mapImage = gfx.readback(false);
    UINT w = gfx.width, h = gfx.height;
    float scale = clamp(h / 856.f, 1.f, 3.f);
    UINT side = UINT(ceil(416 * scale));
    // Allow space for the individual dates and sources of compared journeys.
    UINT height = UINT(ceil((2700 + 110 * sheet.voyages.size()) * scale));
    ComPtr<IWICBitmap> key;
    check(gfx.imaging->CreateBitmap(side, height, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, &key));
    {
        ExportTarget restore;
        auto opt = RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        check(gfx.d2->CreateWicBitmapRenderTarget(key.Get(), opt, gfx.canvas.ReleaseAndGetAddressOf()));
        check(gfx.canvas->CreateSolidColorBrush(ColorF(0xffffff), gfx.brush.ReleaseAndGetAddressOf()));
        auto target = gfx.canvas.Get();
        target->BeginDraw();
        target->SetTransform(Matrix3x2F::Scale(scale, scale));
        target->Clear(ColorF(0x0c1925));
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        sheet.panelX = 8;
        sheet.panelW = 400;
        sheet.top = 23;
        sheet.para(L"Terra Antiqua", UI::white, 24, 600);
        Str location = coordinate(state.camera.x, state.camera.y);
        if (gfx.hasFloe)
            location += L"    /    " + tr(state.march ? L"March" : L"September");
        sheet.para(location, UI::mint, 14);
        sheet.para(tr(L"Relief factor") + L"   " + decimal(state.gain, 1) + L"×", UI::muted, 13);
        sheet.line(26, sheet.top, 389, sheet.top, UI::stroke);
        sheet.top += 12;
        if (ui.hidden) {
            sheet.visiblePorts.clear();
            sheet.shownSites.clear();
            sheet.drawnBlocks = 0;
        }
        sheet.keyPanel();
        if (!ui.hidden && ui.panel == UI::Trace && ui.traceId >= 0) {
            sheet.tag(sheet.entryTitle(sheet.traceId));
            if (sheet.traceVisible() && sheet.traceSeed >= 0)
                sheet.keyItems({tr(L"Upstream"), UI::blueIn, UI::KeyMark::River},
                               {tr(L"Downstream"), UI::amberOut, UI::KeyMark::River});
            if (sheet.traceVisible() && !sheet.traceDates.empty())
                sheet.keyItems({tr(L"Period routes"), UI::phased, UI::KeyMark::River});
            sheet.para(tr(L"Mapped reaches only. The drainage divide and ancient flow are unresolved."),
                       UI::muted, 13);
        }
        if (!ui.hidden && ui.panel == UI::Transect && ui.cut.size() > 1) {
            sheet.tag(tr(L"Terrain section") + L"   ·   " + UI::lengthLabel(ui.cutLength));
            for (int i : {0, int(ui.cut.size()) - 1})
                sheet.para((i ? L"B   " : L"A   ") + coordinate(ui.cut[i].x, ui.cut[i].y), UI::muted, 13);
        }
        if (state.material == 16)
            sheet.para(tr(sheet.themes()[16].notes), UI::muted, 13);
        if (state.material > 0 && gfx.hasFloe)
            sheet.para(tr(L"Month is a reference. This theme does not show seasonal snow or sea ice."),
                       UI::muted, 13);
        sheet.top += 8;
        sheet.line(26, sheet.top, 389, sheet.top, UI::stroke);
        sheet.top += 17;
        sheet.tag(tr(L"Sources"));
        sheet.para(mapCredits(), 0xc6d6dd, 13);
        if (state.material == 0 && gfx.hasIceSupport && state.camera.y - state.camera.dist / 80000. < -60)
            sheet.para(L"SCAR Antarctic Digital Database 7.12, Gerrish et al. (2026), CC BY 4.0", UI::muted,
                       12);
        // Match dated citations to the applied lake model and the map footprint.
        auto stages = researchRoot / L"surface-modes.tsv";
        if (fs::exists(stages))
            rows(stages.wstring(), 7, [&](auto& row) {
                if (state.year < stoi(row[1]) || state.year > stoi(row[2]))
                    return;
                for (int k : gfx.lakeSlots) {
                    if (k < 0)
                        break;
                    const auto& lake = gfx.historicalLakes[k];
                    if (lake.id == row[0] && sheet.keyFootprint(lake.box, lake.level)) {
                        // Only public references and reader-facing captions belong in a PNG.
                        Str url = row[6];
                        if (!url.starts_with(L"https://") && !url.starts_with(L"http://") &&
                            !url.starts_with(L"10."))
                            break;
                        if (url.starts_with(L"https://doi.org/"))
                            url.erase(0, 16);
                        int n = directory.find(row[4]);
                        Str site = n < 0 ? tr(L"Water studies") : sheet.entryTitle(n);
                        sheet.para(site + L"   /   " + url, 0xc6d6dd, 13);
                        break;
                    }
                }
            });
        sheet.top += 8;
        sheet.para(tr(L"Estimated geography. See Sources and the geographic directory for local studies, dates "
                      L"and limits."),
                   UI::muted, 13);
        check(target->EndDraw(), "Export reference column");
    }
    UINT used = UINT(ceil((sheet.top + 12) * scale));
    ensure(used <= height, "Reference column too tall");
    UINT total = w + side, rows = max(h, used);
    vector<unsigned> image(size_t(total) * rows, 0xff0c1925);
    for (UINT row = 0; row < h; ++row)
        copy_n(mapImage.data() + row * w, w, image.data() + row * total);
    WICRect cut{0, 0, int(side), int(used)};
    check(key->CopyPixels(&cut, total * 4, UINT(4 * (image.size() - w)),
                          reinterpret_cast<BYTE*>(image.data() + w)));
    for (auto& pixel : image)
        pixel |= 0xff000000;
    writeNewPng(file, total, rows, image);
}
void saveMapDialog(HWND hwnd, const fs::path& base) {
    wchar_t name[32768]{};
    SYSTEMTIME now{};
    GetLocalTime(&now);
    swprintf_s(name, L"Terra Antiqua - %d %s - %s - %02d%02d%02d.png", abs(state.year),
               state.year < 0 ? L"BCE" : L"CE", state.march ? L"March" : L"September", now.wHour, now.wMinute,
               now.wSecond);
    Str title = tr(L"Export map as PNG");
    OPENFILENAMEW dialog{sizeof(OPENFILENAMEW)};
    dialog.hwndOwner = hwnd;
    dialog.lpstrTitle = title.c_str();
    dialog.lpstrFilter = L"PNG (*.png)\0*.png\0\0";
    dialog.lpstrInitialDir = base.c_str();
    dialog.lpstrDefExt = L"png";
    dialog.lpstrFile = name;
    dialog.nMaxFile = UINT(size(name));
    dialog.Flags = OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_EXPLORER | OFN_DONTADDTORECENT | OFN_HIDEREADONLY |
                   OFN_NOTESTFILECREATE;
    for (;;) {
        if (!GetSaveFileNameW(&dialog)) {
            DWORD code = CommDlgExtendedError();
            if (code)
                MessageBoxW(hwnd, (tr(L"Save dialog failed") + L"   " + to_wstring(code)).c_str(),
                            title.c_str(), MB_ICONERROR);
            return;
        }
        try {
            fs::path path(name);
            if (_wcsicmp(path.extension().c_str(), L".png") != 0)
                path += L".png";
            exportPng(path);
            MessageBoxW(hwnd, (tr(L"Saved map") + L"\n" + path.wstring()).c_str(), title.c_str(),
                        MB_ICONINFORMATION);
            return;
        } catch (const system_error& e) {
            int code = e.code().value();
            if (code == ERROR_FILE_EXISTS || code == ERROR_ALREADY_EXISTS) {
                MessageBoxW(hwnd, tr(L"This name already exists. Choose a new one.").c_str(), title.c_str(),
                            MB_ICONWARNING);
                continue;
            }
            wchar_t why[1024]{};
            FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, 0, why,
                           UINT(size(why)), nullptr);
            MessageBoxW(hwnd,
                        (tr(L"Could not save the map") + L"\n" + why + L" (" + to_wstring(code) + L")").c_str(),
                        title.c_str(), MB_ICONERROR);
        } catch (const exception&) {
            MessageBoxW(
                hwnd, tr(L"Map rendering or PNG encoding failed. Check graphics and memory resources.").c_str(),
                title.c_str(), MB_ICONERROR);
        }
        return;
    }
}
