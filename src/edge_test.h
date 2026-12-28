// Review candidate seams on both sides of study extents. A real coast
// or a measured data limit can also score highly, so retain the image.
void verifyStudyEdges(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"edges.tsv");
    log << "view\tyear\tmode\tside\tcount\tmedian_jump\tmedian_nearby\tp80_jump\tp80_nearby\n";
    ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 800, 540, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE) != FALSE,
           "Study edge window");
    gfx.resize();
    ui.open(UI::Closed);
    ui.hidden = true;
    state = State{};
    auto study = [&](Str name, const Box& box, int year) {
        double x = (box.w + box.e) / 2, y = (box.s + box.n) / 2;
        double span = max((box.e - box.w) * cos(y * Rad) * .75, box.n - box.s);
        state.camera = {x, y, clamp(span * 193000., NearDistance, FarDistance), 0, 0};
        state.changeYear(year);
        for (auto& c : name)
            if (!(c >= L'a' && c <= L'z') && !(c >= L'A' && c <= L'Z') &&
                !(c >= L'0' && c <= L'9') && c != L'-') c = L'_';
        name += L"_" + to_wstring(year);
        const string key = fs::path(name).string();
        gfx.draw(0);
        for (int mode = 0; mode < State::MapCount; ++mode) {
            state.material = mode;
            gfx.draw(0);
            auto pixels = gfx.readback(false);
            auto value = [&](int i, int j) { return pixels.at(size_t(j) * gfx.width + i); };
            auto jump = [](unsigned a, unsigned b) {
                int result = 0;
                for (int k : {0, 8, 16})
                    result = max(result, abs(int(a >> k & 255) - int(b >> k & 255)));
                return result;
            };
            bool save = mode == 0 || mode == 2 || (mode >= 5 && mode <= 7);
            for (int side = 0; side < 4; ++side) {
                vector<int> across, nearby;
                for (int i = 0; i < 250; ++i) {
                    double t = .05 + .90 * i / 249;
                    double lon = side < 2 ? (side ? box.e : box.w) : lerp(box.w, box.e, t);
                    double lat = side < 2 ? lerp(box.s, box.n, t) : (side == 2 ? box.s : box.n);
                    float u, v;
                    if (!gfx.camera.project(lon, lat, gfx.heightAt(lon, lat) * state.gain, u, v)) continue;
                    int a = int(u), b = int(v);
                    if (a < 16 || a >= gfx.width - 16 || b < 16 || b >= gfx.height - 16) continue;
                    auto diff = [&](int offset) {
                        return side < 2 ? jump(value(a + offset - 2, b), value(a + offset + 2, b))
                                        : jump(value(a, b + offset - 2), value(a, b + offset + 2));
                    };
                    across.push_back(diff(0));
                    nearby.push_back(diff(-12));
                    nearby.push_back(diff(12));
                }
                if (across.empty()) continue;
                auto q = [](vector<int>& samples, int percent) {
                    auto it = samples.begin() + samples.size() * percent / 100;
                    nth_element(samples.begin(), it, samples.end());
                    return *it;
                };
                int a = q(across, 50), b = q(nearby, 50), c = q(across, 80), d = q(nearby, 80);
                save |= a > b + 7 || c > d + 14;
                log << key << '\t' << year << '\t' << mode << '\t' << "WESN"[side]
                    << '\t' << across.size() << '\t' << a << '\t' << b << '\t' << c << '\t' << d << '\n';
            }
            if (save) gfx.capture(root / (name + L"_" + to_wstring(mode) + L".png"));
        }
        log.flush();
    };
    for (size_t i = 0; i < patches.size(); ++i)
        if (available[i]) study(patches[i].file, patches[i].box, -648);
    if (hasBay) study(L"mobile-history", mobileBox, -648);
    if (hasPlain) study(L"ravenna", ravennaBox, 100);
    if (hasIce) study(L"greenland", iceBox, -648);
    if (gfx.hasBaltic) study(L"baltic", balticBox, -648);
    if (!gfx.survey.empty()) study(L"nubia", nubiaBox, -648);
    if (!gfx.bed.empty()) study(L"titicaca", titicacaBox, -648);
    if (!gfx.plateau.empty()) study(L"longmu", longmuBox, -648);
    if (!gfx.surround.empty()) study(L"plateau", Box{80,34,81,35}, -648);
    for (auto& lake : gfx.historicalLakes) study(lake.id, lake.box, lake.start);
    for (auto& coast : gfx.estuaries) study(coast.id, coast.box, coast.start);
}
