static constexpr int RoadSwitch = 132, SeaTravelSwitch = 133;
bool transportSaved = true;
vector<int> visibleRoads;
int shownCalls = 0;
bool showRoads() const {
    return state.material == State::Roads || (humanVisible() && roadDisplay);
}
#include "network_layer.h"
void paintRoads() {
    networkPicks.clear();
    roadFocus.clear();
    roadTally = {};
    waterOverlap = false;
    visibleRoads.clear();
    if (!showRoads()) {
        gfx.strokes.clear();
        return;
    }
    const float detail = roadDetail(state.camera.dist * .808 / max(1.f, H));
    paintReferenceRoads(detail);
    for (const auto& r : directory.roadParts) {
        auto period = roadTime(r.start, r.end, state.year, singleDateRoads, networkReference);
        if (period == RoadTime::Hidden || (state.material == State::Roads && state.documentedRoadsOnly() && r.style) ||
            (r.style == 2 && !networkHypotheses))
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
    for (const auto& path : trip.paths) {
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
            int arrows = length >= 85 ? max(1, int(length / 173)) : 0;
            float spacing = length / max(1, arrows), next = arrows ? spacing * .55f : length + 1;
            float reach = 0;
            vector<array<float, 4>> strokes, chevrons;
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
                    for (int sign : {-1, 1})
                        chevrons.push_back(
                            {ex - dx * 5 + dy * 3.5f * sign, ey - dy * 5 - dx * 3.5f * sign, ex, ey});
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
                auto stroke = [&](auto& pieces) {
                    for (auto [x, y, u, v] : pieces)
                        line(x, y, u, v, pass ? seaInk : 0x082c39, pass ? 1.85f : 3.8f, pass ? .98f : .76f);
                };
                stroke(strokes);
                stroke(chevrons);
            }
            screen.clear();
        };
        for (auto [lon, lat] : path) {
            float x, y;
            if (!gfx.camera.project(lon, lat, 0, x, y)) {
                if (!screen.empty())
                    flush();
                continue;
            }
            int wet = 0;
            auto level = gfx.heightAt(lon, lat, -1, &wet);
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
    int rows = voyagesFolded ? 0 : min(voyagePageSize(), int(voyages.size()) - first);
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
        hit(x + 6, topY, w - 43, 31, BookEntry + v.row, title + L" · " + tr(courseTitle));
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
    voyageList();
}
