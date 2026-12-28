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
#include "desert_check.h"
// Only explicit actions change layer settings, camera or year.
void roadBrowseButton(int facet) {
    if (articleTop + 34 > clipTop && articleTop < clipBottom)
        button(BookCategory + facet, bookX() + 20, articleTop, panelW - 40, 32,
               facetName(facet) + L"    " + to_wstring(facetTotals[facet]) + L"   ›", false, 13, 600);
    articleTop += 38;
}
void roadArticle(int row) {
    const auto& study = directory.roadStudies.at(row);
    bool compare = study.earlier != 0;
    const bool desert = hasDesertComparison(row);
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        float w = panelW - 40;
        if (compare) {
            float half = (w - 6) * .5f;
            button(BookTravel, bookX() + 20, articleTop, half, 33, tr(L"View") + L" · " + labelYear(study.earlier),
                   !desert || (networkReference && state.year == study.earlier), 13, 600, {}, desert);
            button(BookTravelLater, bookX() + 26 + half, articleTop, half, 33,
                   tr(L"View") + L" · " + labelYear(study.later), desert && networkReference && state.year == study.later,
                   13, 600, {}, desert);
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
            return labelYear(year) + (desert ? L" · " : L"   ") + to_wstring(count);
        };
        articleParagraph(tr(L"Within both date limits") + L"   ·   " + dated(study.earlier) +
                             L"   /   " + dated(study.later), mint, 13);
        if (desert) {
            articleParagraph(tr(L"The two View buttons above include cross-period roads."), muted, 13);
            bookTag(tr(L"Compare dates · segment counts for this road"));
            articleParagraph(tr(L"These three buttons hide cross-period roads."), muted, 13);
            if (articleTop + 34 > clipTop && articleTop < clipBottom) {
                const float width = (panelW - 52) / 3;
                for (int i = 0; i < 3; ++i)
                    button(BookDesert99 + i, bookX() + 20 + i * (width + 6), articleTop, width, 33,
                           dated(99 + i), !networkReference && state.year == 99 + i, 12, 600, {}, true);
            }
            articleTop += 41;
            articleParagraph(labelYear(state.year) + L" · " +
                                 tr(desertCheck.paths[yearIndex(state.year)] == 4
                                        ? L"4 paths across the three road groups"
                                        : L"No complete path across the three groups"),
                             mint, 13, 600);
            articleParagraph(tr(L"In Itiner-e 2024, two key date ranges overlap only in 100 CE. Using the adjoining roads, "
                                L"four combinations of conjectured segments meet exactly at their endpoints. "
                                L"This cannot establish when caravans travelled."), muted, 13);
        }
    }
    if (!study.stationNotes.empty()) {
        bookTag(tr(L"Water stations and forts"));
        for (const auto& note : study.stationNotes)
            articleProse(tr(note));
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
    if (!desert)
        articleParagraph(tr(L"Viewing includes cross-period lines. Faint stretches do not establish use in that year."), muted, 13);
    if (!compare)
        articleProse(internal(directory.networkIndex, tr(L"Itiner-e road network")), mint, 14);
}
void viewRoadStudy(int n, int year, bool includeReferences) {
    const auto& study = directory.roadStudies.at(n);
    if (year)
        state.changeYear(year);
    if (state.material != State::Roads)
        roadDisplay = true;
    state.mapValues[State::Roads][0] = 0;
    if (study.open)
        singleDateRoads = true;
    if (study.showHypotheses())
        networkHypotheses = true;
    networkReference = includeReferences;
    auto bounds = study.bounds;
    if (hasDesertComparison(n)) {
        // The western approach belongs to the Myos Hormos group.
        int town = directory.find(L"settlement-coptos");
        if (town >= 0) {
            bounds.w = min(bounds.w, directory.all[town].x);
            bounds.n = max(bounds.n, directory.all[town].y);
        }
    }
    state.camera = fitJourney(bounds, 16000.);
}
