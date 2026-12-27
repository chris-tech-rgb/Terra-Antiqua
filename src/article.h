struct BookRun {
    unsigned start, length;
    int target;
};
float articleTop = 0;
Str internal(int id, const Str& label) const {
    return L"[[" + directory.all[id].key + L":" + label + L"]]";
}
void articleParagraph(const Str& raw, unsigned colour = 0xdce7eb, int size = 14, int weight = 400) {
    if (raw.empty())
        return;
    vector<BookRun> spans;
    Str plain;
    auto links = directory.links.find(pageState.id);
    for (size_t i = 0; i < raw.size();) {
        if (raw.compare(i, 2, L"[[") == 0) {
            size_t end = raw.find(L"]]", i + 2), sep = raw.find_first_of(L":|", i + 2);
            if (end != Str::npos && sep < end) {
                int id = directory.find(raw.substr(i + 2, sep - i - 2));
                auto label = raw.substr(sep + 1, end - sep - 1);
                if (id >= 0 && id != pageState.id)
                    spans.push_back({unsigned(plain.size()), unsigned(label.size()), id});
                plain += label;
                i = end + 2;
                continue;
            }
        }
        int ref = -1;
        size_t length = 0;
        if (links != directory.links.end()) {
            auto alpha = [](wchar_t c) { return c < 0x2fff && iswalnum(c); };
            for (auto& [word, id] : links->second) {
                if (word.size() <= length || raw.compare(i, word.size(), word) != 0)
                    continue;
                auto j = i + word.size();
                if ((i && alpha(word.front()) && alpha(raw[i - 1])) ||
                    (j < raw.size() && alpha(word.back()) && alpha(raw[j])))
                    continue;
                length = word.size();
                ref = id;
            }
        }
        if (ref >= 0) {
            spans.push_back({unsigned(plain.size()), unsigned(length), ref});
            plain.append(raw, i, length);
            i += length;
        } else
            plain += raw[i++];
    }
    ComPtr<IDWriteTextLayout> layout;
    check(gfx.write->CreateTextLayout(plain.c_str(), UINT(plain.size()), font(size, weight), panelW - 44,
                                      100000, &layout));
    layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    float x = bookX() + 21, y = articleTop;
    articleTop += ceilf(m.height) + 9;
    if (y > clipBottom || articleTop < clipTop)
        return;
    ComPtr<ID2D1SolidColorBrush> accent;
    if (!spans.empty())
        check(gfx.canvas->CreateSolidColorBrush(ColorF(mint), &accent));
    for (auto span : spans) {
        DWRITE_TEXT_RANGE range{span.start, span.length};
        layout->SetDrawingEffect(accent.Get(), range);
        layout->SetUnderline(TRUE, range);
        UINT32 count = 0;
        layout->HitTestTextRange(span.start, span.length, x, y, nullptr, 0, &count);
        if (!count)
            continue;
        vector<DWRITE_HIT_TEST_METRICS> rects(count);
        check(layout->HitTestTextRange(span.start, span.length, x, y, rects.data(), count, &count));
        for (auto& r : rects)
            hit(r.left, r.top, r.width, r.height, BookEntry + span.target, entryTitle(span.target));
    }
    gfx.canvas->DrawTextLayout(Point2F(x, y), layout.Get(), ink(colour));
}
void bookTag(const Str& s) {
    articleTop += 8;
    articleParagraph(s, gold, 13, 600);
}
void bookSource(const Str& label, const Str& url) {
    if (!url.starts_with(L"https://") && !url.starts_with(L"http://")) {
        articleParagraph(label, muted, 13);
        return;
    }
    auto y = articleTop;
    articleParagraph(L"\u2197  " + (label.empty() ? tr(L"Source") : label), 0xaac9f2, 13, 600);
    if (y < clipBottom && articleTop > clipTop) {
        hit(bookX() + 20, y, panelW - 40, articleTop - y - 6, BookExternal + int(bookActions.size()),
            tr(L"Open external source"));
        bookActions.push_back(url);
    }
}
Str bookDates(const Str& a, const Str& b) {
    if (a.empty() && b.empty())
        return tr(L"Undated");
    if (a.empty() || b.empty())
        return tr(L"Partial date") + L" " + labelYear(stoi(a.empty() ? b : a));
    int l = stoi(a), r = stoi(b);
    if (!l || !r)
        return tr(L"Undated");
    return l == r ? labelYear(l) : labelYear(l) + L" – " + labelYear(r);
}
Str languageName(const Str& text) {
    static const map<Str, Str> names = {
        {L"akk", L"Akkadian"},      {L"cana", L"Canaanite"},
        {L"cop", L"Coptic"},        {L"egy", L"Egyptian"},
        {L"grc", L"Ancient Greek"}, {L"hbo", L"Biblical Hebrew"},
        {L"la", L"Latin"},          {L"peo", L"Old Persian"},
        {L"sa", L"Sanskrit"},       {L"und", L"Language unspecified"},
        {L"xur", L"Urartian"},      {L"zh", L"Chinese"},
    };
    return tr(names.contains(text) ? names.at(text) : Gazetteer::bi(text));
}
void indexBlock(const Gazetteer::Entry& e) {
    bookTag(tr(L"Index names and aliases"));
    articleParagraph(directory.indexTitle(e), white, 15, 600);
    if (e.referenceName)
        articleParagraph(tr(L"Modern reference name only. The older waters are documented separately."), gold,
                         13);
    Str other;
    for (auto& term : directory.alternativesFor(e)) {
        if (chinese && term.find(L" · ") != Str::npos)
            articleParagraph(term, white, 14);
        else {
            if (!other.empty())
                other += L"    /    ";
            other += term;
        }
    }
    if (!other.empty())
        articleParagraph(tr(L"Other index forms") + L"    " + other, muted, 13);
    articleParagraph(tr(L"Index names identify the feature. They do not date the name."), muted, 13);
}
void renderArticle(int row) {
    auto& e = directory.all[row];
    articleParagraph(entryTitle(row), white, 22, 600);
    articleParagraph(Gazetteer::kind(e.category), mint, 13, 600);
    if (e.category == 30) {
        indexBlock(e);
        articleParagraph(
            tr(L"Continuous land stretches from the Atlantic to the Pacific. The Urals lie inland. This "
               L"mainland spans multiple tectonic plates and has no single plate outline."));
        bookSource(tr(L"Source"),
                   L"https://www.fj.gov.cn/zwgk/ztzl/sxzygwzxsgzx/flsxkmh/202408/t20240809_6499769.htm");
        return;
    }
    articleParagraph(coordinate(e.x, e.y) + L"   ·   " + e.key, muted, 12);
    if (!e.region.empty())
        articleParagraph(tr(Gazetteer::bi(e.region)), muted, 13);
    float x = bookX() + 20;
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        button(BookLocate, x, articleTop, 138, 32, tr(L"Locate"), true, 14, 600);
        button(BookProfile, x + 146, articleTop, panelW - 186, 32, tr(L"Map profile"), false, 13, 600, {},
               true);
    }
    articleTop += 43;
    if (traceable(row)) {
        if (articleTop + 32 > clipTop && articleTop < clipBottom)
            button(TraceRow, x, articleTop, panelW - 42, 32, tr(L"Water connections"), false, 13, 600, {},
                   true);
        articleTop += 41;
    }
    if (e.category >= 17 && e.category <= 29) {
        auto& obj = directory.offshore.at(e.sourceRow);
        bookTag(chinese ? tr(Gazetteer::oceanTerm(obj.type)) : obj.type);
        indexBlock(e);
        if (e.category < 28) {
            articleParagraph(tr(obj.paths.empty()
                                    ? L"Catalogue position only. No extent or deepest point is implied."
                                    : L"Source coordinates support selection. The name anchor does not "
                                      L"establish an exact depth or ancient limit."));
            articleParagraph(tr(L"Modern reference name. Ocean depth shows the reference bed. Draw a terrain "
                                L"section across the feature for elevations."));
            if (e.category == 17)
                articleParagraph(tr(L"A trench is a long, narrow depression. Compare its relief with the "
                                    L"independent plate model. Their paths need not coincide."));
        } else {
            articleParagraph(tr(
                e.category == 28
                    ? L"Approximate plate geometry. A plate may carry both ocean floor and continental crust."
                    : L"Deformation is distributed over a broad region. A single fault line cannot represent "
                      L"the zone."));
            articleParagraph(tr(L"The structural reference stays fixed throughout the timeline. It cannot date "
                                L"a rupture or give a local slip rate."));
        }
        bookSource(e.source, obj.url);
        if (chinese)
            for (int k : e.indexNames)
                bookSource(directory.indexNames[k][4], directory.indexNames[k][5]);
        return;
    }
    if (auto record = directory.polarNotes.find(e.key); record != directory.polarNotes.end()) {
        bookTag(tr(L"Ice record"));
        articleParagraph(chinese ? record->second.second : record->second.first);
        bookSource(tr(L"Source"), e.source);
    }
    if (e.category == 15) {
        auto& a = directory.ports[e.sourceRow];
        bookTag(Gazetteer::precision(e.source));
        articleParagraph(chinese ? a[11] : a[10], mint, 14, 600);
        if (articleTop + 36 > clipTop && articleTop < clipBottom)
            button(BookHarbour, x, articleTop, panelW - 42, 34,
                   tr(L"Show in period") + L"   ·   " + bookDates(a[3], a[4]), true, 13, 600);
        articleTop += 43;
        articleParagraph(
            tr(L"Display window only. It does not establish uninterrupted use or an opening date."), muted, 13);
        articleParagraph(chinese ? a[13] : a[12]);
        bookSource(a[15], a[16]);
        indexBlock(e);
        for (int n : e.testimony) {
            auto& form = directory.names[n];
            articleParagraph(bookDates(form[5], form[6]) + L"   ·   " + languageName(form[3]), mint, 13);
            articleParagraph(directory.paired(e, form[1]) + L"   " + directory.paired(e, form[2]), white, 15,
                             600);
            articleParagraph(Gazetteer::bi(form[4]) + L"   ·   " + Gazetteer::bi(form[10]), muted, 13);
            bookSource(form[8], form[9]);
        }
    } else if (e.category == 14) {
        auto& a = directory.changes[e.sourceRow];
        bookTag(chinese ? a[10] : a[9]);
        articleParagraph(chinese ? a[12] : a[11]);
        if (!a[5].empty()) {
            bookTag(tr(L"View on globe"));
            int x0 = 0;
            for (int j : {5, 6}) {
                if (a[j].empty())
                    continue;
                if (articleTop + 36 > clipTop && articleTop < clipBottom)
                    button(j == 5 ? BookEarlier : BookLater, x + x0, articleTop, 152, 34, labelYear(stoi(a[j])),
                           true, 13, 600);
                x0 += 160;
            }
            articleTop += 44;
            articleParagraph(tr(L"Choose a date to pause playback and compare the same view. Dates select "
                                L"scenarios, not event years."),
                             muted, 13);
        } else
            articleParagraph(tr(L"Evidence record only. No dated geometry is available."), muted, 13);
        if (a[15] == L"nile" || a[15] == L"canopic")
            articleParagraph(tr(L"Use the water or evidence map for the study zones."), mint, 13);
        bookSource(tr(a[13]), a[14]);
    } else if (e.category == 10) {
        const auto& r = records.at(byId.at(e.source));
        bookTag(r.period);
        articleParagraph(r.region + L"  ·  " + r.kind, muted, 13);
        articleParagraph(r.text);
        articleParagraph(r.location, muted);
        if (fieldNotes.contains(r.id))
            articleParagraph(fieldNotes[r.id]);
        bookSource(r.source, r.url);
        if (!r.dates.empty()) {
            bookTag(tr(L"Dated observations") + L"  ·  " + to_wstring(r.dates.size()));
            for (auto& d : r.dates)
                articleParagraph(d.text, white, 13);
        }
    } else if (e.category == 11) {
        const auto& r = readings.at(e.sourceRow);
        bookTag(bookDates(to_wstring(r.start), to_wstring(r.end)));
        articleParagraph(chinese ? r.local : r.note);
        bookSource(tr(L"Original study"), r.link);
    } else {
        indexBlock(e);
        bookTag(tr(L"Names in the sources"));
        if (e.testimony.empty())
            articleParagraph(tr(L"No dated name is linked to this feature."), muted);
        else {
            articleParagraph(tr(L"Dates refer to the source or its assigned period. They do not establish "
                                L"everyday speech, exclusive use or precise first and last use."),
                             muted, 13);
            for (int k : e.testimony) {
                auto& a = directory.names[k];
                articleParagraph(bookDates(a[5], a[6]) + L"  ·  " + tr(a[7]), gold, 13, 600);
                if (!a[1].empty())
                    articleParagraph(directory.paired(e, a[1]), white, 18, 600);
                if (a[2] != a[1])
                    articleParagraph(directory.paired(e, a[2]), white, 15, 600);
                articleParagraph(languageName(a[3]) + L"  ·  " + tr(Gazetteer::bi(a[4])), mint, 13);
                articleParagraph(tr(Gazetteer::bi(a[10])), muted, 13);
                bookSource(a[8], a[9]);
            }
        }
        for (int k : e.works) {
            auto& a = directory.works[k];
            bookTag(bookDates(a[1], a[2]));
            articleParagraph(chinese ? a[4] : a[3], white, 16, 600);
            articleParagraph(chinese ? a[6] : a[5]);
            bookSource(a[7], a[8]);
        }
    }
    if (chinese && !e.indexNames.empty()) {
        bookTag(tr(L"Chinese name references"));
        vector<Str> cited;
        for (int j : e.indexNames) {
            auto& a = directory.indexNames[j];
            if (find(cited.begin(), cited.end(), a[5]) != cited.end())
                continue;
            cited.push_back(a[5]);
            bookSource(a[4], a[5]);
        }
    }
    if (!e.related.empty()) {
        bookTag(tr(L"Related entries"));
        for (int n : e.related)
            articleParagraph(internal(n, entryTitle(n)) + L"  ·  " + Gazetteer::kind(directory.all[n].category),
                             muted, 13);
    }
    if (e.category < 10 && row >= directory.physical && !e.source.empty() &&
        !directory.polarNotes.contains(e.key))
        articleParagraph(e.source, muted, 13);
    if (row < directory.physical) {
        bookTag(tr(L"Geometry and limits"));
        if (e.shapes) {
            articleParagraph(tr(L"Indexed parts") + L"   " + to_wstring(e.shapes), mint, 13);
            if (e.east > e.west || e.north > e.south) {
                auto length = [](double m) {
                    return m < 1000 ? decimal(m, 0) + L" m" : decimal(m / 1000, m > 100000 ? 0 : 1) + L" km";
                };
                if (e.north > e.south)
                    articleParagraph(tr(L"North to south") + L"   " + length((e.north - e.south) * Rad * Earth),
                                     white, 13);
                if (e.east > e.west && e.east - e.west <= 180)
                    articleParagraph(
                        tr(L"West to east") + L"   " +
                            length((e.east - e.west) * Rad * Earth * cos((e.north + e.south) * .5 * Rad)),
                        white, 13);
                articleParagraph(tr(L"Index geometry may combine several reaches. These spans are not channel "
                                    L"lengths or ancient boundaries."),
                                 muted, 13);
            } else
                articleParagraph(tr(L"Reference point only. The extent cannot be inferred from it."), muted,
                                 13);
        }
        if (e.source == L"GAUGE") {
            articleParagraph(tr(L"This is a reference location on the watercourse. Its ancient course and "
                                L"banks are unresolved."));
        } else if (e.category == 3) {
            articleParagraph(
                tr(L"The network estimates a drainage route. Coastal branches and reaches under later "
                   L"impoundments may have followed different paths. Local widths are indicative."));
            bookSource(L"GRWL · Allen & Pavelsky", L"https://zenodo.org/records/18624542");
        } else if (e.category == 2) {
            articleParagraph(tr(L"A screened basin outline locates this lake. Its existence, level and margins "
                                L"require separate evidence for each period."));
        } else {
            articleParagraph(tr(L"The mapped extent or anchor identifies a geographic feature. Its ancient "
                                L"limits and local conditions are unresolved without dated evidence."));
        }
        if (e.source.find(L"HL") != Str::npos)
            bookSource(L"HydroLAKES", L"https://www.hydrosheds.org/products/hydrolakes");
        if (e.source.starts_with(L"NE"))
            bookSource(L"Natural Earth · 1:10M",
                       L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
        if (directory.gauges.contains(row))
            bookSource(directory.gauges.at(row).first, directory.gauges.at(row).second);
    }
}
