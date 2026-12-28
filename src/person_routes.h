// The selected lines provide geographical context for the two accounts.
// Read original road vertices, independently of the road display filters.
// Never interpolate between disconnected records or between stop markers.
struct PassageTrace {
    int fid;
    bool shared;
    vector<SeaPoint> points;
};
vector<vector<PassageTrace>> personPaths;
int trailDashes = 0, seaGaps = 0;
void loadPersonPaths() {
    personPaths.assign(directory.people.size(), {});
    for (int i = 0; i < int(directory.people.size()); ++i) {
        const auto& record = directory.people[i];
        const bool poem = record.horace();
        auto& traces = personPaths[i];
        auto road = [&](int signedId, bool shared = false, bool resume = false) {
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
                const auto& place = record.stops[poem ? (resume ? 3 : 2) : 3];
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
            traces.push_back({id, shared, std::move(points)});
        };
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
                    traces.push_back({0, false, courseSamples(leg, 175.)});
            // Offshore guide only. Do not infer a berth or the road from Puteoli.
            traces.push_back({0, false, courseSamples({
                {15.591, 38.062}, {15.585, 38.129}, {15.60, 38.18}, {15.618, 38.216},
                {15.63, 38.237}, {15.642, 38.249}, {15.658, 38.26}, {15.665, 38.278},
                {15.651, 38.301}, {15.56, 38.38}, {15.36, 38.68}, {15.12, 39.26},
                {14.80, 39.91}, {14.43, 40.34}, {14.12, 40.50}, {14.10, 40.66},
                {14.118, 40.76}}, 175.)});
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
    const bool comparison = count_if(footprints.begin(), footprints.end(),
                                     [&](auto& f) { return visiblePerson(f); }) > 1;
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        const auto colour = personColours[f.colour % std::size(personColours)];
        vector<array<float, 4>> marks;
        float phase = 0;
        for (const auto& trace : personPaths[f.person]) {
            // Opposing directions separate the shared corridor on screen only.
            const float shift = trace.shared && comparison ? 2.35f : 0.f;
            bool connected = false;
            float px = 0, py = 0;
            auto sample = [&](double lon, double lat) {
                float x, y;
                if (!gfx.camera.project(lon, lat, 0, x, y)) {
                    connected = false;
                    return;
                }
                int wet = 0;
                auto z = gfx.heightAt(lon, lat, -1, &wet);
                if ((!trace.fid && wet != 1) || (trace.fid && wet == 1) ||
                    !gfx.camera.project(lon, lat, z * state.gain, x, y)) {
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
                                if (start < end)
                                    marks.push_back({a + dx * start, b + dy * start,
                                                     a + dx * end, b + dy * end});
                            }
                        phase = fmodf(phase + d, 11.f);
                    }
                }
                px = x;
                py = y;
                connected = true;
            };
            for (size_t j = 0; j < trace.points.size(); ++j) {
                auto [x, y] = trace.points[j];
                if (j && trace.fid) {
                    auto [a, b] = trace.points[j - 1];
                    int parts = clamp(int(ceil(hypot(x - a, y - b) * 111320. /
                                               min(850., state.camera.dist * .012))), 1, 350);
                    for (int k = 1; k < parts; ++k)
                        sample(lerp(a, x, double(k) / parts), lerp(b, y, double(k) / parts));
                }
                sample(x, y);
            }
        }
        for (int pass : {0, 1})
            for (auto [x, y, u, v] : marks)
                line(x, y, u, v, pass ? colour : 0x071d30, pass ? 1.95f : 3.8f, pass ? .97f : .8f);
        trailDashes += int(marks.size());
    }
}
