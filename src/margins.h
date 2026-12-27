// Fine shoreline support is independent of the global ocean permission field.
// A tile stores rounded, signed samples, never a water-class interpolation.
struct LakeMargins {
    static constexpr int samples = 240, side = 4 * samples;
    vector<unsigned> offsets;
    vector<signed char> field;
    Box box{};
    int x = 999, y = 999;
    double weight = 0;
} margins;
void loadMargins() {
    auto path = reconstruction / L"lake-margins.bin";
    if (!fs::exists(path))
        return;
    ifstream file(path, ios::binary);
    unsigned signature[2]{};
    file.read((char*)signature, 8);
    ensure(signature[0] == 0x314c4154 && signature[1] == LakeMargins::samples, "Unknown lake margin file");
    auto& offsets = margins.offsets;
    offsets.resize(64801);
    file.read((char*)offsets.data(), 4 * offsets.size());
    ensure(file && offsets.front() == 0 && is_sorted(offsets.begin(), offsets.end()) &&
               offsets.back() + 8ull + 4 * offsets.size() == fs::file_size(path),
           "Invalid lake margin index");
}
void pageMargins() {
    auto& t = state.camera;
    auto& m = margins;
    m.weight = 0;
    if (m.offsets.empty() || t.dist >= 245000)
        return;
    double f = clamp((245000 - t.dist) / 135000., 0., 1.);
    m.weight = f * f * (3 - 2 * f);
    int x = int(round(t.x)), y = clamp(int(round(t.y)), -88, 88);
    if (m.x == x && m.y == y)
        return;
    m.x = x;
    m.y = y;
    m.box = {double(x - 2), double(y - 2), double(x + 2), double(y + 2)};
    constexpr int n = LakeMargins::side;
    m.field.assign(n * n, 127);
    ifstream file(reconstruction / L"lake-margins.bin", ios::binary);
    vector<unsigned char> data;
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
            int index = (90 - (y + 2) + j) * 360 + (x - 2 + i + 540) % 360;
            unsigned length = m.offsets[index + 1] - m.offsets[index];
            if (!length)
                continue;
            ensure(length <= 57700, "Invalid lake tile length");
            file.seekg(8ull + 4 * m.offsets.size() + m.offsets[index]);
            data.resize(length);
            file.read((char*)data.data(), length);
            ensure(file.good(), "Missing lake margin samples");
            for (unsigned p = 0; p < length;) {
                unsigned tag = data[p++];
                ensure(tag < 200 && (tag >= 100 || p + 576 <= length), "Invalid lake block");
                for (int row = 0; row < 24; ++row) {
                    int start = (j * 240 + (tag % 100) / 10 * 24 + row) * n + i * 240 + tag % 10 * 24;
                    if (tag >= 100)
                        fill_n(m.field.data() + start, 24, (signed char)-127);
                    else {
                        memcpy(m.field.data() + start, data.data() + p, 24);
                        p += 24;
                    }
                }
            }
        }
    texture(36, DXGI_FORMAT_R8_SNORM, n, n, 1, m.field.data());
}
double lakeShore(double lon, double lat, double coast, double marineWeight) const {
    auto& m = margins;
    if (!m.weight || marineWeight >= .5 || abs(coast) >= 48)
        return coast;
    lon += 360. * round((m.x - lon) / 360.);
    if (!m.box.contains(lon, lat))
        return coast;
    auto smooth = [](double x) {
        x = clamp(x, 0., 1.);
        return x * x * (3 - 2 * x);
    };
    double weight = m.weight * edge(m.box, lon, lat) * (1 - smooth((abs(coast) * 4 / 127 - .65) / .85)) *
                    (1 - smooth(marineWeight * 2));
    double fine = field(m.field, m.box, lon, lat, LakeMargins::side, LakeMargins::side);
    return lerp(coast, fine * (127. / 384.), weight);
}
