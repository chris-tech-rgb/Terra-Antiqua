// The macrocell colours are display endmembers. Decode each biome before any
// spatial or temporal interpolation so an intermediate class cannot appear.
static constexpr unsigned colour[29] = {
    0x887c5b, 0x17402b, 0x26522f, 0x506332, 0x325732, 0x234632, 0x345435, 0x36583c, 0x28483b, 0x3a5542,
    0x2d4a3f, 0x526649, 0x808044, 0x9d834c, 0x978053, 0x70703d, 0x718044, 0x606947, 0x7c7b51, 0x828c44,
    0x97915c, 0xcaa576, 0x858263, 0x898669, 0x89866d, 0x9b9886, 0xaca899, 0x998569, 0xe5eff4};
struct Mosaic {
    int x = 999, y = 999, seconds = 0, side = 0;
    Box bounds{};
    vector<short> z;
    vector<unsigned char> support;
    vector<signed char> shore;
    double longitude(double lon) const {
        double offset = lon - x;
        return offset > 180 ? lon - 360 : offset < -180 ? lon + 360 : lon;
    }
    bool includes(double lon, double lat) const { return side && bounds.contains(longitude(lon), lat); }
    int cell(double lon, double lat) const { return bounds.index(longitude(lon), lat, side, side); }
    V4 box() const { return side ? V4{bounds.w, bounds.s, bounds.e, bounds.n} : V4{}; }
} relief, basin;
vector<signed char> shore;
vector<unsigned> biome[3];
vector<unsigned char> forest[7], climateCoverage;
vector<short> climate[3];
vector<unsigned char> polar[4], marineGap, shelfSupport;
vector<unsigned char> marineContext, marineTrace;
// Use exactly the four spatial taps of the material, retaining gaps and
// trace signals which would otherwise be indistinguishable from open water.
struct MarineReading {
    double secondary = 0, nearby = 0, missing = 0, footprint = 0;
    bool trace = false;
};
MarineReading provenance(double x, double y) const {
    MarineReading r;
    if (marineContext.empty())
        return r;
    double u = 179.5 + x, v = 89.5 - y, age = state.climateFrame();
    int i = int(floor(u)), j = int(floor(v)), k = min(2, int(age));
    for (int dx : {0, 1})
        for (int dy : {0, 1}) {
            double w = (dx ? u - i : 1 - u + i) * (dy ? v - j : 1 - v + j);
            if (w <= 1e-8)
                continue;
            int cell = clamp(j + dy, 0, 179) * 360 + (i + dx + 360) % 360;
            auto p = marineContext.data() + cell * 4;
            r.secondary += p[0] * w / 255.;
            r.nearby += p[1] * w / 255.;
            r.missing += p[2] * w / 255.;
            r.footprint += p[3] * w / 255.;
            int bits = marineTrace[cell] >> (k + (state.march ? 0 : 4));
            r.trace |= ((bits & 1) && age < k + 1) || ((bits & 2) && age > k);
        }
    return r;
}
bool iceUnsupported(double x, double y) const {
    if (marineGap.empty())
        return false;
    return marineGap[clamp(int(90 - y), 0, 179) * 360 + clamp(int(180 + x), 0, 359)] != 0;
}
bool shelfAt(double x, double y) const {
    return y < -60 && !shelfSupport.empty() &&
           shelfSupport[clamp(int((-60 - y) * 4), 0, 119) * 1440 + clamp(int((x + 180) * 4), 0, 1439)] >= 64;
}
bool climateReady = false, hasWarm = false;
double packAt(double x, double y, bool sea) const {
    const auto& data = polar[(sea ? 0 : 2) + int(state.march)];
    double u = 179.5 + x, v = 89.5 - y, age = state.climateFrame();
    int i = int(floor(u)), j = int(floor(v)), k = min(2, int(age));
    auto at = [&](int a, int b) {
        int c = 4 * (clamp(b, 0, 179) * 360 + (a + 360) % 360) + k;
        return lerp(double(data[c]), double(data[c + 1]), age - k) / 255.;
    };
    return lerp(lerp(at(i, j), at(i + 1, j), u - i), lerp(at(i, j + 1), at(i + 1, j + 1), u - i), v - j);
}

// Reconstruct an interface from binary support. Each crossing is halfway
// between unlike centres. Two chamfer sweeps extend signed distances, followed
// by a local kernel that rounds corners. No interpolation of class IDs.
static vector<signed char> contour(vector<unsigned char> wet, int width, int height) {
    int n = width * height;
    vector<unsigned char> d(n, 54);
    for (int j = 1; j < height - 1; j++)
        for (int i = j * width + 1; i < (j + 1) * width - 1; i++) {
            if (wet[i] != wet[i - 1] || wet[i] != wet[i + 1] || wet[i] != wet[i - width] ||
                wet[i] != wet[i + width])
                d[i] = 3;
            else
                d[i] = (unsigned char)min(
                    {54, d[i - 1] + 6, d[i - width] + 6, d[i - width - 1] + 8, d[i - width + 1] + 8});
        }
    for (int j = height - 2; j > 0; j--)
        for (int i = (j + 1) * width - 2; i > j * width; i--)
            d[i] = (unsigned char)min(
                {int(d[i]), d[i + 1] + 6, d[i + width] + 6, d[i + width - 1] + 8, d[i + width + 1] + 8});
    vector<signed char> distance(n);
    for (int i = 0; i < n; i++)
        distance[i] = (signed char)((wet[i] ? -2 : 2) * d[i]);
    vector<signed char> smooth = distance;
    for (int j = 1; j < height - 1; j++)
        for (int i = j * width + 1; i < (j + 1) * width - 1; i++)
            if (d[i] < 54) {
                int v = 8 * distance[i] +
                        2 * (distance[i - 1] + distance[i + 1] + distance[i - width] + distance[i + width]) +
                        distance[i - width - 1] + distance[i - width + 1] + distance[i + width - 1] +
                        distance[i + width + 1];
                smooth[i] = (signed char)(v / 20);
            }
    return smooth;
}

void loadEnvironment() {
    for (int i = 0; i < 3; i++) {
        biome[i] = binary<unsigned>(L"vegetation/biome-" + to_wstring(3000 - i * 1000) + L".rgba", 720 * 360);
        auto values = biome[i];
        for (auto& cell : values) {
            unsigned id = cell & 255;
            ensure(id < 29, "Unexpected BIOME4 class");
            unsigned c = colour[id];
            double leaf = double((cell >> 8) & 255) / 255, productivity = double((cell >> 16) & 255) / 255;
            double factor = clamp(1.08 - .28 * leaf - .11 * productivity, .77, 1.1);
            if (id >= 27)
                factor = 1;
            auto channel = [&](int shift) { return unsigned(min(255., double((c >> shift) & 255) * factor)); };
            cell = channel(16) | (channel(8) << 8) | (channel(0) << 16) |
                   (id ? unsigned(1 + 254 * leaf) << 24 : 0);
        }
        // BIOME4 ice cells are large climate-model support areas. Infer a
        // substrate from adjacent decoded land colours, then let seasonal
        // temperature and local relief control visible snow independently.
        vector<int> unknown;
        for (int j = 0; j < int(values.size()); ++j)
            if ((biome[i][j] & 255) == 28) {
                unknown.push_back(j);
                values[j] = 0;
            }
        for (int step = 0; step < 12 && !unknown.empty(); ++step) {
            auto prev = values;
            for (int j : unknown) {
                int rgb[3]{}, count = 0;
                for (int dy = -1; dy <= 1; ++dy) {
                    int y = j / 720 + dy;
                    if (y < 0 || y >= 360)
                        continue;
                    for (int dx = -1; dx <= 1; ++dx) {
                        auto pixel = prev[720 * y + (j % 720 + dx + 720) % 720];
                        if (!(pixel >> 24))
                            continue;
                        for (int c = 0; c < 3; ++c)
                            rgb[c] += (pixel >> (8 * c)) & 255;
                        ++count;
                    }
                }
                if (count) {
                    values[j] = 1u << 24;
                    for (int c = 0; c < 3; ++c)
                        values[j] |= (rgb[c] / count) << (8 * c);
                }
            }
        }
        texture(15 + i, DXGI_FORMAT_R8G8B8A8_UNORM, 720, 360, 4, values.data());
    }
    // Three categorical snapshots. The padded cells used in natural
    // shading have alpha zero and are excluded from quantitative maps.
    vector<unsigned> classes(720 * 360);
    for (int i = 0; i < 3; ++i)
        for (size_t j = 0; j < classes.size(); ++j)
            if (biome[i][j] >> 24)
                classes[j] |= (biome[i][j] & 255) << (8 * i);
    texture(37, DXGI_FORMAT_R8G8B8A8_UINT, 720, 360, 4, classes.data());
    for (int i = 0; i < 7; i++) {
        forest[i] =
            binary<unsigned char>(L"vegetation/forest-" + to_wstring(3000 - i * 250) + L".u8", 648 * 510);
        vector<unsigned short> values(648 * 510);
        for (size_t j = 0; j < values.size(); j++)
            values[j] = forest[i][j] == 255 ? 0 : 0xff00 | forest[i][j];
        texture(18 + i, DXGI_FORMAT_R8G8_UNORM, 648, 510, 2, values.data());
    }
    const wchar_t* pack[] = {L"ice-september.rgba", L"ice-march.rgba", L"snow-september.rgba",
                             L"snow-march.rgba"};
    hasFloe =
        all_of(begin(pack), end(pack), [](const wchar_t* file) { return fs::exists(researchRoot / file); });
    if (hasFloe)
        for (int i = 0; i < 4; i++) {
            polar[i] = binary<unsigned char>((researchRoot / pack[i]).wstring(), 360 * 180 * 4);
            texture(77 + i, DXGI_FORMAT_R8G8B8A8_UNORM, 360, 180, 4, polar[i].data());
        }
    const wchar_t* supportFiles[] = {L"snow-light-september.rgba", L"snow-light-march.rgba",
                                     L"near-ice-september.rgba",   L"near-ice-march.rgba",
                                     L"shelf-support.u8",          L"marine-gap.u8"};
    hasIceSupport = hasFloe && all_of(begin(supportFiles), end(supportFiles),
                                      [](auto file) { return fs::exists(researchRoot / file); });
    if (hasIceSupport) {
        for (int k = 0; k < 4; k++) {
            auto input = binary<unsigned char>((researchRoot / supportFiles[k]).wstring(), 360 * 180 * 4);
            texture(81 + k, DXGI_FORMAT_R8G8B8A8_UNORM, 360, 180, 4, input.data());
        }
        shelfSupport = binary<unsigned char>((researchRoot / supportFiles[4]).wstring(), 1440 * 120);
        marineGap = binary<unsigned char>((researchRoot / supportFiles[5]).wstring(), 360 * 180);
        texture(85, DXGI_FORMAT_R8_UNORM, 1440, 120, 1, shelfSupport.data());
        if (fs::exists(researchRoot / L"marine-context.rgba")) {
            marineContext =
                binary<unsigned char>((researchRoot / L"marine-context.rgba").wstring(), 360 * 180 * 4);
            marineTrace = binary<unsigned char>((researchRoot / L"marine-trace.u8").wstring(), 360 * 180);
            texture(86, DXGI_FORMAT_R8G8B8A8_UNORM, 360, 180, 4, marineContext.data());
        }
    }
    climateReady = fs::exists(dataRoot / L"climate/temperature.i16") &&
                   fs::exists(dataRoot / L"climate/precipitation.i16");
    hasWarm = climateReady && fs::exists(dataRoot / L"climate/warmest.i16");
    if (climateReady) {
        const wchar_t* fields[] = {L"temperature", L"precipitation", L"warmest"};
        for (int i = 0; i < (hasWarm ? 3 : 2); i++) {
            climate[i] = binary<short>(L"climate/" + Str(fields[i]) + L".i16", 4320 * 2160 * 4);
            // The precipitation grid pads three columns across the dateline.
            // Bridge only these display samples, for all four time slices.
            // The source coverage and the shared thematic mask stay intact.
            if (i == 1)
                for (int y = 0; y < 2160; ++y) {
                    auto row = climate[i].data() + y * 4320 * 4;
                    for (int c = 0; c < 4; ++c) {
                        int west = row[4317 * 4 + c], east = row[4 + c];
                        row[4318 * 4 + c] = short((3 * west + east + 2) / 4);
                        row[4319 * 4 + c] = short((west + east + 1) / 2);
                        row[c] = short((west + 3 * east + 2) / 4);
                    }
                }
            texture(12 + i, DXGI_FORMAT_R16G16B16A16_SNORM, 4320, 2160, 8, climate[i].data());
        }
        climateCoverage = binary<unsigned char>(L"climate/coverage.u8", 4320 * 2160);
        // Low-frequency terrain at the climate sample scale. Only the local
        // height residual is used to adjust climate for the snow appearance.
        vector<short> background(4320 * 2160 * 2);
        for (int j = 0; j < 2160; ++j)
            for (int i = 0; i < 4320; ++i) {
                int k = j * 4320 + i, total = 0, n = 0;
                for (int y = (j * 10 + 1) / 3; y < ((j + 1) * 10 + 1) / 3; ++y)
                    for (int x = (i * 10 + 1) / 3; x < ((i + 1) * 10 + 1) / 3; ++x) {
                        total += max(0, int(heights[y * 14400 + x]));
                        ++n;
                    }
                background[2 * k] = short(total / n);
                background[2 * k + 1] = climateCoverage[k] == 15 ? 32767 : 0;
            }
        texture(33, DXGI_FORMAT_R16G16_SNORM, 4320, 2160, 4, background.data());
    }
}

// One resident 4-degree page and its last displaced one-degree strip.
// The strip costs at most 1200 * 4800 * 4 bytes across all three planes.
// Keep the active footprint separate so a zoom excursion can hide the page
// without losing the samples, masks or GPU resources for the return trip.
static constexpr int basinTile = 1200, basinSize = 4 * basinTile;
Mosaic basinStrip;
int basinX = 999, basinY = 999;
map<pair<int, int>, bool> basinFiles;

template <class T> static void shiftBasin(vector<T>& plane, vector<T>& strip, int dx, int dy, bool reverse) {
    constexpr int n = basinTile, side = basinSize;
    if (abs(dx) + abs(dy) == 1) {
        // Slide four rows (or columns) of tiles as independent scanlines.
        // Save the departing edge before overwriting it. On an immediate
        // reversal the incoming edge is already complete, including masks.
        strip.resize(n * side);
        T incoming[side];
        int count = dx ? n : side, step = dx ? n : n * side;
        bool forward = dx + dy > 0;
        int stride = forward ? step : -step;
        for (int j = 0; j < (dx ? side : n); ++j) {
            auto start = plane.data() + j * side + (forward ? 0 : 3 * step);
            auto saved = strip.data() + j * count;
            if (reverse)
                memcpy(incoming, saved, count * sizeof(T));
            memcpy(saved, start, count * sizeof(T));
            for (int k = 0; k < 3; ++k)
                memcpy(start + k * stride, start + (k + 1) * stride, count * sizeof(T));
            if (reverse)
                memcpy(start + 3 * stride, incoming, count * sizeof(T));
        }
    } else {
        // A diagonal or larger move can still retain the overlap in place.
        int w = side - abs(dx) * n, h = side - abs(dy) * n;
        for (int j = 0; j < h; ++j) {
            int y = dy < 0 ? side - 1 - j : j;
            auto dest = plane.data() + y * side + max(0, -dx * n);
            memmove(dest, dest + (dy * side + dx) * n, w * sizeof(T));
        }
    }
}

// Support saturates after 28 cardinal steps (29 * 9 > 255). The chamfer
// reaches at most eight steps (3 + 9 * 6 > 54), plus one neighbour for
// detecting the seed and one for smoothing. A halo wider than both radii
// lets each block reproduce the full sweeps, including the true page border.
static constexpr int basinHalo = 30;
static constexpr int maskBlock = 300;
static void basinRows(Mosaic& m, int left, int top, int right, int bottom, int stride) {
    constexpr int side = basinSize, block = maskBlock;
    vector<unsigned char> support, wet;
    for (int y = top; y < bottom; y += block * stride)
        for (int x = left; x < right; x += block) {
            int x1 = min(x + block, right), y1 = min(y + block, bottom);
            int u = max(0, x - basinHalo), v = max(0, y - basinHalo);
            int w = min(side, x1 + basinHalo) - u, h = min(side, y1 + basinHalo) - v;
            int count = w * h, missing = 0, water = 0;
            support.resize(count);
            wet.resize(count);
            for (int j = 0; j < h; ++j) {
                auto row = m.z.data() + (v + j) * side + u;
                for (int i = 0; i < w; ++i) {
                    int k = j * w + i;
                    bool empty = row[i] == -32768;
                    missing += empty;
                    support[k] = empty ? 0 : 255;
                    wet[k] = empty || row[i] == 0;
                    water += wet[k];
                }
            }
            if (missing && missing != count) {
                for (int j = 0; j < h; ++j)
                    for (int i = 0; i < w; ++i) {
                        int k = j * w + i, d = support[k];
                        if (i)
                            d = min(d, 9 + support[k - 1]);
                        if (j)
                            d = min(d, 9 + support[k - w]);
                        support[k] = (unsigned char)d;
                    }
                for (int j = h - 1; j >= 0; --j)
                    for (int i = w - 1; i >= 0; --i) {
                        int k = j * w + i, d = support[k];
                        if (i + 1 < w)
                            d = min(d, 9 + support[k + 1]);
                        if (j + 1 < h)
                            d = min(d, 9 + support[k + w]);
                        support[k] = (unsigned char)d;
                    }
            }
            vector<signed char> distance;
            if (water && water != count)
                distance = contour(move(wet), w, h);
            for (int j = y; j < y1; ++j) {
                int dest = j * side + x, src = (j - v) * w + x - u;
                memcpy(m.support.data() + dest, support.data() + src, x1 - x);
                if (distance.empty())
                    fill_n(m.shore.data() + dest, x1 - x, water ? -108 : 108);
                else
                    memcpy(m.shore.data() + dest, distance.data() + src, x1 - x);
            }
        }
}

// Adjacent blocks read the same immutable elevations, including their
// halos, but write only disjoint interior scanlines. Complete all strips
// before submitting the page so drawing and picking see one version.
static void basinMasks(Mosaic& m, int left, int top, int right, int bottom) {
    int workers = clamp(int(thread::hardware_concurrency()), 1, 4);
    if ((bottom - top) * (right - left) < 900000)
        workers = 1;
    workers = min(workers, max(1, (bottom - top + maskBlock - 1) / maskBlock));
    array<future<void>, 3> jobs;
    for (int i = 1; i < workers; ++i) {
        auto task = [&, i] { basinRows(m, left, top + i * maskBlock, right, bottom, workers); };
        try {
            jobs[i - 1] = async(launch::async, task);
        } catch (const system_error&) {
            task();
        }
    }
    basinRows(m, left, top, right, bottom, workers);
    for (auto& job : jobs)
        if (job.valid())
            job.get();
}
// Move the existing mosaic and displaced strip into one job rather than
// allocating a second 4800-square working set. Until publication the
// coarser relief remains registered at its own geographic coordinates.
struct SurveyTask {
    Mosaic page, strip;
    int oldX = 999, oldY = 999;
    array<array<Str, 4>, 4> files;
    ComPtr<ID3D11Device> gpu;
    ComPtr<ID3D11ShaderResourceView> elevation, support, shore;
};
future<shared_ptr<SurveyTask>> surveyJob;
static shared_ptr<SurveyTask> buildSurvey(shared_ptr<SurveyTask> task) {
    constexpr int n = basinTile, side = basinSize;
    auto& m = task->page;
    auto& strip = task->strip;
    auto& files = task->files;
    const int x = m.x, y = m.y;
    int dx = x - task->oldX, dy = task->oldY - y;
    if (dx > 180)
        dx -= 360;
    if (dx < -180)
        dx += 360;
    bool overlap = abs(dx) < 4 && abs(dy) < 4;
    bool save = abs(dx) + abs(dy) == 1;
    bool reverse = save && x == strip.x && y == strip.y;
    m.z.resize(side * side);
    m.support.resize(side * side);
    m.shore.resize(side * side);
    if (overlap) {
        shiftBasin(m.z, strip.z, dx, dy, reverse);
        shiftBasin(m.support, strip.support, dx, dy, reverse);
        shiftBasin(m.shore, strip.shore, dx, dy, reverse);
    }
    strip.x = save ? task->oldX : 999;
    strip.y = save ? task->oldY : 999;
    if (!reverse)
        for (int j = 0; j < 4; ++j)
            for (int i = 0; i < 4; ++i) {
                if (i + dx >= 0 && i + dx < 4 && j + dy >= 0 && j + dy < 4)
                    continue;
                vector<short> tile;
                if (!files[j][i].empty())
                    tile = binary<short>(files[j][i], n * n);
                for (int k = 0; k < n; ++k) {
                    auto dest = m.z.data() + (j * n + k) * side + i * n;
                    if (tile.empty())
                        fill_n(dest, n, short(-32768));
                    else
                        memcpy(dest, tile.data() + k * n, n * sizeof(short));
                }
            }

    // Only the overlap more than a halo from either changed edge is
    // invariant. On reversal the saved strip is exact for the target page,
    // but the old and new outer edges of the overlap still need refreshing.
    if (!overlap)
        basinMasks(m, 0, 0, side, side);
    else {
        int left = max(0, -dx * n), right = side - max(0, dx * n);
        int top = max(0, -dy * n), bottom = side - max(0, dy * n);
        int hx = dx ? basinHalo : 0, hy = dy ? basinHalo : 0;
        if (dy) {
            basinMasks(m, 0, reverse ? top : 0, side, top + hy);
            basinMasks(m, 0, bottom - hy, side, reverse ? bottom : side);
        }
        if (dx) {
            basinMasks(m, reverse ? left : 0, top + hy, left + hx, bottom - hy);
            basinMasks(m, right - hx, top + hy, reverse ? right : side, bottom - hy);
        }
    }
    m.side = side;
    task->elevation = staticTexture(task->gpu.Get(), side, side, DXGI_FORMAT_R16_SNORM, 2, m.z.data());
    task->support = staticTexture(task->gpu.Get(), side, side, DXGI_FORMAT_R8_UNORM, 1, m.support.data());
    task->shore = staticTexture(task->gpu.Get(), side, side, DXGI_FORMAT_R8_SNORM, 1, m.shore.data());
    return task;
}
void bindSurvey(shared_ptr<SurveyTask> task) {
    basin = move(task->page);
    basinStrip = move(task->strip);
    basinX = basin.x;
    basinY = basin.y;
    tex[26] = move(task->elevation);
    tex[35] = move(task->support);
    tex[27] = move(task->shore);
}
ComPtr<ID3D11ShaderResourceView> parkedBasin;
void pageBasin(bool enabled) {
    constexpr int side = basinSize;
    auto& m = basin;
    auto& t = state.camera;
    int x = int(round(t.x)), y = int(round(t.y));
    if (enabled ? m.seconds == 3 && m.x == x && m.y == y : !m.seconds)
        return;
    m.seconds = enabled ? 3 : 0;
    m.x = x;
    m.y = y;
    m.side = 0;
    if (tex[26].Get())
        parkedBasin = move(tex[26]);
    if (!enabled)
        return;
    m.bounds = {double(x - 2), double(y - 2), double(x + 2), double(y + 2)};
    if (x == basinX && y == basinY) {
        m.side = side;
        tex[26] = move(parkedBasin);
        return;
    }

    // The installed survey and its sparse corrections are fixed for the
    // session. Remember negative lookups too, especially near survey edges.
    array<array<Str, 4>, 4> files;
    bool any = false;
    for (int j = 0; j < 4; ++j)
        for (int i = 0; i < 4; ++i) {
            int lon = (x - 2 + i + 540) % 360 - 180, lat = y + 1 - j;
            auto [it, fresh] = basinFiles.try_emplace(make_pair(lon, lat), false);
            if (!fresh && !it->second)
                continue;
            auto name = L"basin/" + to_wstring(lon) + L"_" + to_wstring(lat) + L".i16";
            if (fresh)
                it->second = fs::exists(dataRoot / name);
            if (it->second) {
                files[j][i] = move(name);
                any = true;
            }
        }
    if (!any)
        return;
    parkedBasin.Reset();
    auto task = make_shared<SurveyTask>();
    task->gpu = device;
    task->page = move(m);
    task->strip = move(basinStrip);
    task->oldX = basinX;
    task->oldY = basinY;
    task->files = move(files);
    m = {};
    basinX = basinY = 999;
    tex[35].Reset();
    tex[27].Reset();
    if (allowStreaming && !warp) {
        try {
            surveyJob = async(launch::async, buildSurvey, task);
            coastsPending = studiesLoading = true;
            return;
        } catch (const system_error&) {
            // Fall back to finishing the same owned buffers on this thread.
        }
    }
    bindSurvey(buildSurvey(task));
}

// Page a 30-degree relief window around the camera. Dateline tiles wrap.
// Higher resolution ETOPO and GLO-90 can be installed independently.
using ReliefKey = array<int, 3>;
struct ReliefPage {
    Mosaic field;
    ComPtr<ID3D11ShaderResourceView> view;
};
ReliefPage reserveRelief;
ReliefKey pendingKey{};
future<ReliefPage> preload;
ReliefKey reliefKey(double x, double y) const {
    bool med = x >= 7.5 && x < 52.5 && y >= 22.5 && y < 52.5;
    int centre = int(round(x / 15)) * 15;
    return {centre == 180 ? -180 : centre, clamp(int(round(y / 15)) * 15, -75, 75),
            med && fineSea ? 15
            : worldSea     ? 30
                           : 0};
}
static ReliefKey keyOf(const Mosaic& m) {
    return {m.x, m.y, m.seconds};
}
static ReliefPage readRelief(ComPtr<ID3D11Device> gpu, ReliefKey key) {
    // The D3D11 device is multithread-capable. Only the foreground owns
    // the immediate context, the displayed page and the picking surfaces.
    auto [x, y, seconds] = key;
    constexpr int extent = 15;
    ReliefPage result;
    auto& m = result.field;
    m.x = x;
    m.y = y;
    m.seconds = seconds;
    if (!seconds)
        return result;
    int n = 15 * 3600 / seconds, tiles = 2;
    int side = tiles * n;
    m.bounds = {double(x - extent), double(y - extent), double(x + extent), double(y + extent)};
    bool loaded = false;
    for (int j = 0; j < tiles; j++)
        for (int i = 0; i < tiles; i++) {
            int lon = x - extent + i * extent;
            int lat = y + extent - j * extent;
            lon = (lon + 540) % 360 - 180;
            Str name =
                L"relief/" + to_wstring(seconds) + L"_" + to_wstring(lon) + L"_" + to_wstring(lat) + L".i16";
            if (!fs::exists(dataRoot / name))
                continue;
            if (!loaded)
                m.z.assign(side * side, short(-32768));
            loaded = true;
            auto tile = binary<short>(name, n * n);
            for (int k = 0; k < n; k++)
                memcpy(&m.z[(j * n + k) * side + i * n], &tile[k * n], n * 2);
        }
    if (!loaded)
        return result;
    m.side = side;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = desc.Height = side;
    desc.ArraySize = desc.MipLevels = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R16_SNORM;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    D3D11_SUBRESOURCE_DATA payload{m.z.data(), UINT(side * 2), 0};
    ComPtr<ID3D11Texture2D> surface;
    check(gpu->CreateTexture2D(&desc, &payload, &surface), "Insufficient relief memory");
    check(gpu->CreateShaderResourceView(surface.Get(), nullptr, &result.view));
    return result;
}
bool coastsPending = false, reliefWorkerFailed = false;
void updateCoasts() {
    auto& t = state.camera;
    auto need = reliefKey(t.x, t.y);
    bool visible = t.dist <= 3200000 && need[2];
    bool stream = allowStreaming && !warp && !reliefWorkerFailed;
    if (!visible && relief.seconds) {
        reserveRelief = {move(relief), move(tex[25])};
        relief = {};
    }
    if (preload.valid() && (preload.wait_for(chrono::seconds(0)) == future_status::ready ||
                            (!stream && !cameraInMotion && visible && keyOf(relief) != need &&
                             pendingKey == need))) {
        try {
            auto finished = preload.get();
            if (pendingKey == need || keyOf(reserveRelief.field) != need)
                reserveRelief = move(finished);
        } catch (const exception&) {
            // Failed look-ahead must not cause a perpetual stream of retries.
            reliefWorkerFailed = true;
            stream = false;
        }
    }
    // Keep the previous geographic footprint until its replacement is ready.
    // Outside that footprint both drawing and picking use the global field.
    // Snapshots and explicit synchronous reads always resolve the page.
    if (visible && keyOf(relief) != need &&
        ((!stream && !cameraInMotion) || keyOf(reserveRelief.field) == need)) {
        if (keyOf(reserveRelief.field) != need) {
            reserveRelief = {};
            reserveRelief = readRelief(device, need);
        }
        swap(relief, reserveRelief.field);
        swap(tex[25], reserveRelief.view);
    }
    coastsPending = visible && keyOf(relief) != need;
    studiesLoading |= stream && coastsPending;
    if (!preload.valid() && need[2] && !warp && !reliefWorkerFailed && t.dist < 9200000) {
        auto candidate = need;
        if (visible && !coastsPending) {
            double dx = remainder(t.x - need[0], 360.), dy = t.y - need[1];
            // Do not evict the near return page just because two nearby
            // tile edges trade places. Actual requests always use need.
            auto held = keyOf(reserveRelief.field);
            bool adjacent = held[2] && abs(remainder(t.x - held[0], 360.)) < 9.2 && abs(t.y - held[1]) < 9.2;
            if (adjacent && max(abs(dx), abs(dy)) < 7.1)
                candidate = held;
            else if (abs(dx) > 6.4 && abs(dx) > abs(dy))
                candidate = reliefKey(remainder(need[0] + copysign(15., dx), 360.), t.y);
            else if (abs(dy) > 6.4)
                candidate = reliefKey(t.x, clamp(need[1] + copysign(15., dy), -75., 75.));
        }
        if (candidate != keyOf(relief) && candidate != keyOf(reserveRelief.field)) {
            reserveRelief = {};
            pendingKey = candidate;
            try {
                preload = async(launch::async, readRelief, device, candidate);
            } catch (const exception&) {
                reliefWorkerFailed = true;
            }
        }
    }
    bool extended = (t.x >= 16 && t.x < 40 && t.y >= 28 && t.y < 45) ||
                    (t.x >= 13 && t.x <= 21 && t.y >= 57 && t.y <= 62) ||
                    (t.x >= 29 && t.x <= 34 && t.y >= 20 && t.y <= 24) ||
                    (t.x >= -71 && t.x <= -67 && t.y >= -18 && t.y <= -14);
    bool survey = t.dist < 280000 && extended;
    if (surveyJob.valid()) {
        if (allowStreaming && surveyJob.wait_for(chrono::seconds(0)) != future_status::ready) {
            coastsPending |= survey;
            studiesLoading = true;
            return;
        }
        bindSurvey(surveyJob.get());
    }
    int x = int(round(t.x)), y = int(round(t.y));
    // Updating even one survey strip requires re-uploading all three
    // 4800-square surfaces. Reuse a resident page while dragging across
    // its seam. Never re-centre its bounds on the unbuilt page.
    if (cameraInMotion && survey && (x != basinX || y != basinY) &&
        !(basin.seconds && x == basin.x && y == basin.y)) {
        coastsPending = true;
        if (!basin.includes(t.x, t.y))
            pageBasin(false);
    } else
        pageBasin(survey);
}
bool fineSea = false, worldSea = false;
template <typename T>
static double field(const vector<T>& data, const Box& box, double x, double y, int w, int h) {
    double fx = (x - box.w) / (box.e - box.w) * w - .5, fy = (box.n - y) / (box.n - box.s) * h - .5;
    int a = int(floor(fx)), b = int(floor(fy));
    auto f = [&](int u, int v) { return double(data[clamp(v, 0, h - 1) * w + clamp(u, 0, w - 1)]); };
    return lerp(lerp(f(a, b), f(a + 1, b), fx - a), lerp(f(a, b + 1), f(a + 1, b + 1), fx - a), fy - b);
}
