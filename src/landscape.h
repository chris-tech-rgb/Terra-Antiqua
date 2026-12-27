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
    bool includes(double lon, double lat) const { return side && bounds.contains(lon, lat); }
    V4 box() const { return side ? V4{bounds.w, bounds.s, bounds.e, bounds.n} : V4{}; }
} relief, basin;
vector<signed char> shore, detailShore;
vector<unsigned> biome[3];
vector<unsigned char> forest[7], climateCoverage;
vector<short> climate[3];
bool climateReady = false, hasWarm = false;
int coastVersion = -1;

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
    climateReady = fs::exists(dataRoot / L"climate/temperature.i16") &&
                   fs::exists(dataRoot / L"climate/precipitation.i16");
    hasWarm = climateReady && fs::exists(dataRoot / L"climate/warmest.i16");
    if (climateReady) {
        const wchar_t* fields[] = {L"temperature", L"precipitation", L"warmest"};
        for (int i = 0; i < (hasWarm ? 3 : 2); i++) {
            climate[i] = binary<short>(L"climate/" + Str(fields[i]) + L".i16", 4320 * 2160 * 4);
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

// Page a 30-degree relief window around the camera. Dateline tiles wrap.
// Higher resolution ETOPO and GLO-90 can be installed independently.
void page(Mosaic& m, int seconds, int id) {
    auto& t = state.camera;
    int extent = seconds == 3 ? 2 : 15;
    int x = int(round(t.x / extent)) * extent,
        y = clamp(int(round(t.y / extent)) * extent, -90 + extent, 90 - extent);
    if (seconds == 3) {
        x = int(round(t.x));
        y = int(round(t.y));
    }
    if (m.seconds == seconds && m.x == x && m.y == y)
        return;
    m.seconds = seconds;
    m.x = x;
    m.y = y;
    m.side = 0;
    tex[id].Reset();
    if (!seconds)
        return;
    int n = seconds == 3 ? 1200 : 15 * 3600 / seconds, tiles = seconds == 3 ? 4 : 2;
    int side = tiles * n;
    m.bounds = {double(x - extent), double(y - extent), double(x + extent), double(y + extent)};
    bool loaded = false;
    for (int j = 0; j < tiles; j++)
        for (int i = 0; i < tiles; i++) {
            int lon = x - extent + i * (seconds == 3 ? 1 : 15);
            int lat = y + extent - j * (seconds == 3 ? 1 : 15);
            lon = (lon + 540) % 360 - 180;
            Str name = (seconds == 3 ? L"basin/" : L"relief/" + to_wstring(seconds) + L"_") + to_wstring(lon) +
                       L"_" + to_wstring(lat - (seconds == 3)) + L".i16";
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
        return;
    m.side = side;
    texture(id, DXGI_FORMAT_R16_SNORM, side, side, 2, m.z.data());
    if (seconds == 3) {
        // Signal missing neighbours independently from their elevation.
        // Fall back continuously to the parent around the edge of the survey.
        m.support.assign(m.z.size(), 255);
        for (int j = 0; j < side; ++j)
            for (int i = 0; i < side; ++i) {
                int k = j * side + i;
                int d = m.z[k] == -32768 ? 0 : 255;
                if (i)
                    d = min(d, 9 + m.support[k - 1]);
                if (j)
                    d = min(d, 9 + m.support[k - side]);
                m.support[k] = (unsigned char)d;
            }
        for (int j = side - 1; j >= 0; --j)
            for (int i = side - 1; i >= 0; --i) {
                int k = j * side + i;
                int d = m.support[k];
                if (i < side - 1)
                    d = min(d, 9 + m.support[k + 1]);
                if (j < side - 1)
                    d = min(d, 9 + m.support[k + side]);
                m.support[k] = (unsigned char)d;
            }
        texture(35, DXGI_FORMAT_R8_UNORM, side, side, 1, m.support.data());
        vector<unsigned char> water(side * side);
        for (int i = 0; i < side * side; i++)
            water[i] = m.z[i] == 0 || m.z[i] == -32768;
        m.shore = contour(move(water), side, side);
        texture(27, DXGI_FORMAT_R8_SNORM, side, side, 1, m.shore.data());
    }
}
void updateCoasts() {
    auto& t = state.camera;
    bool med = t.x >= 7.5 && t.x < 52.5 && t.y >= 22.5 && t.y < 52.5;
    page(relief, t.dist > 3200000 ? 0 : med && fineSea ? 15 : worldSea ? 30 : 0, 25);
    bool extended = (t.x >= 18 && t.x < 38 && t.y >= 30 && t.y < 43) ||
                    (t.x >= 13 && t.x <= 21 && t.y >= 57 && t.y <= 62) ||
                    (t.x >= 29 && t.x <= 34 && t.y >= 20 && t.y <= 24) ||
                    (t.x >= -71 && t.x <= -67 && t.y >= -18 && t.y <= -14);
    page(basin, t.dist < 280000 && extended ? 3 : 0, 26);
    int version = maskIndex();
    if (!localMap.empty() && coastVersion != version) {
        auto& p = patches[active];
        vector<unsigned char> water(p.w * p.h);
        for (int i = 0; i < p.w * p.h; i++) {
            int k = version ? (localMap[i] >> (8 * version)) & 255 : 0;
            water[i] = k == 1 || k == 3 ? 1 : k == 2 || k == 4 ? 0 : localMap[i] & 255;
        }
        detailShore = contour(move(water), p.w, p.h);
        texture(8, DXGI_FORMAT_R8_SNORM, p.w, p.h, 1, detailShore.data());
        coastVersion = version;
    }
}
bool fineSea = false, worldSea = false;
template <typename T>
static double field(const vector<T>& data, const Box& box, double x, double y, int w, int h) {
    double fx = (x - box.w) / (box.e - box.w) * w - .5, fy = (box.n - y) / (box.n - box.s) * h - .5;
    int a = int(floor(fx)), b = int(floor(fy));
    auto f = [&](int u, int v) { return double(data[clamp(v, 0, h - 1) * w + clamp(u, 0, w - 1)]); };
    return lerp(lerp(f(a, b), f(a + 1, b), fx - a), lerp(f(a, b + 1), f(a + 1, b + 1), fx - a), fy - b);
}
