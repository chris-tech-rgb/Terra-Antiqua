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
// Hue encodes time support. Width and opacity control density only.
static constexpr unsigned RoadDated = 0xf5bc5c, RoadOpen = 0xe59c63, RoadUnknown = 0xebdabe,
                          RoadHypothesis = 0xe4a789, RoadConflict = 0xf1debe;
struct RoadPen {
    unsigned ink;
    float width, opacity, casing, cycle, duty;
};
static float roadDetail(double metres) {
    const float t = clamp(float(log2(10000. / max(10., metres)) / 5.6), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
static RoadPen roadPen(int grade, bool undated, bool oneDate, bool main, float detail, bool curated) {
    const unsigned ink = grade == 2 ? RoadHypothesis : undated ? RoadUnknown : oneDate ? RoadOpen : RoadDated;
    float width = undated ? .91f + .85f * detail : 1.42f + .64f * detail;
    float opacity = undated ? .39f + .43f * detail : oneDate ? .78f + .15f * detail : .97f;
    if (!main) {
        width *= .80f;
        opacity *= undated ? .79f : .91f;
    }
    if (curated) {
        width = undated ? 1.18f + .47f * detail : 1.95f + .42f * detail;
        opacity = undated ? .55f + .17f * detail : 1.f;
    }
    const float casing = (undated && !curated ? .08f : .36f) + .32f * detail;
    const float period = grade == 2 ? 6.5f : grade ? 9.5f + detail * 4.5f : 0.f;
    return {ink, width, opacity, casing, period, grade == 2 ? .32f : .71f};
}
vector<Renderer::RoadStroke> roadFocus;
void roadEdge(float x, float y, float u, float v, RoadPen pen, float& phase, bool focus,
              bool wet = false, float length = -1) {
    if (wet)
        pen = {RoadConflict, 1.65f, .56f, 0, 9.f, .26f};
    else if (focus) {
        pen.width = max(2.45f, pen.width + .86f);
        pen.casing = .68f;
        pen.opacity = pen.ink == RoadUnknown ? .82f : 1.f;
    }
    auto& buffer = focus ? roadFocus : gfx.strokes;
    buffer.push_back({x * scale, y * scale, u * scale, v * scale, pen.width * scale, pen.casing * scale,
                      pen.cycle * scale, phase * scale, 2.f / gfx.width, -2.f / gfx.height, pen.duty,
                      focus && !wet ? 2.25f * scale : 0.f, ((pen.ink >> 16) & 255) / 255.f,
                      ((pen.ink >> 8) & 255) / 255.f, (pen.ink & 255) / 255.f, pen.opacity});
    phase = pen.cycle ? fmodf(phase + (length >= 0 ? length : hypotf(x - u, y - v)), pen.cycle) : 0;
}
// The same evidence and visibility rules apply to the original examples
// and the regional inventory. Source dates remain intact for inspection.
enum class RoadTime { Hidden, Reference, Single, Bounded };
static RoadTime roadTime(int start, int end, int year, bool emphasize, bool context) {
    if ((!start || year >= start) && (!end || year <= end)) {
        if (start && end)
            return RoadTime::Bounded;
        if ((start || end) && emphasize)
            return RoadTime::Single;
    }
    return context ? RoadTime::Reference : RoadTime::Hidden;
}
static const wchar_t* referenceCaption() {
    return singleDateRoads ? L"Undated or outside the period" : L"References incl. single limits";
}
static const wchar_t* roadStatus(int start, int end, int year) {
    if (!start && !end)
        return L"Undated alignment";
    if ((start && year < start) || (end && year > end))
        return L"Outside the recorded period";
    return start && end ? L"Within the recorded period" : L"Only one date limit is known";
}
void paintReferenceRoads(float detail) {
    gfx.strokes.clear();
    const double metres = state.camera.dist * .808 / max(1.f, H);
    const int lod = metres > 4200 ? 2 : metres > 1100 ? 1 : metres > 180 ? 0 : -1;
    const bool strict = state.material == State::Roads && state.documentedRoadsOnly();
    for (int pass = 0; pass < 2; ++pass) {
        if (!pass && !networkReference)
            continue;
        for (auto& [fid, row] : directory.network) {
            auto period = roadTime(row.first, row.last, state.year, singleDateRoads, networkReference);
            const bool reference = period == RoadTime::Reference;
            if (period == RoadTime::Hidden || reference != (pass == 0) || (strict && row.grade) ||
                (row.grade == 2 && !networkHypotheses))
                continue;
            if (!gfx.visible(row.bounds, 20000))
                continue;
            const RoadPen pen = roadPen(row.grade, reference, period == RoadTime::Single, row.mainRoad, detail, false);
            const bool focus = bookOpen &&
                (directory.inNamedRoad(pageState.id, fid) ||
                 (pageState.id == directory.networkIndex && pageState.roadId == fid) ||
                 (row.article >= 0 && pageState.id == row.article &&
                  (pageState.roadId < 0 || pageState.roadId == fid)));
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
                        ++roadTally[row.grade == 2 ? 3 : reference ? 2 : row.open() ? 1 : 0];
                        any = true;
                    }
                    if (!printing && !hidden)
                        networkPicks.push_back({px, py, u, v, fid});
                    // A source trace can cross the model water mask. Retain
                    // its actual position but never draw that part as a solid road.
                    bool conflict = water || wet > 0;
                    waterOverlap |= conflict;
                    roadEdge(px, py, u, v, pen, phase, focus, conflict, d);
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
}
