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
bool portNames = false;
#include "harbours.h"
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
        // A minimal pack may predate the feature index. Keep its own
        // editorial anchor available without inventing another geometry.
        if (!directory.physical) {
            Gazetteer::Entry e;
            e.en = p.en;
            e.zh = p.zh;
            e.x = p.x;
            e.y = p.y;
            e.category = p.category;
            e.key = L"label-" + to_wstring(labels.size());
            e.source = L"NE";
            p.feature = directory.add(std::move(e));
        }
        labels.push_back(std::move(p));
    });
    stable_sort(labels.begin(), labels.end(), [](auto& a, auto& b) { return a.rank < b.rank; });
}
#include "ocean_layers.h"
void labelControls() {
    oceanControls();
    command(RiverVisibility, tr(L"Indicative rivers  /  R"), gfx.showDrainage);
    if (!directory.ports.empty()) {
        command(HarbourNames, tr(L"Ancient harbours") + L"   ·   " + to_wstring(directory.ports.size()),
                portNames);
        if (portNames)
            para(tr(L"Gold shows a model basin. Squares mark structures, dots mark sites and rings indicate an "
                    L"approximate area. Only records in the date window appear."),
                 muted, 13);
    }
    command(StudyNames, tr(L"Evidence site names"), evidenceNames);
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
    button(NamesAll, left(), top, w - 3, 32, tr(L"Show all"),
           nameBits == 1023 && (!directory.marineCount || oceanBits == allOcean) && evidenceNames &&
               (portNames || directory.ports.empty()),
           13, 600, {}, true);
    button(NamesNone, left() + w + 3, top, w - 3, 32, tr(L"Hide all"),
           !nameBits && !portNames && !evidenceNames && !oceanBits && !platesOn, 13, 600, {}, true);
    top += 43;
    for (int i = 0; i < 10; ++i) {
        bool on = (nameBits & (1 << i)) != 0;
        command(GroupName + i, Str(on ? L"\u2713   " : L"\u2013   ") + tr(groups[i]), on);
    }
    para(tr(L"Press L to toggle your selection. Zoom closer to reveal smaller features."), muted, 13);
    para(L"Natural Earth  /  1:10M", muted, 12);
}
#include "feature_labels.h"
