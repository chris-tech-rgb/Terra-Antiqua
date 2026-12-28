static constexpr int RoadSwitch = 132, SeaTravelSwitch = 133, UndatedSwitch = 134;
bool transportSaved = true;
vector<int> visibleRoads;
int shownCalls = 0;
bool showRoads() const {
    return state.material == State::Roads || roadDisplay;
}
void paintRoads() {
    visibleRoads.clear();
    if (!showRoads())
        return;
    for (const auto& r : directory.roadParts) {
        if (!Gazetteer::applies(r, state.year, roadReference) ||
            (state.material == State::Roads && state.documentedRoadsOnly() && r.style))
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
        auto title = entryTitle(r.article) + L"  ·  " + tr(themes()[State::Roads].labels[r.style]) + L"  ·  " +
                     to_wstring(r.fid);
        if (!r.start)
            title += L"  ·  " + tr(L"Undated alignment");
        unsigned hue = r.start ? 0xffca69 : 0xffebc6;
        for (auto [x, y, u, v] : edges)
            line(x, y, u, v, 0x331e17, 5, .9f);
        float phase = 0;
        for (auto [x, y, u, v] : edges) {
            float length = hypotf(x - u, y - v);
            if (!r.style)
                line(x, y, u, v, hue, 2.3f);
            else {
                float cycle = r.style == 1 ? 11.f : 5.f;
                for (float t = -phase; t < length; t += cycle) {
                    if (r.style == 2) {
                        if (t >= 0)
                            dot(lerp(x, u, t / length), lerp(y, v, t / length), 1.35f, hue);
                    } else {
                        float a = max(0.f, t) / length, b = min(length, t + 7) / length;
                        if (b > a)
                            line(lerp(x, u, a), lerp(y, v, a), lerp(x, u, b), lerp(y, v, b), hue, 2.3f);
                    }
                }
                phase = fmodf(phase + length, cycle);
            }
            if (!printing && !hidden) {
                int count = clamp(int(ceil(length / 7.f)), 1, 2000);
                for (int k = 0; k < count; ++k) {
                    float t = (k + .5f) / count;
                    hit(lerp(x, u, t) - 5, lerp(y, v, t) - 5, 10, 10, id, title);
                }
            }
        }
    }
}
void paintVoyage() {
    shownCalls = 0;
    if (!seaTravel || directory.voyage < 0 || state.year < 50 || state.year > 60)
        return;
    int order = 0;
    for (auto& call : Gazetteer::calls) {
        ++order;
        float x, y;
        if (!gfx.camera.project(call.x, call.y, gfx.heightAt(call.x, call.y) * state.gain, x, y))
            continue;
        x /= scale;
        y /= scale;
        if (x < 15 || y < 81 || x > W - 15 || y > H - 82)
            continue;
        ++shownCalls;
        // Leave an independent harbour symbol selectable where both are on.
        if (portNames && (order == 1 || order == 5)) {
            line(x, y, x + 19, y - 18, mint, 1.3f);
            x += 19;
            y -= 18;
        }
        Str n = to_wstring(order);
        dot(x, y, 10.5f, 0x122435);
        dot(x, y, 9, mint, true);
        text(n, x - 9, y - 10, 18, 20, 13, white, 600, true);
        if (!printing && !hidden)
            hit(x - 11, y - 11, 22, 22, BookEntry + directory.voyage, n + L"  ·  " + tr(call.name));
    }
}
