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
    const int selected = chosenTrip(entry.sourceRow);
    if (person.account == Gazetteer::PersonRecord::ReturnPoem)
        articleParagraph(tr(L"Four sections of one voyage. Diamonds mark places seen or passed at sea. The ship need not have stopped there."), muted, 13);
    else if (any_of(person.stops.begin(), person.stops.end(), [&](const auto& p) {
                 return (selected < 0 || selected == p.trip) && p.offshoreLandmark();
             }))
        articleParagraph(tr(L"Diamonds mark offshore sightings and approaches. They do not establish a landing."), muted, 13);
    if (selected < 0)
        articleParagraph(tr(L"Recorded journeys only. A white dot marks repeated mentions. Open a place for all its passages."), muted, 13);
    else if (!person.trips[selected].dated())
        articleParagraph(tr(L"Undated observations. Viewing them keeps the map year and enables cross-period comparison."), muted, 13);
    else
        articleParagraph(tr(L"The map year is a reference for the whole journey. Individual stops may have different dates."), muted, 13);
    for (int slot = 0; slot < int(person.trips.size()); ++slot) {
        const int section = person.orderedTrip(slot);
        if (selected >= 0 && selected != section)
            continue;
        const auto& t = person.trips[section];
        articleParagraph(tr(t.label) + L"   ·   " + tr(t.date), tripColour(entry.sourceRow, section), 15, 600);
        if (!t.summary.empty())
            articleProse(tr(t.summary), muted, 13);
        if (poem && section == person.primary) {
            articleParagraph(tr(L"The envoys mentioned in lines 27–33 have led scholars to suggest 37 BCE. The "
                                L"date and how closely the satire follows an actual journey remain open to debate."), muted, 13);
            articleProse(tr(L"The first road ends near Forum Appii. After the night on the boat, the road "
                            L"resumes near Feronia. Neither point identifies a quay. The line east of Canusium "
                            L"follows a possible corridor. The road survey covers other centuries as well."), muted, 13);
        }
        bookTag(tr(t.citation));
        for (int i = t.start; i < t.end; ++i) {
            const auto& stop = person.stops[i];
            Str name = tr(stop.name);
            if (name.empty() && stop.row >= 0)
                name = entryTitle(stop.row);
            const auto place = stop.row >= 0 ? internal(stop.row, name) : name;
            articleProse(to_wstring(person.number(i)) + L"    " + place, white, 15, 600);
            const auto lines = passageRef(person, i);
            const auto evidence = tr(stop.kind == 0   ? L"Named in the text"
                                     : stop.kind == 1 ? L"Approximate location"
                                     : stop.kind == 2 ? L"Inferred from context"
                                                      : L"Location unresolved");
            const Str contact = contactLabel(stop);
            articleParagraph(lines + L"   ·   " + (contact.empty() ? Str() : contact + L"   ·   ") +
                             evidence, stop.kind ? gold : muted, 13);
            articleProse(tr(stop.activity));
            if (!stop.note.empty() && (!poem || section != person.primary || stop.kind || i == t.start || i == t.start + 2 || i == t.start + 9 || i == t.start + 11))
                articleProse(tr(stop.note), muted, 13);
            if (!stop.passageUrl.empty())
                bookSource(lines, stop.passageUrl);
            if (!stop.parallel.second.empty())
                bookSource(tr(stop.parallel.first), stop.parallel.second);
            if (!stop.url.empty())
                bookSource(L"Pleiades  ·  " + name, stop.url);
            personStopButton(person.row, i);
        }
    }

    // Keep other places discoverable while the reader shows one journey.
    if (selected >= 0 && person.trips.size() > 1) {
        bookTag(tr(L"Places on other journeys"));
        for (int slot = 0; slot < int(person.trips.size()); ++slot) {
            const int k = person.orderedTrip(slot);
            if (selected == k)
                continue;
            const auto& other = person.trips[k];
            articleParagraph(tr(other.label), other.colour, 13, 600);
            Str places;
            set<int> seen;
            for (int i = other.start; i < other.end; ++i) {
                const auto& stop = person.stops[i];
                if (stop.row >= 0 && seen.insert(stop.row).second) {
                    if (!places.empty())
                        places += L"   ·   ";
                    places += internal(stop.row, tr(stop.name));
                }
            }
            articleProse(places, muted, 13);
        }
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
    const auto hasAccount = [&](auto account) {
        return any_of(footprints.begin(), footprints.end(), [&](const auto& f) {
            const auto& rec = directory.people[f.person];
            return rec.account == account && visiblePerson(f) && any_of(rec.stops.begin(), rec.stops.end(),
                [&](auto& p) { return p.row == row && p.kind != 3 && tripOnMap(f.person, p.trip); });
        });
    };
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        const auto& record = directory.people[f.person];
        for (int i = 0; i < int(record.stops.size()); ++i) {
            const auto& p = record.stops[i];
            if (p.row != row || p.kind == 3 || !tripOnMap(f.person, p.trip))
                continue;
            if (!heading) {
                bookTag(tr(L"Accounts at this place"));
                if (hasAccount(Gazetteer::PersonRecord::Confessions) && hasAccount(Gazetteer::PersonRecord::Companion))
                    articleParagraph(tr(L"One account, two travellers. Both sets of passages come from Augustine."), muted, 13);
                if (hasAccount(Gazetteer::PersonRecord::NileVisit) && hasAccount(Gazetteer::PersonRecord::Procession))
                    articleParagraph(tr(L"Shared source · Tacitus, Annals 2.54"), muted, 13);
                if (hasAccount(Gazetteer::PersonRecord::Pliny) && hasAccount(Gazetteer::PersonRecord::YoungerLetters))
                    articleParagraph(tr(L"These accounts come from letters by Pliny the Younger."), muted, 13);
                heading = true;
            }
            const auto title = internal(record.row, entryTitle(record.row));
            const auto& t = record.trips[p.trip];
            articleProse(title + L"  ·  " + tr(t.label) + L"  ·  " + tr(t.date), tripColour(f.person, p.trip), 14, 600);
            auto contact = contactLabel(p);
            if (!contact.empty()) articleParagraph(contact, muted, 13);
            articleProse(tr(p.activity));
            auto citation = to_wstring(record.number(i)) + L"  ·  " + passageRef(record, i);
            if (!p.passageUrl.empty()) {
                if (!p.note.empty()) articleProse(tr(p.note), muted, 13);
                bookSource(citation, p.passageUrl);
                if (!p.parallel.second.empty())
                    bookSource(tr(p.parallel.first), p.parallel.second);
            } else {
                articleParagraph(citation, muted, 13);
            }
        }
    }
}
