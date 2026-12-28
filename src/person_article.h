// renderArticle has already drawn the title. Keep the order and numbering from
// the text, including the places that have no reliable position on the globe.
bool personArticle(int row) {
    const auto& entry = directory.all[row];
    if (entry.key != L"person-horace")
        return false;
    const auto& person = directory.people.at(entry.sourceRow);
    const auto& reading = directory.readings.at(row);
    articleProse(tr(reading.prose));
    personButtons(row);
    articleParagraph(tr(L"The envoys mentioned in lines 27–33 have led scholars to suggest 37 BCE. The "
                        L"date and how closely the satire follows an actual journey remain open to debate."),
                     muted, 13);

    bookTag(tr(L"Places in the order of the poem"));
    for (int i = 0; i < int(person.stops.size()); ++i) {
        const auto& stop = person.stops[i];
        Str name = tr(stop.name);
        if (name.empty() && stop.row >= 0)
            name = entryTitle(stop.row);
        const auto place = stop.row >= 0 ? internal(stop.row, name) : name;
        articleProse(to_wstring(i + 1) + L"    " + place, white, 15, 600);
        const auto lines = tr(stop.lines.find_first_not_of(L"0123456789") == Str::npos
                                  ? L"Latin line" : L"Latin lines");
        const auto evidence = tr(stop.kind == 0   ? L"Named in the poem"
                                 : stop.kind == 1 ? L"Approximate location"
                                 : stop.kind == 2 ? L"Inferred from context"
                                                  : L"Location unresolved");
        articleParagraph(lines + L"  " + stop.lines + L"   ·   " + evidence, stop.kind ? gold : muted, 13);
        articleProse(tr(stop.note));
        if (!stop.url.empty())
            bookSource(L"Pleiades  ·  " + name, stop.url);
        personStopButton(person.row, i);
    }

    bookTag(tr(L"Text and commentary"));
    for (const auto& [title, url] : reading.references)
        bookSource(tr(title), url);
    bookSource(tr(L"Emily Gowers · Alternative routes to Brundisium, p. xi"),
               L"https://assets.cambridge.org/97805214/52205/frontmatter/"
               L"9780521452205_frontmatter.pdf#page=11");
    bookSource(tr(L"Leendert Weeda · Proposed dates, p. 130 n. 184"),
               L"https://www.degruyterbrill.com/document/doi/10.1515/9783110642636/"
               L"pdf?licenseType=open-access#page=138");
    bookSource(tr(L"Leendert Weeda · The journey as a literary account, pp. 138–139"),
               L"https://www.degruyterbrill.com/document/doi/10.1515/9783110642636/"
               L"pdf?licenseType=open-access#page=146");
    bookSource(tr(L"Thomas Ashby and Robert Gardner · The unnamed town, p. 110 n. 2"),
               L"https://www.cambridge.org/core/journals/papers-of-the-british-school-at-rome/article/"
               L"abs/via-traiana/26937617BA432B80DCD7D832451534E8");
    indexBlock(entry);
    return true;
}
