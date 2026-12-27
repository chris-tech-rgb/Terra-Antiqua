// A geodesic transect across the selected position, oriented to the view.
// Numerical samples use native cells. The renderer smooths between some cells.
static double separation(double x, double y, double a, double b) {
    double u = sin((b - y) * Rad * .5), v = sin((a - x) * Rad * .5);
    return 2 * Earth * asin(sqrt(clamp(u * u + v * v * cos(y * Rad) * cos(b * Rad), 0., 1.)));
}
void profile(bool overlay) {
    double direction = fmod(state.camera.heading + 90, 360.);
    double half = clamp(state.camera.dist * .19, 150., 130000.);
    constexpr int N = 80;
    double lo = 1e5, hi = -1e5, z[N + 1], baseZ[N + 1];
    int water[N + 1], refWater = 0;
    double lat = gy * Rad, az = direction * Rad;
    for (int i = 0; i <= N; i++) {
        double arc = (i * 2. / N - 1) * half / Earth;
        double a = asin(clamp(sin(lat) * cos(arc) + cos(lat) * sin(arc) * cos(az), -1., 1.));
        double b = atan2(sin(az) * sin(arc) * cos(lat), cos(arc) - sin(lat) * sin(a));
        double x = fmod(gx + b / Rad + 540., 360.) - 180., y = a / Rad;
        z[i] = gfx.heightAt(x, y, -1, &water[i]);
        if (overlay) {
            float u, v;
            if (i % 2 == 0 && gfx.camera.project(x, y, z[i] * state.gain, u, v)) {
                u /= scale;
                v /= scale;
                dot(u, v, i == N / 2 ? 7 : 2.1f, 0x081520, false, .85f);
                dot(u, v, i == N / 2 ? 4 : 1.35f, i == N / 2 ? gold : mint);
                if (i == 0 || i == N) {
                    box(u - 10, v - 25, 20, 20, 5, base);
                    text(i ? L"B" : L"A", u - 10, v - 25, 20, 20, 12, white, 600, true);
                }
            }
            continue;
        }
        baseZ[i] = gfx.heightAt(x, y, 1, i == N / 2 ? &refWater : nullptr);
        lo = min({lo, z[i], baseZ[i]});
        hi = max({hi, z[i], baseZ[i]});
    }
    if (overlay)
        return;
    int mid = N / 2;
    bool fine = gfx.active >= 0 && patches[gfx.active].box.contains(gx, gy) && !gfx.regional.empty();
    bool local = false;
    if (gfx.area) {
        Box bounds = gfx.area == 1 ? mobileBox : ravennaBox;
        if (bounds.contains(gx, gy)) {
            int q = gfx.area == 1 ? bounds.index(gx, gy, 441, 251) : bounds.index(gx, gy, 2000, 1080);
            local = gfx.datum[q] != -32768 && gfx.old[q] != -32768;
        }
    }
    bool ice = !gfx.iceDelta.empty() && iceBox.contains(gx, gy) &&
               gfx.iceDelta[iceBox.index(gx, gy, 650, 250)] != 0 && !water[mid];
    int layer = 0;
    if (gfx.maskIndex() && patches[gfx.active].box.contains(gx, gy)) {
        auto& p = patches[gfx.active];
        layer = (gfx.localMap[p.box.index(gx, gy, p.w, p.h)] >> (8 * gfx.maskIndex())) & 255;
    }
    Str meaning = water[mid] ? tr(L"Water surface") : tr(L"Ground");
    if (!state.reference() && local && gfx.scenario)
        meaning = tr(gfx.area == 2 ? L"Buried surface model" : L"Mobile Bay  /  scenario");
    else if (!state.reference() && ice)
        meaning = tr(L"Ice model");
    else if (layer) {
        const wchar_t* zones[] = {L"",
                                  L"Inferred water",
                                  L"Inferred land",
                                  L"Possible lagoon",
                                  L"Possible wetland",
                                  L"Channel trace"};
        meaning = tr(zones[min(layer, 5)]);
    }
    bool usesPast = !state.reference() &&
                    (layer || ice || (local && gfx.scenario) || water[mid] == 1 || refWater != water[mid]);
    para(meaning + L"    " + decimal(z[mid]) + L" m   ·   " + (usesPast ? tr(L"Model") : tr(L"Reference")),
         gold, 15, 600);
    if (usesPast) {
        para(tr(L"Reference") + L"    " + tr(refWater ? L"Water surface" : L"Ground") + L"   " +
                 decimal(baseZ[mid]) + L" m",
             muted, 13);
    }
    if (layer)
        para(tr(L"The shape is interpreted. Land heights are modern. Water is shown at model level. No ancient "
                L"depths are known."),
             muted, 13);
    else if (!state.reference() && ice)
        para(tr(L"Ice model") + L"   ·   " + to_wstring(gfx.iceIdx * 50) + tr(L" years before 2000") +
                 L"   /   10 km",
             mint, 13);
    else if (!state.reference() && local && gfx.scenario)
        para(gfx.area == 1 ? variantName() + L"   /   3500–2300 BP"
                           : tr(L"Buried surface model") + L"   ·   ~" + labelYear(state.year),
             mint, 13);
    else if (!local) {
        para(tr(fine ? L"Modern surface  /  Copernicus DSM" : L"Modern grid  /  ETOPO 2022") + L"   ·   " +
                 (fine ? L"1″" : L"90″"),
             muted, 13);
        if (!state.reference() && (water[mid] != refWater || water[mid] == 1))
            para(tr(L"Coarse sea model only. No local ancient waterline is established at this cell."), muted,
                 13);
        else
            para(tr(L"No local ancient elevation applied at this cell."), muted, 13);
    }
    double span = max(.1, hi - lo), length = half * .002;
    Str summary =
        L"A  →  B     " + decimal(direction, 0) + L"°    /    " + decimal(length, length < 10 ? 2 : 1) + L" km";
    text(summary, left(), top, width(), 24, 14, white, 600);
    top += 29;
    float x0 = left() + 53, w = width() - 59;
    auto height = [&](double z) { return float(top + 6 + (hi - z) * 83 / span); };
    for (int j = 0; j < 3; j++) {
        float y = top + 6 + j * 41.5f;
        line(x0, y, x0 + w, y, stroke);
        text(decimal(hi - (hi - lo) * j * .5, span < 8 ? 1 : 0), left(), y - 10, 52, 20, 11, muted);
    }
    for (int i = 1; i <= N; i++) {
        float leftX = x0 + (i - 1) * w / N, rightX = x0 + i * w / N;
        line(leftX, height(baseZ[i - 1]), rightX, height(baseZ[i]), gold, 2);
        line(leftX, height(z[i - 1]), rightX, height(z[i]), water[i] ? 0x66bbff : mint, 1.7f);
    }
    line(x0 + w * .5f, top + 3, x0 + w * .5f, top + 93, white, 1, .48f);
    dot(x0 + w * .5f, height(z[mid]), 3.5f, white);
    text(L"A", x0 - 5, top + 92, 18, 20, 12, muted);
    text(L"B", x0 + w - 6, top + 92, 18, 20, 12, muted);
    text(L"m", left(), top + 92, 35, 20, 12, muted);
    top += 119;
    para(tr(L"Mint shows land, blue shows water and gold shows the reference. Heights use the original scale. "
            L"The line connects cell samples."),
         muted, 12);
    if (hi - lo < .1)
        para(tr(L"No resolved relief across this section."), gold, 13);
    else
        para(tr(L"Sampled range") + L"    " + decimal(lo) + L" – " + decimal(hi) + L" m", white, 13);
}
void nearby() {
    vector<pair<double, int>> candidates;
    double radius = clamp(state.camera.dist * .23, 5000., 80000.);
    for (int i = 0; i < (int)records.size(); i++) {
        auto& r = records[i];
        if (state.direct && !r.direct)
            continue;
        double distance = separation(gx, gy, r.x, r.y);
        if (distance <= radius && r.covers(state.year) && (r.a || r.b))
            candidates.push_back({distance, i});
    }
    sort(candidates.begin(), candidates.end());
    tag(tr(L"Nearby studies") + L"   ·   " + decimal(radius / 1000., 0) + L" km   /   " +
        labelYear(state.year));
    if (candidates.empty())
        para(tr(L"No indexed record in this radius covers this date. The reference still appears."), muted, 13);
    else {
        para(tr(L"Distance is to the study marker. Its findings may stop short of this location."), muted, 12);
        for (int i = 0; i < min(4, (int)candidates.size()); i++) {
            auto [d, k] = candidates[i];
            auto& r = records[k];
            item(Place + k, r.title, decimal(d / 1000.) + L" km    ·    " + r.period);
        }
    }
}
