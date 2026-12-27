// Year windows select explicit states. Never interpolate an avulsion or a shore.
struct WaterStage {
    Str id, file;
    int start, end;
    double level;
    Box box;
    int width, height;
    vector<short> grid;
    bool exposed = false;
    Str mode, feature;
    bool possible() const { return mode == L"possible"; }
    bool unknown() const { return mode == L"unknown"; }
    bool includes(int year) const { return start <= year && year <= end; }
};
struct Phase {
    Str id;
    int start, end;
    vector<DrainSegment> links;
    vector<unsigned char> mask;
    Box box{};
    int w = 0, h = 0;
    vector<Str> affected;
    bool includes(int year) const { return start <= year && year <= end; }
};
vector<WaterStage> historicalLakes;
vector<Phase> phases;
vector<Str> axisIds;
vector<int> currentPhases;
array<int, 8> lakeSlots{};
int phaseYear = 0;
vector<WaterStage> estuaries;
int currentEstuary = -1;
bool formerBay(double x, double y) const {
    for (auto& a : estuaries)
        if (a.includes(state.year) && a.box.contains(x, y))
            return field(a.grid, a.box, x, y, a.width, a.height) < 0;
    return false;
}
void readHistory() {
    auto use = [&](Str f, int columns, auto fn) {
        auto path = researchRoot / (f + L".tsv");
        if (fs::exists(path))
            rows(path.wstring(), columns, fn);
    };
    auto checkedFile = [](const Str& filename) {
        ensure(!filename.empty() && fs::path(filename).filename() == filename &&
                   filename.find(L':') == Str::npos,
               "Invalid phase grid name");
        return (researchRoot / filename).wstring();
    };
    use(L"estuaries", 10, [&](auto& v) {
        WaterStage s{v[0],       v[9],       stoi(v[1]),
                     stoi(v[2]), 0,          {stod(v[3]), stod(v[4]), stod(v[5]), stod(v[6])},
                     stoi(v[7]), stoi(v[8]), {}};
        ensure(s.width > 1 && s.height > 1 && s.width <= 8192 && s.height <= 8192 && s.start && s.end &&
                   s.start <= s.end,
               "Invalid estuary grid");
        for (auto& old : estuaries)
            ensure(old.end < s.start || s.end < old.start, "Overlapping estuary grids");
        s.grid = binary<short>(checkedFile(s.file), size_t(s.width) * s.height);
        estuaries.push_back(std::move(s));
    });
    lakeSlots.fill(-1);
    for (Str f : {L"basins", L"lakes-dated", L"harbour-stages"})
        use(f, 11, [&](auto& v) {
            WaterStage s{v[0],
                         v[10],
                         stoi(v[1]),
                         stoi(v[2]),
                         v[3] == L"exposed" ? 0. : stod(v[3]),
                         {stod(v[4]), stod(v[5]), stod(v[6]), stod(v[7])},
                         stoi(v[8]),
                         stoi(v[9]),
                         {}};
            ensure(s.width > 1 && s.width <= 8192 && s.height > 1 && s.height <= 8192 && s.start && s.end &&
                       s.end >= s.start,
                   "Invalid lake phase");
            s.exposed = v[3] == L"exposed";
            if (f == L"harbour-stages") {
                s.mode = L"harbour";
                s.feature = L"port-" + s.id;
            }
            checkedFile(s.file);
            historicalLakes.push_back(std::move(s));
        });
    use(L"surface-modes", 7, [&](auto& a) {
        auto it = find_if(historicalLakes.begin(), historicalLakes.end(), [&](auto& s) {
            return s.id == a[0] && s.start == stoi(a[1]) && s.end == stoi(a[2]);
        });
        ensure(it != historicalLakes.end(), "Surface note without stage");
        it->mode = a[3];
        it->feature = a[4];
    });
    use(L"river-ids", 1, [&](auto& v) { axisIds.push_back(v[0]); });
    auto phase = [&](const auto& a) -> Phase& {
        int l = stoi(a[1]), r = stoi(a[2]);
        ensure(l && r && r >= l, "Invalid channel phase");
        for (auto& p : phases)
            if (p.id == a[0] && p.start == l && p.end == r)
                return p;
        phases.push_back({a[0], l, r});
        return phases.back();
    };
    for (Str f : {L"channels-dated", L"channels-east", L"channels-other"})
        use(f, 6, [&](auto& v) {
            auto& p = phase(v);
            double width = stod(v[4]);
            ensure(width > 0 && width <= 4000, "Invalid historical width");
            wistringstream xy(v[5]);
            double x, y, a, b;
            wchar_t comma;
            auto point = [&](double& u, double& d) {
                if (!(xy >> u >> comma >> d))
                    return false;
                ensure(comma == ',' && abs(u) <= 180 && abs(d) <= 90, "Invalid channel geometry");
                return true;
            };
            ensure(point(x, y), "Empty channel");
            // Use a bounded quadratic join for sparsely digitised routes.
            // Keep segment terminals (including shared forks) fixed. Do not add meanders.
            struct Coord {
                double x, y;
            };
            vector<Coord> path = {{x, y}};
            while (point(a, b)) {
                if (x != a || y != b)
                    path.push_back({a, b});
                x = a;
                y = b;
            }
            ensure(path.size() > 1, "Empty channel path");
            auto from = path.front();
            auto emit = [&](Coord to) {
                if (to.x != from.x || to.y != from.y)
                    p.links.push_back({from.x, from.y, to.x, to.y, 0, width, width, 0, v[3] == L"possible"});
                from = to;
            };
            auto mix = [](Coord left, Coord right, double f) {
                return Coord{lerp(left.x, right.x, f), lerp(left.y, right.y, f)};
            };
            for (size_t k = 1; k + 1 < path.size(); ++k) {
                auto c = path[k];
                auto length = [&](Coord d) { return 111195. * hypot((c.x - d.x) * cos(c.y * Rad), c.y - d.y); };
                double l = length(path[k - 1]), r = length(path[k + 1]);
                double trim = min({.3 * l, .3 * r, 4. * width});
                if (trim < 80.) {
                    emit(c);
                    continue;
                }
                auto left = mix(c, path[k - 1], trim / l), right = mix(c, path[k + 1], trim / r);
                emit(left);
                for (int j = 1; j <= 7; j++) {
                    double u = j / 7.;
                    emit(mix(mix(left, c, u), mix(c, right, u), u));
                }
            }
            emit(path.back());
        });
    for (Str f : {L"exclusion-east", L"exclusion-dutch", L"exclusion-other"})
        use(f, 11, [&](auto& v) {
            auto& p = phase(v);
            p.box = {stod(v[3]), stod(v[4]), stod(v[5]), stod(v[6])};
            p.w = stoi(v[7]);
            p.h = stoi(v[8]);
            ensure(p.w > 0 && p.h > 0 && p.w <= 8192 && p.h <= 8192, "Invalid replacement mask");
            p.mask = binary<unsigned char>(checkedFile(v[9]), size_t(p.w) * p.h);
            wistringstream input(v[10]);
            Str id;
            while (getline(input, id, L'|'))
                p.affected.push_back(id);
        });
}
void selectPhases() {
    int year = state.year;
    if (year == phaseYear)
        return;
    phaseYear = year;
    int bay = -1;
    for (int i = 0; i < int(estuaries.size()); ++i)
        if (estuaries[i].includes(year))
            bay = i;
    if (bay != currentEstuary) {
        currentEstuary = bay;
        if (bay < 0)
            tex[88].Reset();
        else {
            auto& a = estuaries[bay];
            texture(88, DXGI_FORMAT_R16_SNORM, a.width, a.height, 2, a.grid.data());
        }
    }
    vector<int> activePhases;
    for (int i = 0; i < int(phases.size()); i++)
        if (phases[i].includes(year))
            activePhases.push_back(i);
    if (activePhases != currentPhases) {
        lastSpan = 0;
        currentPhases = std::move(activePhases);
    }
    array<int, 8> next;
    next.fill(-1);
    int slot = 0;
    for (int i = 0; i < int(historicalLakes.size()); i++) {
        auto& lake = historicalLakes[i];
        if (!lake.includes(year))
            continue;
        ensure(slot < int(next.size()), "Too many simultaneous lake grids");
        next[slot] = i;
        if (lakeSlots[slot] != i) {
            if (lake.grid.empty())
                lake.grid =
                    binary<short>((researchRoot / lake.file).wstring(), size_t(lake.width) * lake.height);
            // A validity weight is separate from the signed shore. A hard
            // no-data switch in the fragment shader used to draw dark grid
            // lines on entirely dry land when fwidth crossed that switch.
            int w = lake.width, h = lake.height;
            vector<short> weighted(lake.grid.size() * 4);
            vector<unsigned char> rim(lake.grid.size(), 12);
            for (size_t k = 0; k < lake.grid.size(); ++k)
                if (lake.grid[k] == SHRT_MIN)
                    rim[k] = 0;
            for (int pass : {1, -1}) {
                for (int row = 0; row < h; row++)
                    for (int col = 0; col < w; col++) {
                        int y = pass > 0 ? row : h - 1 - row, x = pass > 0 ? col : w - 1 - col, k = y * w + x;
                        int d = rim[k];
                        if (row)
                            d = min(d, 1 + rim[k - pass * w]);
                        if (col)
                            d = min(d, 1 + rim[k - pass]);
                        rim[k] = static_cast<unsigned char>(d);
                    }
            }
            for (size_t k = 0; k < lake.grid.size(); ++k)
                if (rim[k]) {
                    double dz = .1 * lake.grid[k] - lake.level;
                    weighted[k * 4] = lake.grid[k];
                    weighted[k * 4 + 1] = SHRT_MAX;
                    // Classify exact-level cells consistently, including flat quays.
                    weighted[k * 4 + 2] =
                        short(round(8191 * clamp(dz <= .001 ? min(-.085, dz * .75) : dz * .75, -4., 4.)));
                    weighted[k * 4 + 3] =
                        short(lake.mode == L"harbour" ? SHRT_MAX : round(32767. * min(1., rim[k] / 6.)));
                }
            // Recover a subcell shoreline from the neighbourhood of the
            // signed samples. The sign at each measured centre is retained.
            // Do not turn a quantized level terrace into a second bank.
            for (int pass = 0; pass < 2; pass++) {
                vector<short> edges(lake.grid.size());
                for (int y = 1; y < h - 1; y++)
                    for (int x = 1; x < w - 1; x++) {
                        int i = y * w + x;
                        if (rim[i] < 2)
                            continue;
                        int val = weighted[4 * i + 2];
                        if (abs(val) > 23000)
                            continue;
                        int sum = 0;
                        for (int dy = -1; dy <= 1; dy++)
                            for (int dx = -1; dx <= 1; dx++)
                                sum += (dy == 0 ? 2 : 1) * (dx == 0 ? 2 : 1) *
                                       clamp(int(weighted[4 * (i + dx + w * dy) + 2]), -9000, 9000);
                        edges[i] = short(val > 0 ? max(75, sum / 16) : min(-75, sum / 16));
                    }
                for (size_t k = 0; k < edges.size(); k++)
                    if (edges[k])
                        weighted[k * 4 + 2] = edges[k];
            }
            texture(68 + slot, DXGI_FORMAT_R16G16B16A16_SNORM, w, h, 8, weighted.data());
        }
        slot++;
    }
    for (int i : lakeSlots)
        if (i >= 0 && std::find(next.begin(), next.end(), i) == next.end())
            historicalLakes[i].grid.clear();
    for (int k = slot; k < int(next.size()); k++)
        if (lakeSlots[k] >= 0)
            tex[68 + k].Reset();
    lakeSlots = next;
}
void lakeConstants() {
    args.estuaryBox = {};
    if (currentEstuary >= 0) {
        auto& b = estuaries[currentEstuary].box;
        args.estuaryBox = {b.w, b.s, b.e, b.n};
    }
    for (int i = 0; i < 8; i++) {
        if (lakeSlots[i] < 0)
            break;
        auto& s = historicalLakes[lakeSlots[i]];
        args.stageBox[i] = {s.box.w, s.box.s, s.box.e, s.box.n};
        args.stageInfo[i] = {1., s.level, double(s.exposed),
                             s.possible()             ? 1.
                             : s.unknown()            ? 2.
                             : s.mode == L"harbour"   ? 3.
                             : s.mode == L"highstand" ? 4.
                             : s.mode == L"reference" ? 5.
                                                      : 0.};
    }
}
int lakeAt(double x, double y, double& bed) const {
    for (int i : lakeSlots) {
        if (i < 0)
            break;
        auto& s = historicalLakes[i];
        if (!s.box.contains(x, y))
            continue;
        if (s.grid[s.box.index(x, y, s.width, s.height)] == SHRT_MIN)
            continue;
        double u = (x - s.box.w) / (s.box.e - s.box.w) * s.width - .5;
        double v = (s.box.n - y) / (s.box.n - s.box.s) * s.height - .5;
        double total = 0, weight = 0;
        for (int a = int(floor(u)); a <= int(floor(u)) + 1; ++a)
            for (int b = int(floor(v)); b <= int(floor(v)) + 1; ++b) {
                short z = s.grid[clamp(b, 0, s.height - 1) * s.width + clamp(a, 0, s.width - 1)];
                if (z == SHRT_MIN)
                    continue;
                double w = (1 - abs(a - u)) * (1 - abs(b - v));
                total += w * z;
                weight += w;
            }
        if (weight > 0) {
            bed = .1 * total / weight;
            return i;
        }
    }
    return -1;
}
bool superseded(const DrainSegment& s, double x, double y) const {
    if (!s.reach || s.reach > axisIds.size())
        return false;
    for (int i : currentPhases) {
        auto& p = phases[i];
        if (p.mask.empty() || !p.box.contains(x, y))
            continue;
        if (!p.mask[p.box.index(x, y, p.w, p.h)])
            continue;
        auto& id = axisIds[s.reach - 1];
        if (std::find(p.affected.begin(), p.affected.end(), id) != p.affected.end())
            return true;
    }
    return false;
}
