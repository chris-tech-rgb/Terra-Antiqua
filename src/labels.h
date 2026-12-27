// Geographical reading aids, independent of the political or historical record.
struct PlaceName {
    int category, rank;
    double x, y;
    Str en, zh;
    int feature = -1;
};
vector<PlaceName> labels;
unsigned nameBits = 0, previousNames = 1023;
int labelsDrawn = 0;
void loadNames() {
    auto path = reconstruction / L"names.tsv";
    if (!fs::exists(path))
        return;
    rows(path.wstring(), 7, [&](auto& a) {
        PlaceName p{stoi(a[0]), stoi(a[3]), stod(a[1]), stod(a[2]), a[4], a[5]};
        ensure(p.category >= 0 && p.category < 10 && p.rank >= 0 && p.rank <= 4 && abs(p.y) <= 90 &&
                   abs(p.x) <= 180,
               "Invalid geographical label");
        if (labels.size() < directory.labels.size())
            p.feature = directory.labels[labels.size()];
        labels.push_back(std::move(p));
    });
    stable_sort(labels.begin(), labels.end(), [](auto& a, auto& b) { return a.rank < b.rank; });
}
void labelControls() {
    command(RiverVisibility, tr(L"Indicative rivers  /  R"), gfx.showDrainage);
    tag(tr(L"Geographic names"));
    para(tr(L"Conventional names for orientation. They do not establish ancient usage or the presence of water "
            L"in a selected year."),
         muted, 13);
    if (labels.empty()) {
        para(tr(L"No local name index installed."), gold);
        return;
    }
    const wchar_t* groups[] = {L"Oceans and seas",
                               L"Bays, straits and fjords",
                               L"Natural lakes",
                               L"Rivers and falls",
                               L"Islands and archipelagos",
                               L"Peninsulas, coasts and capes",
                               L"Mountain ranges",
                               L"Plateaus, plains and hills",
                               L"Valleys and basins",
                               L"Deserts, deltas and wetlands"};
    float w = width() * .5f;
    button(NamesAll, left(), top, w - 3, 32, tr(L"Show all"), nameBits == 1023, 13, 600, {}, true);
    button(NamesNone, left() + w + 3, top, w - 3, 32, tr(L"Hide all"), !nameBits, 13, 600, {}, true);
    top += 43;
    for (int i = 0; i < 10; ++i) {
        bool on = (nameBits & (1 << i)) != 0;
        command(GroupName + i, Str(on ? L"\u2713   " : L"\u2013   ") + tr(groups[i]), on);
    }
    para(tr(L"Press L to toggle your selection. Zoom closer to reveal smaller features."), muted, 13);
    para(L"Natural Earth  /  1:10M", muted, 12);
}
void paintNames() {
    labelsDrawn = 0;
    if (!nameBits || labels.empty())
        return;
    auto& t = state.camera;
    int rank = t.dist > 11000000 ? 0 : t.dist > 5200000 ? 1 : t.dist > 1900000 ? 2 : t.dist > 650000 ? 3 : 4;
    struct LabelBox {
        float x, y, r;
        const Str* text;
    };
    vector<LabelBox> occupied;
    for (const auto& p : labels) {
        if (p.rank > rank)
            break;
        if (!(nameBits & (1 << p.category)))
            continue;
        double z = gfx.heightAt(p.x, p.y) * state.gain;
        float u, v;
        if (!gfx.camera.project(p.x, p.y, z, u, v))
            continue;
        u /= scale;
        v /= scale;
        if (v < 87 || v > H - 100)
            continue;
        const Str& label = chinese && !p.zh.empty() ? p.zh : p.en;
        int size = p.rank == 0 ? 17 : p.rank <= 2 ? 15 : 13;
        float r = 8 + float(label.size()) * size * ((chinese && p.zh != p.en) ? .5f : .307f);
        if (u - r < 12 || u + r > W - 80 - (bookOpen ? panelW + 10 : 0) ||
            (panel != Closed && u - r < panelX + panelW + 10) || (u - r < 330 && v < 192))
            continue;
        bool clash = false;
        for (auto& other : occupied)
            if ((abs(other.x - u) < r + other.r + 9 && abs(other.y - v) < 29) || label == *other.text) {
                clash = true;
                break;
            }
        if (clash)
            continue;
        occupied.push_back({u, v, r, &label});
        for (int y : {-1, 0, 1})
            for (int x : {-1, 0, 1})
                if (x * x + y * y == 1)
                    text(label, u - r + x, v - 13 + y, r * 2, 26, size, 0x122331, 600, true);
        text(label, u - r, v - 13, r * 2, 26, size, p.category < 4 ? 0xbceafe : 0xfff3d8, 600, true);
        if (p.feature >= 0)
            hit(u - r, v - 13, 2 * r, 26, BookEntry + p.feature, label);
        if (++labelsDrawn >= 55)
            break;
    }
}
