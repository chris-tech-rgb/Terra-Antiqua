// Modelled channels on the globe. These are not dated bank surveys.
// Paging in geographic coordinates keeps each stroke registered under tilt.
struct DrainSegment {
    double x, y, a, b;
    int rank;
    double startWidth, endWidth;
    unsigned reach = 0;
};
vector<DrainSegment> drainage;
vector<unsigned char> alluvial;
Box riverBox{};
double lastSpan = 0;
bool showDrainage = true;
// Short Natural Earth v5.0.0 Lake Centerline prefixes only. The key is
// the exact screened TSV terminal in 1e-5 degrees. Comments give the
// zero-based source centerline/lake rows. See docs/river-axes.md.
void lakeContact(double x, double y, int rank, double width, size_t tip, bool start) {
    if (alluvial.empty())
        return;
    using PointE5 = pair<int, int>;
    static const map<PointE5, vector<PointE5>> contacts = {
        {{4847108, -1762716}, {{4847109, -1762713}, {4847330, -1761743}}},                      // 19/735
        {{4859678, -1739681}, {{4858080, -1739506}}},                                           // 19/735
        {{-6877033, -4566028}, {{-6877019, -4566019}, {-6876272, -4564995}}},                   // 134/606
        {{9206748, 3521935}, {{9207420, 3522521}}},                                             // 152/696
        {{9229858, 3522297}, {{9227566, 3522267}}},                                             // 152/696
        {{2918984, -591243}, {{2921068, -591885}}},                                             // 158/477
        {{12383516, 4572419}, {{12384300, 4571998}}},                                           // 164/1033
        {{-5787214, -1751127}, {{-5787212, -1751126}, {-5787068, -1751103}}},                   // 170/690
        {{2888682, -848358}, {{2888721, -848358}, {2889733, -848962}}},                         // 174/491
        {{7453174, 3430163}, {{7453451, 3430440}}},                                             // 324/709
        {{2920615, -333441}, {{2920773, -335722}}},                                             // 351/477
        {{11928418, 3271828}, {{11928300, 3272510}}},                                           // 365/546
        {{10019570, 7516865}, {{10019482, 7515847}, {10018740, 7514172}, {10018726, 7513576}}}, // 377/538
        {{3557690, 3272028}, {{3557947, 3272454}}},                                             // 533/576
        {{3559888, 3289973}, {{3559717, 3287934}, {3559690, 3287486}}},                         // 533/576
        {{9707202, 3493061}, {{9707575, 3493194}}},                                             // 695/554
        {{3527783, -1475750}, {{3526671, -1473932}}},                                           // 701/485
        {{3525732, -1450433}, {{3525186, -1451849}, {3524952, -1453309}}},                      // 701/485
        {{-5414337, -224490},
         {{-5414348, -224505},
          {-5414355, -224505},
          {-5414360, -224505},
          {-5415840, -224749},
          {-5416188, -224770}}},                                        // 746/679
        {{3289307, 131147}, {{3288117, 132423}}},                       // 750/543
        {{-795781, 5345446}, {{-795780, 5345792}}},                     // 822/706
        {{-800415, 5366652}, {{-801207, 5365838}}},                     // 822/706
        {{1178101, 6192049}, {{1178125, 6192060}, {1178283, 6192176}}}, // 828/622
        {{2773399, 5899354}, {{2773398, 5899352}, {2771974, 5898670}}}, // 886/501
        {{1455148, 6099771},
         {{1455151, 6099775}, {1455190, 6099763}, {1455225, 6099743}, {1457516, 6097552}}}, // 929/645
        {{1497305, 6072809}, {{1497280, 6072834}, {1496565, 6073376}}},                     // 929/645
        {{613330, 4620461}, {{614062, 4621516}, {614810, 4622016}, {615917, 4622933}}},     // 932/535
        {{3104272, 5995100}, {{3106618, 5995062}}},                                         // 959/472
        {{918286, 4767067}, {{921505, 4766168}}},                                           // 967/542
        {{17605975, -3869382}, {{17605909, -3869391}, {17605447, -3870078}}},               // 1058/1323
        {{-13523486, 6139350}, {{-13523499, 6139313}, {-13523659, 6138791}}},               // 1133/293
        {{-9199177, 5011682},
         {{-9199163, 5011677}, {-9199146, 5011677}, {-9198308, 5011848}, {-9197313, 5011286}}},     // 1135/282
        {{-9095591, 4983625}, {{-9096008, 4982145}}},                                               // 1135/280
        {{-9884010, 6362190}, {{-9884014, 6362202}, {-9883267, 6363702}}},                          // 1145/286
        {{-10124194, 5965554}, {{-10124155, 5965515}, {-10122869, 5964040}, {-10122782, 5963919}}}, // 1147/288
        {{-10019868, 5974124}, {{-10019866, 5974123}, {-10019774, 5974011}}},                       // 1147/290
        {{-9878149, 6077961}, {{-9878549, 6078156}}},                                               // 1147/290
        {{-8155521, 2921117}, {{-8155522, 2921120}, {-8155725, 2921577}}},                          // 1169/113
        {{-12457549, 6696784}, {{-12457723, 6693796}}},                                             // 1177/291
        {{-11034053, 4457184},
         {{-11034050, 4457172}, {-11034050, 4457136}, {-11034204, 4455163}, {-11034139, 4454671}}}, // 1275/54
        {{-11629680, 6306130}, {{-11628892, 6305158}, {-11628531, 6304753}}},                       // 1291/181
        {{-11599180, 6278271}, {{-11599175, 6278266}, {-11598296, 6277483}}},                       // 1291/6
        {{-10694653, 5581989}, {{-10696738, 5581464}, {-10697933, 5581403}}},                       // 1341/146
        {{-10655313, 5569993}, {{-10655303, 5569982}, {-10654095, 5569207}}},                       // 1341/147
        {{-10614857, 5576390},
         {{-10614861, 5576386},
          {-10614854, 5576386},
          {-10613965, 5575776},
          {-10612329, 5574518},
          {-10610634, 5573808}}},                                                                   // 1341/245
        {{-10501230, 5917316}, {{-10501550, 5917621}}},                                             // 1348/80
        {{-10554980, 5915026}, {{-10553252, 5914699}, {-10552266, 5914390}}},                       // 1348/80
        {{-10818006, 6468575}, {{-10818027, 6468561}, {-10819004, 6467902}, {-10820898, 6467054}}}, // 1385/133
        {{-9699455, 6615142}, {{-9699463, 6615143}, {-9699546, 6615168}, {-9700910, 6615067}}},     // 1385/266
        {{-9790145, 5470474}, {{-9790146, 5470466}, {-9789722, 5469172}, {-9789613, 5468949}}},     // 1391/158
        {{-8587140, 1209781}, {{-8587139, 1209777}, {-8586365, 1208860}}},                          // 1419/13
        {{-8476914, 1111769}, {{-8476982, 1111755}, {-8478249, 1111473}}},                          // 1419/13
        {{-9710327, 6476130}, {{-9710962, 6475434}}},                                               // 1421/246
        {{-9763018, 6297932}, {{-9763420, 6296291}, {-9764191, 6294704}}},                          // 1423/98
        {{-9549712, 6404999}, {{-9549749, 6405065}, {-9550139, 6405952}, {-9550242, 6406530}}},     // 1423/30
        {{-13324487, 6044855}, {{-13324262, 6044756}}},                                             // 1450/65
    };
    auto hit = contacts.find({int(lround(x * 100000)), int(lround(y * 100000))});
    if (hit == contacts.end())
        return;
    // The distance texture is sampled at cell centres, with negative
    // values underwater. A nearest lake class alone can still be dry.
    auto coast = [&](double lon, double lat) {
        double u = (lon + 180.) * 40. - .5, v = (90. - lat) * 40. - .5;
        int k = int(v) * 14400 + int(u);
        double f = u - int(u);
        return lerp(lerp(double(shore[k]), double(shore[k + 1]), f),
                    lerp(double(shore[k + 14400]), double(shore[k + 14401]), f), v - int(v));
    };
    if (coast(x, y) < -5.)
        return;
    bool entered = false;
    vector<DrainSegment> tail;
    for (auto [a, b] : hit->second) {
        double e = a / 100000., n = b / 100000.;
        // Check each intersected cell, including very short corner
        // crossings. Never bridge bare ground, a dam, a delta or the sea.
        vector<double> cuts{0., 1.};
        auto split = [&](double p, double q) {
            for (int h = int(floor(min(p, q) * 40)) + 1; h < max(p, q) * 40; ++h)
                cuts.push_back((h / 40. - p) / (q - p));
        };
        split(x, e);
        split(y, n);
        sort(cuts.begin(), cuts.end());
        double prev = 0.;
        for (double t : cuts) {
            for (double f : {(prev + t) * .5, t}) {
                int k = globalBox.index(lerp(x, e, f), lerp(y, n, f), 14400, 7200);
                if (alluvial[k] || (wet[k] != 2 && (entered || wet[k] != 4)))
                    return;
                entered = wet[k] == 2;
            }
            prev = t;
        }
        tail.push_back({x, y, e, n, rank, width, width});
        x = e;
        y = n;
    }
    if (entered && coast(x, y) < -5.) {
        // Round the terminal elbow only inside the already screened
        // corridor. The point of contact with open water stays fixed.
        auto& first = tail.front();
        auto& incoming = drainage[tip];
        double px = first.x, py = first.y;
        double ax = start ? incoming.a : incoming.x, ay = start ? incoming.b : incoming.y;
        double t = min(.38, .004 / max(1e-8, hypot(ax - px, ay - py)));
        double u = min(.38, .004 / max(1e-8, hypot(first.a - px, first.b - py)));
        double lx = lerp(px, ax, t), ly = lerp(py, ay, t), rx = lerp(px, first.a, u), ry = lerp(py, first.b, u);
        vector<DrainSegment> bend;
        double lastX = lx, lastY = ly;
        for (int i = 1; i <= 8; ++i) {
            double a = i / 8., b = 1 - a;
            double xx = b * b * lx + 2 * a * b * px + a * a * rx, yy = b * b * ly + 2 * a * b * py + a * a * ry;
            int k = globalBox.index(xx, yy, 14400, 7200);
            if (alluvial[k] || wet[k] == 1 || wet[k] == 3 || wet[k] == 5)
                break;
            bend.push_back({lastX, lastY, xx, yy, rank, width, width});
            lastX = xx;
            lastY = yy;
        }
        if (bend.size() == 8) {
            (start ? incoming.x : incoming.a) = lx;
            (start ? incoming.y : incoming.b) = ly;
            first.x = rx;
            first.y = ry;
            drainage.insert(drainage.end(), bend.begin(), bend.end());
        }
        drainage.insert(drainage.end(), tail.begin(), tail.end());
        ++lakeCount;
    }
}
int outletCount = 0, lakeCount = 0;
void loadDrainage() {
    auto root = reconstruction / L"channel-form.tsv";
    bool scaled = fs::exists(root);
    if (!scaled)
        root = reconstruction / L"river-axes.tsv";
    if (!fs::exists(root))
        return;
    if (fs::exists(reconstruction / L"floodplains.u8"))
        alluvial = binary<unsigned char>((reconstruction / L"floodplains.u8").wstring(), 14400 * 7200);
    using Mouth = pair<int, int>;
    map<Mouth, pair<double, double>> outlets;
    ifstream tips(reconstruction / L"estuary-contacts.tsv");
    double sx, sy, ex, ey;
    while (tips >> sx >> sy >> ex >> ey) {
        ensure(abs(sx) <= 180 && abs(ex) <= 180 && abs(sy) <= 90 && abs(ey) <= 90 &&
                   hypot(ex - sx, ey - sy) < .15,
               "Invalid river mouth");
        outlets[{int(lround(sx * 100000)), int(lround(sy * 100000))}] = {ex, ey};
    }
    auto outlet = [&](double x, double y, int rank, double scale) {
        auto it = outlets.find({int(lround(x * 100000)), int(lround(y * 100000))});
        if (it == outlets.end() || alluvial.empty())
            return;
        auto [e, n] = it->second;
        if (marineAt(e, n) < .95 || field(shore, globalBox, e, n, 14400, 7200) >= 0)
            return;
        for (int i = 0; i <= 32; ++i) {
            double px = lerp(x, e, i / 32.), py = lerp(y, n, i / 32.);
            int k = globalBox.index(px, py, 14400, 7200);
            if (deltaRisk(px, py) || wet[k] == 2 || wet[k] == 3 || wet[k] == 5)
                return;
        }
        drainage.push_back({x, y, e, n, rank, scale, scale});
        ++outletCount;
    };
    ifstream river(root);
    string row;
    unsigned reach = 0;
    while (getline(river, row)) {
        ++reach;
        size_t head = drainage.size();
        auto i = row.find('\t');
        ensure(i != string::npos && i + 3 < row.size() && row[i + 2] == '\t', "Invalid drainage record");
        int rank = row[i + 1] - '0';
        auto split = row.find('\t', i + 3);
        istringstream line(row.substr(i + 3, split - (i + 3)));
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
        vector<double> scale(vertices.size(), rank == 0 ? 115. : rank == 1 ? 63. : 34.);
        if (scaled) {
            ensure(split != string::npos, "Missing reach scale");
            istringstream widths(row.substr(split + 1));
            int metres;
            for (auto& value : scale) {
                ensure((widths >> metres) && abs(metres) >= 1 && abs(metres) <= 3500, "Invalid reach scale");
                value = abs(metres);
            }
            ensure(!(widths >> metres), "Reach scale count mismatch");
        }
        double previous = 0;
        // A single round of corner cutting reduces the angularity of the
        // cartographic line. It must not invent tributaries or cross gaps.
        for (size_t i = 1; i < vertices.size(); ++i) {
            auto [lon, lat] = vertices[i - 1];
            auto [e, n] = vertices[i];
            double t = min(.19, .009 / max(1e-6, max(abs(e - lon), abs(n - lat))));
            double u = i == 1 ? lon : lerp(lon, e, t), v = i == 1 ? lat : lerp(lat, n, t);
            double r = i == 1 ? scale.front() : lerp(scale[i - 1], scale[i], t);
            if (i > 1) {
                // A short quadratic fillet stays inside the original corner
                // triangle. The extra samples avoid rigid elbow joints.
                double px = x, py = y, pw = previous;
                for (int h = 1; h <= 4; ++h) {
                    double q = h * .25, k = 1 - q;
                    double nx = k * k * x + 2 * k * q * lon + q * q * u,
                           ny = k * k * y + 2 * k * q * lat + q * q * v;
                    double nw = lerp(previous, r, q);
                    drainage.push_back({px, py, nx, ny, rank, pw, nw});
                    px = nx;
                    py = ny;
                    pw = nw;
                }
            }
            x = i + 1 == vertices.size() ? e : lerp(e, lon, t);
            y = i + 1 == vertices.size() ? n : lerp(n, lat, t);
            previous = i + 1 == vertices.size() ? scale.back() : lerp(scale[i], scale[i - 1], t);
            drainage.push_back({u, v, x, y, rank, r, previous});
        }
        if (vertices.size() >= 2 && vertices.front() != vertices.back()) {
            size_t last = drainage.size() - 1;
            outlet(vertices.front().first, vertices.front().second, rank, scale.front());
            outlet(vertices.back().first, vertices.back().second, rank, scale.back());
            lakeContact(vertices.front().first, vertices.front().second, rank, scale.front(), head, true);
            lakeContact(vertices.back().first, vertices.back().second, rank, scale.back(), last, false);
        }
        for (size_t i = head; i < drainage.size(); ++i)
            drainage[i].reach = reach;
    }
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
    // A union of tapered cross sections. Store a normalized radial field,
    // not a fixed-width screen stroke. The same outer margin encloses
    // both arms at a junction. No channel depth is carved from this proxy.
    vector<unsigned char> layer(n * n, 0);
    // Distinct arms of a junction contribute once each, regardless of
    // how densely the reach was digitised. Restrict fairing to contacts.
    bool closeView = span <= 2;
    vector<unsigned> owner(closeView ? n * n : 0);
    vector<unsigned char> other(closeView ? n * n : 0);
    vector<int> junctions;
    const double metres = span * 111195 / n;
    const double margin = min(.2, 4300. / 111195 / max(.15, cos(y * Rad)));
    for (auto& s : drainage) {
        if (min(s.y, s.b) > b.n + margin || max(s.y, s.b) < b.s - margin || (span >= 64 && s.rank == 2))
            continue;
        double wrap = round((x - s.x) / 360) * 360;
        if (min(s.x, s.a) + wrap > b.e + margin || max(s.x, s.a) + wrap < b.w - margin)
            continue;
        double u = (s.x + wrap - b.w) * n / span - .5, v = (b.n - s.y) * n / span - .5;
        double du = (s.a - s.x) * n / span, dv = (s.y - s.b) * n / span;
        double aspect = max(.15, cos((s.y + s.b) * .5 * Rad));
        double floorRadius = 1.36 - .20 * s.rank;
        double r0 = hypot(floorRadius, s.startWidth / (2 * metres));
        double r1 = hypot(floorRadius, s.endWidth / (2 * metres));
        double extra = 2 * max(r0, r1) / aspect + 2;
        double norm = max(1e-9, du * du * aspect * aspect + dv * dv);
        // Traverse along the major axis to avoid quadratic work on long diagonals.
        bool horizontal = abs(du) > abs(dv);
        double start = horizontal ? u : v, along = horizontal ? du : dv;
        double base = horizontal ? v : u, across = horizontal ? dv : du;
        int first = max(0, int(floor(start + min(0., along) - extra)));
        int last = min(n - 1, int(ceil(start + max(0., along) + extra)));
        for (int i = first; i <= last; ++i) {
            double t = abs(along) < 1e-9 ? 0 : clamp((i - start) / along, 0., 1.);
            double center = base + t * across;
            int rowStart = max(0, int(floor(center - 1.5 * extra)));
            int rowEnd = min(n - 1, int(ceil(center + 1.5 * extra)));
            for (int j = rowStart; j <= rowEnd; ++j) {
                int xx = horizontal ? i : j, yy = horizontal ? j : i;
                double f = clamp(((xx - u) * du * aspect * aspect + (yy - v) * dv) / norm, 0., 1.);
                double dx = (xx - u - du * f) * aspect, dy = yy - v - dv * f;
                double radius = lerp(r0, r1, f);
                double dist = (dx * dx + dy * dy) / (radius * radius);
                if (dist >= 4)
                    continue;
                double lon = lerp(s.x, s.a, f), lat = lerp(s.y, s.b, f);
                int k = globalBox.index(lon, lat, 14400, 7200);
                if (wet[k] == 3 || wet[k] == 5 || deltaRisk(lon, lat))
                    continue;
                auto& value = layer[yy * n + xx];
                unsigned char score = (unsigned char)int((1 - .5 * sqrt(dist)) * 255 + .5);
                if (closeView) {
                    int index = yy * n + xx;
                    if (owner[index] && owner[index] != s.reach && min(value, score) > 0) {
                        auto& second = other[index];
                        if (!second)
                            junctions.push_back(index);
                        second = max(second, min(value, score));
                    }
                    if (score > value)
                        owner[index] = s.reach;
                }
                value = max(value, score);
            }
        }
    }
    for (int k : junctions) {
        // Rounded union near actual overlaps. Never connect separated
        // channels solely because their dry margins are close.
        if (layer[k] < 50 || layer[k] >= 195)
            continue;
        int r = k / n, c = k % n;
        int reach = max(2, int(round(170. / metres)));
        bool overlap = false;
        for (int y0 = max(0, r - reach); !overlap && y0 <= min(n - 1, r + reach); y0 += max(1, reach / 6))
            for (int x0 = max(0, c - reach); x0 <= min(n - 1, c + reach); x0 += max(1, reach / 6)) {
                if (other[y0 * n + x0] > 128) {
                    overlap = true;
                    break;
                }
            }
        if (!overlap)
            continue;
        double blend = max(0., 1. - (layer[k] - other[k]) / 128.);
        double extra = blend * blend * 39 * min(1., other[k] / 80.);
        layer[k] = (unsigned char)min(255., layer[k] + extra);
    }
    texture(34, DXGI_FORMAT_R8_UNORM, n, n, 1, layer.data(), true);
}