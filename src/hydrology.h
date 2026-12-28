// Numerical fields for the same regional surfaces used by the shaders.
struct LakeLevel {
    int label, mean, low, high;
};
struct SurveyCell {
    short z, level, distance, weight;
};
vector<short> bed;
vector<LakeLevel> levels;
vector<SurveyCell> survey;
vector<unsigned char> archipelago;
vector<signed char> islands;
vector<short> plateau, surround;
vector<unsigned char> flooded, collar, bedGap;
vector<signed char> adjacentLake;
static const inline Box plateauBox = {80, 34, 81, 35};
static bool localBasins(double x, double y) {
    return (x > 80.16 && x < 80.63 && y > 34.46 && y < 34.692);
}
int floodedIndex = -1;
void updatePlateau() {
    if (plateau.empty() || floodedIndex == ridge)
        return;
    floodedIndex = ridge;
    int threshold = (ridges[ridge].z + 6 - 5000) * 10;
    int seed = longmuBox.index(80.46, 34.61, 1080, 576);
    vector<int> q{seed};
    flooded.assign(plateau.size(), 0);
    flooded[seed] = 1;
    for (size_t i = 0; i < q.size(); ++i) {
        int k = q[i];
        for (int v : {k - 1, k + 1, k - 1080, k + 1080}) {
            if (v < 0 || v >= int(plateau.size()) || flooded[v] || !connected[v] || plateau[v] > threshold)
                continue;
            flooded[v] = 1;
            q.push_back(v);
        }
    }
    auto d = contour(flooded, 1080, 576);
    vector<short> data(plateau.size() * 2);
    for (size_t i = 0; i < plateau.size(); i++) {
        data[i * 2] = plateau[i];
        data[i * 2 + 1] = short(d[i] * 256);
    }
    texture(31, DXGI_FORMAT_R16G16_SNORM, 1080, 576, 4, data.data());
}
void prepareShelf() {
    // Jointly filter observations and support. Never average a missing depth
    // into a real one. A collar rejects the displaced global lake polygon.
    vector<float> sum(bed.size()), mass(bed.size());
    collar.assign(bed.size(), 255);
    bedGap.assign(bed.size(), 0);
    for (size_t i = 0; i < bed.size(); ++i)
        if (bed[i] != -32768) {
            sum[i] = bed[i];
            mass[i] = 1;
            collar[i] = 0;
        }
    for (int k = 661; k < int(bed.size()) - 660; ++k)
        collar[k] = (unsigned char)min({int(collar[k]), 1 + collar[k - 1], 1 + collar[k - 660]});
    for (int k = int(bed.size()) - 662; k >= 0; --k)
        collar[k] = (unsigned char)min({int(collar[k]), 1 + collar[k + 1], 1 + collar[k + 660]});
    for (int pass = 0; pass < 8; pass++) {
        vector<float> v = sum, m = mass;
        int d = pass % 2 ? 660 : 1;
        for (int k = d; k < int(sum.size()) - d; k++) {
            int a = max(k - 2 * d, 0), b = min(k + 2 * d, int(sum.size()) - 1);
            sum[k] = (v[a] + 4 * v[k - d] + 6 * v[k] + 4 * v[k + d] + v[b]) / 16;
            mass[k] = (m[a] + 4 * m[k - d] + 6 * m[k] + 4 * m[k + d] + m[b]) / 16;
        }
    }
    vector<short> data(bed.size() * 4);
    for (size_t i = 0; i < bed.size(); i++) {
        if (bed[i] != -32768 || mass[i] > .70) {
            bedGap[i] = bed[i] == -32768;
            bed[i] = short(round(sum[i] / mass[i]));
            data[4 * i] = bed[i];
            data[4 * i + 1] = 32767;
        }
        data[4 * i + 2] = collar[i] < 36 ? 32767 : 0;
    }
    texture(29, DXGI_FORMAT_R16G16B16A16_SNORM, 660, 600, 8, data.data());
}
vector<unsigned char> connected;
int ridge = 0;
double plateauLevel() const {
    return plateau.empty() ? 0 : ridges[ridge].z + 6.;
}
bool applies(int i) const {
    return abs(state.bp() - ridges[i].age) <= ridges[i].span;
}
bool hasBaltic = false;
int seaAge = 0, lakeRow = 0, residentBaltic = 0;
static double edge(const Box& b, double x, double y) {
    return clamp(min({(x - b.w) / (b.e - b.w), (b.e - x) / (b.e - b.w), (y - b.s) / (b.n - b.s),
                      (b.n - y) / (b.n - b.s)}) *
                     30.,
                 0., 1.);
}
void loadHydrology() {
    if (fs::exists(dataRoot / L"longmu/height.i16") && fs::exists(dataRoot / L"longmu/water.u8")) {
        plateau = binary<short>(L"longmu/height.i16", 1080 * 576);
        connected = binary<unsigned char>(L"longmu/water.u8", 1080 * 576);
        if (fs::exists(dataRoot / L"longmu/surround.i16")) {
            surround = binary<short>(L"longmu/surround.i16", 3600 * 3600);
            // Keep the adjacent lake flats separate from the Longmu scenarios.
            vector<unsigned char> flat(surround.size());
            for (size_t i = 0; i < surround.size(); ++i)
                flat[i] = surround[i] == 560 || surround[i] == 245;
            adjacentLake = contour(move(flat), 3600, 3600);
            vector<short> data(surround.size() * 2);
            for (size_t i = 0; i < surround.size(); ++i) {
                data[2 * i] = surround[i];
                data[2 * i + 1] = short(adjacentLake[i] * 256);
            }
            texture(32, DXGI_FORMAT_R16G16_SNORM, 3600, 3600, 4, data.data());
        }
    }
    if (fs::exists(dataRoot / L"titicaca/bed.i16") && fs::exists(dataRoot / L"titicaca/levels.tsv")) {
        bed = binary<short>(L"titicaca/bed.i16", 660 * 600);
        ifstream f(dataRoot / L"titicaca/levels.tsv");
        LakeLevel p;
        while (f >> p.label >> p.mean >> p.low >> p.high) {
            ensure(p.low <= p.mean && p.mean <= p.high && p.low > 370000 && p.high < 390000 &&
                       (levels.empty() || p.label > levels.back().label),
                   "Invalid lake level");
            levels.push_back(p);
        }
        ensure(levels.size() == 30 && levels.front().label == -1000 && levels.back().label == 500,
               "Bad lake series");
        prepareShelf();
    }
    if (fs::exists(dataRoot / L"nubia/survey.i16")) {
        survey = binary<SurveyCell>(L"nubia/survey.i16", 1440 * 1980);
        texture(30, DXGI_FORMAT_R16G16B16A16_SNORM, 1440, 1980, 8, survey.data());
    }
    hasBaltic = true;
    for (int k = 1500; k <= 2900; k += 100)
        hasBaltic &= fs::exists(dataRoot / (L"baltic/" + to_wstring(k) + L".u8"));
}
void updateWater() {
    int distance = 100000;
    for (int i = 0; i < 6; i++)
        if (applies(i) && abs(state.bp() - ridges[i].age) < distance) {
            distance = abs(state.bp() - ridges[i].age);
            ridge = i;
        }
    if (state.ridgeChoice >= 0 && applies(state.ridgeChoice))
        ridge = state.ridgeChoice;
    updatePlateau();
    if (!levels.empty()) {
        int nearest = 100000;
        for (int i = 0; i < int(levels.size()); i++) {
            // Zero in the source table denotes the era boundary, never a cursor year.
            int d = abs(2 * state.year - (state.year > 0 ? 1 : -1) - 2 * levels[i].label +
                        (levels[i].label > 0   ? 1
                         : levels[i].label < 0 ? -1
                                               : 0));
            if (d < nearest) {
                lakeRow = i;
                nearest = d;
            }
        }
    }
    auto& p = state.camera;
    int age = hasBaltic && (p.dist > 1100000 || (p.x > 10 && p.x < 24 && p.y > 55 && p.y < 63))
                  ? clamp((state.bp() + 50) / 100 * 100, 1500, 2900)
                  : 0;
    if (age != seaAge) {
        seaAge = age;
        if (!age || age == residentBaltic)
            return;
        residentBaltic=age;
        archipelago = binary<unsigned char>(L"baltic/" + to_wstring(age) + L".u8", 3600 * 3600);
        vector<unsigned char> water(archipelago.size());
        for (size_t i = 0; i < water.size(); i++)
            water[i] = archipelago[i] == 1 || archipelago[i] == 2;
        // Keep the original shore and classes for geometry and queries.
        // Only the distant display integrates water area over each pixel.
        vector<unsigned char> coverage(1800 * 1800);
        for (int y = 0; y < 1800; ++y) {
            for (int x = 0; x < 1800; ++x) {
                int k = 2 * (y * 3600 + x);
                int count = water[k] + water[k + 1] + water[k + 3600] + water[k + 3601];
                coverage[y * 1800 + x] = static_cast<unsigned char>((count * 255 + 2) / 4);
            }
        }
        texture(7, DXGI_FORMAT_R8_UNORM, 1800, 1800, 1, coverage.data(), true);
        islands = contour(move(water), 3600, 3600);
        vector<signed char> grid(archipelago.size() * 2);
        for (size_t i = 0; i < archipelago.size(); i++) {
            grid[i * 2] = islands[i];
            grid[i * 2 + 1] = archipelago[i] == 2 ? 127 : 0;
        }
        texture(28, DXGI_FORMAT_R8G8_SNORM, 3600, 3600, 2, grid.data());
    }
}
double levelNow() const {
    return levels.empty() ? 0 : levels[lakeRow].mean * .01;
}
void sampleHydrology(double x, double y, double& z, int& water, double& level) const {
    if (!surround.empty() && x >= 80 && x < 81 && y > 34 && y <= 35) {
        Box b{80, 34, 81, 35};
        z = lerp(z, 5000. + surround[b.index(x, y, 3600, 3600)] * .1, edge(b, x, y));
        if (localBasins(x, y)) {
            water = adjacentLake[b.index(x, y, 3600, 3600)] < 0 ? 2 : 0;
            level = z;
        }
    }
    if (!plateau.empty() && longmuBox.contains(x, y)) {
        int k = longmuBox.index(x, y, 1080, 576);
        double w = edge(longmuBox, x, y);
        z = lerp(z, 5000. + plateau[k] * .1, w);
        if (w > .5) {
            level = plateauLevel();
            water = flooded[k] ? 2 : 0;
        }
    }
    if (seaAge && balticBox.contains(x, y)) {
        int k = balticBox.index(x, y, 3600, 3600);
        if (edge(balticBox, x, y) > .5) {
            water = islands[k] < 0 ? (archipelago[k] == 2 ? 2 : 1) : 0;
            level = water == 2 ? max(0., z) : 0;
            z = max(z, 0.);
        }
    }
    if (!bed.empty() && titicacaBox.contains(x, y)) {
        int k = titicacaBox.index(x, y, 660, 600);
        if (collar[k] < 36 && y < -16.217)
            water = 0;
        if (bed[k] != -32768) {
            z = 3810 + bed[k] * .01;
            level = levelNow();
            water = z < level ? 2 : 0;
        }
    }
    if (!survey.empty() && nubiaBox.contains(x, y)) {
        auto v = survey[nubiaBox.index(x, y, 1440, 1980)];
        double w = v.weight / 32767.;
        z = lerp(z, v.z * .1, w);
        if (w > .5) {
            water = v.distance < 0 ? 2 : 0;
            level = v.level * .1;
        }
    }
}
