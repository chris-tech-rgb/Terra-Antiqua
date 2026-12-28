// Screen-space picks stay outside the ordinary button list. A press on
// a dense road map still permits a drag, and panel controls take priority.
static constexpr int RoadArchive = 1320000, ReferenceGrid = 170, SpeculativeGrid = 171, SingleDate = 172;
struct RoadEdge {
    float x, y, u, v;
    int id;
};
vector<RoadEdge> networkPicks;
array<int, 4> roadTally{};
bool waterOverlap = false;
int networkAt(float x, float y) const {
    if (hidden || mapOpen || !showRoads() || panel == Trace || (panel == Transect && cutArmed))
        return -1;
    int best = -1;
    float limit = 20;
    for (const auto& e : networkPicks) {
        if (x < min(e.x, e.u) - 5 || x > max(e.x, e.u) + 5 || y < min(e.y, e.v) - 5 || y > max(e.y, e.v) + 5)
            continue;
        float dx = e.u - e.x, dy = e.v - e.y;
        float t = clamp(((x - e.x) * dx + (y - e.y) * dy) / max(.0001f, dx * dx + dy * dy), 0.f, 1.f);
        float d = powf(x - e.x - t * dx, 2) + powf(y - e.y - t * dy, 2);
        if (d < limit) {
            best = e.id;
            limit = d;
        }
    }
    return best;
}
void paintReferenceRoads() {
    gfx.strokes.clear();
    const double metres = state.camera.dist * .808 / max(1.f, H);
    const int lod = metres > 4200 ? 2 : metres > 1100 ? 1 : metres > 180 ? 0 : -1;
    const bool strict = state.material == State::Roads && state.documentedRoadsOnly();
    for (int pass = 0; pass < 2; ++pass) {
        if (!pass && !networkReference)
            continue;
        for (auto& [fid, row] : directory.network) {
            if (row.undated() != (pass == 0) || (!row.undated() && !row.overlaps(state.year)) ||
                (row.open() && !singleDateRoads) || (strict && row.grade) ||
                (row.grade == 2 && !networkHypotheses))
                continue;
            if (!gfx.visible(row.bounds, 20000))
                continue;
            float w =
                clamp(float(2.8 - log10(max(10., metres)) * .40), .76f, 2.2f) * (row.mainRoad ? 1.f : .84f);
            float opacity = metres > 5000 ? .60f : metres > 1800 ? .78f : .97f;
            unsigned colour = row.grade == 2  ? 0xfabca0
                              : row.undated() ? 0xffebc6
                              : row.open()    ? 0xe8b07a
                                              : 0xffce61;
            float px = 0, py = 0, phase = 0;
            bool last = false, any = false, water = false;
            auto point = [&](double x, double y) {
                float u, v;
                if (!gfx.camera.project(x, y, 0, u, v)) {
                    last = false;
                    return;
                }
                int wet = 0;
                if (state.camera.dist < 600000 &&
                    !gfx.camera.project(x, y, gfx.heightAt(x, y, -1, &wet) * state.gain, u, v)) {
                    last = false;
                    return;
                }
                u /= scale;
                v /= scale;
                if (last) {
                    float d = hypotf(u - px, v - py);
                    if (d < .035f)
                        return;
                    if (!any) {
                        ++roadTally[row.grade == 2 ? 3 : row.undated() ? 2 : row.open() ? 1 : 0];
                        any = true;
                    }
                    if (!printing && !hidden)
                        networkPicks.push_back({px, py, u, v, fid});
                    // A source trace can cross the model water mask. Retain
                    // its actual position but never draw that part as a solid road.
                    bool conflict = water || wet > 0;
                    waterOverlap |= conflict;
                    float cycle = conflict         ? 8.f
                                  : row.grade == 2 ? 5.f
                                  : row.grade == 0 ? 0.f
                                  : metres > 1300  ? 7.f
                                                   : 10.f;
                    float duty = conflict ? .34f : row.grade == 2 ? .29f : .65f;
                    gfx.strokes.push_back({px * scale, py * scale, u * scale, v * scale, w * scale,
                                           !conflict && metres < 2400 ? .9f * scale : 0.f, cycle * scale,
                                           phase * scale, 2.f / gfx.width, -2.f / gfx.height, duty, 0,
                                           ((colour >> 16) & 255) / 255.f, ((colour >> 8) & 255) / 255.f,
                                           (colour & 255) / 255.f, conflict ? .58f : opacity});
                    phase = cycle ? fmodf(phase + d, cycle) : 0;
                }
                water = wet > 0;
                px = u;
                py = v;
                last = true;
            };
            size_t n = lod < 0 ? row.points.size() : row.keep[lod].size();
            double a = 0, b = 0;
            for (size_t k = 0; k < n; ++k) {
                auto [x, y] = row.points[lod < 0 ? k : row.keep[lod][k]];
                if (k && state.camera.dist < 850000) {
                    int pieces =
                        clamp(int(ceil(hypot(x - a, y - b) * 111320 / (state.camera.dist * .022))), 1, 500);
                    for (int j = 1; j < pieces; ++j)
                        point(lerp(a, x, double(j) / pieces), lerp(b, y, double(j) / pieces));
                }
                point(x, y);
                a = x;
                b = y;
            }
        }
    }
    gfx.drawStrokes();
}
