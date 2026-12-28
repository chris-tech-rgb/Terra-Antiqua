// The left legend, right reader and camera controls can hide both
// endpoints of a long east-west passage even at a valid zoom level.
Pose fitJourney(Box b, double minimumDistance) const {
    const double west = panel == Closed ? 367. : panelX + panelW + 18.;
    const double east = (bookOpen ? bookX() : W) - 133.;
    double lon = (b.w + b.e) * .5, lat = (b.n + b.s) * .5;
    double horizontal = max(100., east - west), vertical = max(120., H - 252.);
    double unit = Earth * Rad, zonal = unit * cos(lat * Rad);
    double metres = max((b.e - b.w) * zonal / horizontal, (b.n - b.s) * unit / vertical);
    double angle = 2 * tan(22 * Rad) / min<double>(W, H);
    double dist = max(minimumDistance, 1.10 * metres / angle + 3000.);
    lon += (W - west - east) * .5 * angle * dist / zonal;
    lat -= 14 * angle * dist / unit;
    return {lon, lat, dist, 0, 0};
}
// The reading panel reports the source, not the current frame. Only the
// explicit View actions change layer settings, camera or year.
void roadBrowseButton(int facet) {
    if (articleTop + 34 > clipTop && articleTop < clipBottom)
        button(BookCategory + facet, bookX() + 20, articleTop, panelW - 40, 32,
               facetName(facet) + L"    " + to_wstring(facetTotals[facet]) + L"   ›", false, 13, 600);
    articleTop += 38;
}
void roadArticle(int row) {
    const auto& study = directory.roadStudies.at(row);
    bool compare = study.earlier != 0;
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        float w = panelW - 40;
        if (compare) {
            float half = (w - 6) * .5f;
            button(BookTravel, bookX() + 20, articleTop, half, 33, tr(L"View") + L" · " + labelYear(study.earlier),
                   true, 13, 600);
            button(BookTravelLater, bookX() + 26 + half, articleTop, half, 33,
                   tr(L"View") + L" · " + labelYear(study.later), false, 13, 600);
        } else
            button(BookTravel, bookX() + 20, articleTop, w, 33,
                   tr(study.showHypotheses() ? L"View hypothetical lines" : study.byTitle ? L"View grouped road" : L"View reference lines"), true, 13, 600);
    }
    articleTop += 41;
    Str total = tr(L"Mapped segments") + L"   " + to_wstring(study.ids.size());
    if (study.hypothetical)
        total += L"   ·   " + tr(L"Hypothetical alignments") + L"   " + to_wstring(study.hypothetical);
    articleParagraph(total, gold, 13);
    if (compare) {
        auto dated = [&](int year) {
            int count = 0;
            for (int fid : study.ids) {
                const auto& r = directory.network.at(fid);
                if (r.first && r.last && r.overlaps(year))
                    ++count;
            }
            return labelYear(year) + L"   " + to_wstring(count);
        };
        articleParagraph(tr(L"Within both date limits") + L"   ·   " + dated(study.earlier) +
                             L"   /   " + dated(study.later), mint, 13);
    }
    if (study.byTitle && study.dated())
        articleParagraph(tr(L"Both date limits") + L"   " + to_wstring(study.dated()), mint, 13);
    if (study.open || study.undated)
        articleParagraph(tr(L"One date limit") + L"   " + to_wstring(study.open) +
                             L"   ·   " + tr(L"Undated alignment") + L"   " + to_wstring(study.undated), muted, 13);
    if (!compare && study.limits.size() && study.limits.size() <= 5) {
        Str limits;
        for (int y : study.limits)
            limits += (limits.empty() ? L"" : L"  /  ") + labelYear(y);
        articleParagraph(tr(L"Recorded limits") + L"   " + limits, mint, 13);
    }
    articleParagraph(tr(L"Combined line length") + L"   " + decimal(study.mappedKm, 1) + L" km" +
                         (study.components > 1 ? L"   ·   " + tr(L"Separate groups") + L"   " +
                                                        to_wstring(study.components) : L""),
                     muted, 13);
    if (study.ids.size() > 1)
        articleParagraph(tr(L"Length sums branches and alternatives. Only exact endpoint matches join groups."), muted, 13);
    if (!compare && !study.byTitle)
        articleParagraph(tr(L"These labels come from the source. They can include modern places or disconnected stretches."), muted, 13);
    if (study.hypothetical && !study.showHypotheses())
        articleParagraph(tr(L"Counts include hypotheses. The map only shows those lines when enabled."), muted, 13);
    articleParagraph(tr(L"Viewing includes cross-period lines. Faint stretches do not establish use in that year."), muted, 13);
    if (!compare)
        articleProse(internal(directory.networkIndex, tr(L"Itiner-e road network")), mint, 14);
}
void viewRoadStudy(int n, bool later) {
    const auto& study = directory.roadStudies.at(n);
    if (study.earlier)
        state.changeYear(later ? study.later : study.earlier);
    if (state.material != State::Roads)
        roadDisplay = true;
    state.mapValues[State::Roads][0] = 0;
    if (study.includesAppia)
        roadReference = true;
    if (study.open)
        singleDateRoads = true;
    if (study.showHypotheses())
        networkHypotheses = true;
    networkReference = true;
    state.camera = fitJourney(study.bounds, 16000.);
}
