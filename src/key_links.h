// The cue and its hit area use the same semantic key. The map palette,
// translation, filter state and button position are never used as identifiers.
using ConceptId = const wchar_t*;
static ConceptId mapConcept(int mode) {
    static constexpr ConceptId ids[] = {L"surface",      L"relief",          L"relative-sea", L"evidence",
                                        L"contours",     L"hillshade",       L"slope",        L"aspect",
                                        L"marine-depth", L"surface-classes", L"relative-sea", L"mean-temp",
                                        L"warm-quarter", L"precipitation",   L"biome",        L"forest-cover",
                                        L"contrast",     L"local-relief",    L"roads"};
    return mode >= 0 && mode < int(std::size(ids)) ? ids[mode] : nullptr;
}
static ConceptId scaleConcept(int mode) {
    return mode == 4 ? L"elevation" : mapConcept(mode);
}
static ConceptId classConcept(int mode, int i) {
    static constexpr ConceptId cover[] = {L"tropical-forest", L"temperate-forest", L"boreal-forest",
                                          L"open-woodland",   L"dry-scrub",        L"grassland",
                                          L"desert-bare",     L"tundra",           L"ice-class"};
    static constexpr ConceptId water[] = {L"land", L"marine-water", L"inland-water"};
    if (mode == 14)
        return cover[i];
    if (mode == 9)
        return water[i];
    return scaleConcept(mode);
}
int keyTarget(ConceptId id) const {
    if (!id || printing)
        return -1;
    int n = *id == L'@' ? directory.find(id + 1) : directory.find(Str(L"legend-") + id);
    return n < 0 ? -1 : BookEntry + n;
}
void keyZone(ConceptId id, float x, float y, float w, float h) {
    int target = keyTarget(id);
    if (target >= 0)
        hit(x, y, w, h, target, entryTitle(target - BookEntry));
}
// A zero fixed height selects wrapping. In print use the original measure,
// colours and spacing and do not register any interactive targets.
float keyText(ConceptId id, const Str& label, float x, float y, float w, float fixed, int size, unsigned colour,
              int weight = 400, bool centered = false, float extraLeft = 0, float minHeight = 0) {
    int target = keyTarget(id);
    if (target < 0) {
        if (!fixed)
            return paragraph(label, x, y, w, size, colour, weight);
        text(label, x, y, w, fixed, size, colour, weight, centered);
        return fixed;
    }
    while (fixed && size > 11 && cueWidth(label, size) > w - 2)
        --size;
    auto format = font(size, weight);
    ComPtr<IDWriteTextLayout> layout;
    check(gfx.write->CreateTextLayout(label.c_str(), (UINT)label.size(), format, w, fixed ? fixed : 10000,
                                      &layout));
    layout->SetWordWrapping(fixed ? DWRITE_WORD_WRAPPING_NO_WRAP : DWRITE_WORD_WRAPPING_WRAP);
    layout->SetParagraphAlignment(fixed ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    layout->SetTextAlignment(centered ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
    layout->SetUnderline(TRUE, {0, UINT(label.size())});
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);
    float height = fixed ? fixed : ceilf(metrics.height);
    unsigned tint = hot == target ? white : colour == gold ? gold : mint;
    gfx.canvas->DrawTextLayout(Point2F(x, y), layout.Get(), ink(tint),
                               fixed ? D2D1_DRAW_TEXT_OPTIONS_CLIP : D2D1_DRAW_TEXT_OPTIONS_NONE);
    hit(x - extraLeft, y, w + extraLeft, max(height, minHeight), target, entryTitle(target - BookEntry));
    return height;
}
void keyNote(ConceptId id, const Str& label, unsigned colour = muted, int size = 13, int weight = 400) {
    top += keyText(id, label, left(), top, width(), 0, size, colour, weight) + 11;
}
