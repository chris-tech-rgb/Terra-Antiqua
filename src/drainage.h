// Schematic drainage on the globe. This is not a dated bank survey.
// Paging in geographic coordinates keeps each stroke registered under tilt.
struct DrainSegment {
    double x, y, a, b;
    int rank;
};
vector<DrainSegment> drainage;
vector<unsigned char> alluvial;
Box riverBox{};
double lastSpan = 0;
bool showDrainage = true;
void loadDrainage() {
    auto root = reconstruction / L"river-axes.tsv";
    if (!fs::exists(root))
        return;
    ifstream river(root);
    string row;
    while (getline(river, row)) {
        auto i = row.find('\t');
        ensure(i != string::npos && i + 3 < row.size() && row[i + 2] == '\t', "Invalid drainage record");
        int rank = row[i + 1] - '0';
        istringstream line(row.substr(i + 3));
        double x = 0, y = 0, a, b;
        char comma;
        bool first = true;
        vector<pair<double, double>> vertices;
        while (line >> a >> comma >> b) {
            ensure(comma == ',' && abs(a) <= 180 && abs(b) <= 90 && rank >= 0 && rank <= 2,
                   "Invalid river axis");
            if (first || abs(a - x) < 180)
                vertices.emplace_back(a, b);
            first = false;
            x = a;
            y = b;
        }
        // A single round of corner cutting reduces the angularity of the
        // cartographic line. It must not invent tributaries or cross gaps.
        for (size_t i = 1; i < vertices.size(); ++i) {
            auto [lon, lat] = vertices[i - 1];
            auto [e, n] = vertices[i];
            double t = min(.19, .009 / max(1e-6, max(abs(e - lon), abs(n - lat))));
            double u = i == 1 ? lon : lerp(lon, e, t), v = i == 1 ? lat : lerp(lat, n, t);
            if (i > 1)
                drainage.push_back({x, y, u, v, rank});
            x = i + 1 == vertices.size() ? e : lerp(e, lon, t);
            y = i + 1 == vertices.size() ? n : lerp(n, lat, t);
            drainage.push_back({u, v, x, y, rank});
        }
    }
    if (fs::exists(reconstruction / L"floodplains.u8"))
        alluvial = binary<unsigned char>((reconstruction / L"floodplains.u8").wstring(), 14400 * 7200);
}
bool deltaRisk(double x, double y) const {
    return !alluvial.empty() && alluvial[globalBox.index(x, y, 14400, 7200)] != 0;
}
void pageDrainage() {
    auto& t = state.camera;
    if (!showDrainage || drainage.empty() || t.dist > 5200000 || state.direct) {
        args.channels = {};
        return;
    }
    double span = .25;
    while (span < 128 && span < t.dist / 42500.)
        span *= 2;
    double x = round(t.x * 4 / span) * span / 4, y = round(t.y * 4 / span) * span / 4;
    auto& b = riverBox;
    args.channels = {x - span * .5, y - span * .5, x + span * .5, y + span * .5};
    if (lastSpan == span && b.w == x - span * .5 && b.s == y - span * .5)
        return;
    lastSpan = span;
    b = {x - span * .5, y - span * .5, x + span * .5, y + span * .5};
    constexpr int n = 3072;
    vector<unsigned char> layer(n * n, 0);
    for (auto& s : drainage) {
        if (min(s.y, s.b) > b.n || max(s.y, s.b) < b.s || (span >= 64 && s.rank == 2))
            continue;
        double wrap = round((x - s.x) / 360) * 360;
        if (min(s.x, s.a) + wrap > b.e || max(s.x, s.a) + wrap < b.w)
            continue;
        double u = (s.x + wrap - b.w) * n / span - .5, v = (b.n - s.y) * n / span - .5;
        double du = (s.a - s.x) * n / span, dv = (s.y - s.b) * n / span;
        int steps = max(1, int(ceil(max(abs(du), abs(dv)) * 1.8)));
        for (int j = 0; j <= steps; ++j) {
            double fraction = double(j) / steps;
            double px = u + du * fraction, py = v + dv * fraction;
            if (px < -4 || px > n + 4 || py < -4 || py > n + 4)
                continue;
            double lon = lerp(s.x, s.a, fraction), lat = lerp(s.y, s.b, fraction);
            int k = globalBox.index(lon, lat, 14400, 7200);
            // On mobile plains and over later impoundments an inferred course
            // cannot be located from the surviving axis. Leave the gap visible.
            if (deltaRisk(lon, lat) || wet[k] == 3 || wet[k] == 5)
                continue;
            // Stroke size is a readability choice in texture pixels.
            double width = clamp(1.32 * t.dist / (span * 33000.), .78, 1.46) * (1. - .19 * s.rank);
            for (int yy = max(0, int(py) - 3); yy <= min(n - 1, int(py) + 3); ++yy)
                for (int xx = max(0, int(px) - 3); xx <= min(n - 1, int(px) + 3); ++xx) {
                    double d = sqrt((xx - px) * (xx - px) + (yy - py) * (yy - py));
                    auto& value = layer[yy * n + xx];
                    value = max(value, (unsigned char)int(clamp(width + .62 - d, 0., 1.) * 255));
                }
        }
    }
    texture(34, DXGI_FORMAT_R8_UNORM, n, n, 1, layer.data(), true);
}
