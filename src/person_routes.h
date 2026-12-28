// The selected lines provide geographical context for the two accounts.
// Read original road vertices, independently of the road display filters.
// Never interpolate between disconnected records or between stop markers.
struct PassageTrace {
    int fid;
    bool shared;
    vector<SeaPoint> points;
    int trip;
    vector<SeaPoint> wide{};
};
vector<vector<PassageTrace>> personPaths;
int trailDashes = 0, seaGaps = 0;
void loadPersonPaths() {
    personPaths.assign(directory.people.size(), {});
    for (int i = 0; i < int(directory.people.size()); ++i) {
        const auto& record = directory.people[i];
        const bool poem = record.horace();
        auto& traces = personPaths[i];
        auto road = [&](int signedId, bool shared = false, bool resume = false, int trip = -1) {
            int id = abs(signedId);
            const vector<SeaPoint>* source = nullptr;
            for (auto& r : directory.roadParts)
                if (r.fid == id && r.article == directory.appia)
                    source = &r.path;
            if (!source) {
                auto it = directory.network.find(id);
                if (it == directory.network.end() || it->second.grade > 1)
                    return;
                source = &it->second.points;
            }
            vector<SeaPoint> points = *source;
            if (id == 14090) {
                // This file runs from Tarracina towards Rome. Cut at the
                // nearest point on the source line, never at the town pin.
                const auto& place = record.stops[poem ? record.trips[record.primary].start + (resume ? 3 : 2) : int(record.stops.size()) - 3];
                double best = .0001;
                size_t split = 0;
                SeaPoint cut;
                for (size_t j = 1; j < points.size(); ++j) {
                    auto [x, y] = points[j - 1];
                    auto [u, v] = points[j];
                    double k = cos(place.y * Rad), dx = (u - x) * k, dy = v - y;
                    double t = clamp(((place.x - x) * k * dx + (place.y - y) * dy) /
                                     max(1.e-20, dx * dx + dy * dy), 0., 1.);
                    double a = lerp(x, u, t), b = lerp(y, v, t);
                    double distance = (a - place.x) * (a - place.x) * k * k + (b - place.y) * (b - place.y);
                    if (distance < best) {
                        best = distance;
                        cut = {a, b};
                        split = j;
                    }
                }
                if (!split)
                    return;
                if (resume) {
                    points.resize(split);
                    points.push_back(cut);
                } else {
                    points.erase(points.begin(), points.begin() + split - 1);
                    points.front() = cut;
                }
            }
            if (signedId < 0)
                reverse(points.begin(), points.end());
            traces.push_back({id, shared, std::move(points), trip >= 0 ? trip : (poem ? record.primary : 5)});
        };
        auto sea = [&](int trip, const Str& key, int begin = 0) {
            auto v = directory.seaRecords.find(directory.find(key));
            if (v == directory.seaRecords.end())
                return;
            for (int k = begin; k < int(v->second.legs.size()); ++k)
                traces.push_back({0, false, courseSamples(v->second.legs[k], 400.), trip});
        };
        // Additional paths are possible open-water corridors only. Leave
        // unknown landfalls, offshore references and storm drift unresolved.
        auto offshore = [&](int trip, const vector<SeaPoint>& points) {
            traces.push_back({0, false, courseSamples(points, 225.), trip});
        };
        if (record.account == Gazetteer::PersonRecord::Pliny) {
            offshore(0, {{14.102,40.762}, {14.15,40.746}, {14.24,40.744},
                         {14.32,40.752}, {14.4,40.737}, {14.463,40.712}});
            continue;
        }
        // Textual observations with no surveyed route must never inherit a different traveller's lines.
        if (!record.usesRoads())
            continue;
        if (!poem) {
            auto roads = [&](int trip, initializer_list<int> ids) {
                for (int id : ids)
                    road(id, false, false, trip);
            };
            roads(1, {5008, 5009, 5126});
            sea(1, L"voyage-seleucia");
            sea(1, L"voyage-paphos");
            roads(1, {5572, 5611, 5613, 5620, 5621, -5563, -6167, 6160,
                      6163, 6164, -6150, -6148, -6149, -6147, -6015});
            roads(1, {-5570, -5521, 5527, 5528});
            offshore(1, {{30.69,36.834}, {30.79,36.42}, {31.51,36.01}, {32.53,35.81},
                         {33.43,35.89}, {34.46,36.03}, {35.1,36.08}, {35.84,36.1}});
            sea(3, L"voyage-samothrace");
            roads(3, {-3013, -3014, -3012, -3011, -3003, -3002, -3001, -3000, -2994, -2993,
                      -2988, -2987, -2986, -2985, -2982, 2447, 2446});
            offshore(3, {{23.026, 37.879}, {23.208, 37.844}, {23.477, 37.834}, {23.638, 37.755},
                         {23.93, 37.59}, {24.122, 37.569}, {24.257, 37.482}, {24.339, 37.494},
                         {24.442, 37.532}, {24.534, 37.535}, {24.735, 37.543}, {24.823, 37.507},
                         {24.815, 37.384}, {24.92, 37.32}, {25.38, 37.355}, {25.66, 37.45},
                         {25.94, 37.667}, {26.17, 37.874}, {26.54, 37.932}, {26.941, 37.945},
                         {27.18, 37.92}});
            offshore(4, {{24.43, 40.892}, {24.55, 40.839}, {24.654, 40.804}, {24.744, 40.804},
                         {24.817, 40.817}, {24.964, 40.737}, {25.18, 40.57}, {25.3, 40.356},
                         {25.57, 40.06}, {25.896, 39.98}, {26.106, 39.876}, {26.11, 39.77}});
            // Only the second leg belongs to Paul. Acts 20:13 separates his
            // overland walk to Assos from the companions' course by ship.
            roads(4, {-7004, -7003, -7002, -7001});
            sea(4, L"voyage-assos", 1);
            offshore(4, {{26.609, 39.117}, {26.648, 38.924}, {26.36, 38.769}, {26.294, 38.634},
                         {26.333, 38.534}, {26.316, 38.467}, {26.208, 38.401}, {26.207, 38.231},
                         {26.36, 37.951}, {26.38, 37.673}, {26.397, 37.55}, {26.5, 37.488},
                         {26.68, 37.512}, {26.892, 37.545}, {27.091, 37.524}});
            for (const auto& leg : sailingLegs())
                offshore(4, leg);
            offshore(4, {{35.161,33.257}, {35.113,33.168}, {35.066,33.02}, {35.038,32.911}});
            roads(4, {-3320, -3321, -3319, -3270, -3269, -3268, 3342, 3343, 3351, 3626, 3630, 3627, 3628, 3629});
            roads(5, {-3629, -3628, -3627, -3630, -3626, -3351, -3343, -3342, 3268, 3269, 3270, 3319, 3321, 3320});
            sea(5, L"voyage-sidon");
            offshore(5, {{14.64,35.94}, {14.92,36.22}, {15.24,36.5},
                         {15.38,36.76}, {15.392,37.043}});
        }
        if (poem) {
            for (int id : {-14485, -14092, -14093, -14091, -14090})
                road(id, true);
            // No secure alignment for the overnight boat or the towpath.
            road(-14090, false, true);
            for (int id : {-14089, -14087, -14088, -14086, -14082, -14083, -14084, -14085,
                           -14081, -14080, -14079, -14078})
                road(id);
            // Stop at Beneventum. Resume with a possible corridor in Apulia.
            for (int id : {-14161, -14048, 14174, -14158, -14157, 14050, -14044, -14040, -14039})
                road(id);
        } else {
            const auto voyage = directory.seaRecords.find(directory.find(L"voyage-syracuse"));
            if (voyage != directory.seaRecords.end())
                for (auto& leg : voyage->second.legs)
                    traces.push_back({0, false, courseSamples(leg, 175.), 5});
            // Offshore guide only. Do not infer a berth or the road from Puteoli.
            traces.push_back({0, false, courseSamples({
                {15.591, 38.062}, {15.585, 38.129}, {15.60, 38.18}, {15.618, 38.216},
                {15.63, 38.237}, {15.642, 38.249}, {15.658, 38.26}, {15.665, 38.278},
                {15.651, 38.301}, {15.56, 38.38}, {15.36, 38.68}, {15.12, 39.26},
                {14.80, 39.91}, {14.43, 40.34}, {14.12, 40.50}, {14.10, 40.66},
                {14.118, 40.76}}, 175.), 5});
            for (int id : {14090, 14091, 14093, 14092, 14485})
                road(id, true);
        }
    }
}
void paintPersonRoutes() {
    trailDashes = seaGaps = 0;
    if (!showPeople || !humanVisible() || footprints.empty() || hidden || !showPersonRoutes)
        return;
    if (personPaths.size() != directory.people.size())
        loadPersonPaths();
    const bool moving = !printing && inMotion();
    const auto& camera = gfx.camera;
    const RoadView routeView(camera);
    const double ca = cos(camera.lat * Rad), sa = sin(camera.lat * Rad);
    const double cl = cos(camera.lon * Rad), sl = sin(camera.lon * Rad);
    // Camera::project with the sample's unit vector already rotated into
    // this view. Retain both the sea-level and actual-height visibility tests.
    auto project = [&](V3 q, double height, float& x, float& y) {
        V3 p = q * (Earth + height) - V3{0, 0, Earth} - camera.eye;
        double d = p.dot(camera.look);
        if (d <= 0 || q.dot(p) > 0)
            return false;
        x = float(camera.width * .5 * (1 + camera.offset + p.dot(camera.right) / (d * camera.angle * camera.aspect)));
        y = float(camera.height * .5 * (1 - p.dot(camera.up) / (d * camera.angle)));
        return x >= 0 && x < camera.width && y >= 0 && y < camera.height;
    };
    const bool comparison = count_if(footprints.begin(), footprints.end(),
                                     [&](auto& f) { return visiblePerson(f); }) > 1;
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        auto& traces = personPaths[f.person];
        for (size_t leg = 0; leg < traces.size(); ++leg) {
            auto& trace = traces[leg];
            if (!tripOnMap(f.person, trace.trip))
                continue;
            const auto colour = tripColour(f.person, trace.trip);
            // Beyond this zoom the original road interpolation always uses
            // 850 metres. Keep the exact same samples for repeated wide views.
            const bool wide = moving && trace.fid && state.camera.dist * .012 >= 850.;
            if (wide && trace.wide.empty() && !trace.points.empty()) {
                trace.wide.push_back(trace.points.front());
                for (size_t j = 1; j < trace.points.size(); ++j) {
                    auto [a, b] = trace.points[j - 1];
                    auto [x, y] = trace.points[j];
                    int parts = clamp(int(ceil(hypot(x - a, y - b) * 111320. / 850.)), 1, 350);
                    for (int k = 1; k < parts; ++k)
                        trace.wide.emplace_back(lerp(a, x, double(k) / parts), lerp(b, y, double(k) / parts));
                    trace.wide.push_back(trace.points[j]);
                }
            }
            const auto& points = wide ? trace.wide : trace.points;
            // Negative owners keep personal passages separate from voyage rows.
            auto* levels = moving ? routeWaterPage(-1 - int(f.person), leg, points.size()) : nullptr;
            vector<array<float, 4>> marks;
            float phase = 0;
            // Opposing directions separate the shared corridor on screen only.
            const float shift = trace.shared && comparison ? 2.35f : 0.f;
            bool connected = false, joinDash = false;
            float px = 0, py = 0, dashX = 0, dashY = 0;
            auto sample = [&](double lon, double lat, RouteWaterSample* level = nullptr) {
                float x, y;
                V3 q;
                if (level) {
                    if (level->lon != lon || level->lat != lat) {
                        const double b = lat * Rad, l = lon * Rad;
                        level->normal = {cos(b) * cos(l), cos(b) * sin(l), sin(b)};
                        level->lon = lon;
                        level->lat = lat;
                        level->wet = -1;
                    }
                    const auto& n = level->normal;
                    const double forward = cl * n.x + sl * n.y;
                    q = {cl * n.y - sl * n.x, ca * n.z - sa * forward, sa * n.z + ca * forward};
                }
                if (!(level ? project(q, 0, x, y) : camera.project(lon, lat, 0, x, y))) {
                    connected = false;
                    return;
                }
                int wet = 0;
                auto z = routeHeight(lon, lat, level, wet);
                if ((!trace.fid && wet != 1) || (trace.fid && wet == 1) ||
                    !(level ? project(q, z * state.gain, x, y) : camera.project(lon, lat, z * state.gain, x, y))) {
                    if (!trace.fid && wet != 1)
                        ++seaGaps;
                    connected = false;
                    return;
                }
                x /= scale;
                y /= scale;
                if (connected) {
                    const float d = hypotf(x - px, y - py);
                    if (d > .0001f) {
                        const float dx = (x - px) / d, dy = (y - py) / d;
                        const float a = px - dy * shift, b = py + dx * shift;
                        if (max(px, x) >= -4 && min(px, x) <= W + 4 &&
                            max(py, y) >= -4 && min(py, y) <= H + 4)
                            for (float t = -phase; t < d; t += 11.f) {
                                float start = max(0.f, t), end = min(t + 6.5f, d);
                                if (start >= end)
                                    continue;
                                // Coalesce adjacent pieces of one dash only after
                                // every sample passed the original clipping tests.
                                // Limit lateral deviation over 6.5 px to < 0.3 px.
                                if (joinDash && start == 0 && dx * dashX + dy * dashY > .9991f) {
                                    marks.back()[2] = a + dx * end;
                                    marks.back()[3] = b + dy * end;
                                } else {
                                    marks.push_back({a + dx * start, b + dy * start,
                                                     a + dx * end, b + dy * end});
                                    dashX = dx;
                                    dashY = dy;
                                }
                                joinDash = moving && !shift && end == d && t + 6.5f > d;
                            }
                        phase = fmodf(phase + d, 11.f);
                        if (phase >= 6.5f || phase <= 0)
                            joinDash = false;
                    } else
                        joinDash = false;
                } else
                    joinDash = false;
                px = x;
                py = y;
                connected = true;
            };
            for (size_t j = 0; j < points.size(); ++j) {
                if (moving && j % routeBlock == 0 && !routeBlockVisible(routeView, points, j)) {
                    connected = false;
                    j += routeBlock - 1;
                    continue;
                }
                auto [x, y] = points[j];
                if (j && trace.fid && !wide) {
                    auto [a, b] = points[j - 1];
                    int parts = clamp(int(ceil(hypot(x - a, y - b) * 111320. /
                                               min(850., state.camera.dist * .012))), 1, 350);
                    for (int k = 1; k < parts; ++k)
                        sample(lerp(a, x, double(k) / parts), lerp(b, y, double(k) / parts));
                }
                sample(x, y, levels ? levels + j : nullptr);
            }
            routeStroke(marks, 0x071d30, 3.8f, .8f);
            routeStroke(marks, colour, 1.95f, .97f);
            trailDashes += int(marks.size());
        }
    }
}
