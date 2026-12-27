// Replay arbitrary views against the actual raster pipeline. The second
// pass writes continuous water coverage to RGB before UI compositing.
void verifyCoverage(fs::path root) {
    fs::create_directories(root);
    ifstream input(root / L"views.tsv");
    ensure(input.good(), "Place views.tsv in the Coverage test output directory");
    ofstream out(root / L"probes.tsv");
    out << "view\twidth\theight\twater\tlevel\tlabels\tspan\n";
    string id;
    int layer, year, flags;
    Pose p;
    while (input >> id >> p.x >> p.y >> p.dist >> p.tilt >> p.heading >> year >> layer >> flags) {
        ensure(id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-_") == string::npos && year &&
                   year >= -1000 && year <= 500 && layer >= 0 && layer < 18,
               "Invalid probe");
        state = State{};
        state.year = year;
        state.march = bool(flags & 16);
        ui.open(flags & 32 ? ui.Key : ui.Closed);
        state.camera = p;
        state.camera.bound();
        state.material = layer;
        if (chinese != bool(flags & 1))
            ui.changeLanguage(bool(flags & 1), false);
        ui.oceanBits = flags & 2 ? UI::allOcean : 0;
        ui.platesOn = bool(flags & 64);
        ui.nameBits = flags & 2 ? 1023 : flags & 4 ? 4 : 0;
        ui.portNames = ui.evidenceNames = (flags & 2) != 0;
        frame(root / (id + ".png"));
        int wet = 0;
        auto z = gfx.heightAt(p.x, p.y, -1, &wet);
        out << id << '\t' << gfx.width << '\t' << gfx.height << '\t' << wet << '\t' << z << '\t'
            << ui.labelsDrawn << '\t' << gfx.lastSpan << endl;
        ofstream ids(root / (id + "-labels.tsv"));
        ids << "row\tid\tdrawn\n";
        for (int n : ui.eligible) {
            auto& key = directory.all[n].key;
            ids << n << "\t" <<
                [&]() {
                    string u(key.size() * 4, 0);
                    u.resize(WideCharToMultiByte(CP_UTF8, 0, key.c_str(), int(key.size()), u.data(),
                                                 int(u.size()), nullptr, nullptr));
                    return u;
                }()
                << "\t" << int(find(ui.labelled.begin(), ui.labelled.end(), n) != ui.labelled.end()) << "\n";
        }
        if (!(flags & 8)) {
            gfx.probeCoverage = true;
            gfx.draw(ui.shift());
            check(gfx.canvas->EndDraw(), "Coverage drawing");
            gfx.capture(root / (id + "-mask.png"));
            gfx.probeCoverage = false;
            check(gfx.chain->Present(1, 0), "Coverage presentation");
        }
    }
    ensure(input.eof(), "Malformed probe row");
}
