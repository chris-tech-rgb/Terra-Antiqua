// Included in UI. Tabs and the scope action remain visible while scrolling.
static constexpr int LabelTab = 174, OverlayTab = 175, OverlayMaster = 176, PhysicalToggle = 177,
                     HumanToggle = 178, AllSiteTypes = 179;
bool overlaysTab = false, groupSettingSaved = true;
float tabScroll[2]{};
void readGroupChoices(const fs::path& file) {
    // Legacy sessions had no persisted group switches. Retain the established
    // display defaults and leave the separate site, transport and ice files alone.
    visibility = {};
    gfx.showDrainage = plateText = true;
    platesOn = portNames = waterworkNames = false;
    if (file.empty())
        return;
    ifstream input(file);
    string tag, extra;
    unsigned current, previous;
    bool river, plates, names, ports, works;
    if ((input >> tag >> current >> previous >> river >> plates >> names >> ports >> works) && tag == "v1" &&
        current <= BothGroups && previous > 0 && previous <= BothGroups && !(input >> extra)) {
        visibility = {current, previous};
        gfx.showDrainage = river;
        platesOn = plates;
        plateText = names;
        portNames = ports;
        waterworkNames = works;
    }
}
void saveGroupChoices() {
    ostringstream data;
    data << "v1 " << visibility.shown << ' ' << visibility.previous << ' ' << gfx.showDrainage << ' '
         << platesOn << ' ' << plateText << ' ' << portNames << ' ' << waterworkNames;
    groupSettingSaved = saveDisplaySetting(groupPreference, data.str());
}
void revealGroup(unsigned bit) {
    visibility.shown |= bit;
    saveGroupChoices();
}
bool anyHumanChoice() const {
    return portNames || waterworkNames || settlementDisplay || roadDisplay || seaTravel;
}
bool anyPhysicalChoice() const {
    auto& l = gfx.layers;
    return gfx.showDrainage || (gfx.hasFloe && gfx.showSeaIce) || l.snow || l.vegetation || l.contours ||
           l.isobaths || l.highlight || platesOn;
}
void groupChanged() {
    hot = 0;
    hint.clear();
    if (!humanVisible()) {
        locatedSite = -1;
        shownSites.clear();
        visiblePorts.clear();
        portMarks.clear();
        if (state.material != State::Roads)
            networkPicks.clear();
    }
    // Do not let the next click hit a row that collapsed before repaint.
    buttons.clear();
    scroll = 0;
    saveGroupChoices();
}
bool scopeAction(int id) {
    if (id == LabelTab || id == OverlayTab) {
        tabScroll[overlaysTab] = scroll;
        overlaysTab = id == OverlayTab;
        scroll = tabScroll[overlaysTab];
        hot = 0;
        hint.clear();
        buttons.clear();
        return true;
    }
    if (id == OverlayMaster)
        visibility.toggleAll();
    else if (id == HumanToggle) {
        if (humanVisible() && !anyHumanChoice()) {
            portNames = !directory.ports.empty();
            waterworkNames = totals[12] > 0;
            roadDisplay = !directory.roadParts.empty() || !directory.network.empty();
            seaTravel = directory.voyage >= 0;
            settlementDisplay = !directory.settlements.empty();
            if (!settlementMask)
                settlementMask = 15;
            transportSaved = saveTransport();
            siteSettingSaved = saveSettlements();
        } else
            visibility.toggle(HumanGroup);
    } else if (id == PhysicalToggle) {
        if (physicalVisible() && !anyPhysicalChoice()) {
            gfx.showDrainage = gfx.layers.snow = gfx.layers.vegetation = true;
            gfx.showSeaIce = gfx.hasFloe;
            overlaySettingSaved = saveOverlays();
            iceSettingSaved = saveSeaIce();
        } else
            visibility.toggle(PhysicalGroup);
    } else if (id == AllSiteTypes) {
        settlementDisplay = true;
        settlementMask = 15;
        siteSettingSaved = saveSettlements();
        revealGroup(HumanGroup);
        hint.clear();
        return true;
    } else
        return false;
    groupChanged();
    return true;
}
void scopeBar() {
    float x = left(), w = width(), half = (w - 6) * .5f;
    box(x, top, w, 35, 9, 0x0a1722, 1, true);
    for (int k = 0; k < 2; k++) {
        bool current = overlaysTab == bool(k);
        const float start = x + 3 + k * half;
        int id = k ? OverlayTab : LabelTab;
        if (current || hot == id)
            box(start, top + 3, half, 29, 7, current ? 0x284356 : raised);
        text(tr(k ? L"Map overlays" : L"Labels"), start, top + 3, half, 29, 14, current ? gold : muted, 600,
             true);
        hit(start, top + 2, half, 31, id);
    }
    top += 42;
    if (!overlaysTab) {
        bool all = (labels.empty() || nameBits == 1023) && (!directory.marineCount || oceanBits == allOcean) &&
                   evidenceNames;
        button(NamesAll, x, top, half, 30, tr(L"Show all labels"), all, 13, 600, {}, true);
        button(NamesNone, x + half + 6, top, half, 30, tr(L"Hide all labels"),
               !nameBits && !oceanBits && !evidenceNames, 13, 600, {}, true);
    } else {
        const bool hiddenGroups = !visibility.shown;
        Str title = tr(hiddenGroups ? L"Restore previous selection" : L"Hide all overlays");
        box(x, top, w, 31, 7, hiddenGroups ? 0x25453f : hot == OverlayMaster ? raised : 0x1d3241, 1, true);
        text(title, x + 11, top, w - 48, 31, 14, hiddenGroups ? mint : white, 600);
        text(hiddenGroups ? L"\uE72C" : L"\uED1A", x + w - 36, top, 31, 31, 15, hiddenGroups ? mint : muted, 1,
             true);
        hit(x, top, w, 31, OverlayMaster, tr(L"Keep individual choices. The active map stays visible."));
    }
    top += 37;
    line(x, top, x + w, top, stroke);
    top += 4;
}
void groupHeading(bool physical) {
    bool on = physical ? physicalVisible() : humanVisible();
    bool empty = physical ? !anyPhysicalChoice() : !anyHumanChoice();
    auto label = tr(!on        ? L"Restore group"
                    : !empty   ? L"Pause group"
                    : physical ? L"Default layers"
                               : L"Enable group");
    auto title = tr(physical ? L"Physical geography" : L"Human geography");
    float right = left() + width();
    float w = max(110.f, ceilf(cueWidth(label, 13)) + 25.f);
    text(title, left(), top, width() - w - 5, 30, 14, on ? gold : muted, 600);
    Str tip = tr(
        !on        ? L"Show the previous choices in this group."
        : !empty   ? L"Hide this group without clearing its settings."
        : physical ? L"Enable river lines, snow, sea ice and vegetation."
                   : L"Enable ports, waterworks, settlements, roads and sea voyages. Keep reference filters.");
    button(physical ? PhysicalToggle : HumanToggle, right - w, top, w, 28, label, !on, 13, 600, tip, true);
    top += 34;
}
