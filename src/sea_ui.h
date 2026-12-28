// The selected episode is session-local. A fresh launch always starts with
// the original Miletus example, respecting the saved layer visibility.
int selectedSea = -1;
vector<vector<SeaPoint>> seaPaths;
int seaRow() const {
    return selectedSea < 0 ? directory.voyage : selectedSea;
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
    if (articleTop + 34 > clipTop && articleTop < clipBottom)
        button(BookTravel, bookX() + 20, articleTop, panelW - 40, 33,
               tr(L"View voyage") + L" · " + labelYear(s.year), true, 13, 600);
    articleTop += 43;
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
    const auto& s = directory.seaRecords.at(row);
    selectedSea = row;
    seaPaths.clear();
    for (auto& leg : s.legs)
        seaPaths.push_back(courseSamples(leg, 175.));
    state.changeYear(s.year);
    Box extent{180, 90, -180, -90};
    auto includePoint = [&](double x, double y) {
        extent.w = min(extent.w, x);
        extent.e = max(extent.e, x);
        extent.s = min(extent.s, y);
        extent.n = max(extent.n, y);
    };
    for (const auto& call : s.calls)
        includePoint(call.x, call.y);
    for (const auto& leg : s.legs)
        for (auto [x, y] : leg)
            includePoint(x, y);
    state.camera = fitJourney(extent, 16000.);
    state.camera.bound();
    state.playing = false;
    revealGroup(HumanGroup);
    seaTravel = true;
    transportSaved = saveTransport();
}
