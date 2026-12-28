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
#include "settlement_layer.h"
#include "transport_layer.h"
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
// Expansion and visibility are independent. Exactly one natural section can
// occupy the reading pane, while any combination of classes can be selected.
static constexpr int NaturalAll = 140, NaturalNone = 141, NaturalMenu = 142, NaturalGroup = 145,
                     WaterworkNames = 148, PlateText = 149;
static constexpr unsigned naturalMasks[] = {0x3c0u, 0x00cu, 0x033u};
bool waterworkNames = false, previousWorks = false;
int naturalSection = -1;
bool iceSettingSaved = true;
bool overlaySettingSaved = true;
float naturalDetailHeight = 0;

bool naturalAction(int id) {
    if (id == WaterworkNames) {
        if (totals[12])
            waterworkNames = !waterworkNames;
        return true;
    }
    if (id == OceanMenu || (id >= NaturalMenu && id < NaturalMenu + 3)) {
        int next = id == OceanMenu ? 3 : id - NaturalMenu;
        // Keep a clicked heading in view when a longer list above it closes.
        if (panel == Names && naturalSection >= 0 && next > naturalSection)
            scroll = max(0.f, scroll - naturalDetailHeight);
        naturalSection = next == naturalSection ? -1 : next;
        oceanMenu = naturalSection == 3;
        return true;
    }
    if (id == NaturalAll || id == NaturalNone) {
        nameBits = id == NaturalAll && !labels.empty() ? 1023u : 0;
        oceanBits = id == NaturalAll && directory.marineCount ? allOcean : 0;
    } else if (id >= NaturalGroup && id < NaturalGroup + 3) {
        const unsigned mask = naturalMasks[id - NaturalGroup];
        if ((nameBits & mask) == mask)
            nameBits &= ~mask;
        else if (!labels.empty())
            nameBits |= mask;
    } else
        return false;
    return true;
}

void naturalHeading(int section, const wchar_t* titleText) {
    bool seabed = section == 3, expanded = naturalSection == section;
    unsigned mask = seabed ? allOcean : naturalMasks[section];
    unsigned enabled = (seabed ? oceanBits : nameBits) & mask;
    bool full = enabled == mask;
    int menu = seabed ? OceanMenu : NaturalMenu + section;
    float x = left(), w = width() - 92;
    box(x, top, w, 29, 7, expanded ? active : hot == menu ? raised : base, 1, true);
    text(expanded ? L"\u2212" : L"+", x, top, 28, 29, 17, mint, 600, true);
    text(tr(titleText), x + 28, top, w - 83, 29, 14, expanded ? gold : white, 600);
    text(to_wstring(popcount(enabled)) + L" / " + to_wstring(popcount(mask)), x + w - 54, top, 51, 29, 12,
         enabled ? mint : muted, 600, true);
    hit(x, top, w, 29, menu);
    button(seabed ? OceanAll : NaturalGroup + section, x + w + 6, top, 86, 29,
           tr(full ? L"Hide group" : L"Show group"), full, 13, 600, {}, true);
    top += 32;
}

void overlayControls() {
    const auto& layer = gfx.layers;
    const float half = width() * .5f - 3;
    auto row = [&](int first, const Str& title, bool on, int second = None, Str other = {},
                   bool enabled = false) {
        float y = top;
        nameOption(first, title, on, 0, second == None ? width() : half);
        if (second != None) {
            top = y;
            nameOption(second, other, enabled, half + 6, half);
        }
        top = y + 32;
    };
    text(tr(L"Map overlays"), left(), top, width() - 186, 29, 13, gold, 600);
    Str step = tr(L"Line interval") + L"  ";
    if (!layer.spacing)
        step += tr(L"Auto") + L" \u00b7 ";
    step += to_wstring(gfx.overlayPitch()) + L" m   \u203a";
    button(OverlaySpacing, left() + width() - 182, top, 182, 28, step, false, 12, 600,
           tr(L"Cycle line spacing in metres. Auto follows zoom."), true);
    top += 33;
    row(RiverVisibility, tr(globeKeys() ? L"River lines  /  R" : L"River lines"), gfx.showDrainage,
        VegetationSwitch, tr(L"Vegetation tint"), layer.vegetation);
    if (gfx.hasFloe)
        row(SeaIceSwitch, tr(L"Sea ice cover"), gfx.showSeaIce, SnowSwitch, tr(L"Land snow cover"), layer.snow);
    if (!directory.margins.empty())
        row(PlateSwitch, tr(L"Plate boundaries"), platesOn, platesOn ? PlateText : None, tr(L"Plate names"),
            plateText);
    row(ContourSwitch, tr(L"Land contours"), layer.contours, DepthSwitch, tr(L"Depth contours"),
        layer.isobaths);
    row(HighlightSwitch, tr(L"Highlight inferred extents"), layer.highlight);
    if (!directory.roadParts.empty()) {
        row(RoadSwitch, tr(state.material == State::Roads ? L"Roads on other maps" : L"Ancient roads"),
            roadDisplay);
        if (showRoads()) {
            row(UndatedSwitch, tr(L"Via Appia · undated stretches"), roadReference);
            if (!directory.network.empty()) {
                row(SingleDate, tr(L"One date limit"), singleDateRoads);
                row(ReferenceGrid, tr(L"Undated network"), networkReference);
                row(SpeculativeGrid, tr(L"Hypothetical alignments"), networkHypotheses);
                para(tr(L"Reference lines do not establish travel in the selected year."), muted, 13);
            } else
                para(tr(L"Regional road network unavailable."), muted, 13);
        }
    }
    if (directory.voyage >= 0) {
        row(SeaTravelSwitch, tr(L"Sea voyages"), seaTravel);
        if (seaTravel)
            para(tr(L"50–60 CE · reported places and an illustrative sailing course."), muted, 13);
    }
    if (!transportSaved)
        para(tr(L"Overlay settings could not be saved. They apply to this session."), gold, 13);
    if (!directory.settlements.empty()) {
        row(SettlementSwitch, tr(L"Settlements"), settlementDisplay);
        if (settlementDisplay) {
            if (!directory.blocks.empty())
                row(SettlementPlanSwitch, tr(L"Excavated block plans"), settlementPlans);
            if (settlementPlans && !directory.blocks.empty())
                para(tr(L"Pompeii · 79 CE before burial. Zoom in to see the documented blocks."), mint, 13);
            for (int k : {0, 2})
                row(SettlementFilter + k, tr(Gazetteer::settlementKind(k)), settlementMask & (1u << k),
                    SettlementFilter + k + 1, tr(Gazetteer::settlementKind(k + 1)), settlementMask & (2u << k));
            para(tr(L"Select a site for its phases. Sites without a verified name use symbols only."), muted,
                 13);
        }
        if (!siteSettingSaved)
            para(tr(L"Overlay settings could not be saved. They apply to this session."), gold, 13);
    }
    top += 6;
    if (!overlaySettingSaved)
        para(tr(L"Overlay settings could not be saved. They apply to this session."), gold, 13);
    if (gfx.hasFloe && !iceSettingSaved)
        para(tr(L"Sea ice setting could not be saved. It applies to this session."), gold, 13);
    if (state.material == 4)
        para(tr(L"The Contours map uses its own land interval. Depth contours use the overlay interval."), gold,
             13);
    if (gfx.hasFloe)
        para(tr(L"Vegetation tint, land snow and sea ice apply to Natural only. Ice shelves and perennial ice "
                L"remain visible."),
             muted, 13);
    else
        para(tr(L"Vegetation tint applies to Natural only."), muted, 13);
    if (layer.highlight)
        para(tr(L"Emphasis shows mapped estimates. Their edges remain uncertain."), muted, 13);
}

void labelControls() {
    bool allNatural = (labels.empty() || nameBits == 1023) && (!directory.marineCount || oceanBits == allOcean);
    bool allLabels = allNatural && (!platesOn || plateText) && evidenceNames &&
                     (directory.ports.empty() || portNames) && (!totals[12] || waterworkNames);
    bool noNatural = !nameBits && !oceanBits;
    float w = width() * .5f;
    button(NamesAll, left(), top, w - 3, 29, tr(L"Show all labels"), allLabels, 13, 600, {}, true);
    button(NamesNone, left() + w + 3, top, w - 3, 29, tr(L"Hide all labels"),
           noNatural && !showingPlateText() && !portNames && !evidenceNames && !waterworkNames, 13, 600, {},
           true);
    top += 32;
    if (labels.empty() && !directory.marineCount)
        para(tr(L"No local name index installed."), gold);
    else {
        text(tr(L"Natural names"), left(), top, width() - 174, 28, 14, gold, 600);
        button(NaturalAll, left() + width() - 170, top, 82, 28, tr(L"Select all"), allNatural, 13, 600, {},
               true);
        button(NaturalNone, left() + width() - 82, top, 82, 28, tr(L"Clear all"), noNatural, 13, 600, {}, true);
        top += 30;
        static constexpr const wchar_t* sections[] = {L"Landforms", L"Rivers and lakes", L"Seas and coasts",
                                                      L"Seafloor relief"};
        naturalDetailHeight = 0;
        for (int i = 0; i < 4; ++i) {
            if (i == 3 ? !directory.marineCount : labels.empty())
                continue;
            naturalHeading(i, sections[i]);
            if (naturalSection != i)
                continue;
            float start = top;
            if (i == 3)
                oceanControls();
            else
                for (int k = 0; k < 10; ++k)
                    if (naturalMasks[i] & (1u << k))
                        nameOption(GroupName + k, Gazetteer::kind(k), (nameBits & (1u << k)) != 0, 16);
            naturalDetailHeight = top - start;
        }
    }

    // Keep the overlay switches above the fold at minimum height with
    // the accordion closed, regardless of the selected language.
    if (!directory.ports.empty() || totals[12]) {
        text(tr(L"Human place names"), left(), top, width(), 23, 13, gold, 600);
        top += 23;
        const bool pair = !directory.ports.empty() && totals[12];
        float span = pair ? width() * .5f - 3 : width();
        if (!directory.ports.empty())
            nameOption(HarbourNames, tr(L"Ancient ports") + L"  \u00b7  " + to_wstring(directory.ports.size()),
                       portNames, 0, span);
        if (pair)
            top -= 34;
        if (totals[12])
            nameOption(WaterworkNames, tr(L"Waterworks"), waterworkNames, pair ? span + 6 : 0, span);
    }
    text(tr(L"Research annotations"), left(), top, w - 3, 29, 13, gold, 600);
    nameOption(StudyNames, tr(L"Evidence site names"), evidenceNames, w + 3, w - 3);
    overlayControls();
    if (portNames && !directory.ports.empty())
        para(tr(L"Gold shows a model basin. Squares mark structures, dots mark sites and rings indicate an "
                L"approximate area. Only records in the date window appear."),
             muted, 13);
    para(tr(L"Conventional names for orientation. They do not establish ancient usage or the presence of water "
            L"in a selected year."),
         muted, 13);
    para(tr(globeKeys() ? L"Press L to toggle your selection. Zoom closer to reveal smaller features."
                        : L"Zoom closer to reveal smaller features."),
         muted, 13);
    if (!labels.empty())
        para(L"Natural Earth  /  1:10M", muted, 12);
}
#include "feature_labels.h"
