// Only the explicitly enabled geological linework is drawn.
unsigned oceanBits = 0, previousOcean = 0;
static constexpr unsigned allOcean = (1u << 11) - 1;
bool platesOn = false, oceanMenu = false;
bool plateText = true;
bool showingPlateText() const {
    return physicalVisible() && platesOn && plateText;
}
bool oceanEnabled(int c) const {
    return c >= 28 ? physicalVisible() && platesOn && c <= 29 : c >= 17 && (oceanBits & (1u << (c - 17)));
}
static unsigned marginInk(const Str& kind) {
    if (kind == L"spreading center")
        return 0x5CE0C6;
    if (kind == L"extension zone")
        return 0x57AFE8;
    if (kind == L"collision zone")
        return 0xFFB66C;
    if (kind == L"subduction zone")
        return 0xF57964;
    if (kind == L"dextral transform")
        return 0xECB0E6;
    if (kind == L"sinistral transform")
        return 0xB899FF;
    return 0xD4DECE;
}
void drawMargins() {
    if (!physicalVisible() || !platesOn)
        return;
    auto& cam = state.camera;
    double step = clamp(cam.dist / 2200000., .018, 1.2);
    double band = min(180., cam.dist / 27000. + 1.);
    for (auto& path : directory.margins) {
        if (path.south > cam.y + band || path.north < cam.y - band)
            continue;
        unsigned color = marginInk(path.kind);
        bool broken = path.kind == L"inferred" || path.kind == L"conflicting";
        float px = 0, py = 0;
        bool good = false;
        double dash = 0;
        auto vertex = [&](double x, double y) {
            x = remainder(x, 360.);
            float u, v;
            double z = cam.dist < 500000 ? gfx.heightAt(x, y) * state.gain : 0.;
            if (!gfx.camera.project(x, y, z, u, v)) {
                good = false;
                return;
            }
            u /= scale;
            v /= scale;
            if (good) {
                double d = hypot(u - px, v - py);
                if (d < .7)
                    return;
                auto strokePart = [&](float a, float b, float c, float e) {
                    line(a, b, c, e, 0x102532, 3, .64f);
                    line(a, b, c, e, color, 1.6f, .94f);
                };
                if (!broken)
                    strokePart(px, py, u, v);
                else
                    for (double i = 0; i < d;) {
                        double phase = fmod(dash, 12.);
                        double run = min(d - i, phase < 7. ? 7. - phase : 12. - phase);
                        if (phase < 7.)
                            strokePart(lerp(px, u, float(i / d)), lerp(py, v, float(i / d)),
                                       lerp(px, u, float((i + run) / d)), lerp(py, v, float((i + run) / d)));
                        i += max(.001, run);
                        dash += max(.001, run);
                    }
            }
            px = u;
            py = v;
            good = true;
        };
        for (size_t j = 1; j < path.nodes.size(); ++j) {
            auto [x, y] = path.nodes[j - 1];
            auto [a, b] = path.nodes[j];
            double dx = remainder(a - x, 360.);
            if (min(b, y) > cam.y + band || max(b, y) < cam.y - band ||
                (abs(cam.y) + band < 85 &&
                 abs(remainder(x - cam.x, 360.)) > abs(dx) + band / cos((abs(cam.y) + band) * Rad))) {
                good = false;
                continue;
            }
            if (!good)
                vertex(x, y);
            int n = max(1, int(ceil(max(abs(dx) * cos(y * Rad), abs(b - y)) / step)));
            for (int k = 1; k <= n; ++k)
                vertex(x + dx * k / n, lerp(y, b, double(k) / n));
        }
    }
}
void nameOption(int id, const Str& label, bool on, float indent = 0, float span = 0) {
    float x = left() + indent, w = span > 0 ? span : width() - indent;
    box(x, top, w, 29, 6, on ? active : hot == id ? raised : base, 1, true);
    text(on ? L"\u2713" : L"\u2013", x, top, 30, 29, 14, on ? mint : muted, 600, true);
    text(label, x + 30, top, w - 36, 29, 13, on ? gold : white, 600);
    hit(x, top, w, 29, id);
    top += 34;
}
void oceanControls() {
    if (!oceanMenu || !directory.marineCount)
        return;
    button(OceanMap, left() + 16, top, width() - 16, 29, tr(L"Ocean depth"), state.material == 8, 13, 600, {},
           true);
    top += 34;
    for (int k = 0; k < 11; ++k)
        nameOption(OceanGroup + k, Gazetteer::kind(17 + k) + L"   \u00b7   " + to_wstring(totals[17 + k]),
                   oceanEnabled(17 + k), 16);
    para(tr(L"Names identify reference features. Points do not mark the deepest spot. Use Ocean depth to see "
            L"bed relief."),
         muted, 13);
}
