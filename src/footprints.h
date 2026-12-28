// A footprint belongs to the map session. Catalogue links do not select it.
// Horace is the only reviewed person. The chosen year frames a reading of
// Satires 1.5, not a dated observation of the traveller.
static constexpr int PeoplePicker = 37000, PersonMember = 37001, PersonView = 37002,
                     PeopleFold = 37003, PeopleClear = 37004, PeopleTime = 37005,
                     PeopleLayer = 37006, PersonLocality = 37007, PersonPin = 37100, PersonFocus = 37500,
                     PersonRemove = 38000, PersonHide = 38500;
struct Footprint {
    int person, colour;
    bool shown;
};
vector<Footprint> footprints;
bool showPeople = false, peopleFolded = false, peopleCrossTime = true;
int footprintCount = 0;
static constexpr unsigned personColours[] = {0xffbb7c, 0x9addf8, 0xdfacff, 0xa1dc99};
static constexpr int horaceViewYear = -37;
int personIndex(int row) const {
    for (int i = 0; i < int(directory.people.size()); ++i)
        if (directory.people[i].row == row)
            return i;
    return -1;
}
int footprintIndex(int person) const {
    for (int i = 0; i < int(footprints.size()); ++i)
        if (footprints[i].person == person)
            return i;
    return -1;
}
bool validPersonDate(const Footprint& f) const {
    return directory.all[directory.people[f.person].row].key == L"person-horace" && state.year == horaceViewYear;
}
bool visiblePerson(const Footprint& f) const {
    return showPeople && humanVisible() && f.shown && (peopleCrossTime || validPersonDate(f));
}
void addPerson(int n) {
    int i = footprintIndex(n);
    if (i < 0) {
        int c = 0;
        while (any_of(footprints.begin(), footprints.end(), [c](auto& p) { return p.colour == c; }))
            ++c;
        footprints.push_back({n, c, true});
    } else
        footprints[i].shown = true;
    peopleFolded = false;
    showPeople = true;
    revealGroup(HumanGroup);
}
void focusPerson(int n, int stop = -1) {
    auto& person = directory.people[n];
    Box extent{180, 90, -180, -90};
    for (int i = 0; i < int(person.stops.size()); ++i) {
        auto& p = person.stops[i];
        if (p.kind >= 3 || (stop >= 0 && stop != i))
            continue;
        extent.w = min(extent.w, p.x);
        extent.e = max(extent.e, p.x);
        extent.s = min(extent.s, p.y);
        extent.n = max(extent.n, p.y);
    }
    if (extent.w > extent.e)
        return;
    state.camera = fitJourney(extent, stop < 0 ? 16000. : 42000.);
    state.camera.bound();
}
void personButtons(int row) {
    const int n = personIndex(row);
    if (n < 0)
        return;
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        const bool on = footprintIndex(n) >= 0;
        float x = bookX() + 20, half = (panelW - 46) / 2;
        button(PersonView, x, articleTop, half, 33, tr(L"View trip · c. 37 BCE"), true, 12, 600);
        button(PersonMember, x + half + 6, articleTop, half, 33,
               tr(on ? L"Remove from map" : L"Add to comparison"), false, 12, 600,
               tr(on ? L"Remove this person only" : L"Keep the year and view. Compare across periods."), true);
    }
    articleTop += 43;
}
void personStopButton(int row, int i) {
    int n = personIndex(row);
    if (n < 0 || i < 0 || i >= int(directory.people[n].stops.size()) || directory.people[n].stops[i].kind >= 3)
        return;
    if (articleTop + 29 > clipTop && articleTop < clipBottom)
        button(PersonPin + i, bookX() + 20, articleTop, panelW - 40, 28, tr(L"Locate this passage"), false,
               12, 600, {}, true);
    articleTop += 36;
}
// Supplemental places can be reached independently of their first
// literary source. Never manufacture a locator for an unresolved place.
bool personLocality(int row, bool activate) {
    if (row < 0 || directory.all[row].category != Gazetteer::GeographicReference)
        return false;
    for (int n = 0; n < int(directory.people.size()); ++n) {
        auto& person = directory.people[n];
        for (int i = 0; i < int(person.stops.size()); ++i) {
            auto& p = person.stops[i];
            if (p.row != row || p.kind >= 3)
                continue;
            if (activate) {
                addPerson(n);
                peopleCrossTime = true;
                focusPerson(n, i);
            } else {
                articleParagraph(coordinate(p.x, p.y), muted, 13);
                if (articleTop + 30 > clipTop && articleTop < clipBottom)
                    button(PersonLocality, bookX() + 20, articleTop, panelW - 40, 29,
                           tr(L"Locate on itinerary") + L" · " + entryTitle(person.row), false, 13, 600, {}, true);
                articleTop += 37;
            }
            return true;
        }
    }
    return false;
}
void removePerson(int i) {
    if (i < 0 || i >= int(footprints.size()))
        return;
    footprints.erase(footprints.begin() + i);
    if (footprints.empty()) {
        showPeople = peopleFolded = false;
        peopleCrossTime = true;
    }
}
bool personAction(int id) {
    if (id < PeoplePicker || id >= VoyageMember)
        return false;
    if (id == PeoplePicker || (id == PeopleLayer && footprints.empty())) {
        open(Closed);
        PageState next;
        next.id = -2;
        next.category = Gazetteer::Person;
        navigate(next);
    } else if (id == PersonLocality)
        personLocality(pageState.id, true);
    else if (id == PeopleLayer)
        showPeople = !showPeople;
    else if (id == PeopleFold)
        peopleFolded = !peopleFolded;
    else if (id == PeopleTime)
        peopleCrossTime = !peopleCrossTime;
    else if (id == PeopleClear) {
        footprints.clear();
        peopleCrossTime = true;
        showPeople = peopleFolded = false;
    } else if (id == PersonView || id == PersonMember || (id >= PersonPin && id < PersonFocus)) {
        int n = personIndex(pageState.id);
        int k = id - PersonPin;
        if (n < 0 || (k >= 0 && (k >= int(directory.people[n].stops.size()) ||
                                 directory.people[n].stops[k].kind >= 3)))
            return true;
        int i = footprintIndex(n);
        if (id == PersonMember && i >= 0) {
            removePerson(i);
            return true;
        }
        addPerson(n);
        if (id == PersonView) {
            state.changeYear(horaceViewYear);
            state.playing = false;
            focusPerson(n);
        } else {
            peopleCrossTime = true;
            if (k >= 0)
                focusPerson(n, k);
        }
    } else if (id >= PersonFocus) {
        const int baseId = id >= PersonHide ? PersonHide : id >= PersonRemove ? PersonRemove : PersonFocus;
        int i = footprintIndex(id - baseId);
        if (i < 0)
            return true;
        if (baseId == PersonRemove)
            removePerson(i);
        else if (baseId == PersonHide)
            footprints[i].shown = !footprints[i].shown;
        else {
            int n = footprints[i].person;
            bookArticle(directory.people[n].row);
            focusPerson(n);
        }
    } else
        return false;
    return true;
}

// Use line numbers only in the article. On the map, numbers follow
// narrative order. Neither a missing stop nor a nearby road supplies a leg.
void paintFootprints() {
    footprintCount = 0;
    if (!showPeople || !humanVisible() || footprints.empty() || hidden)
        return;
    struct Mark {
        float x, y;
        int index, row;
        unsigned ink;
        const Gazetteer::PersonStop* stop;
    };
    vector<Mark> marks;
    vector<pair<float, float>> used;
    if (!printing)
        for (auto& b : buttons)
            if (b.action >= BookEntry && b.w == 22 && b.h == 22)
                used.emplace_back(b.x + 11, b.y + 11);
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        const auto& person = directory.people[f.person];
        const unsigned ink = personColours[f.colour % std::size(personColours)];
        int seq = 0;
        for (const auto& p : person.stops) {
            ++seq;
            if (p.kind >= 3)
                continue;
            float a, b;
            if (!gfx.camera.project(p.x, p.y, gfx.heightAt(p.x, p.y) * state.gain, a, b))
                continue;
            a /= scale;
            b /= scale;
            if (a < 12 || a > W - 12 || b < 81 || b > H - 110)
                continue;
            for (int j = -1; j < 64; ++j) {
                const float d = j < 0 ? 0.f : 26.f * (1 + j / 12);
                const float angle = (j % 12) * .52359878f - 1.57079633f;
                float x = a + d * cosf(angle), y = b + d * sinf(angle);
                if (x < 13 || x > W - 13 || y < 81 || y > H - 109 ||
                    any_of(used.begin(), used.end(), [&](auto pair) {
                        return hypotf(x - pair.first, y - pair.second) < 25;
                    }))
                    continue;
                used.emplace_back(x, y);
                if (j >= 0) {
                    line(a, b, x, y, 0x0a2335, 2.7f);
                    line(a, b, x, y, ink, 1.2f);
                    dot(a, b, 2, ink);
                }
                marks.push_back({x, y, seq, person.row, ink, &p});
                break;
            }
        }
    }
    // Draw the leaders first so later landmarks never cross out earlier numbers.
    for (auto& mark : marks) {
        float x = mark.x, y = mark.y;
        const auto& p = *mark.stop;
        const auto ink = mark.ink;
        int seq = mark.index;
        if (p.kind == 0) {
            dot(x, y, 12, 0x102536);
            dot(x, y, 10, ink);
        } else if (p.kind == 1) {
            dot(x, y, 12, 0x102536);
            dot(x, y, 10, ink, true);
        } else {
            box(x - 11, y - 11, 22, 22, 4, 0x102536);
            for (int i : {-1, 1})
                for (int k : {-1, 1}) {
                    line(x + i * 10, y + k * 10, x + i * 10, y + k * 4, ink, 1.5f);
                    line(x + i * 10, y + k * 10, x + i * 4, y + k * 10, ink, 1.5f);
                }
        }
        text(to_wstring(seq), x - 11, y - 11, 22, 22, 12, p.kind ? white : 0x0a2030, 600, true);
        if (!printing) {
            auto how = tr(p.kind == 0 ? L"Named place" : p.kind == 1 ? L"Nearby landmark" : L"Inferred stop");
            hit(x - 11, y - 11, 22, 22, BookEntry + p.row,
                entryTitle(mark.row) + L" · " + tr(p.name) + L" · " + how + L" · " + tr(L"Lines") + L" " + p.lines);
        }
        ++footprintCount;
    }
}
void personList() {
    if (hidden || printing || mapOpen || panel != Closed || footprints.empty() || !humanVisible() || !showPeople)
        return;
    int rows = peopleFolded ? 0 : int(footprints.size());
    float x = 20, w = 335, h = 38 + 32.f * rows, y = H - 115 - h;
    if (seaTravel && !voyages.empty())
        y -= 44 + 32.f * voyageVisibleRows();
    box(x, y, w, h, 9, base, .96f, true);
    hit(x, y, w, h, None);
    button(PeopleFold, x + 4, y + 4, 91, 29,
           Str(peopleFolded ? L"▸ " : L"▾ ") + tr(L"Footprints") + L" " + to_wstring(footprints.size()), false, 12);
    button(PeopleTime, x + 96, y + 4, 94, 29, tr(L"Cross-period"), peopleCrossTime, 12, 600,
           tr(L"Include activities outside the selected year"), true);
    button(PeopleClear, x + 192, y + 4, 62, 29, tr(L"Clear list"), false, 12, 500, tr(L"Remove all people"));
    button(PeoplePicker, x + w - 38, y + 4, 33, 29, L"+", false, 18, 500, tr(L"People"), true);
    for (int j = 0; j < rows; ++j) {
        const auto& f = footprints[j];
        const auto& record = directory.people[f.person];
        const auto ink = visiblePerson(f) ? personColours[f.colour % std::size(personColours)] : muted;
        float v = y + 36 + j * 32.f;
        line(x + 10, v, x + w - 10, v, stroke, 1, .55f);
        button(PersonHide + f.person, x + 5, v + 2, 33, 28, f.shown ? L"●" : L"○", f.shown, 15,
               500, tr(f.shown ? L"Hide footprints" : L"Show footprints"));
        text(entryTitle(record.row), x + 45, v, 140, 31, 13, ink, 600);
        Str status = !visiblePerson(f) ? tr(L"Hidden") : tr(L"c. 37 BCE");
        if (visiblePerson(f) && !validPersonDate(f))
            status += L" · " + tr(L"Other date");
        text(status, x + 178, v, 121, 31, 11, muted, 500, true);
        hit(x + 39, v, w - 76, 31, PersonFocus + f.person, tr(L"Open and locate"));
        button(PersonRemove + f.person, x + w - 35, v + 2, 30, 27, L"×", false, 18, 400,
               tr(L"Remove this person only"));
    }
}
void personKey() {
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        int row = directory.people[f.person].row;
        Str key = L"@" + directory.all[row].key;
        keyNote(key.c_str(), entryTitle(row) + L"  ·  " + tr(L"c. 37 BCE") +
                    (validPersonDate(f) ? Str() : L"  ·  " + tr(L"Other date")), gold, 13, 600);
        keyNote(key.c_str(), tr(L"Numbers follow the poem. Filled dots mark named places, rings mark nearby landmarks and open corners mark inferences."), muted, 13);
        keyNote(key.c_str(), tr(L"Stops 13 and 14 are unplaced. The date is a hypothesis."), muted, 13);
        if (printing)
            para(L"Horace, Satires 1.5, 1–104  ·  Pleiades, CC BY 3.0", muted, 12);
    }
}
