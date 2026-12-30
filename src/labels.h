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
#include "footprints.h"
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
static constexpr int NaturalMenu = 142, NaturalGroup = 145,
                     WaterworkNames = 148, PlateText = 149;
static constexpr unsigned naturalMasks[] = {0x3c0u, 0x00cu, 0x033u};
bool waterworkNames = false;
int naturalSection = -1;
bool iceSettingSaved = true;
bool overlaySettingSaved = true;
float naturalDetailHeight = 0;

bool naturalAction(int id) {
    if (id == WaterworkNames) {
        if (totals[12])
            waterworkNames = !waterworkNames;
        saveGroupChoices();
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
    if (id >= NaturalGroup && id < NaturalGroup + 3) {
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

#include "overlay_groups.h"
void overlayControls() {
    const auto& layer = gfx.layers;
    float half = (width() - 6) * .5f;
    auto row = [&](int a, Str title, bool on, int b = None, Str other = {}, bool activeB = false,
                   float inset = 0) {
        const float y = top;
        auto cell = [&](int id, float x, float w, Str s, bool enabled) {
            int size = 13;
            while (size > 11 && cueWidth(s, size) > w - 35)
                --size;
            if (cueWidth(s, size) > w - 31)
                cueOverflow = true;
            box(x, y, w, 29, 7, hot == id ? raised : enabled ? active : base, 1, true);
            text(enabled ? L"\u2713" : L"\u2013", x + 1, y, 24, 29, 14, enabled ? mint : muted, 600, true);
            text(s, x + 26, y, w - 30, 29, size, enabled ? white : 0xc9d6df, enabled ? 600 : 400);
            hit(x, y, w, 29, id);
        };
        const float x = left() + inset, w = width() - inset, column = (w - 6) * .5f;
        cell(a, x, b == None ? w : column, title, on);
        if (b != None && b != OverlaySpacing)
            cell(b, x + column + 6, column, other, activeB);
        top += 33;
    };
    groupHeading(true);
    if (physicalVisible()) {
        row(RiverVisibility, tr(globeKeys() ? L"River lines  /  R" : L"River lines"), gfx.showDrainage,
            VegetationSwitch, tr(L"Vegetation tint"), layer.vegetation);
        row(SnowSwitch, tr(L"Land snow cover"), layer.snow, gfx.hasFloe ? SeaIceSwitch : None,
            tr(L"Sea ice cover"), gfx.showSeaIce);
        if (!directory.margins.empty())
            row(PlateSwitch, tr(L"Plate boundaries"), platesOn, platesOn ? PlateText : None, tr(L"Plate names"),
                plateText);
        row(ContourSwitch, tr(L"Land contours"), layer.contours, DepthSwitch, tr(L"Depth contours"),
            layer.isobaths);
        float rowY = top;
        row(HighlightSwitch, tr(L"Inferred extents"), layer.highlight, OverlaySpacing, L"", false);

        Str step = layer.spacing ? tr(L"Line interval") : tr(L"Auto interval");
        step += L" · " + to_wstring(gfx.overlayPitch()) + L" m  ›";
        button(OverlaySpacing, left() + half + 6, rowY, half, 29, step, false, 12, 600,
               tr(L"Cycle line spacing in metres. Auto follows zoom."), true);
    } else {
        para(tr(L"Physical layers hidden. Your choices are saved."), muted, 13);
    }
    top += 5;
    line(left(), top, left() + width(), top, stroke);
    top += 8;
    groupHeading(false);
    if (humanVisible()) {
        bool ports = !directory.ports.empty(), works = totals[12] > 0;
        if (ports)
            row(HarbourNames, tr(L"Ancient ports"), portNames, works ? WaterworkNames : None, tr(L"Waterworks"),
                waterworkNames);
        else if (works)
            row(WaterworkNames, tr(L"Waterworks"), waterworkNames);
        if (works && waterworkNames) {
            int inPeriod = 0, later = 0;
            for (const auto& [i, span] : directory.waterworkSites) {
                if (!span.visible(state.year)) continue;
                if (span.covers(state.year)) ++inPeriod;
                else ++later;
            }
            button(BookWorkList, left()+14, top, width()-14, 29,
                   tr(L"Global list") + L"  ·  " + tr(L"In period") + L" " +
                   to_wstring(inPeriod) + L"  ·  " + tr(L"Site only") + L" " + to_wstring(later),
                   false, 12, 600, {}, true);
            top += 33;
        }
        bool roads = !directory.roadParts.empty() || !directory.network.empty();
        if (roads)
            row(RoadSwitch, tr(state.material == State::Roads ? L"Roads on other maps" : L"Ancient roads"),
                roadDisplay, directory.voyage >= 0 ? SeaTravelSwitch : None, tr(L"Sea voyages"), seaTravel);
        else if (directory.voyage >= 0)
            row(SeaTravelSwitch, tr(L"Sea voyages"), seaTravel);
        if (directory.voyage >= 0 && (seaTravel || !voyages.empty())) {
            const float clear = voyages.empty() ? 0.f : 92.f;
            button(VoyagePicker, left() + 14, top, width() - 14 - clear, 29,
                   tr(L"Choose voyage") + L"  ·  " + to_wstring(voyages.size()), false, 13, 600, {}, true);
            if (clear)
                button(VoyageClear, left() + width() - clear + 5, top, clear - 5, 29, tr(L"Clear list"),
                       false, 12, 600, tr(L"Remove all voyages"), true);
            top += 33;
        }
        if (!directory.people.empty()) {
            const float tail = footprints.empty() ? 0.f : 105.f;
            button(PeoplePicker, left(), top, width() - tail, 29, tr(L"Choose a person") + L"  ›",
                   false, 13, 600, {}, true);
            if (tail)
                button(PeopleLayer, left() + width() - tail + 5, top, tail - 5, 29, tr(L"Footprints"),
                       showPeople, 12, 600, tr(showPeople ? L"Hide footprints" : L"Show footprints"), true);
            top += 33;
        }
        if (!directory.settlements.empty()) {
            const bool hasPlans = !directory.blocks.empty();
            row(SettlementSwitch, tr(L"Settlements"), settlementDisplay);
            const float inset = 26, branch = left() + 13, first = top;
            if (settlementDisplay) {
                const int checked = popcount(settlementMask) + (hasPlans && settlementPlans);
                text(to_wstring(checked) + (hasPlans ? L" / 5" : L" / 4"), left() + width() - 60, top - 33,
                     54, 29, 13, mint, 600, true);
                for (int k : {0, 2})
                    row(SettlementFilter + k, tr(Gazetteer::settlementKind(k)), settlementMask & (1u << k),
                        SettlementFilter + k + 1, tr(Gazetteer::settlementKind(k + 1)),
                        settlementMask & (2u << k), inset);
                if (hasPlans)
                    row(SettlementPlanSwitch, tr(L"Block plans"), settlementPlans, None, {}, false, inset);
                line(branch, first - 4, branch, top - 18.5f, pale, 1, .65f);
                for (float y = first + 14.5f; y < top; y += 33)
                    line(branch, y, left() + inset - 3, y, pale, 1, .65f);
            }
            if (settlementMask != 15) {
                button(AllSiteTypes, left() + inset, top, width() - inset, 29, tr(L"Show all settlement types"),
                       false, 13, 600, {}, true);
                top += 33;
            }
        }
    } else
        para(tr(L"Human layers hidden. Your choices are saved."), muted, 13);
    if (showRoads() && (!directory.network.empty() || !directory.roadParts.empty())) {
        top += 3;
        text(tr(L"Road comparisons"), left(), top, width(), 25, 13, gold, 600);
        top += 27;
        if (!directory.hellenicNetwork.empty())
            row(ItinerLayer, L"Itiner-e", showItiner, HellenicLayer, tr(L"Hellenistic routes"), showHellenistic);
        if (directory.easternIndex >= 0) {
            const float rowY = top;
            row(EasternLayer, tr(L"Eastern roads"), showEastern, OverlaySpacing);
            button(BookEntry + directory.easternIndex, left() + half + 6, rowY, half, 29,
                   tr(L"Browse by region") + L"  ›", false, 12, 600, tr(L"Eastern roads"), true);
        }
        if (showItiner)
            row(SingleDate, tr(L"Single-limit emphasis"), singleDateRoads, ReferenceGrid, tr(L"Cross-period roads"),
                networkReference);
        else if (showHellenistic || showEastern)
            row(ReferenceGrid, tr(L"Cross-period roads"), networkReference);
        if (directory.modelIndex >= 0) {
            const float modelY = top;
            row(ModelLayer, tr(L"Modelled roads"), modelledRoads, OverlaySpacing);
            button(BookEntry + directory.modelIndex, left() + half + 6, modelY, half, 29,
                   tr(L"Browse models") + L"  ›", false, 12, 600, tr(L"Modelled roads"), true);
            if (modelledRoads && state.material == State::Roads && state.documentedRoadsOnly())
                para(tr(L"Choose All evidence to see modelled roads."), gold, 13);
        }
        if (showItiner && !directory.network.empty())
            row(SpeculativeGrid, tr(L"Hypothetical alignments"), networkHypotheses);
        para(tr(L"Reference lines do not establish travel in the selected year."), muted, 13);
    }
    top += 6;
    if (!overlaySettingSaved || !groupSettingSaved || !transportSaved || !siteSettingSaved || !iceSettingSaved)
        para(tr(L"Overlay settings could not be saved. They apply to this session."), gold, 13);
    if (state.material == 4)
        para(tr(L"The Contours map uses its own land interval. Depth contours use the overlay interval."), gold,
             13);
    if (state.material == State::Roads)
        para(tr(L"The Roads map keeps its own lines. The road switch applies to other maps."), gold, 13);
    if (physicalVisible()) {
        para(tr(gfx.hasFloe ? L"Vegetation tint, land snow and sea ice apply to Natural only. Ice shelves and "
                              L"perennial ice remain visible."
                            : L"Vegetation tint applies to Natural only."),
             muted, 13);
        if (layer.highlight)
            para(tr(L"Emphasis shows mapped estimates. Their edges remain uncertain."), muted, 13);
    }
    if (humanVisible()) {
        if (portNames && !directory.ports.empty())
            para(tr(L"Gold shows a model basin. Squares mark structures, dots mark sites and rings indicate an "
                    L"approximate area. Only records in the date window appear."),
                 muted, 13);
        if (settlementDisplay)
            para(tr(L"Select a site for its phases. Sites without a verified name use symbols only."), muted,
                 13);
    }
    if (!visibility.shown)
        para(tr(L"The selected map and reconstructed terrain remain visible."), mint, 13);
}

void labelControls() {
    if (overlaysTab) {
        overlayControls();
        return;
    }
    if (labels.empty() && !directory.marineCount)
        para(tr(L"No local name index installed."), gold);
    else {
        text(tr(L"Natural names"), left(), top, width(), 28, 14, gold, 600);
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

    top += 5;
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
