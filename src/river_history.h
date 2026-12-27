// Year windows select explicit states. Never interpolate an avulsion or a shore.
struct WaterStage {
    Str id, file;
    int start, end;
    double level;
    Box box;
    int width, height;
    vector<short> grid;
    bool exposed = false;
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
    lakeSlots.fill(-1);
    for (Str f : {L"basins", L"lakes-dated"})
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
            checkedFile(s.file);
            historicalLakes.push_back(std::move(s));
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
            vector<short> weighted(lake.grid.size() * 2);
            for (size_t k = 0; k < lake.grid.size(); ++k)
                if (lake.grid[k] != SHRT_MIN) {
                    weighted[k * 2] = lake.grid[k];
                    weighted[k * 2 + 1] = SHRT_MAX;
                }
            texture(68 + slot, DXGI_FORMAT_R16G16_SNORM, lake.width, lake.height, 4, weighted.data());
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
    for (int i = 0; i < 8; i++) {
        if (lakeSlots[i] < 0)
            break;
        auto& s = historicalLakes[lakeSlots[i]];
        args.stageBox[i] = {s.box.w, s.box.s, s.box.e, s.box.n};
        args.stageInfo[i] = {1., s.level, double(s.exposed), 0.};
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
