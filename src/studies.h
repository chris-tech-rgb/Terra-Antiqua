// Local water and terrain belong to their footprint, not the current camera target.
// Each resident study has its own coast field and dated interpretation.
struct StudyPage {
    vector<short> z;
    vector<unsigned> flags;
    vector<signed char> edge;
    int version = -1;
    double weight = 0;
};
array<StudyPage, 10> studies{};
int lightingGrid = -1;
int studyAt(double x, double y, bool requireZ = false) const {
    for (int i = 0; i < int(patches.size()); ++i)
        if (studies[i].weight > 0 && (!requireZ || !studies[i].z.empty()) && patches[i].box.contains(x, y))
            return i;
    return -1;
}
int detailAt(double x, double y) const {
    return studyAt(x, y, true);
}
int maskIndex() const {
    return active < 0 ? 0 : studies[active].version;
}
double rangeTo(const Box& b) const {
    const auto& t = state.camera;
    double a = clamp(t.x, b.w, b.e), c = clamp(t.y, b.s, b.n);
    double d = sin(.5 * Rad * (a - t.x)), e = sin(.5 * Rad * (c - t.y));
    return 2 * Earth * asin(sqrt(clamp(e * e + d * d * cos(t.y * Rad) * cos(c * Rad), 0., 1.)));
}
bool visible(const Box& b, double guard = 0) const {
    const auto& t = state.camera;
    // Conservative bounding circle for a tilted view. Include off-centre framing.
    double aspect = max(width, height) / double(max(1, min(width, height)));
    double q = .405 * hypot(1., 1.55 * aspect);
    double horizon = Earth * acos(Earth / (Earth + t.dist + 12000)) + t.dist * sin(t.tilt * Rad);
    double extent = t.dist * q / max(.001, cos(t.tilt * Rad) - q * sin(t.tilt * Rad));
    return rangeTo(b) < guard + min(horizon, extent * 1.23 + 42000);
}
void updateStudies() {
    ensure(patches.size() <= studies.size(), "Too many regional study grids");
    lightingGrid = -1;
    double nearest = 1e10;
    for (int i = 0; i < int(patches.size()); i++) {
        auto& p = patches[i];
        auto& page = studies[i];
        double range = p.file == L"pharos" ? 50000. : p.file == L"canopic" ? 180000. : 1000000.;
        double f = clamp((1.20 - state.camera.dist / range) * 5., 0., 1.);
        page.weight = 0;
        if (!available[i] || f <= 0 || !visible(p.box)) {
            if (page.version >= 0 && (f <= 0 || !visible(p.box, 120000))) {
                page = StudyPage{};
                for (int base : {38, 48, 58})
                    tex[base + i].Reset();
            }
            continue;
        }
        page.weight = f * f * (3 - 2 * f);
        int version = state.direct || !p.mask || p.date != state.year ? 0
                      : p.file == L"tyre" && state.variant % 2        ? 2
                                                                      : 1;
        if (page.version < 0) {
            if (p.unit > 0) {
                page.z = binary<short>(p.file + L".i16", p.w * p.h);
                texture(38 + i, DXGI_FORMAT_R16_SNORM, p.w, p.h, 2, page.z.data());
            }
            if (p.mask) {
                page.flags = binary<unsigned>(p.file + L".rgba", p.w * p.h);
                texture(48 + i, DXGI_FORMAT_R8G8B8A8_UINT, p.w, p.h, 4, page.flags.data());
            }
        }
        if (!page.z.empty() && rangeTo(p.box) < nearest) {
            lightingGrid = i;
            nearest = rangeTo(p.box);
        }
        if (version == page.version)
            continue;
        page.version = version;
        vector<unsigned char> water(p.w * p.h);
        // The lower Nile reconstructions contain broad environmental zones.
        // The supplied local water reference also contains modern fragments of
        // the same river. Only one network should occupy the inland corridor.
        bool delta = p.file == L"nile" || p.file == L"canopic";
        for (int k = 0; k < p.w * p.h; k++) {
            if (!p.mask) {
                water[k] = page.z[k] == 0;
                continue;
            }
            unsigned v = page.flags[k], kind = version ? (v >> (8 * version)) & 255 : 0;
            if (delta) {
                double x = lerp(p.box.w, p.box.e, (k % p.w + .5) / p.w);
                double y = lerp(p.box.n, p.box.s, (k / p.w + .5) / p.h);
                int cell = globalBox.index(x, y, 14400, 7200);
                bool supported = marine[cell] || wet[cell] == 2;
                water[k] = supported ? v & 255 : 0;
                continue;
            }
            water[k] = kind == 1 || kind == 3 ? 1 : kind == 2 || kind == 4 ? 0 : v & 255;
        }
        page.edge = contour(move(water), p.w, p.h);
        texture(58 + i, DXGI_FORMAT_R8_SNORM, p.w, p.h, 1, page.edge.data());
    }
    tex[6] = lightingGrid < 0 ? nullptr : tex[38 + lightingGrid].Get();
    active = studyAt(state.camera.x, state.camera.y);
}
