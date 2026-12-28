// Included inside Renderer. A section can extend far outside the live
// camera pages. Sample installed grids at their native cells on the UI
// thread, without changing any camera, page selection or GPU resource.
struct SectionSample {
    double z = NAN, ref = NAN, bed = NAN;
    // A known ordinate can still be a model. Inferred water marks an
    // additional interpretive step, e.g. a tentative area or datum.
    bool water = false, known = false, inferred = false;
    int src = 0, detail = 0, site = 0;
    bool bedInferred = false;
};

// Map only the files touched by the transect. The OS faults in the pages
// actually read. Even a long route uses a bounded number of views. A miss
// is cached too, since many ocean tiles deliberately have no land survey.
struct SectionFile {
    fs::path path;
    const unsigned char* data = nullptr;
    size_t bytes = 0;
    unsigned long long used = 0;
    SectionFile() = default;
    SectionFile(const SectionFile&) = delete;
    SectionFile& operator=(const SectionFile&) = delete;
    ~SectionFile() {
        if (data)
            UnmapViewOfFile(data);
    }
    void open(const fs::path& name) {
        if (data)
            UnmapViewOfFile(data);
        data = nullptr;
        bytes = 0;
        path = name;
        HANDLE file = CreateFileW(name.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            return;
        LARGE_INTEGER length{};
        HANDLE mapping = nullptr;
        if (GetFileSizeEx(file, &length) && length.QuadPart > 0 && length.QuadPart <= INT_MAX)
            mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        CloseHandle(file);
        if (!mapping)
            return;
        data = static_cast<const unsigned char*>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0));
        CloseHandle(mapping);
        if (data)
            bytes = size_t(length.QuadPart);
    }
};
mutable SectionFile sectionFiles[16];
mutable unsigned long long sectionClock = 0;
const SectionFile& sectionView(const fs::path& path) const {
    auto* victim = &sectionFiles[0];
    for (auto& f : sectionFiles) {
        if (f.path == path) {
            f.used = ++sectionClock;
            return f;
        }
        if (f.used < victim->used)
            victim = &f;
    }
    victim->open(path);
    victim->used = ++sectionClock;
    return *victim;
}
template <class T>
bool sectionCell(const Str& name, int count, int index, T& value, T* original = nullptr) const {
    if (index < 0 || index >= count)
        return false;
    const auto& base = sectionView(dataRoot / name);
    if (base.bytes != size_t(count) * sizeof(T))
        return false;
    memcpy(&value, base.data + size_t(index) * sizeof(T), sizeof(T));
    if (original)
        *original = value;
    // Same sorted index/value pairs as binary<T>(). Keep the unedited
    // observation available for a separate reference trace.
    const auto& edits = sectionView(reconstruction / (name + L".edit"));
    size_t lo = 0, hi = edits.bytes / 8;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        unsigned pair[2];
        memcpy(pair, edits.data + mid * 8, 8);
        if (pair[0] == unsigned(index)) {
            value = T(pair[1]);
            break;
        }
        if (pair[0] < unsigned(index))
            lo = mid + 1;
        else
            hi = mid;
    }
    return true;
}

static int sectionStageSite(const Str& id) {
    if (id == L"lop")
        return 17;
    if (id == L"bodele")
        return 18;
    if (id == L"caspian")
        return 19;
    if (id == L"water-fucino")
        return 20;
    if (id == L"portus")
        return 21;
    return 0;
}

// Match lakeAt for a selected year, even before the next draw has selected
// its texture slots. Never interpolate across an invalid central cell.
const WaterStage* sectionStage(double x, double y, double& floorZ) const {
    if (phaseYear == state.year) {
        int i = lakeAt(x, y, floorZ);
        return i < 0 ? nullptr : &historicalLakes[i];
    }
    for (auto& s : historicalLakes) {
        if (!s.includes(state.year) || !s.box.contains(x, y))
            continue;
        auto& view = sectionView(researchRoot / s.file);
        if (view.bytes != size_t(s.width) * s.height * 2)
            continue;
        auto at = [&](int i) {
            short h;
            memcpy(&h, view.data + size_t(i) * 2, 2);
            return h;
        };
        if (at(s.box.index(x, y, s.width, s.height)) == SHRT_MIN)
            continue;
        double u = (x - s.box.w) * s.width / (s.box.e - s.box.w) - .5;
        double v = (s.box.n - y) * s.height / (s.box.n - s.box.s) - .5;
        double total = 0, weight = 0;
        for (int j = int(floor(v)); j <= int(floor(v)) + 1; ++j)
            for (int i = int(floor(u)); i <= int(floor(u)) + 1; ++i) {
                short h = at(clamp(j, 0, s.height - 1) * s.width + clamp(i, 0, s.width - 1));
                if (h == SHRT_MIN)
                    continue;
                double w = (1 - abs(u - i)) * (1 - abs(v - j));
                total += w * h;
                weight += w;
            }
        if (weight > 0) {
            floorZ = total * .1 / weight;
            return &s;
        }
    }
    return nullptr;
}

// The routed corridors provide indicative widths only. Test geometric
// half-widths directly, without the shader's minimum screen width.
int sectionChannel(double x, double y) const {
    if (!drainageVisible() || state.direct)
        return 0;
    for (auto& p : phases) {
        if (!p.includes(state.year))
            continue;
        for (auto& link : p.links) {
            if (y < min(link.y, link.b) - .02 || y > max(link.y, link.b) + .02)
                continue;
            double k = max(.15, cos((link.y + link.b) * .5 * Rad));
            double a = remainder(x - link.x, 360.) * k, b = y - link.y;
            double dx = remainder(link.a - link.x, 360.) * k, dy = link.b - link.y;
            double f = clamp((a * dx + b * dy) / max(dx * dx + dy * dy, 1e-24), 0., 1.);
            double r = lerp(link.startWidth, link.endWidth, f) / (2 * 111195.);
            a -= f * dx;
            b -= f * dy;
            if (a * a + b * b <= r * r)
                return p.id == L"rhine" ? 24 : p.id == L"yellow" ? 25 : 26;
        }
    }
    return 0;
}

// A secondary flood test is needed only when sampling a newly selected
// date or ridge before the renderer has refreshed the active flood mask.
mutable int sectionRidge = -1;
mutable vector<unsigned char> sectionFlood;
bool sectionLongmu(int selected, int cell) const {
    if (selected == floodedIndex && flooded.size() == plateau.size())
        return flooded[cell] != 0;
    if (sectionRidge != selected) {
        int seed = longmuBox.index(80.46, 34.61, 1080, 576);
        int threshold = (ridges[selected].z + 6 - 5000) * 10;
        vector<int> queue{seed};
        sectionFlood.assign(plateau.size(), 0);
        sectionFlood[seed] = 1;
        for (size_t j = 0; j < queue.size(); ++j) {
            int k = queue[j];
            for (int i : {k - 1, k + 1, k - 1080, k + 1080}) {
                if (i < 0 || i >= int(plateau.size()) || !connected[i] || sectionFlood[i] ||
                    plateau[i] > threshold)
                    continue;
                sectionFlood[i] = 1;
                queue.push_back(i);
            }
        }
        sectionRidge = selected;
    }
    return sectionFlood[cell] != 0;
}

SectionSample sectionSample(double lon, double lat) const {
    SectionSample r;
    if (!isfinite(lon) || !isfinite(lat) || lat < -90 || lat > 90 || heights.empty() || marine.empty() ||
        wet.empty() || shore.empty())
        return r;
    double x = remainder(lon, 360.), y = lat;
    if (x == 180)
        x = -180;
    const int cell = globalBox.index(x, y, 14400, 7200);
    auto result = [&](int source, int site, int spacing, bool water, double height, bool inferred) {
        r.src = source;
        r.site = site;
        r.detail = spacing;
        r.water = water;
        r.z = height;
        r.known = isfinite(height);
        r.inferred = inferred;
        return r;
    };

    // A fixed terrain hierarchy is essential for sections that cross
    // multiple map pages. Retain bathymetry before sampling land-only DSMs.
    double terrain = heights[cell];
    r.ref = terrain;
    int spacing = 2780;
    int west = int(floor(x / 15)) * 15;
    int north = clamp(int(ceil(y / 15)) * 15, -75, 90);
    for (int sec : {15, 30}) {
        if (sec == 15 && (west < 0 || west >= 60 || north <= 15 || north > 60))
            continue;
        int n = 54000 / sec;
        Box tile{double(west), double(north - 15), double(west + 15), double(north)};
        Str file = L"relief/" + to_wstring(sec) + L"_" + to_wstring(west) + L"_" + to_wstring(north) + L".i16";
        short z, base;
        if (sectionCell(file, n * n, tile.index(x, y, n, n), z, &base) && z != SHRT_MIN) {
            terrain = .5 * z;
            r.ref = base == SHRT_MIN ? NAN : .5 * base;
            spacing = sec == 15 ? 463 : 927;
            break;
        }
    }
    if (spacing == 2780) {
        short grid, original;
        if (sectionCell(L"earth.i16", 14400 * 7200, cell, grid, &original))
            r.ref = original == SHRT_MIN ? NAN : double(original);
        if (heights[cell] == SHRT_MIN)
            return r;
    }
    double oceanFloor = r.ref;
    bool changed = terrain != r.ref || wet[cell] == 3 || wet[cell] == 5;
    bool marineHere = marineAt(x, y) >= .5;
    // Interpolate the signed distance with periodic longitude, including
    // the two columns straddling the antimeridian.
    double u = (180 + x) * 40 - .5, v = (90 - y) * 40 - .5;
    int a = int(floor(u)), b = int(floor(v));
    auto distanceAt = [&](int i, int j) {
        return double(shore[clamp(j, 0, 7199) * 14400 + (i + 14400) % 14400]);
    };
    double coast = lerp(lerp(distanceAt(a, b), distanceAt(a + 1, b), u - a),
                        lerp(distanceAt(a, b + 1), distanceAt(a + 1, b + 1), u - a), v - b);
    bool water = coast < 0;
    double seaZ = waterLevel.empty() ? NAN : relativeSea(x, y);
    int shift = transitions.empty() ? 0 : difference(x, y);
    if (marineHere && (shift == 1 || shift == 2) && abs(terrain - seaZ) < 12)
        water = shift == 1;
    if (spacing < 2780 && abs(y) > 59 && marineHere && abs(coast) < 44 && isfinite(seaZ))
        water = terrain < seaZ;
    bool inferred = changed || water != (coast < 0);
    bool seaBed = wet[cell] == 1 && coast < 0 && oceanFloor < 0 && !changed;
    bool landGrid = false;
    int site = 0;
    if ((x >= 16 && x < 40 && y >= 28 && y < 45) || (x >= 13 && x <= 21 && y >= 57 && y <= 62) ||
        (x >= 29 && x <= 34 && y >= 20 && y <= 24) || (x >= -71 && x <= -67 && y >= -18 && y <= -14)) {
        int w = int(floor(x)), top = int(ceil(y));
        Box tile{double(w), double(top - 1), double(w + 1), double(top)};
        Str file = L"basin/" + to_wstring(w) + L"_" + to_wstring(top - 1) + L".i16";
        short z, base;
        if (sectionCell(file, 1200 * 1200, tile.index(x, y, 1200, 1200), z, &base) && z != SHRT_MIN) {
            if (marineHere && abs(coast) < 127)
                water = z == 0;
            if (!water || !marineHere) {
                terrain = z * .2;
                r.ref = base == SHRT_MIN ? NAN : base * .2;
                spacing = 93;
                landGrid = true;
            }
            inferred |= base != z;
            seaBed &= base == z;
        }
    }

    // Reconstruct local cell classes from the same version bytes as the
    // map. A regional land DEM may be zero over water. It is never a bed.
    bool localWater = false;
    for (int i = int(patches.size()) - 1; i >= 0; --i) {
        auto& p = patches[i];
        if (!p.box.contains(x, y) || i >= int(available.size()) || !available[i])
            continue;
        int k = p.box.index(x, y, p.w, p.h);
        int version = state.direct || p.date != state.year || !p.mask ? 0
                      : p.file == L"tyre" && state.variant % 2        ? 2
                                                                      : 1;
        unsigned flags = 0, previous = 0;
        short z = 0, base = 0;
        if (p.mask && !sectionCell(p.file + L".rgba", p.w * p.h, k, flags, &previous))
            continue;
        if (p.unit && (!sectionCell(p.file + L".i16", p.w * p.h, k, z, &base) || z == SHRT_MIN))
            continue;
        int kind = version ? (flags >> (8 * version)) & 255 : 0;
        bool delta = p.file == L"nile" || p.file == L"canopic";
        if (delta)
            water = (marine[cell] || wet[cell] == 2) && (flags & 255);
        else if (!p.mask)
            water = z == 0;
        else
            water = kind == 1 || kind == 3 || (kind != 2 && kind != 4 && (flags & 255));
        localWater = !delta && (kind == 1 || kind == 3);
        if (localWater)
            marineHere = true;
        if (p.unit && (!water || !marineHere)) {
            terrain = z * double(p.unit);
            r.ref = base == SHRT_MIN ? NAN : base * double(p.unit);
            spacing = 31;
            landGrid = true;
        }
        site = i + 1;
        inferred |= kind != 0 || flags != previous || z != base;
        seaBed &= !kind && flags == previous && z == base;
    }

    // Dated stages have independent vertical datums. A surface-only port
    // uses its level as a drawing placeholder, never as a depth observation.
    double floorZ = NAN;
    if (auto stage = sectionStage(x, y, floorZ)) {
        site = sectionStageSite(stage->id);
        int scale = site == 20 ? 31 : site >= 17 && site <= 19 ? 927 : 0;
        if (stage->unknown())
            return result(7, site, scale, false, NAN, false);
        water = !stage->exposed && floorZ <= stage->level + .001;
        if (water && stage->mode != L"harbour" && site >= 17 && site <= 20 && floorZ < stage->level) {
            r.bed = floorZ;
            r.bedInferred = true;
        }
        bool tentative = stage->possible() || stage->mode == L"reference" || stage->mode == L"harbour";
        return result(3, site, scale, water, water ? stage->level : floorZ, !water || tentative);
    }
    if (!bed.empty() && !levels.empty() && titicacaBox.contains(x, y)) {
        int k = titicacaBox.index(x, y, 660, 600);
        if (bed[k] != SHRT_MIN) {
            // Compare integer centimetres. Label zero is between the eras.
            int best = INT_MAX, level = 0;
            for (auto& row : levels) {
                int d = abs(2 * state.year - (state.year > 0 ? 1 : -1) - 2 * row.label +
                            (row.label > 0   ? 1
                             : row.label < 0 ? -1
                                             : 0));
                if (d < best) {
                    best = d;
                    level = row.mean;
                }
            }
            int bottom = 381000 + bed[k];
            if (bottom < level) {
                r.bed = bottom * .01;
                r.bedInferred = bedGap[k] != 0;
            }
            return result(3, 13, 93, bottom < level, max(bottom, level) * .01, bedGap[k] != 0);
        }
        if (collar[k] < 36 && y < -16.217 && water)
            return result(7, 13, 93, false, NAN, false);
    }
    if (!survey.empty() && nubiaBox.contains(x, y)) {
        auto& s = survey[nubiaBox.index(x, y, 1440, 1980)];
        if (s.weight > 16383) {
            bool river = s.distance < 0;
            short h = river ? s.level : s.z;
            return result(4, 15, 31, river, h == SHRT_MIN ? NAN : h * .1, !river);
        }
    }
    if (!plateau.empty() && !connected.empty() && longmuBox.contains(x, y)) {
        int k = longmuBox.index(x, y, 1080, 576);
        if (plateau[k] == SHRT_MIN)
            return result(0, 16, 31, false, NAN, false);
        r.ref = 5000. + plateau[k] * .1;
        int selected = -1, best = INT_MAX;
        for (int i = 0; i < 6; ++i) {
            int d = abs(state.bp() - ridges[i].age);
            if (applies(i) && d < best) {
                best = d;
                selected = i;
            }
        }
        if (state.ridgeChoice >= 0 && state.ridgeChoice < 6 && applies(state.ridgeChoice))
            selected = state.ridgeChoice;
        if (selected < 0)
            return result(7, 16, 31, false, NAN, false);
        if (sectionLongmu(selected, k))
            return result(3, 16, 31, true, ridges[selected].z + 6., false);
        return result(1, 16, 31, false, r.ref, false);
    }
    if (!surround.empty() && plateauBox.contains(x, y)) {
        int k = plateauBox.index(x, y, 3600, 3600);
        if (surround[k] != SHRT_MIN) {
            r.ref = terrain = 5000. + surround[k] * .1;
            spacing = 31;
            if (localBasins(x, y))
                water = adjacentLake[k] < 0;
        }
    }
    if (hasBaltic && balticBox.contains(x, y)) {
        int age = clamp((state.bp() + 50) / 100 * 100, 1500, 2900);
        int k = balticBox.index(x, y, 3600, 3600);
        unsigned char kind = 255;
        if (age == residentBaltic && !archipelago.empty())
            kind = archipelago[k];
        else
            sectionCell(L"baltic/" + to_wstring(age) + L".u8", 3600 * 3600, k, kind);
        if (kind == 1)
            return result(4, 14, 80, true, 0., true); // SGU display datum only.
        if (kind == 2)
            return result(6, 14, 80, true, NAN, true);
        if (kind != 0 || terrain < 0)
            return result(0, 14, 80, false, NAN, false);
        return result(1, 14, spacing, false, terrain, inferred);
    }

    int region = hasBay && mobileBox.contains(x, y) ? 1 : hasPlain && ravennaBox.contains(x, y) ? 2 : 0;
    if (region) {
        int i = state.historyIndex(region);
        static const wchar_t* bay[] = {L"mobile-rs", L"mobile-mp", L"mobile-ph", L"mobile-mp_ph"};
        static const wchar_t* plain[] = {L"ravenna-modern", L"ravenna-bronze", L"ravenna-roman"};
        int n = region == 1 ? 441 * 251 : 2000 * 1080;
        int k = region == 1 ? mobileBox.index(x, y, 441, 251) : ravennaBox.index(x, y, 2000, 1080);
        auto read = [&](int v, short& value) {
            Str name = Str(L"history/") + (region == 1 ? bay[v] : plain[v]) + L".i16";
            return sectionCell(name, n, k, value) && value != SHRT_MIN;
        };
        short control, scenarioZ;
        if (read(0, control) && read(i, scenarioZ)) {
            r.ref = control * .01;
            water = region == 1 && scenarioZ < 0;
            if (water) {
                r.bed = scenarioZ * .01;
                r.bedInferred = true;
            }
            return result(4, region + 10, region == 1 ? 111 : 56, water, water ? 0. : scenarioZ * .01, true);
        }
    }
    if (kameniBox.contains(x, y)) {
        if (state.year > 47 && x < 25.3857 && y < 36.4025 && landGrid && terrain > 42) {
            double f = clamp((terrain - 42.) / 34., 0., 1.);
            return result(4, 22, spacing, false, terrain * f * f * (3 - 2 * f), true);
        }
        return result(4, 22, spacing, true, seaZ, true);
    }
    if ((!water || !marineHere) && formerBay(x, y))
        return result(2, 0, spacing, true, seaZ, true);
    if (water) {
        if (!marineHere)
            return result(6, site, spacing, true, NAN, inferred);
        if (seaBed && !localWater && oceanFloor < seaZ)
            r.bed = oceanFloor;
        return result(localWater ? 4 : 2, site, spacing, true, seaZ, localWater || inferred || !seaBed);
    }
    if (hasIce && iceBox.contains(x, y) && terrain > 0 && coast > 0) {
        int snap = clamp(int(round((2000 - state.year - (state.year < 0 ? 1 : 0)) / 50.)), 30, 60);
        Str name = L"ice/" + to_wstring(snap * 50) + L".i16";
        double col = (x - iceBox.w) * 10 - .5, row = (iceBox.n - y) * 10 - .5;
        auto at = [&](int i, int j) {
            int k = clamp(j, 0, 249) * 650 + clamp(i, 0, 649);
            short h = 0;
            if (iceIdx == snap && !iceDelta.empty())
                h = iceDelta[k];
            else
                sectionCell(name, 650 * 250, k, h);
            return h == SHRT_MIN ? 0. : .1 * h;
        };
        int i = int(floor(col)), j = int(floor(row));
        double delta =
            lerp(lerp(at(i, j), at(i + 1, j), col - i), lerp(at(i, j + 1), at(i + 1, j + 1), col - i), row - j);
        auto ease = [](double d) {
            d = clamp(d, 0., 1.);
            return d * d * (3 - 2 * d);
        };
        if (abs(delta) > .05)
            return result(5, 23, 10000, false,
                          terrain + delta * ease(terrain / 435.) * ease(coast * 4 / 127 / 3.1), true);
    }
    if (int channel = sectionChannel(x, y))
        return result(8, channel, spacing, true, NAN, true);
    return result(inferred && site ? 4 : 1, site, spacing, false, terrain, inferred);
}
