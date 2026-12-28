// Selection is session-only. Layer visibility survives a restart independently.
// An empty list has no implied voyage, including the original Miletus example.
struct Sailing {
    int row, colour;
    vector<vector<SeaPoint>> paths;
};
vector<Sailing> voyages;
bool voyageCrossTime = false, voyagesFolded = false;
int voyagePage = 0;
static constexpr int VoyageMember = 39000, VoyageClear = 39001, VoyageTime = 39002,
                     VoyageFold = 39003, VoyagePrev = 39004, VoyageNext = 39005, VoyagePicker = 39006,
                     VoyageRemove = 39010, VoyageFocus = 39510;
static constexpr unsigned voyageColours[] = {
    0x72e3d5, 0xffc375, 0xb5a1ff, 0xff90ac, 0x9cdc7d, 0x7ecaff,
    0xff9663, 0xf7df82, 0xe09dd6, 0xb7f4fc, 0xecd4ae, 0xd0ea67};
int voyageIndex(int row) const {
    for (int j = 0; j < int(voyages.size()); ++j)
        if (voyages[j].row == row)
            return j;
    return -1;
}
bool sailingPeriod(int row) const {
    if (row == directory.voyage && row >= 0)
        return state.year >= 50 && state.year <= 60;
    auto it = directory.seaRecords.find(row);
    return it != directory.seaRecords.end() && state.year >= it->second.first && state.year <= it->second.last;
}
bool showsVoyage(int row) const {
    return humanVisible() && seaTravel && (voyageCrossTime || sailingPeriod(row));
}
int voyagePageSize() const {
    return showPeople && !footprints.empty() && !peopleFolded
               ? (H < 745 ? 1 : H < 820 ? 2 : 3)
               : H >= 820 ? 4 : 3;
}
int voyageVisibleRows() const {
    return voyagesFolded ? 0 : min(voyagePageSize(), int(voyages.size()) - voyagePage * voyagePageSize());
}
int voyagePages() const {
    return max(1, (int(voyages.size()) + voyagePageSize() - 1) / voyagePageSize());
}
void selectVoyage(int row, bool compare) {
    int i = voyageIndex(row);
    if (i < 0) {
        if (row < 0 || (row != directory.voyage && !directory.seaRecords.contains(row)))
            return;
        int colour = 0;
        while (any_of(voyages.begin(), voyages.end(), [colour](auto& v) { return v.colour == colour; }))
            ++colour;
        Sailing v{row, colour, {}};
        const auto& legs = row == directory.voyage ? sailingLegs() : directory.seaRecords.at(row).legs;
        for (const auto& leg : legs)
            v.paths.push_back(courseSamples(leg, 175.));
        i = int(voyages.size());
        voyages.push_back(std::move(v));
        if (compare)
            voyageCrossTime = true;
    }
    voyagePage = i / voyagePageSize();
    voyagesFolded = false;
    revealGroup(HumanGroup);
    seaTravel = true;
    transportSaved = saveTransport();
}
void removeVoyage(int i) {
    if (i < 0 || i >= int(voyages.size()))
        return;
    voyages.erase(voyages.begin() + i);
    voyagePage = min(voyagePage, voyagePages() - 1);
    if (voyages.empty()) {
        voyageCrossTime = false;
        voyagesFolded = false;
    }
}
bool voyageAction(int id) {
    if (id == VoyagePicker) {
        open(Closed);
        PageState dest;
        dest.id = -2;
        dest.category = Gazetteer::Voyage;
        navigate(dest);
    } else if (id == VoyageMember) {
        const int i = voyageIndex(pageState.id);
        if (i >= 0)
            removeVoyage(i);
        else
            selectVoyage(pageState.id, true);
    } else if (id == VoyageClear) {
        voyages.clear();
        voyageCrossTime = voyagesFolded = false;
        voyagePage = 0;
    } else if (id == VoyageTime)
        voyageCrossTime = !voyageCrossTime;
    else if (id == VoyageFold)
        voyagesFolded = !voyagesFolded;
    else if (id == VoyageNext || id == VoyagePrev)
        voyagePage = (voyagePage + voyagePages() + (id == VoyageNext ? 1 : -1)) % voyagePages();
    else if (id >= VoyageFocus && id < TraceRow) {
        for (const auto& v : voyages) {
            if (v.colour != id - VoyageFocus)
                continue;
            bookArticle(v.row);
            frameVoyage(v.row);
            break;
        }
    } else if (id >= VoyageRemove && id < VoyageRemove + 500) {
        for (int i = 0; i < int(voyages.size()); ++i)
            if (voyages[i].colour == id - VoyageRemove) {
                removeVoyage(i);
                break;
            }
    } else
        return false;
    return true;
}
void voyageButtons(int row, const Str& label) {
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        float x = bookX() + 20, w = panelW - 40, tail = chinese ? 110.f : 125.f;
        bool on = voyageIndex(row) >= 0;
        int size = cueWidth(label, 13) < w - tail - 14 ? 13 : 12;
        button(BookTravel, x, articleTop, w - tail - 6, 33, label, true, size, 600);
        button(VoyageMember, x + w - tail, articleTop, tail, 33,
               tr(on ? L"Remove from map" : L"Add to comparison"), false, 12, 600,
               tr(on ? L"Remove this voyage only" : L"Keep the year and view. Compare across periods."), true);
    }
    articleTop += 43;
}
Str seaWindow(int row) const {
    const auto& s = directory.seaRecords.at(row);
    if (directory.all[row].key == L"voyage-apsarus")
        return tr(L"Display date · approximate") + L" · " + labelYear(s.first);
    return tr(L"Display window") + L" · " + labelYear(s.first) +
           (s.first == s.last ? Str() : L" – " + labelYear(s.last));
}
static constexpr auto seaCaution =
    L"Numbers follow the account. Dashes show one possible course offshore, with no precise landings implied.";
void seaArticle(int row) {
    const auto& s = directory.seaRecords.at(row);
    voyageButtons(row, tr(L"View voyage") + L" · " + labelYear(s.year));
    articleParagraph(seaWindow(row), muted, 13);
    articleParagraph(tr(L"A single voyage is shown within an approximate date window. The month controls the climate layer only."), muted, 13);
    int n = 0;
    for (auto& p : s.calls) {
        int dest = *p.ref ? directory.find(p.ref) : -1;
        Str name = tr(p.name);
        if (p.passed)
            name += L"  ·  " + tr(L"Passed offshore");
        articleProse(to_wstring(++n) + L"    " + (dest >= 0 ? internal(dest, name) : name),
                     dest >= 0 ? mint : white, 14);
    }
    articleParagraph(tr(seaCaution), muted, 13);
}
void viewSea(int row) {
    const auto* trip = row == directory.voyage ? nullptr : &directory.seaRecords.at(row);
    selectVoyage(row, false);
    state.changeYear(trip ? trip->year : 57);
    frameVoyage(row);
    state.playing = false;
}
void frameVoyage(int row) {
    const auto* trip = row == directory.voyage ? nullptr : &directory.seaRecords.at(row);
    Box extent{180, 90, -180, -90};
    auto includePoint = [&](double x, double y) {
        extent.w = min(extent.w, x);
        extent.e = max(extent.e, x);
        extent.s = min(extent.s, y);
        extent.n = max(extent.n, y);
    };
    if (trip) {
        for (const auto& call : trip->calls)
            includePoint(call.x, call.y);
    } else {
        for (const auto& call : Gazetteer::calls)
            includePoint(call.x, call.y);
    }
    for (const auto& leg : trip ? trip->legs : sailingLegs())
        for (auto [x, y] : leg)
            includePoint(x, y);
    state.camera = fitJourney(extent, 16000.);
    state.camera.bound();
}
