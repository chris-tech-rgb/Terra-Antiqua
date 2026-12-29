// The same Detail intervals drive the chart, the evidence filter and
// the record drawer. Use yearIndex so that the axis has no year zero.
float deltaChartOffset = 0;
void deltaArticle(const Gazetteer::Entry& e, int row) {
    auto notes = directory.deltaNotes.find(row);
    if (notes == directory.deltaNotes.end()) return;
    if (e.key == deltaStudy || e.key == L"feature-tiber-mouth") {
        float x = bookX() + 20, width = panelW - 42;
        if (articleTop + 33 > clipTop && articleTop < clipBottom)
            button(BookDeltaMap, x, articleTop, width, 32, tr(L"Show cores on Evidence map"), true, 13, 600);
        articleTop += 39;
        deltaChartOffset = pageState.scroll + articleTop - clipTop;
        float y = articleTop, l = x + 98, r = x + width - 14;
        auto time = [&](int year) { return l + (r - l) * clamp(yearIndex(year), 0, 1499) / 1499.f; };
        if (y + 161 > clipTop && y < clipBottom) {
            box(x, y, width, 161, 9, 0x0b1b28, .99f, true);
            text(tr(L"Sample ages"), x + 10, y + 3, 101, 22, 12, white, 600);
            text(labelYear(state.year), x + width - 109, y + 3, 108, 22, 12, gold, 600, true);
            for (int k : {-1000, -500, 1, 500})
                line(time(k), y + 27, time(k), y + 135, 0x33495a, 1);
            int i = 0;
            for (auto& core : deltaCores) {
                int target = directory.find(Str(L"site-") + core.id);
                int action = BookEntry + target;
                auto& site = records[byId.at(core.id)];
                float cy = y + 41 + 27 * i;
                if (hot == action)
                    box(x + 4, cy - 12, width - 8, 24, 4, 0x264555, .85f);
                constexpr const wchar_t* labels[] = {L"North · W", L"North · E", L"Canal south", L"Old mouth"};
                text(tr(labels[i++]), x + 10, cy - 11, 85, 22, 12, mint, 600);
                line(l, cy, r, cy, 0x314856, 1);
                int j = 0;
                for (const auto& d : site.dates) {
                    bool current = state.year >= d.a && state.year <= d.b;
                    float t = cy + (j++ - (int(site.dates.size()) - 1) * .5f) * 3;
                    line(time(d.a), t, time(d.b), t, current ? gold : 0x70daca, site.dates.size() > 1 ? 2.f : 5.f);
                }
                hit(x + 4, cy - 12, width - 8, 24, action, entryTitle(target));
            }
            float cursor = time(state.year);
            line(cursor, y + 27, cursor, y + 135, gold, 1.2f);
            dot(cursor, y + 27, 2.7f, gold);
            text(labelYear(-1000), l - 12, y + 135, 85, 22, 11, muted);
            text(labelYear(500), r - 67, y + 135, 71, 22, 11, muted, 400, true);
        }
        articleTop += 169;
        articleParagraph(tr(L"Click a row for sample depths. Bands show the date ranges of samples. Gaps have no dates."), muted, 13);
    }
    for (const auto& body : notes->second)
        articleProse(tr(body));
}
