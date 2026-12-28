// Both axes use the reported height at each borehole. Connecting the
// cores would imply a continuous surface across two different transects.
void sarnoArticle(const Gazetteer::Entry& e, int row) {
    auto notes = directory.sarnoNotes.find(row);
    if (notes == directory.sarnoNotes.end()) return;
    if (e.key == sarnoStudy) {
        const float x = bookX() + 20, width = panelW - 42;
        if (articleTop + 32 > clipTop && articleTop < clipBottom)
            button(BookSoilMap, x, articleTop, width, 32, tr(L"Show boreholes on Evidence map"), true, 13, 600);
        articleTop += 39;
        const bool height = pageState.soilHeight;
        const float half = (width - 6) * .5f;
        if (articleTop + 29 > clipTop && articleTop < clipBottom) {
            button(BookSoilDepth, x, articleTop, half, 29, tr(L"Burial depth"), !height, 13, 600);
            button(BookSoilHeight, x + half + 6, articleTop, half, 29, tr(L"Elevation today"), height, 13, 600);
        }
        articleTop += 35;
        float y = articleTop;
        if (y + 189 > clipTop && y < clipBottom) {
            box(x, y, width, 189, 9, 0x0b1b28, .99f, true);
            text(tr(L"Bar · soil layer"), x + 10, y + 2, 136, 22, 12, mint, 600);
            text(tr(L"Top of soil"), x + width - 107, y + 2, 97, 22, 12, white, 600, true);
            const float left = x + 72, right = x + width - 83;
            const int low = height ? -100 : 500, span = height ? 400 : 200;
            auto axis = [&](int cm) { return left + (right - left) * (cm - low) / span; };
            for (int k = 0; k <= 4; ++k) {
                int cm = low + k * span / 4;
                float u = axis(cm);
                bool zero = cm == 0;
                line(u, y + 28, u, y + 161, zero ? 0x7ea6b1 : 0x324b5d, zero ? 1.5f : 1.f);
                if (k % 2 == 0 || height)
                    text(to_wstring(cm / 100) + L" m", u - 12, y + 162, 42, 21, 11, muted);
            }
            int i = 0;
            for (const auto& s : sarnoSoils) {
                int target = directory.find(Str(L"site-") + s.id);
                int action = BookEntry + target;
                bool focus = hot == action || state.selected == byId.at(s.id);
                float cy = y + 41 + 26 * i++;
                if (focus) box(x + 4, cy - 12, width - 8, 24, 5, 0x264555, .86f);
                auto ink = focus ? gold : mint;
                text(tr(s.label), x + 10, cy - 11, 61, 22, 12, ink, 600);
                int topCm = height ? s.top() : s.depth;
                int baseCm = topCm + (height ? -s.thickness : s.thickness);
                float u = axis(topCm), v = axis(baseCm);
                line(left, cy, right, cy, 0x304655, 1);
                box(min(u, v), cy - 3.5f, abs(u - v), 7, 2, ink, .83f);
                line(u, cy - 6, u, cy + 6, white, 1.5f);
                text(soilMetres(topCm), right + 3, cy - 11, 70, 22, 12, white, 600, true);
                hit(x + 4, cy - 12, width - 8, 24, action, entryTitle(target));
            }
        }
        articleTop += 195;
        articleParagraph(tr(height ? L"Heights use the survey’s sea-level datum. Ground movement since burial may have changed them."
                                   : L"Depth down from the ground at each borehole includes later deposits as well as the eruption layer."), muted, 13);
        articleParagraph(tr(L"Each bar spans the soil layer. Select a row for the drilling record."), muted, 13);
        articleParagraph(tr(L"The five locations are approximate. The paper lists grid coordinates without naming the coordinate system."), muted, 13);
    }
    for (const auto& body : notes->second)
        articleProse(tr(body));
}
