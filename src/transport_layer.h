static constexpr int RoadSwitch = 132, SeaTravelSwitch = 133;
bool transportSaved = true;
vector<int> visibleRoads;
int shownCalls = 0;
bool showRoads() const {
    return state.material == State::Roads || (humanVisible() && roadDisplay);
}
#include "network_layer.h"
void paintRoads(bool deferStrokes = false) {
    networkPicks.clear();
    roadFocus.clear();
    roadTally = {};
    hellenicVisible = easternVisible = 0;
    alternativeArticle = -1;
    shownRiverContext = 0;
    waterOverlap = false;
    visibleRoads.clear();
    if (!showRoads()) {
        gfx.strokes.clear();
        paintRiverContext();
        if (shownRiverContext && !deferStrokes) gfx.drawStrokes();
        return;
    }
    const float detail = roadDetail(state.camera.dist * .808 / max(1.f, H));
    const RoadView roadView(gfx.camera);
    paintReferenceRoads(detail, roadView);
    if (showItiner) for (const auto& r : directory.roadParts) {
        auto period = roadTime(r.start, r.end, state.year, singleDateRoads, networkReference);
        if (period == RoadTime::Hidden || (state.material == State::Roads && state.documentedRoadsOnly() && r.style) ||
            (r.style == 2 && !networkHypotheses))
            continue;
        // Unlike the archive overlay these 27 detailed paths project at terrain
        // height immediately. Pad generously for relief and vertical exaggeration.
        Box bounds{180, 90, -180, -90};
        for (auto [lon, lat] : r.path) {
            bounds.w = min(bounds.w, lon);
            bounds.e = max(bounds.e, lon);
            bounds.s = min(bounds.s, lat);
            bounds.n = max(bounds.n, lat);
        }
        if (!roadView.intersects(RoadSphere(bounds), 40000. * abs(state.gain)))
            continue;
        // Each piece retains its source vertices. Interpolation here subdivides
        // existing edges for clipping and terrain sampling, never between records.
        vector<array<float, 4>> edges;
        float prevX = 0, prevY = 0;
        bool visible = false;
        auto sample = [&](double lon, double lat) {
            float x, y;
            if (!gfx.camera.project(lon, lat, gfx.heightAt(lon, lat) * state.gain, x, y)) {
                visible = false;
                return;
            }
            x /= scale;
            y /= scale;
            if (visible && hypotf(x - prevX, y - prevY) > .005f)
                edges.push_back({prevX, prevY, x, y});
            prevX = x;
            prevY = y;
            visible = true;
        };
        for (size_t j = 0; j < r.path.size(); ++j) {
            auto [lon, lat] = r.path[j];
            if (j && state.camera.dist < 200000) {
                auto [a, b] = r.path[j - 1];
                int parts =
                    clamp(int(ceil(hypot(lon - a, lat - b) * 111320. / (state.camera.dist * .012))), 1, 350);
                for (int k = 1; k < parts; ++k)
                    sample(lerp(a, lon, double(k) / parts), lerp(b, lat, double(k) / parts));
            }
            sample(lon, lat);
        }
        if (edges.empty())
            continue;
        visibleRoads.push_back(r.fid);
        int id = BookEntry + r.article;
        auto title = entryTitle(r.article) + L"  ·  " + tr(themes()[State::Roads].labels[r.style]);
        title += L"  ·  " + tr(roadStatus(r.start, r.end, state.year));
        const auto pen = roadPen(r.style, period == RoadTime::Reference, period == RoadTime::Single,
                                 true, detail, true);
        const bool focus = bookOpen &&
            (directory.inNamedRoad(pageState.id, r.fid) ||
             (pageState.id == r.article && (pageState.roadId < 0 || pageState.roadId == r.fid)));
        float phase = 0;
        for (auto [x, y, u, v] : edges) {
            roadEdge(x, y, u, v, pen, phase, focus);
            if (!printing && !hidden) {
                int count = clamp(int(ceil(hypotf(x - u, y - v) / 7.f)), 1, 2000);
                for (int k = 0; k < count; ++k) {
                    float t = (k + .5f) / count;
                    hit(lerp(x, u, t) - 5, lerp(y, v, t) - 5, 10, 10, id, title, r.fid);
                }
            }
        }
    }
    // Draw the active record above intersections without registering it twice.
    gfx.strokes.insert(gfx.strokes.end(), roadFocus.begin(), roadFocus.end());
    if (!deferStrokes)
        gfx.drawStrokes();
}
// Four independent, illustrative offshore legs. Intermediate bends are
// drafting controls for open water, not historical observations or extra calls.
// The separate call positions can be inland on the model, notably at Miletus.
using SeaPoint = pair<double, double>;
static const auto& sailingLegs() {
    static const vector<vector<SeaPoint>> legs = {
        {{27.169, 37.507},
         {27.09, 37.45},
         {27.115, 37.365},
         {27.133, 37.263},
         {27.155, 37.165},
         {27.159, 37.055},
         {27.17, 36.97},
         {27.248, 36.94},
         {27.298, 36.928}},
        {{27.298, 36.928},
         {27.37, 36.883},
         {27.375, 36.836},
         {27.335, 36.743},
         {27.33, 36.687},
         {27.381, 36.636},
         {27.528, 36.592},
         {27.783, 36.526},
         {27.926, 36.482},
         {28.102, 36.474},
         {28.234, 36.476}},
        {{28.234, 36.476},
         {28.455, 36.43},
         {28.786, 36.367},
         {29.056, 36.292},
         {29.197, 36.245},
         {29.302, 36.231}},
        {{29.302, 36.231},
         {29.47, 36.089},
         {30.014, 35.733},
         {31.21, 35.012},
         {32.346, 34.423},
         {32.985, 34.176},
         {33.855, 33.865},
         {34.856, 33.445},
         {35.174, 33.28}},
    };
    return legs;
}
static vector<SeaPoint> courseSamples(const vector<SeaPoint>& leg, double step) {
    vector<SeaPoint> out;
    out.push_back(leg.front());
    for (size_t i = 1; i < leg.size(); ++i) {
        auto [a, e] = leg[i > 1 ? i - 2 : 0];
        auto [b, f] = leg[i - 1];
        auto [c, g] = leg[i];
        auto [d, h] = leg[min(i + 1, leg.size() - 1)];
        const int pieces = max(1, int(ceil(hypot(c - b, g - f) * 111320. / step)));
        for (int j = 1; j <= pieces; ++j) {
            const double t = double(j) / pieces;
            auto curve = [t](double p, double q, double r, double s) {
                return q +
                       .5 * t * ((r - p) + t * ((2 * p - 5 * q + 4 * r - s) + t * (-p + 3 * q - 3 * r + s)));
            };
            out.emplace_back(curve(a, b, c, d), curve(e, f, g, h));
        }
    }
    return out;
}
#include "sea_ui.h"
// Cache the terrain below dated channels only while navigating. Reapply the
// current river page for dry samples. A change of terrain page, epoch or
// study blend invalidates the levels before any route reuses them.
struct RouteWaterState {
    array<int, 9> scene{};
    array<int, 10> versions{};
    array<double, 10> weights{};
    array<int, 8> lakes{};
    array<int, 3> relief{}, basin{};
    int reliefSide = 0;
    bool operator==(const RouteWaterState&) const = default;
} routeWaterState;
struct RouteWaterSample {
    double lon = 999, lat = 999, level = 0;
    int wet = -1, reliefHeight = 32768;
    V3 normal;
};
map<pair<int, size_t>, vector<RouteWaterSample>> routeWater;
// Preserve the difference between no mosaic and a covered cell with no
// survey height (-32768). High-latitude coast tests depend on coverage.
int routeReliefAt(double lon, double lat) const {
    const auto& m = gfx.relief;
    return m.includes(lon, lat) ? int(m.z[m.cell(lon, lat)]) : 32768;
}
RouteWaterSample* routeWaterPage(int owner, size_t leg, size_t count) {
    RouteWaterState next;
    next.scene = {state.year, state.variant, int(state.direct), gfx.area, gfx.scenario,
                  gfx.seaAge, gfx.iceIdx, gfx.ridge, gfx.basin.side};
    next.lakes = gfx.lakeSlots;
    next.relief = gfx.keyOf(gfx.relief);
    next.reliefSide = gfx.relief.side;
    next.basin = gfx.keyOf(gfx.basin);
    for (size_t i = 0; i < gfx.studies.size(); ++i) {
        next.versions[i] = gfx.studies[i].version;
        next.weights[i] = gfx.studies[i].weight;
    }
    if (next != routeWaterState) {
        // Relief tiles overlap. Retain the geographic normals and only
        // discard a sample when its input surface actually changes.
        auto sameScene = routeWaterState;
        sameScene.relief = next.relief;
        sameScene.reliefSide = next.reliefSide;
        const bool changed = next != sameScene;
        for (auto& [key, samples] : routeWater)
            for (auto& p : samples)
                if (changed || (p.wet >= 0 && p.reliefHeight != routeReliefAt(p.lon, p.lat)))
                    p.wet = -1;
        routeWaterState = next;
    }
    auto& page = routeWater[{owner, leg}];
    page.resize(count);
    return page.data();
}
double routeHeight(double lon, double lat, RouteWaterSample* sample, int& wet) {
    if (!sample)
        return gfx.heightAt(lon, lat, -1, &wet);
    if (sample->wet < 0 || sample->lon != lon || sample->lat != lat) {
        sample->lon = lon;
        sample->lat = lat;
        sample->reliefHeight = routeReliefAt(lon, lat);
        sample->level = gfx.heightAt(lon, lat, 0, &sample->wet);
    }
    wet = sample->wet;
    double level = sample->level;
    if (!wet)
        gfx.dateSurface(lon, lat, level, wet);
    return level;
}
// The first test for every sample is a projection at sea level. Cull a
// whole block only if its enclosing sphere misses that frustum. Include the
// preceding vertex so interpolated road samples are also inside the bound.
static constexpr size_t routeBlock = 96;
static bool routeBlockVisible(const RoadView& view, const vector<SeaPoint>& path, size_t begin) {
    const size_t end = min(begin + routeBlock, path.size());
    auto [w, s] = path[begin ? begin - 1 : 0];
    double e = w, n = s;
    for (size_t i = begin; i < end; ++i) {
        w = min(w, path[i].first);
        e = max(e, path[i].first);
        s = min(s, path[i].second);
        n = max(n, path[i].second);
    }
    return view.intersects(RoadSphere(Box{w, s, e, n}));
}
void routeStroke(const vector<array<float, 4>>& pieces, unsigned colour, float width, float alpha) {
    if (pieces.empty())
        return;
    auto* brush = ink(colour, alpha);
    for (auto [x, y, u, v] : pieces)
        gfx.canvas->DrawLine(Point2F(x, y), Point2F(u, v), brush, width);
}
// The dark keyline stays legible across pale roads and open water.
void courseArrow(float x, float y, float dx, float dy, unsigned colour) {
    for (int pass : {0, 1}) {
        const float r = pass ? 1.28f : 2.4f;
        const auto c = pass ? colour : 0x061729u;
        for (int sign : {-1, 1}) {
            float u = x - 3.6f * dx + 4.4f * sign * dy;
            float v = y - 3.6f * dy - 4.4f * sign * dx;
            line(u, v, x + 3.5f * dx, y + 3.5f * dy, c, r * 2);
            dot(u, v, r, c);
        }
        dot(x + 3.5f * dx, y + 3.5f * dy, r, c);
    }
}
int courseEdges = 0;
static constexpr auto courseTitle = L"Illustrative sailing course";
void seaKeyLine(float x, float y, unsigned seaInk) {
    for (int i = 0; i < 4; ++i)
        line(x + 11 * i, y, x + 11 * i + 7, y, seaInk, 1.85f);
}
void paintSeaLegs(const Sailing& trip, unsigned seaInk) {
    const int action = BookEntry + trip.row;
    const auto tooltip = tr(courseTitle);
    // Split on a failed projection or nonmarine sample. Screen-space
    // dash spacing stays legible at every scale. No straight port leaders.
    const bool moving = !printing && inMotion();
    const RoadView routeView(gfx.camera);
    for (size_t leg = 0; leg < trip.paths.size(); ++leg) {
        const auto& path = trip.paths[leg];
        auto* levels = moving ? routeWaterPage(trip.row, leg, path.size()) : nullptr;
        vector<pair<float, float>> screen;
        auto flush = [&]() {
            float length = 0;
            for (size_t i = 1; i < screen.size(); ++i)
                length +=
                    hypotf(screen[i].first - screen[i - 1].first, screen[i].second - screen[i - 1].second);
            if (length < 2) {
                screen.clear();
                return;
            }
            float along = 0;
            int arrows = length >= 48 ? max(1, int(length / 100.f + .5f)) : 0;
            float spacing = length / max(1, arrows), next = arrows ? spacing * .55f : length + 1;
            float reach = 0;
            vector<array<float, 4>> strokes, arrowsAt;
            for (size_t i = 1; i < screen.size(); ++i) {
                auto [x, y] = screen[i - 1];
                auto [u, v] = screen[i];
                float len = hypotf(u - x, v - y);
                if (len < .001f)
                    continue;
                float dx = (u - x) / len, dy = (v - y) / len;
                for (float t = -fmodf(along, 11.f); t < len; t += 11) {
                    float a = max(t, 0.f), b = min(t + 6.9f, len);
                    if (b > a)
                        strokes.push_back({x + dx * a, y + dy * a, x + dx * b, y + dy * b});
                }
                if (next >= along && next < along + len) {
                    float ex = x + dx * (next - along), ey = y + dy * (next - along);
                    arrowsAt.push_back({ex, ey, dx, dy});
                    next += spacing;
                }
                if (!hidden && !printing) {
                    for (; reach < along + len; reach += 6) {
                        hit(x + dx * (reach - along) - 5, y + dy * (reach - along) - 5, 10, 10, action,
                            tooltip);
                    }
                }
                along += len;
            }
            courseEdges += int(strokes.size());
            for (int pass = 0; pass < 2; ++pass) {
                auto stroke = [&](const auto& pieces) {
                    routeStroke(pieces, pass ? seaInk : 0x082c39, pass ? 1.85f : 3.8f, pass ? .98f : .76f);
                };
                stroke(strokes);
            }
            for (auto [x, y, dx, dy] : arrowsAt)
                courseArrow(x, y, dx, dy, seaInk);
            screen.clear();
        };
        for (size_t j = 0; j < path.size(); ++j) {
            if (moving && j % routeBlock == 0 && !routeBlockVisible(routeView, path, j)) {
                if (!screen.empty())
                    flush();
                j += routeBlock - 1;
                continue;
            }
            auto [lon, lat] = path[j];
            float x, y;
            if (!gfx.camera.project(lon, lat, 0, x, y)) {
                if (!screen.empty())
                    flush();
                continue;
            }
            int wet = 0;
            auto level = routeHeight(lon, lat, levels ? levels + j : nullptr, wet);
            if (wet != 1 || !gfx.camera.project(lon, lat, level * state.gain, x, y)) {
                if (!screen.empty())
                    flush();
                continue;
            }
            x /= scale;
            y /= scale;
            if (!screen.empty() && hypotf(x - screen.back().first, y - screen.back().second) < 1.8f &&
                !(lon == path.back().first && lat == path.back().second))
                continue;
            screen.emplace_back(x, y);
        }
        flush();
    }
}

void paintJourneyStops(const Sailing& chosen, vector<pair<float, float>>& used) {
    const auto ink = voyageColours[chosen.colour % std::size(voyageColours)];
    int order = 0;
    const auto* trip = chosen.row == directory.voyage ? nullptr : &directory.seaRecords.at(chosen.row);
    size_t count = trip ? trip->calls.size() : std::size(Gazetteer::calls);
    for (size_t i = 0; i < count; ++i) {
        const auto& call = trip ? trip->calls[i] : Gazetteer::calls[i];
        ++order;
        float x, y;
        if (!gfx.camera.project(call.x, call.y, gfx.heightAt(call.x, call.y) * state.gain, x, y))
            continue;
        x /= scale;
        y /= scale;
        auto inside = [&](float u, float v) {
            return u >= 15 && v >= 81 && u <= W - 15 && v <= H - 82;
        };
        if (!inside(x, y))
            continue;
        const float origX = x, origY = y;
        const bool harbour = portNames && (trip || order == 1 || order == 5);
        auto available = [&](float u, float v) {
            return inside(u, v) && none_of(used.begin(), used.end(), [&](auto p) {
                return hypotf(u - p.first, v - p.second) < 23;
            });
        };
        if (harbour || !available(x, y)) {
            // Displace the marker, never the geographic anchor. Keep the leader
            // inside the viewport even when a harbour sits by the frame edge.
            bool found = false;
            for (int j = -1; j < 40; ++j) {
                const float a = j * .78539816f, d = (1 + j / 8) * 25.f;
                float u = origX + (j < 0 ? 19.f : d * cosf(a)), v = origY + (j < 0 ? -18.f : d * sinf(a));
                if (!available(u, v))
                    continue;
                line(origX, origY, u, v, ink, harbour ? 1.3f : 1.f, harbour ? 1.f : .72f);
                x = u;
                y = v;
                found = true;
                break;
            }
            if (!found)
                continue;
        }
        ++shownCalls;
        used.emplace_back(x, y);
        Str n = to_wstring(order);
        dot(x, y, 10.5f, 0x122435);
        if (call.passed)
            box(x - 9, y - 9, 18, 18, 3, 0x735328, 1, true);
        else
            dot(x, y, 9, ink, true);
        text(n, x - 9, y - 10, 18, 20, 13, white, 600, true);
        if (!printing && !hidden)
            hit(x - 11, y - 11, 22, 22, BookEntry + chosen.row, entryTitle(chosen.row) + L" · " + n + L" · " + tr(call.name)
                + (call.passed ? L"  ·  " + tr(L"Passed offshore") : Str{}));
    }

}
// Keep controls out of exports. Membership survives panning and timeline changes.
void voyageList() {
    if (hidden || printing || mapOpen || panel != Closed || voyages.empty() || !humanVisible() || !seaTravel)
        return;
    voyagePage = min(voyagePage, voyagePages() - 1);
    const int first = voyagePage * voyagePageSize();
    int rows = voyageVisibleRows();
    const float x = 20, w = 335, h = 38 + 32.f * rows, y = H - 115 - h;
    box(x, y, w, h, 9, base, .96f, true);
    hit(x, y, w, h, None);
    const int count = int(voyages.size());
    button(VoyageFold, x + 4, y + 4, 91, 29,
           Str(voyagesFolded ? L"▸ " : L"▾ ") + tr(L"Voyages") + L" " + to_wstring(count), false, 12);
    button(VoyageTime, x + 96, y + 4, 94, 29, tr(L"Cross-period"), voyageCrossTime, 12, 600,
           tr(L"Include voyages outside the selected year"), true);
    button(VoyageClear, x + 191, y + 4, 59, 29, tr(L"Clear trips"), false, 12, 500, tr(L"Remove all voyages"));
    button(VoyagePicker, x + w - 38, y + 4, 33, 29, L"+", false, 18, 500,
           tr(L"Sea voyages"), true);
    if (voyagePages() > 1 && !voyagesFolded) {
        button(VoyagePrev, x + 252, y + 4, 22, 29, L"‹", false, 18, 600);
        button(VoyageNext, x + 274, y + 4, 22, 29, L"›", false, 18, 600);
    }
    for (int k = 0; k < rows; ++k) {
        const auto& v = voyages[first + k];
        float topY = y + 36 + k * 32.f;
        const bool dated = sailingPeriod(v.row);
        const unsigned ink = dated || voyageCrossTime ? voyageColours[v.colour % std::size(voyageColours)] : muted;
        line(x + 10, topY, x + w - 10, topY, stroke, 1, .55f);
        for (int j = 0; j < 3; ++j)
            line(x + 12 + j * 9, topY + 16, x + 18 + j * 9, topY + 16, ink, 2);
        Str title = entryTitle(v.row);
        const Str status = dated ? Str{} : tr(voyageCrossTime ? L"Other date" : L"Hidden");
        const float tag = status.empty() ? 0 : (chinese ? 46.f : 71.f);
        const float room = w - 83 - tag;
        int size = cueWidth(title, 13) <= room ? 13 : 12;
        Str shown = title;
        if (cueWidth(shown, size) > room) {
            while (!shown.empty() && cueWidth(shown, size) > room - 16)
                shown.pop_back();
            shown += L"…";
        }
        text(shown, x + 45, topY, room, 31, size, ink, 600);
        if (tag)
            text(status, x + w - 36 - tag, topY, tag, 31, 11, voyageCrossTime ? gold : muted, 500, true);
        hit(x + 6, topY, w - 43, 31, VoyageFocus + v.colour, title + L" · " + tr(L"Open and locate"));
        button(VoyageRemove + v.colour, x + w - 35, topY + 2, 30, 27, L"×", false, 18, 400,
               tr(L"Remove this voyage only"));
    }
}

void paintVoyage() {
    courseEdges = shownCalls = 0;
    if (!humanVisible() || !seaTravel || voyages.empty())
        return;
    vector<pair<float, float>> used;
    for (const auto& v : voyages)
        if (showsVoyage(v.row))
            paintSeaLegs(v, voyageColours[v.colour % std::size(voyageColours)]);
    for (const auto& v : voyages)
        if (showsVoyage(v.row))
            paintJourneyStops(v, used);
}
