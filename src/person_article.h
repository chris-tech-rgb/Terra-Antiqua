// renderArticle has already drawn the title. Keep the order and numbering from
// the text, including the places that have no reliable position on the globe.
bool personArticle(int row) {
    const auto& entry = directory.all[row];
    if (entry.category != Gazetteer::Person)
        return false;
    const auto& person = directory.people.at(entry.sourceRow);
    const auto& reading = directory.readings.at(row);
    articleProse(tr(reading.prose));
    personButtons(row);
    const bool poem = person.horace();
    articleParagraph(poem ? tr(L"The envoys mentioned in lines 27–33 have led scholars to suggest 37 BCE. The "
                        L"date and how closely the satire follows an actual journey remain open to debate.")
                          : tr(L"The chronology places the journey to Rome in 59–60 CE. The map uses 60 CE for "
                               L"the Italian leg. The account gives no fixed date for each stop."),
                     muted, 13);

    bookTag(tr(L"Reading the route"));
    articleProse(tr(poem ? L"The first road ends near Forum Appii. After the night on the boat, the road "
                           L"resumes near Feronia. Neither point identifies a quay. The line east of Canusium "
                           L"follows a possible corridor. The road survey covers other centuries as well."
                         : L"The sea passage and the final approach to Rome are illustrative. No approach "
                           L"from Puteoli to Forum Appii is assumed."), muted, 13);
    bookTag(tr(poem ? L"Places in the order of the poem" : L"Places in the order of the account"));
    for (int i = 0; i < int(person.stops.size()); ++i) {
        const auto& stop = person.stops[i];
        Str name = tr(stop.name);
        if (name.empty() && stop.row >= 0)
            name = entryTitle(stop.row);
        const auto place = stop.row >= 0 ? internal(stop.row, name) : name;
        articleProse(to_wstring(i + 1) + L"    " + place, white, 15, 600);
        const auto lines = poem ? tr(L"Latin lines") : tr(L"Acts 28 · verses");
        const auto evidence = tr(stop.kind == 0   ? (poem ? L"Named in the poem" : L"Named in Acts")
                                 : stop.kind == 1 ? L"Approximate location"
                                 : stop.kind == 2 ? L"Inferred from context"
                                                  : L"Location unresolved");
        articleParagraph(lines + L"  " + stop.lines + L"   ·   " + evidence, stop.kind ? gold : muted, 13);
        articleProse(tr(stop.activity));
        if (!poem || stop.kind || i == 0 || i == 2 || i == 9 || i == 11)
            articleProse(tr(stop.note), muted, 13);
        if (!stop.url.empty())
            bookSource(L"Pleiades  ·  " + name, stop.url);
        personStopButton(person.row, i);
    }

    bookTag(tr(L"Text and commentary"));
    for (const auto& [title, url] : reading.references)
        bookSource(tr(title), url);
    if (poem) {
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
    }
    indexBlock(entry);
    return true;
}
// Show the text behind a visible map point on its place page too. Comparing
// visits at a shared place never implies that the travellers met.
void placePassages(int row) {
    if (!showPeople || !humanVisible())
        return;
    bool heading = false;
    for (const auto& f : footprints) {
        if (!f.shown)
            continue;
        const auto& record = directory.people[f.person];
        for (const auto& p : record.stops) {
            if (p.row != row || p.kind == 3)
                continue;
            if (!heading)
                bookTag(tr(L"Accounts at this place"));
            heading = true;
            const auto title = internal(record.row, entryTitle(record.row));
            articleProse(title + L"   ·   " + tr(record.date), personColours[f.colour % std::size(personColours)], 14, 600);
            articleProse(tr(p.activity));
            const Str cite = record.horace() ? tr(L"Satires 1.5 · lines") : tr(L"Acts 28 · verses");
            articleParagraph(cite + L"  " + p.lines, muted, 13);
        }
    }
}
