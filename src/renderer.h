#pragma once
#include "EarthVS.h"
#include "RoadVS.h"
#include "RoadPS.h"
#include "EarthPS.h"
#include "SkyVS.h"
#include "SkyPS.h"
#include "Sections.h"
#include "PackPage.h"
using namespace D2D1;
struct Renderer {
    DisplayLayers layers;
    bool cameraInMotion = false, allowStreaming = false, previewDepth = false;
    ComPtr<ID3D11Texture2D> pickBuffer;
    // Preferences survive a group mute. Rendering and inspection use
    // these effective values, including when drawing an exported image.
    DisplayLayers surfaceLayers() const {
        if (physicalVisible())
            return layers;
        return {false, false, false, false, false, layers.spacing};
    }
    bool seaIceVisible() const { return physicalVisible() && showSeaIce; }
    bool drainageVisible() const { return physicalVisible() && showDrainage; }
    int overlayPitch() const { return state.contourInterval(layers.spacing); }
    HWND hwnd{};
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> chain;
    ComPtr<ID3D11Texture2D> back, depth;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11DepthStencilView> depthView;
    ComPtr<ID3D11DepthStencilState> depthState;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11VertexShader> vs, skyVs;
    ComPtr<ID3D11PixelShader> ps, skyPs;
    ComPtr<ID3D11Buffer> meshes[4], constants;
    ComPtr<ID3D11ShaderResourceView> tex[90];
    ComPtr<ID3D11SamplerState> samplers[2];
    ComPtr<IWICImagingFactory> imaging;
    ComPtr<ID2D1Factory> d2;
    ComPtr<ID2D1RenderTarget> canvas;
    ComPtr<ID2D1Bitmap> brandMark, lakeOccurrence;
    int lakeRaster = -1;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<IDWriteFactory> write;
    map<pair<int, int>, ComPtr<IDWriteTextFormat>> fonts;
    int width = 0, height = 0;
    int active = -2, area = -2, scenario = -2, iceIdx = -2;
    bool warp = false, hasFloe = false, hasIceSupport = false, showSeaIce = true;
    // Motion changes vertex density only. Pixels, labels, roads and UI keep
    // their native resolution. The first stationary frame restores the mesh.
    static constexpr unsigned grids[] = {480, 896, 336, 544};
    vector<short> heights, datum, old, waterLevel, iceDelta;
    vector<unsigned char> wet, transitions;

    Camera camera;
    Scene args;
    Str adapter;
#include "road_strokes.h"
    void init(HWND win) {
        hwnd = win;
        check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&imaging)));
        DXGI_SWAP_CHAIN_DESC sc{};
        sc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        sc.SampleDesc.Count = 1;
        sc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sc.BufferCount = 2;
        sc.OutputWindow = win;
        sc.Windowed = true;
        sc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        auto create = [&](D3D_DRIVER_TYPE driver) {
            return D3D11CreateDeviceAndSwapChain(nullptr, driver, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                                 &level, 1, D3D11_SDK_VERSION, &sc, &chain, &device, nullptr,
                                                 &ctx);
        };
        if (FAILED(create(D3D_DRIVER_TYPE_HARDWARE))) {
            warp = true;
            check(create(D3D_DRIVER_TYPE_WARP), "Direct3D 11 unavailable");
        }
        ComPtr<IDXGIDevice> dev;
        ComPtr<IDXGIAdapter> gpu;
        ComPtr<IDXGIFactory> fx;
        check(device.As(&dev));
        ComPtr<IDXGIDevice1> pacing;
        if (SUCCEEDED(device.As(&pacing)))
            pacing->SetMaximumFrameLatency(1);
        check(dev->GetAdapter(&gpu));
        DXGI_ADAPTER_DESC desc{};
        gpu->GetDesc(&desc);
        adapter = desc.Description;
        gpu->GetParent(IID_PPV_ARGS(&fx));
        fx->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
        check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, d2.GetAddressOf()));
        check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                  reinterpret_cast<IUnknown**>(write.GetAddressOf())));
        check(device->CreateVertexShader(EarthVS, sizeof EarthVS, nullptr, &vs));
        check(device->CreatePixelShader(EarthPS, sizeof EarthPS, nullptr, &ps));
        check(device->CreateVertexShader(SkyVS, sizeof SkyVS, nullptr, &skyVs));
        check(device->CreatePixelShader(SkyPS, sizeof SkyPS, nullptr, &skyPs));
        D3D11_BUFFER_DESC bd{};
        for (int lod = 0; lod < int(size(grids)); lod++) {
            unsigned density = grids[lod];
            vector<unsigned> triangles;
            triangles.reserve(density * density * 6);
            // Reuse transformed vertices across rows while preserving the
            // exact grid, diagonal and winding at every distance.
            for (unsigned row = 0; row < density; row += 8)
                for (unsigned col = 0; col < density; col += 8)
                    for (unsigned y = row; y < min(density, row + 8); ++y)
                        for (unsigned x = col; x < min(density, col + 8); ++x) {
                            unsigned a = y * (density + 1) + x, b = a + density + 1;
                            triangles.insert(triangles.end(), {a, a + 1, b, b, a + 1, b + 1});
                        }
            bd.ByteWidth = UINT(triangles.size() * 4);
            bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
            bd.Usage = D3D11_USAGE_IMMUTABLE;
            D3D11_SUBRESOURCE_DATA sd{};
            sd.pSysMem = triangles.data();
            check(device->CreateBuffer(&bd, &sd, &meshes[lod]));
        }
        bd.ByteWidth = sizeof(Scene);
        bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        check(device->CreateBuffer(&bd, nullptr, &constants));
        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.DepthClipEnable = TRUE;
        check(device->CreateRasterizerState(&rd, &raster));
        D3D11_DEPTH_STENCIL_DESC ds{};
        ds.DepthEnable = TRUE;
        ds.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        ds.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
        check(device->CreateDepthStencilState(&ds, &depthState));
        for (int i = 0; i < 2; i++) {
            D3D11_SAMPLER_DESC s{};
            s.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
            s.AddressU = i ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;
            s.AddressV = s.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
            s.MaxLOD = D3D11_FLOAT32_MAX;
            check(device->CreateSamplerState(&s, &samplers[i]));
        }
        resize();
    }
    void drawBrand(float scale) {
        // Match the exact physical size and align to the pixel grid. Sampling
        // a large rendering at fractional positions breaks fine coast strokes.
        const auto n = UINT(clamp(lroundf(36 * scale), 16L, 256L));
        if (!brandMark || brandMark->GetPixelSize().width != n) {
            brandMark.Reset();
            const auto pixels = emblem::render(n, true);
            auto properties = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            check(canvas->CreateBitmap(D2D1::SizeU(n, n), pixels.data(), n * 4, properties, &brandMark));
        }
        float x = roundf(39 * scale - .5f * n), y = roundf(40 * scale - .5f * n);
        canvas->DrawBitmap(brandMark.Get(),
                           D2D1::RectF(x / scale, y / scale, (x + n) / scale, (y + n) / scale));
    }
    void resize() {
        RECT r{};
        GetClientRect(hwnd, &r);
        if (!device || r.right <= 0 || r.bottom <= 0 || (r.right == width && r.bottom == height))
            return;
        width = r.right;
        height = r.bottom;
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
        brush.Reset();
        brandMark.Reset();
        lakeOccurrence.Reset();
        lakeRaster = -1;
        canvas.Reset();
        back.Reset();
        target.Reset();
        depthView.Reset();
        depth.Reset();
        pickBuffer.Reset();
        check(chain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0));
        check(chain->GetBuffer(0, IID_PPV_ARGS(&back)));
        check(device->CreateRenderTargetView(back.Get(), nullptr, &target));
        D3D11_TEXTURE2D_DESC d{};
        d.Width = width;
        d.Height = height;
        d.MipLevels = 1;
        d.ArraySize = 1;
        d.SampleDesc.Count = 1;
        d.Format = DXGI_FORMAT_R32_TYPELESS;
        d.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        check(device->CreateTexture2D(&d, nullptr, &depth));
        D3D11_DEPTH_STENCIL_VIEW_DESC dd{};
        dd.Format = DXGI_FORMAT_D32_FLOAT;
        dd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        check(device->CreateDepthStencilView(depth.Get(), &dd, &depthView));
        ComPtr<IDXGISurface> surf;
        check(back.As(&surf));
        check(d2->CreateDxgiSurfaceRenderTarget(
            surf.Get(),
            RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
                                   PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96),
            &canvas));
        check(canvas->CreateSolidColorBrush(ColorF(0xffffff), &brush));
        canvas->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    void texture(int id, DXGI_FORMAT format, int w, int h, int bytes, const void* ptr, bool mip = false) {
        tex[id].Reset();
        D3D11_TEXTURE2D_DESC d{};
        d.Width = w;
        d.Height = h;
        d.Format = format;
        d.SampleDesc.Count = 1;
        d.ArraySize = 1;
        d.MipLevels = mip ? 0 : 1;
        d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        if (mip) {
            d.BindFlags |= D3D11_BIND_RENDER_TARGET;
            d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        }
        D3D11_SUBRESOURCE_DATA sub{};
        sub.pSysMem = ptr;
        sub.SysMemPitch = UINT(w * bytes);
        ComPtr<ID3D11Texture2D> t;
        check(device->CreateTexture2D(&d, mip ? nullptr : &sub, &t), "Insufficient texture memory");
        check(device->CreateShaderResourceView(t.Get(), nullptr, &tex[id]));
        if (mip) {
            ctx->UpdateSubresource(t.Get(), 0, nullptr, ptr, w * bytes, 0);
            ctx->GenerateMips(tex[id].Get());
        }
    }
    // Background page builders use the device only. Publishing views and
    // all immediate-context operations stay on the rendering thread.
    static ComPtr<ID3D11ShaderResourceView> staticTexture(ID3D11Device* gpu, int w, int h,
                                                         DXGI_FORMAT format, UINT bytes, const void* data) {
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = w;
        desc.Height = h;
        desc.ArraySize = desc.MipLevels = desc.SampleDesc.Count = 1;
        desc.Format = format;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        D3D11_SUBRESOURCE_DATA payload{data, w * bytes, 0};
        ComPtr<ID3D11Texture2D> texture;
        ComPtr<ID3D11ShaderResourceView> view;
        check(gpu->CreateTexture2D(&desc, &payload, &texture), "Insufficient terrain memory");
        check(gpu->CreateShaderResourceView(texture.Get(), nullptr, &view));
        return view;
    }
#include "landscape.h"
#include "hydrology.h"
#include "drainage.h"
#include "margins.h"
#include "river_history.h"
    void load() {
        heights = binary<short>(L"earth.i16", 14400 * 7200);
        texture(0, DXGI_FORMAT_R16_SNORM, 14400, 7200, 2, heights.data());
        wet = binary<unsigned char>(L"waterways/waterways.u8", 14400 * 7200);
        buildMarineSupport();
        texture(1, DXGI_FORMAT_R8_UNORM, 14400, 7200, 1, marine.data());
        transitions = binary<unsigned char>(L"changes.u8", 10797 * 5400);
        vector<unsigned> support(transitions.size());
        for (size_t i = 0; i < support.size(); i++)
            for (unsigned j = 0; j < 4; j++) {
                int k = (transitions[i] >> (j * 2)) & 3;
                support[i] |= (k == 1 ? 127u : k == 2 ? 129u : 0u) << (j * 8);
            }
        texture(2, DXGI_FORMAT_R8G8B8A8_SNORM, 10797, 5400, 4, support.data());
        waterLevel = binary<short>(L"rsl.i16", 1800 * 901 * 4);
        texture(3, DXGI_FORMAT_R16G16B16A16_SNORM, 1800, 901, 8, waterLevel.data());
        shore = binary<signed char>(L"waterways/distance.i8", 14400 * 7200);
        texture(4, DXGI_FORMAT_R8_SNORM, 14400, 7200, 1, shore.data());
        if (fs::exists(dataRoot / L"waterways/rivers.u8")) {
            auto flow = binary<unsigned char>(L"waterways/rivers.u8", 14400 * 7200);
            texture(5, DXGI_FORMAT_R8_UNORM, 14400, 7200, 1, flow.data());
        }
        loadEnvironment();
        loadHydrology();
        loadDrainage();
        readHistory();
        setupChannels();
        loadMargins();
        fineSea = fs::exists(dataRoot / L"relief/15_15_45.i16");
        worldSea = fs::exists(dataRoot / L"relief/30_0_0.i16");
    }
#include "studies.h"
    void updateRegion() {
        auto& t = state.camera;
        selectPhases();
        updateStudies();
        updateCoasts();
        updateWater();
        int a = t.dist > 530000                   ? 0
                : hasBay && visible(mobileBox)    ? 1
                : hasPlain && visible(ravennaBox) ? 2
                                                  : 0;
        int v = state.historyIndex(a);
        if (a != area || v != scenario) {
            area = a;
            scenario = v;
            datum.clear();
            old.clear();
            tex[9].Reset();
            tex[10].Reset();
            if (area) {
                int w = a == 1 ? 441 : 2000, h = a == 1 ? 251 : 1080;
                static Str mobile[] = {L"rs", L"mp", L"ph", L"mp_ph"};
                static Str plains[] = {L"modern", L"bronze", L"roman"};
                Str stem = a == 1 ? L"history/mobile-" : L"history/ravenna-";
                Str* names = a == 1 ? mobile : plains;
                datum = binary<short>(stem + names[0] + L".i16", w * h);
                old = v ? binary<short>(stem + names[v] + L".i16", w * h) : datum;
                // A missing neighbour must never contribute its sentinel
                // as a height. Both epochs use the same interpolation weights.
                vector<short> surfaces(old.size() * 2);
                vector<unsigned char> support(old.size());
                for (size_t i = 0; i < old.size(); ++i) {
                    if (old[i] == -32768 || datum[i] == -32768) continue;
                    surfaces[2 * i] = old[i];
                    surfaces[2 * i + 1] = datum[i];
                    support[i] = 255;
                }
                texture(9, DXGI_FORMAT_R16G16_SNORM, w, h, 4, surfaces.data());
                texture(10, DXGI_FORMAT_R8_UNORM, w, h, 1, support.data());
            }
        }
        int next = hasIce && (visible(iceBox) || t.dist > 2000000)
                       ? clamp(int(round((2000 - state.year - (state.year < 0 ? 1 : 0)) / 50.)), 30, 60)
                       : -1;
        if (next != iceIdx) {
            iceIdx = next;
            iceDelta.clear();
            tex[11].Reset();
            Str file = L"ice/" + to_wstring(next * 50) + L".i16";
            if (next >= 0 && fs::exists(dataRoot / file)) {
                iceDelta = binary<short>(file, 650 * 250);
                texture(11, DXGI_FORMAT_R16_SNORM, 650, 250, 2, iceDelta.data());
            }
        }
    }
    // Shore distance refers to either sea or lake. Only explicit ocean
    // neighbours may supply a marine datum. Keep original classes intact.
    vector<unsigned char> marine;
    void buildMarineSupport() {
        constexpr int W = 14400, H = 7200, N = W * H;
        auto distance = [&](int source) {
            vector<unsigned char> d(N, 6);
            vector<int> front, next;
            for (int i = 0; i < N; ++i) {
                if (wet[i] != source)
                    continue;
                d[i] = 0;
                if (i < W || i >= N - W || i % W == 0 || i % W == W - 1 || wet[i - 1] != source ||
                    wet[i + 1] != source || wet[i - W] != source || wet[i + W] != source ||
                    wet[i + W - 1] != source || wet[i + W + 1] != source || wet[i - W - 1] != source ||
                    wet[i - W + 1] != source)
                    front.push_back(i);
            }
            for (int r = 1; r <= 5; ++r) {
                next.clear();
                for (int i : front) {
                    int x = i % W;
                    for (int k = i - W; k <= i + W; k += W) {
                        if (k < 0 || k >= N)
                            continue;
                        for (int t : {k + (x ? -1 : W - 1), k, k + (x == W - 1 ? 1 - W : 1)}) {
                            if (d[t] <= r)
                                continue;
                            d[t] = (unsigned char)r;
                            next.push_back(t);
                        }
                    }
                }
                next.swap(front);
            }
            return d;
        };
        marine = distance(1);
        auto lakes = distance(2);
        // Keep an appearance-only distance field on the marine side of lake contacts.
        // The bathymetry, shoreline, sea fraction and original classifications never change.
        if (fs::exists(researchRoot / L"marine-context.rgba")) {
            vector<unsigned char> edge(W * H / 4);
            for (int j = 0; j < H; j += 2)
                for (int i = 0; i < W; i += 2) {
                    int k = j * W + i;
                    int d = lakes[k] + lakes[k + 1] + lakes[k + W] + lakes[k + W + 1];
                    edge[(j / 2) * (W / 2) + i / 2] = static_cast<unsigned char>((24 - d) * 255 / 24);
                }
            texture(87, DXGI_FORMAT_R8_UNORM, W / 2, H / 2, 1, edge.data());
        }
        for (int k = 0; k < N; ++k) {
            int sea = marine[k], strength = min(255, 85 * (6 - sea));
            marine[k] = (unsigned char)(sea > lakes[k] ? 0 : sea == lakes[k] ? (strength + 1) / 2 : strength);
        }
    }
    double marineAt(double x, double y) const {
        double u = (180 + x) * 40 - .5, v = (90 - y) * 40 - .5;
        int i = (int)floor(u), j = (int)floor(v);
        auto at = [&](int a, int b) { return marine[clamp(b, 0, 7199) * 14400 + (a + 14400) % 14400] / 255.; };
        return lerp(lerp(at(i, j), at(i + 1, j), u - i), lerp(at(i, j + 1), at(i + 1, j + 1), u - i), v - j);
    }
    double relativeSea(double x, double y) const {
        double u = (180 + x) * 5, v = (90 - y) * 5;
        int i = (int)u, j = (int)v;
        double fx = u - i, fy = v - j;
        auto at = [&](int a, int b) {
            return waterLevel[4 * (clamp(b, 0, 900) * 1800 + (a + 1800) % 1800) + state.frame()] * .01;
        };
        return lerp(lerp(at(i, j), at(i + 1, j), fx), lerp(at(i, j + 1), at(i + 1, j + 1), fx), fy);
    }
    int difference(double x, double y) const {
        int i = int((180 + x) * 30), j = int((90 - y) * 30);
        return i < 0 || j < 0 || i >= 10797 || j >= 5400
                   ? 0
                   : (transitions[j * 10797 + i] >> (2 * state.frame())) & 3;
    }
    double heightAt(double x, double y, int reference = -1, int* surfaceType = nullptr) const {
        int i = globalBox.index(x, y, 14400, 7200);
        double z = heights[i];
        bool modern = reference == 1;
        double coast = field(shore, globalBox, x, y, 14400, 7200);
        if (relief.includes(x, y)) {
            auto h = relief.z[relief.cell(x, y)];
            if (h != -32768)
                z = h * .5;
        }
        double marineWeight = marineAt(x, y);
        coast = lakeShore(x, y, coast, marineWeight);
        bool inland = marineWeight < .5;
        int water = coast < 0 ? (inland ? 2 : 1) : 0;
        double level = lerp(z, modern ? 0. : relativeSea(x, y), marineWeight);
        int d = difference(x, y);
        if (!modern && d && !inland && abs(z - level) < 12)
            water = d == 1;
        if (relief.includes(x, y) && abs(y) > 59 && !inland && abs(coast) < 44)
            water = z < level;
        if (basin.includes(x, y)) {
            int k = basin.cell(x, y);
            if (basin.z[k] != -32768) {
                double margin = clamp((basin.support[k] / 255. - .1) / .9, 0., 1.);
                double blend = margin * margin * (3 - 2 * margin) * edge(basin.bounds, basin.longitude(x), y);
                z = lerp(z, basin.z[k] * .2, blend);
                if (inland)
                    level = lerp(z, modern ? 0. : relativeSea(x, y), marineWeight);
                if (blend > .5 && !inland && abs(coast) < 127)
                    water = basin.shore[k] < 0;
            }
        }
        for (int slot = int(patches.size()) - 1; slot >= 0; --slot) {
            auto& page = studies[slot];
            auto& p = patches[slot];
            if (page.weight <= 0 || !p.box.contains(x, y))
                continue;
            int k = p.box.index(x, y, p.w, p.h);
            double f = edge(p.box, x, y) * page.weight;
            if (!page.z.empty())
                z = lerp(z, page.z[k] * p.unit, f);
            if (!page.edge.empty()) {
                double local = modern && !page.flags.empty() && p.file != L"nile" && p.file != L"canopic"
                                   ? (page.flags[k] & 255 ? -.5 : .5)
                                   : field(page.edge, p.box, x, y, p.w, p.h) * (10.58 / 127.);
                coast = lerp(coast, local * 127. / 4., f);
                water = coast < 0 ? (inland && !page.version ? 2 : 1) : 0;
                level = inland && !page.version ? z : modern ? 0 : relativeSea(x, y);
            }
        }
        if (area) {
            Box box = area == 1 ? mobileBox : ravennaBox;
            if (box.contains(x, y)) {
                int j = area == 1 ? box.index(x, y, 441, 251) : box.index(x, y, 2000, 1080);
                if (old[j] != -32768 && datum[j] != -32768) {
                    z = (modern ? datum : old)[j] * .01;
                    level = 0;
                    water = area == 1 && z < 0;
                }
            }
        }
        if (!modern && kameniBox.contains(x, y)) {
            bool remnant =
                state.year > 47 && x < 25.3857 && y < 36.4025 && (detailAt(x, y) >= 0 || basin.includes(x, y));
            water = !remnant || z <= 42;
            level = relativeSea(x, y);
            double a = clamp((z - 42.) / 34., 0., 1.);
            if (!water)
                z *= a * a * (3. - 2. * a);
        }
        if (!modern && !iceDelta.empty() && iceBox.contains(x, y) && !water) {
            auto ease = [](double x) {
                x = clamp(x, 0., 1.);
                return x * x * (3. - 2. * x);
            };
            double weight = ease(coast * 4. / 127. / 3.1) * ease(z / 435.);
            z += field(iceDelta, iceBox, x, y, 650, 250) * .1 * weight;
        }
        if (!modern)
            sampleHydrology(x, y, z, water, level);
        if (!modern) {
            double bedZ = 0;
            int id = lakeAt(x, y, bedZ);
            if (id >= 0 && !historicalLakes[id].unknown()) {
                level = historicalLakes[id].level;
                z = bedZ;
                water = !historicalLakes[id].exposed && z <= level + .001 ? 2 : 0;
            }
        }
        if (!modern && water != 1 && formerBay(x, y)) {
            water = 1;
            level = relativeSea(x, y);
        }
        if (reference == -1)
            dateSurface(x, y, z, water);
        if (surfaceType)
            *surfaceType = water;
        return water && water != 3 ? level : z;
    }
#include "section_sample.h"
    ID3D11Query *beginGPU = nullptr, *endGPU = nullptr;
    double regionElapsed = 0, riverElapsed = 0;
    bool probeCoverage = false;
    void draw(double offset) {
        double start = beginGPU ? timeNow() : 0;
        updateRegion();
        previewDepth = cameraInMotion || studiesPending || coastsPending;
        if (beginGPU)
            regionElapsed = timeNow() - start;
        auto& t = state.camera;
        // Keep one reference frame through time, except to prevent a very close
        // observer from going below a rising local surface.
        double focus = max(heightAt(t.x, t.y, 1) * state.gain,
                           heightAt(t.x, t.y) * state.gain - t.dist * cos(t.tilt * Rad) * .72);
        camera.setup(t, focus, width, height, offset);
        // Close views concentrate vertices near the target while outer rings reach the horizon.
        double k = clamp(log(2.0 * Earth / t.dist) + 2.3, 1., 14.);
        double scale = 1.2 / (exp(k) - 1);
        int lod = (cameraInMotion ? 2 : 0) + (t.dist < 1800000 ? 1 : 0);
        unsigned density = grids[lod];
        args = {};
        lakeConstants();
        if (beginGPU)
            start = timeNow();
        pageDrainage();
        if (beginGPU) {
            riverElapsed = timeNow() - start;
            ctx->End(beginGPU);
        }
        args.eye = {camera.eye, max(.2, t.dist * .0002)};
        args.right = {camera.right, camera.aspect};
        args.up = {camera.up, camera.angle};
        args.look = {camera.look, offset};
        args.center = {t.x, t.y, sin(t.y * Rad), cos(t.y * Rad)};
        args.grid = {k, scale, state.gain, t.dist};
        args.dates = {double(state.year), double(state.frame()), double(state.direct),
                      double(state.material == State::Roads ? 1 : state.material)};
        args.region = {-180, -90, 180, 90};
        for (int i = 0; i < int(patches.size()); ++i) {
            auto& p = patches[i];
            auto& r = studies[i];
            if (r.weight <= 0)
                continue;
            args.studyBox[i] = {p.box.w, p.box.s, p.box.e, p.box.n};
            args.studyInfo[i] = {r.weight, p.unit * 32767.,
                                 p.file == L"nile" || p.file == L"canopic" ? 2.
                                 : p.mask                                  ? 1.
                                                                           : -1.,
                                 double(r.version)};
        }
        if (lightingGrid >= 0) {
            args.region = args.studyBox[lightingGrid];
            args.local = args.studyInfo[lightingGrid];
        }
        args.history = {double(area), double(scenario), double(scenario > 0), 0};
        args.ice = {double(!iceDelta.empty()), double(iceIdx), 3276.7, double(!surround.empty())};
        args.environment = {state.climateFrame(), state.forestFrame(), double(climateReady), double(hasWarm)};
        args.relief = relief.box();
        args.basin = basin.box();
        args.lakeBox = {margins.box.w, margins.box.s, margins.box.e, margins.box.n};
        args.lakeArgs = {margins.weight, hasFloe ? (state.march ? 1. : -1.) : 0., double(hasIceSupport),
                         double(probeCoverage)};
        args.options = {double(relief.side), double(basin.side), double(tex[5] != nullptr), double(state.bp())};
        args.water = {double(seaAge), levelNow(), double(!survey.empty()), plateauLevel()};
        args.window = {double(width), double(height), double(density), 0};
        args.window.w = float(state.contourMetres);
        auto controls = state.themeSettings();
        args.themeSettings = {controls[0], controls[1], controls[2], controls[3]};
        const auto display = surfaceLayers();
        args.overlays = {double(seaIceVisible()), double(display.snow), double(display.vegetation),
                         double(display.highlight)};
        args.overlayLines = {display.contours && state.material != 4 ? double(overlayPitch()) : 0.,
                             display.isobaths ? double(overlayPitch()) : 0.,
                             double(display.highlight && drainageVisible() && tex[89].Get() != nullptr), 0.};
        ctx->UpdateSubresource(constants.Get(), 0, nullptr, &args, 0, 0);
        ctx->OMSetRenderTargets(1, target.GetAddressOf(), depthView.Get());
        ctx->ClearDepthStencilView(depthView.Get(), D3D11_CLEAR_DEPTH, 0, 0);
        ctx->OMSetDepthStencilState(depthState.Get(), 0);
        D3D11_VIEWPORT vp{0, 0, (float)width, (float)height, 0, 1};
        ctx->RSSetViewports(1, &vp);
        ctx->RSSetState(raster.Get());
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->VSSetShader(skyVs.Get(), nullptr, 0);
        ctx->PSSetShader(skyPs.Get(), nullptr, 0);
        ctx->Draw(3, 0);
        ID3D11ShaderResourceView* views[85];
        for (int i = 0; i < 77; i++)
            views[i] = tex[i].Get();
        ID3D11SamplerState* states[] = {samplers[0].Get(), samplers[1].Get()};
        ctx->PSSetSamplers(0, 2, states);
        ctx->VSSetSamplers(0, 2, states);
        int first = min(5, int(state.forestFrame()));
        views[18] = tex[18 + first].Get();
        views[19] = tex[19 + first].Get();
        views[77] = tex[(hasIceSupport ? 83 : 77) + int(state.march)].Get();
        views[79] = tex[81 + int(state.march)].Get();
        views[80] = tex[85].Get();
        views[78] = tex[79 + int(state.march)].Get();
        views[81] = tex[86].Get();
        views[82] = tex[87].Get();
        views[83] = tex[88].Get();
        views[84] = tex[89].Get();
        ctx->VSSetShaderResources(0, 85, views);
        ctx->PSSetShaderResources(0, 85, views);
        ctx->IASetIndexBuffer(meshes[lod].Get(), DXGI_FORMAT_R32_UINT, 0);
        ctx->VSSetShader(vs.Get(), nullptr, 0);
        ctx->PSSetShader(ps.Get(), nullptr, 0);
        ctx->DrawIndexed(density * density * 6, 0, 0);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
        if (endGPU)
            ctx->End(endGPU);
        // Start shading while the CPU clips and projects overlay geometry.
        // Flush submits queued work without waiting for the GPU to finish.
        if (cameraInMotion)
            ctx->Flush();
        canvas->BeginDraw();
    }
    vector<unsigned> readback(bool isDepth) {
        ID3D11Texture2D* from = isDepth ? depth.Get() : back.Get();
        D3D11_TEXTURE2D_DESC d{};
        from->GetDesc(&d);
        d.BindFlags = 0;
        d.MiscFlags = 0;
        d.Usage = D3D11_USAGE_STAGING;
        d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        ComPtr<ID3D11Texture2D> buf;
        check(device->CreateTexture2D(&d, nullptr, &buf));
        ctx->CopyResource(buf.Get(), from);
        D3D11_MAPPED_SUBRESOURCE m{};
        check(ctx->Map(buf.Get(), 0, D3D11_MAP_READ, 0, &m));
        vector<unsigned> output(size_t(width) * height);
        for (int j = 0; j < height; j++)
            memcpy(output.data() + width * j, (char*)m.pData + m.RowPitch * j, width * 4);
        ctx->Unmap(buf.Get(), 0);
        return output;
    }
    bool pick(int x, int y, double& lon, double& lat) {
        if (x < 0 || x >= width || y < 0 || y >= height)
            return false;
        // An immediate click can arrive before the settle timer. Resolve
        // depth on the final mesh. D3D11 requires a full depth copy, but
        // reuse staging storage and only read the requested texel on the CPU.
        if (previewDepth) {
            cameraInMotion = false;
            draw(camera.offset);
            check(canvas->EndDraw());
        }
        if (!pickBuffer) {
            D3D11_TEXTURE2D_DESC desc{};
            depth->GetDesc(&desc);
            desc.BindFlags = 0;
            desc.Usage = D3D11_USAGE_STAGING;
            desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            check(device->CreateTexture2D(&desc, nullptr, &pickBuffer));
        }
        ctx->CopyResource(pickBuffer.Get(), depth.Get());
        D3D11_MAPPED_SUBRESOURCE mapped{};
        check(ctx->Map(pickBuffer.Get(), 0, D3D11_MAP_READ, 0, &mapped));
        float d;
        auto row = static_cast<const char*>(mapped.pData) + size_t(y) * mapped.RowPitch;
        memcpy(&d, row + x * sizeof(d), sizeof(d));
        ctx->Unmap(pickBuffer.Get(), 0);
        if (!(d > 0 && d <= 1))
            return false;
        double dist = args.eye.w / d;
        auto& a = camera;
        V3 ray = a.look + a.right * ((2 * (x + .5) / width - 1 - a.offset) * a.aspect * a.angle) +
                 a.up * ((1 - 2 * (y + .5) / height) * a.angle);
        V3 p = a.eye + ray * dist + V3{0, 0, Earth};
        double l = a.lat * Rad;
        lon = fmod(a.lon + atan2(p.x, p.z * cos(l) - p.y * sin(l)) / Rad + 540., 360.) - 180;
        lat = asin(clamp((p.y * cos(l) + p.z * sin(l)) / p.length(), -1., 1.)) / Rad;
        return true;
    }
    void capture(fs::path file) {
        auto pixels = readback(false);
        for (auto& a : pixels)
            a |= 0xff000000;
        ComPtr<IWICStream> stream;
        check(imaging->CreateStream(&stream));
        check(stream->InitializeFromFilename(file.c_str(), GENERIC_WRITE));
        ComPtr<IWICBitmapEncoder> e;
        check(imaging->CreateEncoder(GUID_ContainerFormatPng, nullptr, &e));
        check(e->Initialize(stream.Get(), WICBitmapEncoderNoCache));
        ComPtr<IWICBitmapFrameEncode> frame;
        check(e->CreateNewFrame(&frame, nullptr));
        check(frame->Initialize(nullptr));
        frame->SetSize(width, height);
        WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
        check(frame->SetPixelFormat(&fmt));
        check(frame->WritePixels(height, 4 * width, 4 * width * height, (BYTE*)pixels.data()));
        check(frame->Commit());
        check(e->Commit());
    }
};
Renderer gfx;
