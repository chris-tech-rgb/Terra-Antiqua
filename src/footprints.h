// A footprint belongs to the map session. Catalogue links do not select it.
static constexpr int PeoplePicker = 37000, PersonMember = 37001, PersonView = 37002,
                     PeopleFold = 37003, PeopleClear = 37004, PeopleTime = 37005,
                     PeopleLayer = 37006, PersonLocality = 37007, PeopleRoutes = 37008, PeopleFit = 37009,
                     PersonPlace = 37010, PeoplePrev = 37090, PeopleNext = 37091,
                     PersonPin = 37100, PersonFocus = 37500,
                     PersonRemove = 38000, PersonHide = 38500;
struct Footprint {
    int person, colour;
    bool shown;
};
vector<Footprint> footprints;
int peoplePage = 0;
bool compareByPerson = false;
bool showPeople = false, peopleFolded = false, peopleCrossTime = true;
int footprintCount = 0;
static constexpr unsigned personColours[] = {0x64efff, 0xff96cf, 0xb7f579, 0xbfadff, 0xff858a,
                                               0x58baff, 0x55e8b5, 0xf5adef, 0x8edaff, 0xffd37c,
                                               0x8bff83, 0xff778f, 0xce93ff, 0xffad76, 0x7dfae6,
                                               0x94b7ff, 0xffe066, 0xe59ad3, 0x49f5a1,
                                               0xff9a70, 0xb4ceff};
bool showPersonRoutes = true;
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
static constexpr int PersonLifetime = 37450, PersonTrip = 37451;
map<int, int> tripChoice;
int chosenTrip(int n) const {
    auto it = tripChoice.find(n);
    return it == tripChoice.end() ? directory.people[n].primary : it->second;
}
bool tripOnMap(int n, int trip) const {
    if (chosenTrip(n) >= 0 && chosenTrip(n) != trip)
        return false;
    const auto& t = directory.people[n].trips[trip];
    return peopleCrossTime || (t.dated() && state.year >= t.first && state.year <= t.last);
}
unsigned tripColour(int n, int trip) const {
    // Keep the comparison colours stable when a companion is removed.
    if (compareByPerson && footprintIndex(n) >= 0)
        return personColours[n % std::size(personColours)];
    return directory.people[n].trips[trip].colour;
}
bool validPersonDate(const Footprint& f) const {
    const auto& rec = directory.people[f.person];
    int c = chosenTrip(f.person);
    for (int i = 0; i < int(rec.trips.size()); ++i) {
        const auto& t = rec.trips[i];
        if ((c < 0 || c == i) && t.dated() && state.year >= t.first && state.year <= t.last)
            return true;
    }
    return false;
}
Str contactLabel(const Gazetteer::PersonStop& p) const {
    using Role = Gazetteer::PersonStop::Contact;
    switch (p.contact) {
    case Role::Ashore: return tr(L"On land");
    case Role::Departure: return tr(L"Setting out");
    case Role::Moored: return tr(L"Moored here");
    case Role::Harbour: return tr(L"Harbour area");
    case Role::Passing: return tr(L"Passed by sea");
    case Role::Sighted: return tr(L"Seen from the boat");
    case Role::Approach: return tr(L"Approached by sea");
    case Role::Bearing: return tr(L"Direction at sea");
    case Role::ApproachLand: return tr(L"Destination named");
    case Role::Reference: return tr(L"Landmark in the text");
    default: return {};
    }
}
Str passageRef(const Gazetteer::PersonRecord& r, int i) const {
    const auto& p = r.stops[i];
    if (r.horace() && p.trip == r.primary)
        return tr(L"Satires 1.5 · lines") + L" " + p.lines;
    if (r.account == Gazetteer::PersonRecord::Acts && iswdigit(p.lines.front()))
        return tr(L"Acts") + L" " + p.lines;
    if (r.account == Gazetteer::PersonRecord::Geography)
        return tr(L"Geography") + L" " + p.lines;
    return tr(p.lines);
}
bool visiblePerson(const Footprint& f) const {
    return showPeople && humanVisible() && f.shown && (peopleCrossTime || validPersonDate(f));
}
Str shortPersonName(const Gazetteer::PersonRecord& record) const {
    switch (record.account) {
    case Gazetteer::PersonRecord::ReturnPoem: return tr(L"Rutilius");
    case Gazetteer::PersonRecord::Confessions: return tr(L"Augustine");
    case Gazetteer::PersonRecord::Pilgrimage: return tr(L"Paula");
    case Gazetteer::PersonRecord::MoralLetters: return tr(L"Seneca");
    case Gazetteer::PersonRecord::Procession: return tr(L"Agrippina");
    default: return entryTitle(record.row);
    }
}
int peoplePageSize() const {
    const int seaPanel = seaTravel && !voyages.empty() ? 44 + 32 * voyageVisibleRows() : 0;
    return max(1, (int(H) - 115 - 69 - 212 - seaPanel) / 32);
}
void addPerson(int n) {
    int i = footprintIndex(n);
    if (i < 0) {
        footprints.push_back({n, n, true});
    } else
        footprints[i].shown = true;
    peopleFolded = false;
    showPeople = true;
    compareByPerson = footprints.size() > 1;
    peoplePage = footprintIndex(n) / peoplePageSize();
    revealGroup(HumanGroup);
}
void focusPerson(int n, int stop = -1) {
    Box extent{180, 90, -180, -90};
    auto bound = [&](double x, double y) {
        extent.w = min(extent.w, x);
        extent.e = max(extent.e, x);
        extent.s = min(extent.s, y);
        extent.n = max(extent.n, y);
    };
    if (stop < 0 && showPersonRoutes && personPaths.size() != directory.people.size())
        loadPersonPaths();
    auto include = [&](int id) {
        const auto& person = directory.people[id];
        for (int i = 0; i < int(person.stops.size()); ++i) {
            const auto& p = person.stops[i];
            if (p.kind >= 3 || (stop >= 0 ? stop != i : !tripOnMap(id, p.trip)))
                continue;
            bound(p.x, p.y);
        }
        // A coastal crossing or mountain road can extend beyond its endpoints.
        // A request to locate a single stop must still frame just that stop.
        if (stop < 0 && showPersonRoutes)
            for (const auto& track : personPaths[id])
                if (tripOnMap(id, track.trip))
                    for (auto [x, y] : track.points) bound(x, y);
    };
    if (n >= 0)
        include(n);
    else
        for (const auto& f : footprints)
            if (visiblePerson(f))
                include(f.person);
    if (extent.w > extent.e)
        return;
    // A single site is a town-scale reference. Show enough of the surrounding
    // coast or valley to orient it even when several passages share the pin.
    const bool oneSite = extent.w == extent.e && extent.s == extent.n;
    state.camera = fitJourney(extent, stop >= 0 ? 42000. : oneSite ? 90000. : 16000.);
    state.camera.bound();
    // A wide itinerary can use the space between the small key and the
    // comparison list. Fit projected points, since on a sphere an off-axis
    // journey can occupy much less space than its longitude span suggests.
    if (n >= 0 && stop < 0 && panel == Closed && bookOpen && state.camera.dist > 700000 &&
        state.material == 0 && (!seaTravel || voyages.empty()) && footprints.size() == 1) {
        const double unit = Earth * Rad, angle = 2 * tan(22 * Rad) / min(W,H);
        const double zonal = unit * cos((extent.n + extent.s) * .5 * Rad);
        const double left = 36., right = bookX() - 134., top = 236., bottom = H - 240.;
        if (right > left + 320 && bottom > top + 130 && zonal > .2 * unit) {
            vector<SeaPoint> samples;
            for (const auto& p : directory.people[n].stops)
                if (p.kind < 3 && tripOnMap(n,p.trip)) samples.emplace_back(p.x,p.y);
            if (showPersonRoutes)
                for (const auto& path : personPaths[n])
                    if (tripOnMap(n,path.trip) && !path.points.empty()) {
                        for (size_t i = 0; i < path.points.size(); i += max(size_t(1),path.points.size()/48))
                            samples.push_back(path.points[i]);
                        samples.push_back(path.points.back());
                    }
            const double initial = max((extent.e-extent.w)*zonal/(right-left),
                                       (extent.n-extent.s)*unit/(bottom-top)) / angle;
            for (double d = max(16000., initial * .72); d < state.camera.dist; d *= 1.065) {
                Pose q{(extent.e+extent.w)*.5 + (W-left-right)*.5*d*angle/zonal,
                       (extent.n+extent.s)*.5 - (H-top-bottom)*.5*d*angle/unit, d, 0, 0};
                for (int attempt = 0; attempt < 6; ++attempt) {
                    q.bound();
                    Camera c;
                    c.setup(q,0,int(W),int(H),0);
                    double l = W, r = 0, t = H, b = 0;
                    bool fits = true;
                    for (auto [x,y] : samples) {
                        float u,v;
                        if (!c.project(x,y,0,u,v)) { fits = false; break; }
                        l = min(l,double(u)); r = max(r,double(u));
                        t = min(t,double(v)); b = max(b,double(v));
                    }
                    if (!fits) break;
                    if (l >= left && r <= right && t >= top && b <= bottom) {
                        state.camera = q;
                        break;
                    }
                    q.x += .5 * (l+r-left-right) * angle * d / zonal;
                    q.y -= .5 * (t+b-top-bottom) * angle * d / unit;
                }
            }
        }
    }
}
void viewTrip(int n, int trip) {
    auto& record = directory.people[n];
    if (trip < -1 || trip >= int(record.trips.size()))
        return;
    tripChoice[n] = trip;
    addPerson(n);
    if (trip < 0 || !record.trips[trip].dated())
        peopleCrossTime = true;
    else {
        state.changeYear(record.trips[trip].sample);
        state.playing = false;
    }
    focusPerson(n);
}
void personButtons(int row) {
    const int n = personIndex(row);
    if (n < 0)
        return;
    const auto& record = directory.people[n];
    const int c = chosenTrip(n);
    const bool on = footprintIndex(n) >= 0;
    const float x = bookX() + 20, half = (panelW - 46) / 2;
    if (record.trips.size() > 1) {
        if (articleTop + 33 > clipTop && articleTop < clipBottom)
            button(PersonLifetime, x, articleTop, panelW - 40, 31, tr(L"Lifetime footprints"),
                   c < 0, 13, 600, tr(L"Fit all recorded journeys without changing the year"), true);
        articleTop += 36;
        for (int slot = 0; slot < int(record.trips.size()); ++slot) {
            const int k = record.orderedTrip(slot);
            const auto& t = record.trips[k];
            if (articleTop + 32 > clipTop && articleTop < clipBottom) {
                const float bx = x + (slot % 2) * (half + 6);
                const auto title = tr(t.label);
                const int id = PersonTrip + k;
                int size = 12;
                while (size > 10 && cueWidth(title, size) > half - 23) --size;
                button(id, bx, articleTop, half, 30, {}, c == k, 12, 600, title + L" · " + tr(t.date), true);
                dot(bx + 10, articleTop + 15, 3.5f, tripColour(n, k));
                text(title, bx + 17, articleTop, half - 22, 30, size,
                     c == k ? gold : hot == id ? white : 0xd6e0e7, 600, true);
            }
            if (slot % 2 || slot + 1 == int(record.trips.size()))
                articleTop += 35;
        }
    }
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        button(PersonView, x, articleTop, half, 33, c < 0 ? tr(L"Fit journeys") :
               !record.trips[c].dated() ? tr(L"View places") :
               tr(L"View") + L" · " + labelYear(record.trips[c].sample), true, 12, 600);
        button(PersonMember, x + half + 6, articleTop, half, 33,
               tr(on ? L"Remove from map" : L"Add to comparison"), false, 12, 600,
               tr(on ? L"Remove this person only" : L"Keep the year and view. Compare across periods."), true);
    }
    articleTop += 41;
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
bool personLocality(int row, int selected = -1) {
    if (row < 0 || directory.all[row].category != Gazetteer::GeographicReference)
        return false;
    bool found = false;
    for (int n = 0; n < int(directory.people.size()); ++n) {
        if (selected >= 0 && selected != n)
            continue;
        auto& person = directory.people[n];
        for (int i = 0; i < int(person.stops.size()); ++i) {
            auto& p = person.stops[i];
            if (p.row != row || p.kind >= 3)
                continue;
            if (selected >= 0) {
                addPerson(n);
                peopleCrossTime = true;
                if (!tripOnMap(n, p.trip))
                    tripChoice[n] = p.trip;
                focusPerson(n, i);
            } else {
                if (!found)
                    articleParagraph(coordinate(p.x, p.y), muted, 13);
                if (articleTop + 30 > clipTop && articleTop < clipBottom)
                    button(n ? PersonPlace + n : PersonLocality, bookX() + 20, articleTop, panelW - 40, 29,
                           tr(L"Locate on itinerary") + L" · " + entryTitle(person.row), false, 13, 600, {}, true);
                articleTop += 37;
            }
            found = true;
            break;
        }
    }
    return found;
}
void removePerson(int i) {
    if (i < 0 || i >= int(footprints.size()))
        return;
    footprints.erase(footprints.begin() + i);
    if (footprints.empty()) {
        showPeople = peopleFolded = compareByPerson = false;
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
    } else if (id == PeoplePrev || id == PeopleNext)
        peoplePage += id == PeoplePrev ? -1 : 1;
    else if (id == PersonLocality || (id >= PersonPlace && id < PersonPin))
        personLocality(pageState.id, id == PersonLocality ? 0 : id - PersonPlace);
    else if (id == PeopleFit)
        focusPerson(-1);
    else if (id == PeopleRoutes)
        showPersonRoutes = !showPersonRoutes;
    else if (id == PeopleLayer)
        showPeople = !showPeople;
    else if (id == PeopleFold)
        peopleFolded = !peopleFolded;
    else if (id == PeopleTime)
        peopleCrossTime = !peopleCrossTime;
    else if (id == PeopleClear) {
        footprints.clear();
        peopleCrossTime = true;
        showPeople = peopleFolded = compareByPerson = false;
    } else if (id >= PersonLifetime && id < PersonFocus) {
        const int n = personIndex(pageState.id);
        if (n >= 0) {
            pageState.scroll = 0;
            viewTrip(n, id - PersonTrip);
        }
    } else if (id == PersonView || id == PersonMember || (id >= PersonPin && id < PersonLifetime)) {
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
        if (id == PersonView)
            viewTrip(n, chosenTrip(n));
        else {
            addPerson(n);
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

#include "person_routes.h"
struct PersonMark {
    float x, y;
    int person, index;
    unsigned colour;
    int visits = 1;
};
vector<PersonMark> personMarks;
int enlarged = -1;
int closestMark() const {
    // Small glyphs retain a generous circular pick radius. In a cluster,
    // select by distance, including two travellers at the same place.
    float best = 11.f * 11.f;
    int at = -1;
    for (int i = 0; i < int(personMarks.size()); ++i) {
        const auto& m = personMarks[i];
        float d = (mx - m.x) * (mx - m.x) + (my - m.y) * (my - m.y);
        if (d < best) {
            best = d;
            at = i;
        }
    }
    return at;
}
const Gazetteer::PersonStop& markStop(const PersonMark& m) const {
    return directory.people[m.person].stops[m.index];
}
void drawPersonMark(const PersonMark& mark, bool large) {
    const auto& p = markStop(mark);
    const auto colour = mark.colour;
    const float x = mark.x, y = mark.y, r = large ? 10.5f : 3.8f;
    constexpr unsigned rim = 0x092238;
    if (p.offshoreLandmark()) {
        float radius = large ? 13.f : 4.6f;
        dot(x, y, radius * .79f, rim);
        for (int pass : {0, 1})
            for (int i : {-1, 1})
                for (int j : {-1, 1})
                    line(x + i * radius, y, x, y + j * radius, pass ? colour : rim, pass ? 1.9f : 4.2f);
    } else if (p.kind < 2) {
        dot(x, y, r + (large ? 2.2f : 1.65f), rim);
        dot(x, y, r, colour, p.kind == 1);
    } else {
        box(x - r - 1.5f, y - r - 1.5f, r * 2 + 3, r * 2 + 3, large ? 4.f : 2.f, rim, 1.f);
        for (int i : {-1, 1})
            for (int k : {-1, 1}) {
                line(x + i * r, y + k * r, x + i * r, y + k * r * .36f, colour, 1.7f);
                line(x + i * r, y + k * r, x + i * r * .36f, y + k * r, colour, 1.7f);
            }
    }
    if (mark.visits > 1 && !large) {
        dot(x + 4, y - 4, 3.f, rim);
        dot(x + 4, y - 4, 1.8f, white);
    }
    if (large)
        text(mark.visits > 1 ? L"×" + to_wstring(mark.visits) : to_wstring(directory.people[mark.person].number(mark.index)), x - 12, y - 12, 24, 24, 12, (p.kind || p.offshoreLandmark()) ? white : rim, 600, true);
}
// Readable even when a voyage spans the whole Mediterranean and the
// surviving stretches are too short for a chevron. Never promote a nearby
// stop to first or last when the actual endpoint has no location.
int endpointLabels = 0;
void labelJourneyEnds(const vector<pair<float, float>>& used) {
    if (personMarks.empty() || printing || (inMotion() && drag))
        return;
    int n = personMarks.front().person, t = chosenTrip(n);
    const auto& rec = directory.people[n];
    using Account = Gazetteer::PersonRecord;
    if (t < 0 || rec.account == Account::Geography || rec.account == Account::Pausanias ||
        rec.account == Account::Herodotus ||
        (rec.horace() && t != rec.primary) ||
        (rec.account == Account::Acts && t == 0) ||
        (rec.account == Account::YoungerLetters && t == 2) ||
        count_if(footprints.begin(), footprints.end(), [&](auto& f) { return visiblePerson(f); }) != 1)
        return;
    const auto& trip = rec.trips[t];
    // Test against the full group, since zooming can leave one of many pins in view.
    int first = rec.stops[trip.start].row, last = rec.stops[trip.end - 1].row;
    const auto& anchor = markStop(personMarks.front());
    const bool oneSite = personMarks.size() == 1 &&
        none_of(rec.stops.begin() + trip.start, rec.stops.begin() + trip.end,
                [&](auto& p) { return p.kind < 3 && p.row != anchor.row; });
    if (!oneSite && (trip.end <= trip.start + 1 || personMarks.size() < 2)) return;
    float lastX = 0, lastY = 0, lastWidth = 0;
    for (const auto& m : personMarks) {
        const auto& p = markStop(m);
        if (!oneSite && p.row != first && p.row != last) continue;
        Str tag = oneSite ? contactLabel(p) : tr(first == last ? L"Round trip" : p.row == first
                     ? (p.kind || p.offshoreLandmark() ? L"First mention" : L"First stop")
                     : (p.kind || p.offshoreLandmark() ? L"Last mention" : L"Last stop"));
        if (tag.empty()) tag = tr(L"Location");
        float titleW = cueWidth(tag), w = titleW + 23 + cueWidth(tr(p.name));
        float right = bookOpen ? bookX() - 112.f : W - 115.f;
        // Put the tags outside clusters. They carry no new hit area.
        for (int i = 0; i < 18; ++i) {
            float x = m.x - w * .5f;
            if (i % 6 >= 2) x = i % 6 < 4 ? m.x - w + 7 : m.x - 7;
            const float reach = 15.f + (i / 6) * 11.f;
            float y = i % 2 ? m.y + reach : m.y - 23 - reach;
            if (x < 12 || x + w >= right || y < 81 || y + 23 > H - 102 ||
                (lastWidth && x < lastX + lastWidth + 4 && x + w > lastX - 4 && abs(y - lastY) < 27))
                continue;
            auto covers = [&](float u, float v) {
                return u >= x - 10 && u <= x + w + 10 && v >= y - 10 && v <= y + 33;
            };
            auto onStem = [&](float u, float v) {
                float distance = (i % 2 ? 1.f : -1.f) * (v - m.y);
                return abs(u - m.x) < 6 && distance > 5 && distance < reach;
            };
            if (any_of(used.begin(), used.end(), [&](auto a) {
                    return covers(a.first, a.second) || onStem(a.first, a.second);
                }) || any_of(visibleBearings.begin(), visibleBearings.end(), [&](auto& a) {
                    return covers(a.x, a.y) || onStem(a.x, a.y);
                }))
                continue;
            line(m.x, m.y, m.x, y < m.y ? y + 23 : y, m.colour, 1.3f);
            box(x, y, w, 23, 6, 0x091d2d, .96f, true);
            text(tag, x + 7, y, titleW, 23, 12, m.colour, 600);
            text(tr(p.name), x + titleW + 15, y, w - titleW - 20, 23, 12, white, 600);
            lastX = x;
            lastY = y;
            lastWidth = w;
            ++endpointLabels;
            break;
        }
    }
}
void paintFootprints() {
    endpointLabels = 0;
    footprintCount = 0;
    enlarged = -1;
    personMarks.clear();
    if (!showPeople || !humanVisible() || footprints.empty() || hidden)
        return;
    vector<pair<float, float>> used;
    if (!printing)
        for (const auto& b : buttons)
            if (b.action >= BookEntry && b.w == 22 && b.h == 22)
                used.emplace_back(b.x + 11, b.y + 11);
    const auto otherMarkers = used.size();
    const float spacing = printing ? 27.f : 12.5f;
    static const auto spokes = [] {
        array<pair<float, float>, 12> directions{};
        for (int i = 0; i < 12; ++i) {
            const float angle = i * .52359878f - 1.57079633f;
            directions[i] = {cosf(angle), sinf(angle)};
        }
        return directions;
    }();
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        const auto& record = directory.people[f.person];
        // One pin per place per person. The page retains every separate visit.
        map<int, int> byPlace;
        for (int i = 0; i < int(record.stops.size()); ++i) {
            const auto& p = record.stops[i];
            if (p.kind >= 3 || !tripOnMap(f.person, p.trip))
                continue;
            const auto colour = tripColour(f.person, p.trip);
            auto prior = byPlace.find(p.row);
            if (prior != byPlace.end()) {
                auto& m = personMarks[prior->second];
                ++m.visits;
                if (p.kind < record.stops[m.index].kind) {
                    m.index = i;
                    m.colour = colour;
                }
                continue;
            }
            float a, b;
            if (!gfx.camera.project(p.x, p.y, gfx.heightAt(p.x, p.y) * state.gain, a, b))
                continue;
            a /= scale;
            b /= scale;
            if (a < 12 || a > W - 12 || b < 81 || b > H - 110)
                continue;
            for (int j = -1; j < 72; ++j) {
                const float d = j < 0 ? 0.f : spacing * (1 + j / 12);
                const auto [dx, dy] = spokes[j < 0 ? 0 : j % 12];
                float x = a + d * dx, y = b + d * dy;
                if (x < 13 || x > W - 13 || y < 81 || y > H - 109)
                    continue;
                bool free = true;
                for (size_t k = 0; k < used.size(); ++k) {
                    const float r = k < otherMarkers ? max(18.f, spacing - 1) : spacing - .6f;
                    const float u = x - used[k].first, v = y - used[k].second;
                    if (abs(u) < r && abs(v) < r && hypotf(u, v) < r) {
                        free = false;
                        break;
                    }
                }
                if (!free)
                    continue;
                used.emplace_back(x, y);
                if (j >= 0) {
                    line(a, b, x, y, 0x0a2335, 2.5f);
                    line(a, b, x, y, colour, 1.15f);
                    dot(a, b, 1.6f, colour);
                }
                byPlace[p.row] = int(personMarks.size());
                personMarks.push_back({x, y, f.person, i, colour});
                break;
            }
        }
    }
    paintBearings(used);
    labelJourneyEnds(used);
    for (const auto& m : personMarks) {
        drawPersonMark(m, printing);
        if (!printing) {
            hit(m.x - 11, m.y - 11, 22, 22, BookEntry + markStop(m).row);
            buttons.back().footprint = true;
        }
    }
    footprintCount = int(personMarks.size());
}
// Draw once all controls have registered their hit regions. A panel, toolbar or
// voyage list over a location should not accidentally open its activity card.
void hoverPerson() {
    if (printing || hidden || drag || edit || mapOpen || personMarks.empty() || mx < 0)
        return;
    int index = closestMark();
    if (index < 0)
        return;
    for (auto b = buttons.rbegin(); b != buttons.rend(); ++b)
        if (b->has(mx, my)) {
            if (!b->footprint)
                return;
            break;
        }
    enlarged = index;
    const auto& mark = personMarks[index];
    const auto& record = directory.people[mark.person];
    const auto& stop = markStop(mark);
    drawPersonMark(mark, true);
    const Str title = shortPersonName(record) + L"  ·  " + tr(stop.name);
    Str kind = contactLabel(stop);
    if (kind.empty()) kind = tr(stop.kind == 0 ? L"Place in the account" :
                        stop.kind == 1 ? L"Approximate place" : L"Inferred stop");
    // This is text order even where geography or a return leg is uncertain.
    const auto& section = record.trips[stop.trip];
    Str neighbours;
    if (section.end > section.start + 1 && mark.visits == 1) {
        auto label = [&](int i) {
            return to_wstring(record.number(i)) + L" " + tr(record.stops[i].name);
        };
        neighbours = tr(L"Order in the account") + L"  ·  ";
        if (mark.index > section.start) neighbours += label(mark.index - 1) + L" → ";
        neighbours += label(mark.index);
        if (mark.index + 1 < section.end) neighbours += L" → " + label(mark.index + 1);
        neighbours += L"\n";
    }
    const Str note = neighbours + tr(section.label) + L"  ·  " + tr(stop.activity) +
        (mark.visits > 1 ? L"\n" + tr(L"Click for all visits") + L"  ×" + to_wstring(mark.visits) : Str{});
    const float right = bookOpen ? bookX() - 9.f : W - 9.f;
    const float w = min(302.f, right - 10.f);
    if (w < 100)
        return;
    ComPtr<IDWriteTextLayout> layout;
    check(gfx.write->CreateTextLayout(note.c_str(), UINT(note.size()), font(13, 400), w - 24, 280, &layout));
    layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    DWRITE_TEXT_METRICS metrics;
    layout->GetMetrics(&metrics);
    const float h = 61 + ceilf(metrics.height);
    float x = 0, y = 0;
    int best = 100000;
    // Try the empty side of a bend before covering another stop or a control.
    auto tryCard = [&](float left, float top) {
        left = clamp(left, 8.f, right - w);
        top = clamp(top, 70.f, max(70.f, H - h - 106));
        auto insideCard = [&](float a, float b, float r) {
            return a >= left - r && a <= left + w + r && b >= top - r && b <= top + h + r;
        };
        int cost = insideCard(mark.x, mark.y, 15) ? 10000 : 0;
        for (const auto& m : personMarks)
            if (insideCard(m.x, m.y, 8))
                cost += 30;
        for (const auto& b : buttons)
            if (!b.footprint && b.w >= 26 && b.x + b.w > left && b.x < left + w &&
                b.y + b.h > top && b.y < top + h)
                cost += 3;
        if (cost < best) {
            best = cost;
            x = left;
            y = top;
        }
    };
    for (float a : {.5f, .1f, .9f}) {
        tryCard(mark.x - a * w, mark.y - 19 - h);
        tryCard(mark.x - a * w, mark.y + 19);
    }
    tryCard(mark.x + 19, mark.y - h * .5f);
    tryCard(mark.x - 19 - w, mark.y - h * .5f);
    box(x, y + 3, w, h, 9, 0x081824, .44f);
    box(x, y, w, h, 9, base, .98f, true);
    text(title, x + 12, y + 5, w - 24, 22, 14, mark.colour, 600);
    gfx.canvas->DrawTextLayout(Point2F(x + 12, y + 29), layout.Get(), ink(white));
    text(kind + L"   ·   " + passageRef(record, mark.index), x + 12, y + h - 28, w - 24, 22, 12, muted);
}
void personList() {
    if (hidden || printing || mapOpen || panel != Closed || footprints.empty() || !humanVisible() || !showPeople)
        return;
    int total = int(footprints.size()), limit = peoplePageSize();
    int pages = (total + limit - 1) / limit;
    peoplePage = clamp(peoplePage, 0, pages - 1);
    int first = peoplePage * limit;
    int rows = peopleFolded ? 0 : min(limit, total - first);
    float x = 20, w = 335, h = 38 + 32.f * rows + (rows ? 31.f : 0.f), y = H - 115 - h;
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
        const auto& f = footprints[first + j];
        const auto& record = directory.people[f.person];
        const auto accent = chosenTrip(f.person) < 0 ? personColours[f.colour % std::size(personColours)]
                                                     : tripColour(f.person, chosenTrip(f.person));
        const auto ink = visiblePerson(f) ? accent : muted;
        float v = y + 36 + j * 32.f;
        line(x + 10, v, x + w - 10, v, stroke, 1, .55f);
        const float bx = x + 5;
        box(bx, v + 2, 33, 28, 6, hot == PersonHide + f.person ? raised : base, 1.f, true);
        dot(bx + 16.5f, v + 16, 5, accent, !f.shown);
        hit(bx, v + 2, 33, 28, PersonHide + f.person, tr(f.shown ? L"Hide footprints" : L"Show footprints"));
        const auto name = shortPersonName(record);
        text(name, x + 45, v, 107, 31, cueWidth(name, 13) > 105 ? 11 : 13, ink, 600);
        int c = chosenTrip(f.person);
        Str status = !visiblePerson(f) ? tr(L"Hidden") : c < 0 ?
            tr(peopleCrossTime ? L"Lifetime footprints" : L"Period filter") : tr(record.trips[c].label);
        Str secondLine;
        if (visiblePerson(f) && c >= 0 && !validPersonDate(f)) {
            auto note = tr(record.trips[c].dated() ? L"Other date" : L"Undated");
            auto combined = status + L" · " + note;
            if (cueWidth(combined, 11) <= 145)
                status = std::move(combined);
            else
                secondLine = note;
        }
        const int size = cueWidth(status, 11) > 145 ? 10 : 11;
        text(status, x + 154, v, 145, secondLine.empty() ? 31.f : 15.f, size, muted, 500, true);
        if (!secondLine.empty())
            text(secondLine, x + 154, v + 15, 145, 16, 11, muted, 500, true);
        hit(x + 39, v, w - 76, 31, PersonFocus + f.person, tr(L"Open and locate"));
        button(PersonRemove + f.person, x + w - 35, v + 2, 30, 27, L"×", false, 18, 400,
               tr(L"Remove this person only"));
    }
    if (rows) {
        float v = y + h - 31;
        const bool routes = routesInComparison();
        if (routes)
            button(PeopleRoutes, x + 5, v, 110, 26, tr(L"Inferred routes"), showPersonRoutes, 12, 600, {}, true);
        else
            text(placeOnlyReason(), x + 5, v, 110, 26, 12, muted, 500, true);
        if (count_if(footprints.begin(), footprints.end(), [&](auto& f) { return visiblePerson(f); }) > 1) {
            button(PeopleFit, x + 119, v, 99, 26, tr(L"Fit journeys"), false, 12, 600,
                   tr(L"See the visible journeys together"), true);
            if (pages == 1)
                text(tr(L"Hover for details"), x + 220, v, w - 222, 26, 12, muted, 400, true);
        } else if (pages == 1)
            text(tr(L"Hover for activities · Click for place"), x + 118, v, w - 122, 26, 12, muted, 400, true);
        if (pages > 1) {
            if (peoplePage > 0)
                button(PeoplePrev, x + 222, v, 29, 26, L"‹", false, 18);
            text(to_wstring(peoplePage + 1) + L" / " + to_wstring(pages),
                 x + 251, v, 49, 26, 12, muted, 500, true);
            if (peoplePage + 1 < pages)
                button(PeopleNext, x + 301, v, 29, 26, L"›", false, 18);
        }
    }
}
Str placeOnlyReason() const {
    // Use all records in the selected group. A cropped view of a longer trip
    // must not look like a single-site account.
    int group = -1, row = -1;
    for (const auto& f : footprints) {
        if (!visiblePerson(f)) continue;
        const auto& rec = directory.people[f.person];
        for (const auto& p : rec.stops) {
            if (!tripOnMap(f.person, p.trip)) continue;
            if (p.kind == 3) return tr(L"Route unknown");
            if (group >= 0 && (group != p.trip || row != p.row)) return tr(L"Separate notes");
            group = p.trip;
            row = p.row;
        }
    }
    return row < 0 ? tr(L"Places only") : tr(L"One location");
}
bool routesInComparison() {
    if (personPaths.size() != directory.people.size())
        loadPersonPaths();
    for (const auto& f : footprints)
        if (visiblePerson(f) && f.person < int(personPaths.size()))
            for (const auto& path : personPaths[f.person])
                if (tripOnMap(f.person, path.trip))
                    return true;
    return false;
}
void personKey() {
    bool first = true;
    for (const auto& f : footprints) {
        if (!visiblePerson(f))
            continue;
        const auto& record = directory.people[f.person];
        const int row = record.row;
        Str key = L"@" + directory.all[row].key;
        keyNote(key.c_str(), entryTitle(row) + L"  ·  " + (chosenTrip(f.person) < 0 ? tr(peopleCrossTime ? L"Lifetime footprints" : L"Period filter") : tr(record.trips[chosenTrip(f.person)].date)) +
                    (validPersonDate(f) || (chosenTrip(f.person) >= 0 && !record.trips[chosenTrip(f.person)].dated()) ? Str() : L"  ·  " + tr(L"Other date")),
                chosenTrip(f.person) < 0 ? personColours[f.colour % std::size(personColours)] : tripColour(f.person, chosenTrip(f.person)), 13, 600);
        if (first) {
            if (footprints.size() > 1)
                keyNote(key.c_str(), tr(L"Colours identify people in this comparison."), muted, 13);
            keyNote(key.c_str(), tr(printing
                ? L"Numbers follow the source. Rings indicate approximate locations and open corners indicate inferences."
                : L"Hover over a point for the place and activity. Rings mark approximate locations and open corners mark inferences."), muted, 13);
            keyNote(key.c_str(), tr(printing ? L"Numbers restart on each journey. × counts mentions."
                                            : L"A white dot marks repeated mentions. Numbers restart with each journey."), muted, 13);
            if (showPersonRoutes && routesInComparison())
                keyNote(key.c_str(), tr(L"Arrows give the direction along a possible route. Gaps leave the path open."), muted, 13);
            first = false;
        }
        for (int slot = 0; slot < int(record.trips.size()); ++slot)
            if (int i = record.orderedTrip(slot); tripOnMap(f.person, i)) {
                const auto& t = record.trips[i];
                keyNote(key.c_str(), tr(t.label) + L" · " + tr(t.date), tripColour(f.person, i), 12, 600);
            }
        if (showPersonRoutes && (((record.account == Gazetteer::PersonRecord::Geography ||
                                  record.account == Gazetteer::PersonRecord::Herodotus) && tripOnMap(f.person, 0)) ||
                                 (record.account == Gazetteer::PersonRecord::NileVisit && tripOnMap(f.person, 2))))
            keyNote(key.c_str(), tr(L"The upstream guide follows the reference Nile. Ancient channels and landings remain uncertain."), muted, 13);
        if (showPersonRoutes && record.account == Gazetteer::PersonRecord::Acts && tripOnMap(f.person, 1))
            keyNote(key.c_str(), tr(L"The first journey’s inland arrows show the outward leg. The return through the same towns has no separate road trace."), muted, 13);
        if (any_of(record.stops.begin(), record.stops.end(), [&](const auto& p) {
                return tripOnMap(f.person, p.trip) && p.offshoreLandmark();
            }))
            keyNote(key.c_str(), tr(L"Diamonds mark offshore sightings and approaches. They do not establish a landing."), muted, 13);
        if (showPersonRoutes && record.account == Gazetteer::PersonRecord::Pausanias)
            keyNote(key.c_str(), tr(L"The arrows follow the order of the description. They do not establish the writer’s own route."), muted, 13);
        if (showPersonRoutes && record.account == Gazetteer::PersonRecord::Herald)
            keyNote(key.c_str(), tr(L"The dashes compare later roads with the mission. The runner’s own path is unknown."), muted, 13);
        if (record.account == Gazetteer::PersonRecord::Correspondence)
            keyNote(key.c_str(), tr(L"A letter written at one place may recall another. Dashes trace possible corridors."), muted, 13);
        if (record.account == Gazetteer::PersonRecord::Geography)
            keyNote(key.c_str(), tr(L"Strabo’s numbers follow the reading order. The course between places is unresolved."), muted, 13);
        if (record.horace() && tripOnMap(f.person, record.primary))
            keyNote(key.c_str(), tr(L"Stops 13 and 14 are unplaced. The date is a hypothesis."), muted, 13);
        if (printing) {
            for (int slot = 0; slot < int(record.trips.size()); ++slot)
                if (int i = record.orderedTrip(slot); tripOnMap(f.person, i))
                    para(tr(record.trips[i].citation), muted, 12);
            para(L"Pleiades · CC BY 3.0", muted, 12);
            if (showPersonRoutes && record.account == Gazetteer::PersonRecord::MoralLetters && tripOnMap(f.person, 0))
                para(L"Crypta Neapolitana · Pleiades 2160179 · © OpenStreetMap contributors", muted, 12);
            if (showPersonRoutes && record.usesRoads())
                para(tr(L"Itiner-e · de Soto et al. · CC BY 4.0"), muted, 12);
        }
    }
}
