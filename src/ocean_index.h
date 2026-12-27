// Included inside Gazetteer. Footprints are query geometry only.
// Plate margins come from a separate, explicitly typed line layer.
struct MarinePath {
    Str kind;
    vector<pair<double, double>> nodes;
    double south = 90, north = -90;
    double west = 180, east = -180, last = 0;
    bool nearLongitude(double x, double degrees) const {
        return abs(remainder(x - (east + west) * .5, 360.)) <= (east - west) * .5 + degrees + 1e-9;
    }
};
struct MarineEntry {
    int id;
    Str type, url;
    vector<MarinePath> paths;
};
vector<MarineEntry> offshore;
vector<MarinePath> margins;
int marineCount = 0, trenchCount = 0;
static int family(const Str& s) {
    if (s == L"Trench")
        return 17;
    if (s.find(L"Ridge") != Str::npos || s == L"Rise")
        return 18;
    if (s == L"Basin" || s == L"Abyssal Plain" || s == L"Plain")
        return 19;
    if (s.find(L"Seamount") != Str::npos || s == L"Guyot" || s == L"Tablemount" || s == L"Peak" ||
        s == L"Knoll" || s == L"Hill")
        return 20;
    if (s.find(L"Canyon") != Str::npos || s.find(L"Channel") != Str::npos || s.find(L"Valley") != Str::npos)
        return 21;
    if (s == L"Shelf" || s.find(L"Slope") != Str::npos || s == L"Bank" || s == L"Shoal" || s == L"Reef")
        return 22;
    if (s == L"Trough" || s == L"Rift")
        return 23;
    if (s == L"Plateau" || s == L"Terrace")
        return 24;
    if (s.find(L"Fracture") != Str::npos)
        return 25;
    if (s == L"Deep" || s == L"Hole")
        return 26;
    if (s == L"Plate")
        return 28;
    if (s == L"Diffuse zone")
        return 29;
    return 27;
}
static Str oceanTerm(const Str& k) {
    if (k == L"Slope")
        return L"Marine slope";
    if (k == L"Ground")
        return L"Marine ground";
    return k;
}
static Str translatedKey(const Str& key) {
    auto it = localeText.find(key);
    return it == localeText.end() ? Str{} : it->second;
}
void loadOcean() {
    for (bool plate : {false, true}) {
        use(plate ? L"plates" : L"seabed", 8, [&](auto& a) {
            Entry e;
            e.key = a[0];
            e.category = family(a[1]);
            e.x = stod(a[2]);
            e.y = stod(a[3]);
            e.sourceRow = int(offshore.size());
            e.en = a[4];
            e.aliases = a[5];
            e.source = a[6];
            int id = add(std::move(e));
            auto& item = all[id];
            item.words += fold(a[1]) + L"|" + fold(translatedKey(oceanTerm(a[1]))) + L"|";
            if (!plate)
                ++marineCount;
            if (item.category == 17)
                ++trenchCount;
            offshore.push_back({id, a[1], a[7]});
        });
        use(plate ? L"plate-shapes" : L"seabed-shapes", 3, [&](auto& a) {
            MarinePath path;
            path.kind = a[1];
            wistringstream stream(a[2]);
            double x, y;
            wchar_t comma;
            while (stream >> x >> comma >> y) {
                ensure(comma == ',' && abs(x) <= 180 && abs(y) <= 90, "Invalid reference vertex");
                path.south = min(path.south, y);
                path.north = max(path.north, y);
                path.last = path.nodes.empty() ? x : path.last + remainder(x - path.nodes.back().first, 360.);
                path.west = min(path.west, path.last);
                path.east = max(path.east, path.last);
                path.nodes.emplace_back(x, y);
            }
            ensure(!path.nodes.empty() && stream.eof(), "Missing reference positions");
            if (plate && a[0] == L"boundary")
                margins.push_back(std::move(path));
            else {
                int id = find(a[0]);
                ensure(id >= 0 && all[id].category >= 17 && all[id].category <= 29,
                       "Invalid marine feature ID");
                offshore.at(all[id].sourceRow).paths.push_back(std::move(path));
            }
        });
    }
    // Reading only. Never offer a coordinate, hit target or map label.
    if (!offshore.empty()) {
        Entry e;
        e.key = L"reading-eurasia";
        e.category = 30;
        e.en = L"Eurasian mainland";
        e.zh = translatedKey(e.en);
        e.aliases = L"Eurasia|" + translatedKey(L"Eurasian landmass");
        add(std::move(e));
    }
}
static bool containsWaterFeature(const MarineEntry& obj, double x, double y, double tolerance) {
    bool inside = false;
    double c = max(.002, cos(y * Rad)), pad = tolerance / 111195.;
    for (auto& path : obj.paths) {
        if (y < path.south - pad || y > path.north + pad || !path.nearLongitude(x, pad / c))
            continue;
        const auto& v = path.nodes;
        if (path.kind == L"point") {
            if (hypot(remainder(v[0].first - x, 360.) * c, v[0].second - y) <= pad)
                return true;
            continue;
        }
        bool ring = path.kind == L"area";
        // Keep the entire ring in one longitude frame near the query.
        double first = v.front().first;
        double ref = ring ? (path.east + path.west) * .5 : x;
        double q = ref + remainder(x - ref, 360.);
        double px = ring ? first : x + remainder(first - x, 360.), py = v.front().second;
        for (size_t j = 1; j < v.size() + size_t(ring); ++j) {
            auto [lon, lat] = v[j % v.size()];
            double nx = px + remainder(lon - px, 360.);
            if (ring) {
                if ((lat > y) != (py > y) && px + (nx - px) * (y - py) / (lat - py) > q)
                    inside = !inside;
            } else {
                double ax = remainder(px - x, 360.) * c, ay = py - y, bx = (nx - px) * c, by = lat - py;
                double u = clamp(-(ax * bx + ay * by) / max(1.e-14, bx * bx + by * by), 0., 1.);
                if (hypot(ax + bx * u, ay + by * u) <= pad)
                    return true;
            }
            px = nx;
            py = lat;
        }
    }
    return inside;
}
