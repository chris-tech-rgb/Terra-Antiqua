// A second drawer with its own history and scroll. Only Locate updates the globe.
enum {
    BookEdit = 7,
    BookToggle = 50000,
    BookBack,
    BookForward,
    BookClose,
    BookSearch,
    BookClear,
    BookIndex,
    BookAll,
    BookLocate,
    BookScroll,
    BookProfile,
    BookEarlier,
    BookLater,
    BookHarbour,
    BookParent,
    BookPlan,
    BookTravel,
    BookTravelLater,
    BookDesert99,
    BookDesert100,
    BookDesert101,
    BookDeltaMap,
    BookSoilMap,
    BookSoilDepth,
    BookSoilHeight,
    BookWorkList = 50026,
    BookPhase = 50030,
    BookCategory = 50100,
    BookGroup = 50200,
    BookWaterwork = 50300,
    BookRouteChoice = 50350,
    BookRouteDetail = 50380,
    BookRouteLinks,
    BookExternal = 51000,
    BookEntry = 100000
};
struct PageState {
    int id = -1; // -1 index, -2 catalogue, -3 candidates
    int category = -1;
    float scroll = 0;
    Str query;
    vector<int> candidates;
    int branch = 0;
    int roadId = -1, roadPickYear = 0;
    bool soilHeight = false;
};
PageState pageState;
vector<PageState> previousPages, nextPages;
int locatedSite = -1;
bool locatorDrawn = false;
bool bookOpen = false, bookSelectAll = false;
float bookMax = 0, bookY = 0, bookView = 0, bookDrag = 0;
vector<Str> bookActions;
vector<int> bookRows, categories, alphabet;
array<int, Gazetteer::CategoryCount> totals{};
map<int, vector<int>> surveyNeighbors;
float bookX() const {
    return W - panelW - 20;
}
Str entryTitle(int id) const {
    return Gazetteer::title(directory.all[id]);
}
static Str sortText(Str s) {
    // Windows zh-CN uses the Simplified Chinese pronunciation order.
    const wchar_t* lang = chinese ? L"zh-CN" : L"en-US";
    auto flags = LCMAP_SORTKEY | NORM_IGNORECASE | NORM_IGNORENONSPACE | NORM_IGNOREWIDTH;
    int size = LCMapStringEx(lang, flags, s.c_str(), -1, nullptr, 0, nullptr, nullptr, 0);
    if (!size)
        return lower(s);
    Str key((size + 1) / 2, 0);
    LCMapStringEx(lang, flags, s.c_str(), -1, key.data(), size, nullptr, nullptr, 0);
    auto bytes = reinterpret_cast<const unsigned char*>(key.data());
    return Str(bytes, bytes + size);
}
#include "catalogue_tree.h"
void groupDirectory() {
    catalogTree();
    auto& items = directory.all;
    totals.fill(0);
    categories.clear();
    alphabet.clear();
    vector<Str> keys;
    keys.reserve(items.size());
    for (int i = 0; i < int(items.size()); ++i) {
        auto& e = items[i];
        ++totals.at(e.category);
        bool empty = e.en.empty() || e.en.starts_with(L"Unnamed ");
        keys.push_back(empty ? Str(1, wchar_t(0xffff)) + e.key : sortText(entryTitle(i)));
        alphabet.push_back(i);
    }
    sort(alphabet.begin(), alphabet.end(), [&](int i, int j) {
        if (keys[i] != keys[j])
            return keys[i] < keys[j];
        if (items[i].region != items[j].region)
            return items[i].region < items[j].region;
        return items[i].key < items[j].key;
    });
    for (int j = 0; j < int(totals.size()); ++j)
        if (totals[j])
            categories.push_back(j);
    sort(categories.begin(), categories.end(),
         [](int a, int b) { return sortText(Gazetteer::kind(a)) < sortText(Gazetteer::kind(b)); });
    rebuildBook();
}
void rebuildBook() {
    bookRows.clear();
    if (pageState.id == -3) {
        auto ids = pageState.candidates;
        sort(ids.begin(), ids.end());
        for (int i : alphabet)
            if (binary_search(ids.begin(), ids.end(), i))
                bookRows.push_back(i);
        return;
    }
    if (pageState.id != -2)
        return;
    Str term = Gazetteer::fold(pageState.query);
    for (int i : alphabet) {
        auto& e = directory.all[i];
        if (pageState.category >= 0 && facets[i] != pageState.category)
            continue;
        if (term.empty() || e.words.find(term) != Str::npos)
            bookRows.push_back(i);
    }
}
void updateSearch() {
    bookSelectAll = false;
    pageState.id = -2;
    pageState.scroll = 0;
    pageState.candidates.clear();
    nextPages.clear();
    rebuildBook();
}
void navigate(PageState dest, bool remember = true) {
    locatedSite = -1;
    if (remember) {
        if (previousPages.size() >= 128)
            previousPages.erase(previousPages.begin());
        previousPages.push_back(pageState);
        nextPages.clear();
    }
    bookOpen = true;
    pageState = std::move(dest);
    edit = 0;
    bookSelectAll = false;
    bookMax = 0;
    hot = 0;
    rebuildBook();
}
void bookArticle(int id) {
    if (id < 0 || id >= int(directory.all.size()))
        return;
    if (bookOpen && pageState.id == id)
        return;
    PageState dest;
    dest.id = id;
    navigate(dest);
}
void bookTravel(bool back) {
    auto& from = back ? previousPages : nextPages;
    auto& to = back ? nextPages : previousPages;
    if (from.empty())
        return;
    to.push_back(pageState);
    auto dest = from.back();
    from.pop_back();
    navigate(dest, false);
}
bool bookPick(double x, double y, int explicitId = -1, vector<int>* candidates = nullptr) {
    double mpp = state.camera.dist * 2 * gfx.camera.angle / max(1, gfx.height);
    auto found = directory.nearby(x, y, clamp(mpp * 7.5, 45., 65000.));
    auto append = [&](int i) {
        if (i >= 0 && std::find(found.begin(), found.end(), i) == found.end())
            found.push_back(i);
    };
    // Exclude an axis replaced by the selected edition in this area.
    erase_if(found, [&](int n) {
        if (directory.all[n].referenceName)
            return true;
        if (directory.all[n].category == 2) {
            int water = 0;
            gfx.heightAt(x, y, -1, &water);
            if (water != 2)
                return true;
            double z;
            int slot = gfx.lakeAt(x, y, z);
            if (slot >= 0 && !gfx.historicalLakes[slot].feature.empty() &&
                gfx.historicalLakes[slot].feature != directory.all[n].key)
                return true;
        }
        if (directory.all[n].category != 3)
            return false;
        // The immutable index can contain superseded or decommissioned
        // traces. Resolve routed rivers from the active segment set below.
        if (!directory.river.empty() &&
            find(directory.river.begin(), directory.river.end(), n) != directory.river.end())
            return true;
        for (int i : gfx.currentPhases) {
            auto& p = gfx.phases[i];
            if (!p.mask.empty() && p.box.contains(x, y) && p.mask[p.box.index(x, y, p.w, p.h)] &&
                std::find(p.affected.begin(), p.affected.end(), directory.all[n].key) != p.affected.end())
                return true;
        }
        return false;
    });
    // An actual displayed channel can be wider than the line index. Include the
    // GPU input segments after rounding, never unmapped gaps or hidden traces.
    if (gfx.drainageVisible() && !state.direct && state.camera.dist < 5200000 && !directory.river.empty()) {
        double cosY = max(.03, cos(y * Rad)), dy = (mpp * 8 + 2200) / 111195.;
        for (const auto& s : gfx.drainage) {
            if (!s.reach || s.reach > directory.river.size() || min(s.y, s.b) > y + dy ||
                max(s.y, s.b) < y - dy)
                continue;
            if (gfx.superseded(s, x, y))
                continue;
            double ax = remainder(s.x - x, 360.) * cosY, ay = s.y - y, dx = (s.a - s.x) * cosY, b = s.b - s.y;
            double u = clamp(-(ax * dx + ay * b) / max(1.e-14, dx * dx + b * b), 0., 1.);
            if (hypot(ax + dx * u, ay + b * u) * 111195. < mpp * 6 + .6 * lerp(s.startWidth, s.endWidth, u))
                append(directory.river[s.reach - 1]);
        }
    }
    for (int i = directory.physical; i < int(directory.all.size()); ++i) {
        auto& e = directory.all[i];
        if (e.category >= 17)
            continue;
        if (e.category == 3 && find(directory.river.begin(), directory.river.end(), i) != directory.river.end())
            continue;
        if (e.category == 15 && (!portNames || !directory.portVisible(e, state.year)))
            continue;
        if (e.category == 2) {
            double z;
            auto lake = gfx.lakeAt(x, y, z);
            if (lake < 0 || gfx.historicalLakes[lake].exposed || z > gfx.historicalLakes[lake].level + .001)
                continue;
        }
        if (separation(x, y, e.x, e.y) < clamp(8 * mpp, 55., 65000.))
            append(i);
    }
    if ((physicalVisible() && platesOn) || oceanBits || state.material == 8) {
        double tol = clamp(8 * mpp, 55., 65000.);
        for (auto& obj : directory.offshore) {
            auto& item = directory.all[obj.id];
            bool plate = item.category >= 28;
            if (plate ? !physicalVisible() || !platesOn : (!oceanEnabled(item.category) && state.material != 8))
                continue;
            if ((!plate && separation(x, y, item.x, item.y) < tol) ||
                Gazetteer::containsWaterFeature(obj, x, y, tol))
                append(obj.id);
        }
    }
    if (explicitId >= 0) {
        append(explicitId);
        stable_sort(found.begin(), found.end(),
                    [&](int a, int b) { return a == explicitId && b != explicitId; });
    }
    if (gfx.drainageVisible() && !state.direct && state.camera.dist < 5200000)
        for (int i : gfx.currentPhases) {
            auto& phase = gfx.phases[i];
            for (auto& s : phase.links) {
                double metric = max(.05, cos(y * Rad));
                double a = (s.x - x) * metric, b = s.y - y, u = (s.a - s.x) * metric, v = s.b - s.y;
                double f = clamp(-(a * u + b * v) / max(1e-12, u * u + v * v), 0., 1.);
                if (hypot(a + u * f, b + v * f) * 111195. < 6 * mpp + s.startWidth * .6) {
                    int change = directory.find(L"change-" + phase.id);
                    append(change);
                    // A branch in a shared belt cannot identify one of several named rivers.
                    if (change >= 0) {
                        int single = -1;
                        for (int linked : directory.all[change].related) {
                            if (directory.all[linked].category != 3)
                                continue;
                            if (single >= 0) {
                                single = -1;
                                break;
                            }
                            single = linked;
                        }
                        append(single);
                    }
                    break;
                }
            }
        }
    double bedZ = 0;
    int lake = gfx.lakeAt(x, y, bedZ);
    if (lake >= 0) {
        int change = directory.find(L"change-" + gfx.historicalLakes[lake].id);
        append(change);
        auto& stage = gfx.historicalLakes[lake];
        if (!stage.exposed && bedZ <= stage.level + .001)
            append(directory.find(stage.feature));
        if (change >= 0)
            for (int linked : directory.all[change].related)
                if (directory.all[linked].category == 2 || directory.all[linked].category == 8 ||
                    directory.all[linked].category == 15)
                    append(linked);
    }
    // A dated surface can contribute related records after the spatial lookup.
    // Apply drawing gates here too, including at a harbour basin and on a lake.
    erase_if(found, [&](int i) {
        auto& e = directory.all[i];
        if (e.category == 15)
            return !humanVisible() || !portNames || !directory.portVisible(e, state.year);
        if (e.category == 12)
            return !humanVisible() || !waterworkNames || !directory.showWork(i, state.year);
        if (e.category == 28 || e.category == 29)
            return !physicalVisible() || !platesOn;
        return e.category == 3 && !gfx.drainageVisible() && i != explicitId;
    });
    if (candidates) {
        *candidates = std::move(found);
        return !candidates->empty();
    }
    if (found.empty())
        return false;
    if (found.size() == 1) {
        bookArticle(found.front());
        return true;
    }
    PageState pick;
    pick.id = -3;
    pick.candidates = found;
    navigate(pick);
    if (explicitId >= 0)
        bookArticle(explicitId);
    return true;
}
void bookPin() {
    locatorDrawn = false;
    if (locatedSite >= 0) {
        if (!bookOpen || pageState.id != locatedSite) {
            locatedSite = -1;
        } else {
            auto& e = directory.all[locatedSite];
            if (e.hasLocator()) {
                float x, y;
                if (!hidden && !printing && gfx.camera.project(e.x, e.y, gfx.heightAt(e.x, e.y) * state.gain, x, y)) {
                    x /= scale;
                    y /= scale;
                    if (x > 14 && x < bookX() - 14 && y > 70 && y < H - 90) {
                        dot(x, y, 10, base, false, .90f);
                        dot(x, y, 7, mint, true);
                        dot(x, y, 2.5f, mint);
                        for (float s : {-1.f, 1.f}) {
                            line(x + 7 * s, y, x + 14 * s, y, mint, 1.6f);
                            line(x, y + 7 * s, x, y + 14 * s, mint, 1.6f);
                        }
                        locatorDrawn = true;
                    }
                }
            } else if (abs(remainder(state.camera.x - e.x, 360.)) > .00001 || abs(state.camera.y - e.y) > .00001)
                locatedSite = -1;
            else if (find(shownSites.begin(), shownSites.end(), locatedSite) == shownSites.end()) {
                auto& site = directory.settlements.at(e.sourceRow);
                auto p = site.at(state.year);
                const wchar_t* why = !p                                    ? L"Outside displayed phases"
                                     : !humanVisible()                     ? L"Human overlays hidden"
                                     : !settlementDisplay                  ? L"Settlement layer off"
                                     : !(settlementMask & (1u << p->type)) ? L"Type filtered"
                                                                           : L"Locator only";
                float u, v;
                if (gfx.camera.project(e.x, e.y, gfx.heightAt(e.x, e.y) * state.gain, u, v)) {
                    u /= scale;
                    v /= scale;
                    auto neutral = 0xd9e9f1;
                    dot(u, v, 10, base, false, .87f);
                    dot(u, v, 7, neutral, true);
                    for (float s : {-1.f, 1.f}) {
                        line(u + 4 * s, v, u + 14 * s, v, neutral, 1.6f);
                        line(u, v + 4 * s, u, v + 14 * s, neutral, 1.6f);
                    }
                    auto title = tr(L"Site locator");
                    auto note = tr(why);
                    float left = panel == Closed ? 12.f : panelX + panelW + 4;
                    float right = bookX() - 114;
                    float w = min(max(cueWidth(note, 13), cueWidth(title, 13)) + 26, right - left);
                    float x = clamp(u - w / 2, left, max(left, right - w)), y = v + 23;
                    box(x, y, w, 51, 9, base, .96f, true);
                    text(title, x + 5, y + 4, w - 10, 21, 13, neutral, 600, true);
                    text(note, x + 5, y + 24, w - 10, 22, 13, white, 400, true);
                    locatorDrawn = true;
                }
            }
        }
    }
    if (!bookOpen || pageState.id < 0)
        return;
    auto& e = directory.all[pageState.id];
    if (e.category == 10 || ((e.category == 11 || e.category == 16) && (!evidenceNames() || state.direct)))
        return; // Site pins own the date and sample filters on the Evidence map.
    if (e.category >= 17 || e.category == 15 || e.category == 3 || e.category == 2 ||
        e.category == 12)
        return;
    float u, v;
    if (!gfx.camera.project(e.x, e.y, gfx.heightAt(e.x, e.y) * state.gain, u, v))
        return;
    u /= scale;
    v /= scale;
    if (u > bookX() - 5 || v < 70 || v > H - 90 || (panel != Closed && u < panelX + panelW + 5))
        return;
    dot(u, v, 10, 0x071523, true);
    dot(u, v, 9, gold, true);
    dot(u, v, 2.5f, gold);
}
void bookBar() {
    float grip = max(29.f, bookView * bookView / max(1.f, bookView + bookMax));
    pageState.scroll = bookMax * clamp((my - bookY - bookDrag) / max(1.f, bookView - grip), 0.f, 1.f);
}
void bookAction(int id) {
    if (id >= BookEntry) {
        bookArticle(id - BookEntry);
        return;
    }
    if (id >= BookExternal) {
        int k = id - BookExternal;
        if (k < int(bookActions.size())) {
            auto u = bookActions[k];
            if (u.starts_with(L"https://") || u.starts_with(L"http://"))
                ShellExecuteW(gfx.hwnd, L"open", u.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        return;
    }
    edit = 0;
    bookSelectAll = false;
    if (id == BookToggle || id == BookClose) {
        locatedSite = -1;
        bookOpen = id == BookToggle && !bookOpen;
        return;
    }
    if (id == BookBack || id == BookForward) {
        bookTravel(id == BookBack);
        return;
    }
    if (id == BookScroll) {
        drag = 4;
        float grip = max(29.f, bookView * bookView / max(1.f, bookView + bookMax));
        float offset = my - bookY - pageState.scroll / max(1.f, bookMax) * (bookView - grip);
        bookDrag = offset >= 0 && offset < grip ? offset : grip * .5f;
        bookBar();
        return;
    }
    if (id == BookIndex) {
        PageState p;
        if (pageState.id == -2)
            p.query = pageState.query;
        navigate(p);
        return;
    }
    if (id == BookParent) {
        moveUpDirectory();
        return;
    }
    if (id >= BookGroup && id < BookGroup + BranchCount) {
        PageState next;
        next.branch = id - BookGroup;
        if (pageState.id == -1 || pageState.id == -2)
            next.query = pageState.query;
        navigate(next);
        return;
    }
    if (id == BookWorkList) {
        PageState list;
        list.id = -2;
        list.category = 12;
        navigate(list);
        return;
    }
    if (id == BookAll || (id >= BookCategory && id < BookCategory + FacetCount)) {
        PageState next;
        next.id = -2;
        next.category = id == BookAll ? -1 : id - BookCategory;
        if (pageState.id == -2 || pageState.id == -1)
            next.query = pageState.query;
        navigate(next);
        return;
    }
    if (id == BookSearch || id == BookClear) {
        if (pageState.id != -2) {
            PageState next;
            next.id = -2;
            next.query = pageState.query;
            navigate(next);
        }
        if (id == BookClear) {
            pageState.query.clear();
            updateSearch();
        }
        edit = BookEdit;
        return;
    }
    if ((id == BookEarlier || id == BookLater) && pageState.id >= 0) {
        auto& e = directory.all[pageState.id];
        if (e.category != 14)
            return;
        auto& a = directory.changes[e.sourceRow];
        auto& date = a[id == BookEarlier ? 5 : 6];
        if (!date.empty()) {
            state.playing = false;
            state.direct = false;
            if (physicalVisible())
                gfx.showDrainage = true;
            state.camera = {e.x, e.y, stod(a[4]), 0, 0};
            state.camera.bound();
            state.changeYear(stoi(date));
            state.gain = 1;
            if (a[15] == L"tyre" || a[15] == L"tyre-old")
                state.variant = a[15] == L"tyre-old" ? 1 : 0;
            if (a[15] == L"nile" || a[15] == L"canopic")
                state.material = 2;
        }
        return;
    }
    if (id == BookRouteLinks) {
        pageState.scroll = clamp(routeLinkOffset - 4.f, 0.f, bookMax);
        return;
    }
    if (id >= BookRouteChoice && id < BookRouteChoice + 25) {
        auto it = directory.hellenicGroups.find(pageState.id);
        const int choice = id - BookRouteChoice;
        if (it != directory.hellenicGroups.end() && !it->second.alternatives.empty() &&
            choice <= int(it->second.alternatives.size()))
            pageState.roadId = it->second.firstLeg(choice);
        return;
    }
    if ((id == BookLocate || (id >= BookWaterwork && id < BookWaterwork + Gazetteer::MaxWorkPhases)) &&
        directory.waterworkSites.contains(pageState.id)) {
        auto& item = directory.all[pageState.id];
        if (id != BookLocate) {
            const auto& phases = directory.waterworkSites.at(pageState.id).phases;
            const int index = id - BookWaterwork;
            if (index >= int(phases.size())) return;
            state.playing = false;
            state.changeYear(phases[index].first);
        }
        waterworkNames = true;
        revealGroup(HumanGroup);
        state.camera = fitJourney({item.x, item.y, item.x, item.y}, 55000.);
        state.camera.bound();
        return;
    }
    if (id == BookHarbour && pageState.id >= 0) {
        auto& item = directory.all[pageState.id];
        if (item.category != 15)
            return;
        auto& p = directory.ports[item.sourceRow];
        state.playing = false;
        state.changeYear(fromIndex((yearIndex(stoi(p[3])) + yearIndex(stoi(p[4]))) / 2));
        portNames = true;
        revealGroup(HumanGroup);
        state.camera = {item.x, item.y,
                        item.source == L"basin"  ? NearDistance
                        : item.source == L"area" ? 54000.
                                                 : 18500.,
                        0, 0};
        state.camera.bound();
        return;
    }
    const bool compareDesert = id >= BookDesert99 && id <= BookDesert101;
    const bool detail = id == BookRouteDetail;
    if (detail && (!directory.hellenicGroups.contains(pageState.id) ||
                   directory.hellenicGroups.at(pageState.id).detailLabel.empty()))
        return;
    if ((id == BookTravel || id == BookTravelLater || detail || compareDesert) && pageState.id >= 0) {
        int n = pageState.id;
        if (compareDesert && !hasDesertComparison(n))
            return;
        if (n == directory.voyage || directory.seaRecords.contains(n)) {
            viewSea(n);
            return;
        }
        if (directory.hellenicGroups.contains(n)) {
            const auto& study = directory.hellenicGroups.at(n);
            const bool model = study.modelled() || n == directory.modelIndex;
            if (model) modelledRoads = true;
            else (study.eastern ? showEastern : showHellenistic) = true;
            if (state.material != State::Roads) roadDisplay = true;
            state.mapValues[State::Roads][0] = 0;
            if (!model) {
                if (!study.first || id == BookTravelLater || detail)
                    networkReference = true;
                else
                    state.changeYear(study.first);
            }
            if (detail && waterInset(directory.all[n].key) >= 0) revealLakeFigure();
            Box frame = detail ? study.detailBounds : study.bounds;
            if (model && id == BookTravelLater) {
                // Context is an explicit choice. It never supplies a date to the model.
                // Enable the catalogue that actually holds the approaches.
                bool eastern = n == directory.modelIndex, hellenic = eastern;
                for (int linked : directory.all[n].related) {
                    const auto it = directory.hellenicGroups.find(linked);
                    if (it == directory.hellenicGroups.end()) continue;
                    const auto& source = it->second;
                    if (source.kind.empty() || source.modelled()) continue;
                    (source.eastern ? eastern : hellenic) = true;
                }
                if (hellenic) showHellenistic = true;
                if (eastern || !hellenic) showEastern = true;
                networkReference = true;
                if (study.modelled()) {
                    const double pad = .45 * max(frame.e - frame.w, frame.n - frame.s);
                    frame.w -= pad; frame.e += pad;
                    frame.s -= pad; frame.n += pad;
                }
            }
            state.camera = fitJourney(frame, study.eastern && !study.kind.empty() ? NearDistance : 22000.);
        } else if (directory.roadStudies.contains(n)) {
            showItiner = true;
            const auto& study = directory.roadStudies.at(n);
            int year = compareDesert ? 99 + (id - BookDesert99) : id == BookTravelLater ? study.later : study.earlier;
            viewRoadStudy(n, year, !compareDesert);
        } else if (n == directory.appia || n == directory.desertRoad) {
            showItiner = true;
            const bool appia = n == directory.appia;
            state.changeYear(id == BookTravelLater ? (appia ? 334 : 150) : -100);
            if (state.material != State::Roads)
                roadDisplay = true;
            if (appia)
                singleDateRoads = networkReference = true;
            state.mapValues[State::Roads][0] = 0;
            state.camera = appia ? Pose{13.84, 41.82, 385000., 0, 0} : Pose{33.88, 26.28, 325000., 0, 0};
        } else
            return;
        if (state.material != State::Roads)
            revealGroup(HumanGroup);
        transportSaved = saveTransport();
        state.playing = false;
        state.camera.bound();
        return;
    }
    if ((id == BookPlan || (id >= BookPhase && id < BookCategory)) && pageState.id >= 0) {
        const auto& e = directory.all[pageState.id];
        if (e.category != Gazetteer::Settlement)
            return;
        const auto& site = directory.settlements.at(e.sourceRow);
        bool plan = id == BookPlan;
        if (plan && (e.key != L"settlement-pompeii" || directory.blocks.empty()))
            return;
        if (plan && sitePlanActive()) {
            settlementPlans = false;
            siteSettingSaved = saveSettlements();
            return;
        }
        const int phase = id - BookPhase - 1;
        const auto* p = plan ? site.at(79) : id == BookPhase ? &site.preferred(state.year) :
                (phase >= 0 && phase < int(site.phases.size()) ? &site.phases[phase] : nullptr);
        if (!p)
            return;
        revealGroup(HumanGroup);
        settlementDisplay = true;
        settlementMask |= 1u << p->type;
        if (plan)
            settlementPlans = true;
        siteSettingSaved = saveSettlements();
        state.playing = false;
        if (id != BookPhase || !site.at(state.year)) state.changeYear(p->sample);
        locatedSite = pageState.id;
        state.camera = {e.x, e.y, plan ? NearDistance : 48000., 0, 0};
        state.camera.bound();
        return;
    }
    if ((id == BookSoilHeight || id == BookSoilDepth) && pageState.id == directory.find(sarnoStudy)) {
        pageState.soilHeight = id == BookSoilHeight;
        return;
    }
    if ((id == BookDeltaMap || id == BookSoilMap || id == BookLocate) && pageState.id >= 0) {
        const auto& e = directory.all[pageState.id];
        bool soil = e.key.starts_with(L"site-sarno-");
        bool core = soil || e.key.starts_with(L"site-tiber-");
        if ((id == BookDeltaMap && (e.key == deltaStudy || e.key == L"feature-tiber-mouth")) ||
            (id == BookSoilMap && e.key == sarnoStudy) || (id == BookLocate && core)) {
            // This explicit comparison opens the sample map at the user's
            // year, including out-of-range cores as muted reference points.
            open(Closed);
            if (id == BookDeltaMap && deltaChartOffset + 169 > pageState.scroll + bookView)
                pageState.scroll = clamp(deltaChartOffset - 39.f, 0.f, bookMax);
            state.material = 3;
            filter = false;
            reading = -1;
            state.selected = core ? byId.at(e.source) : -1;
            Box bounds{180, 90, -180, -90};
            auto extend = [&](const auto& sample) {
                if (core && e.source != sample.id) return;
                bounds.w = min(bounds.w, sample.lon);
                bounds.e = max(bounds.e, sample.lon);
                bounds.s = min(bounds.s, sample.lat);
                bounds.n = max(bounds.n, sample.lat);
            };
            if (soil || id == BookSoilMap) {
                for (const auto& sample : sarnoSoils) extend(sample);
            } else {
                for (const auto& sample : deltaCores) extend(sample);
            }
            state.camera = fitJourney(bounds, NearDistance);
            state.camera.bound();
            return;
        }
    }
    if (id == BookLocate && pageState.id >= 0) {
        auto& e = directory.all[pageState.id];
        if (waterInset(e.key) >= 0) revealLakeFigure();
        if (e.subject == Gazetteer::ReferenceType::Rivers && directory.riverContext.contains(pageState.id)) {
            for (const auto& river : directory.guideRivers)
                if (river.article == pageState.id) {
                    state.camera = fitJourney(river.bounds,42000.);
                    state.camera.bound();
                    if (!gfx.drainageVisible()) action(RiverVisibility);
                    return;
                }
        }
        if (e.hasLocator()) {
            locatedSite = pageState.id;
            state.camera = fitJourney({e.x, e.y, e.x, e.y}, 42000.);
            state.camera.bound();
            return;
        }
        if (e.directoryOnly())
            return;
        if (e.category >= 17 && e.category < 28)
            oceanBits |= 1u << (e.category - 17);
        if (physicalVisible() && e.category >= 28 && e.category <= 29)
            platesOn = plateText = true;
        if (humanVisible() && e.category == 15)
            portNames = true;
        if (e.category == Gazetteer::Settlement)
            locatedSite = pageState.id;
        state.camera.x = e.x;
        state.camera.y = e.y;
        state.camera.dist = clamp(state.camera.dist, NearDistance,
                                  e.category == Gazetteer::Settlement ? 68000.
                                  : e.category >= 28                  ? 4900000.
                                  : e.category == 17                  ? 1650000.
                                  : e.category == 15                  ? 24000.
                                  : e.category == 0                   ? 2250000.
                                  : e.category == 3                   ? 145000.
                                                                      : 320000.);
        state.camera.bound();
    }
    if (id == BookProfile && pageState.id >= 0 && !directory.all[pageState.id].directoryOnly()) {
        auto& e = directory.all[pageState.id];
        gx = e.x;
        gy = e.y;
        open(Point);
    }
}
bool bookKey(int k, bool ctrl = false) {
    if (ctrl && k == 'F') {
        bookOpen = true;
        if (pageState.category >= 0 || pageState.branch)
            bookAction(BookAll);
        bookAction(BookSearch);
        rebuildBook();
        bookSelectAll = true;
        return true;
    }
    if (!bookOpen)
        return false;
    if (edit == BookEdit) {
        if (k == VK_F11)
            return false;
        if (k == VK_ESCAPE) {
            edit = 0;
            bookSelectAll = false;
            return true;
        }
        if (k == VK_RETURN) {
            if (!bookRows.empty())
                bookArticle(bookRows.front());
            return true;
        }
        if (k == VK_BACK || k == VK_DELETE) {
            if (bookSelectAll)
                pageState.query.clear();
            else if (!pageState.query.empty()) {
                auto c = pageState.query.back();
                pageState.query.pop_back();
                if (c >= 0xdc00 && c <= 0xdfff && !pageState.query.empty())
                    pageState.query.pop_back();
            }
            bookSelectAll = false;
            updateSearch();
            return true;
        }
        if (ctrl && k == 'A') {
            bookSelectAll = true;
            return true;
        }
        if (ctrl && k == 'V' && OpenClipboard(gfx.hwnd)) {
            auto h = GetClipboardData(CF_UNICODETEXT);
            if (h) {
                auto p = (const wchar_t*)GlobalLock(h);
                if (p) {
                    if (bookSelectAll)
                        pageState.query.clear();
                    bookSelectAll = false;
                    for (int i = 0; p[i] && pageState.query.size() < 100 && i < 256; i++)
                        if (p[i] >= 32)
                            pageState.query += p[i];
                    GlobalUnlock(h);
                    updateSearch();
                }
            }
            CloseClipboard();
            return true;
        }
        if (k != VK_PRIOR && k != VK_NEXT && !(ctrl && (k == VK_HOME || k == VK_END)))
            return true;
    }
    if (edit && edit != BookEdit)
        return false;
    if (k == VK_ESCAPE) {
        bookOpen = false;
        return true;
    }
    if (k == VK_NEXT || k == VK_PRIOR) {
        pageState.scroll = clamp(pageState.scroll + (k == VK_NEXT ? 1 : -1) * (bookView - 44), 0.f, bookMax);
        return true;
    }
    if (ctrl && (k == VK_HOME || k == VK_END)) {
        pageState.scroll = k == VK_HOME ? 0 : bookMax;
        return true;
    }
    if (k == VK_BACK) {
        bookTravel(true);
        return true;
    }
    return false;
}
#include "article.h"
struct BookCaption {
    Str value;
    float width = 0;
    bool editing = false;
    ComPtr<IDWriteTextLayout> layout;
} bookCaption;
void drawBookSearch(Str value, float x, float y, float width, unsigned colour) {
    // WM_CHAR can deliver a surrogate pair in two separate messages.
    if (!value.empty() && value.back() >= 0xd800 && value.back() <= 0xdbff)
        value.pop_back();
    bool editing = edit == BookEdit;
    auto& c = bookCaption;
    if (!c.layout || c.value != value || c.width != width || c.editing != editing) {
        auto style = font(14, 400);
        style->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        ComPtr<IDWriteTextLayout> layout;
        auto shape = [&](Str s) {
            if (editing)
                s += L'|';
            check(gfx.write->CreateTextLayout(s.c_str(), UINT(s.size()), style, width, 36,
                                              layout.ReleaseAndGetAddressOf()));
            DWRITE_TEXT_METRICS metrics{};
            check(layout->GetMetrics(&metrics));
            return metrics.widthIncludingTrailingWhitespace <= width - 2;
        };
        if (!shape(value)) {
            // Keep complete shaped clusters at the typing end when editing,
            // or at the start of the query when the field loses focus.
            vector<DWRITE_CLUSTER_METRICS> clusters(value.size() + 1);
            UINT32 count = 0;
            check(layout->GetClusterMetrics(clusters.data(), UINT32(clusters.size()), &count));
            vector<size_t> edges{0};
            for (UINT32 i = 0; i < count && edges.back() < value.size(); ++i)
                edges.push_back(min(value.size(), edges.back() + clusters[i].length));
            auto fit = [&](size_t cut) {
                return shape(editing ? L"\u2026" + value.substr(edges[cut])
                                     : value.substr(0, edges[edges.size() - 1 - cut]) + L"\u2026");
            };
            size_t lo = 1, hi = edges.size() - 1;
            while (lo < hi) {
                auto mid = (lo + hi) / 2;
                if (fit(mid))
                    hi = mid;
                else
                    lo = mid + 1;
            }
            fit(hi);
        }
        c = {std::move(value), width, editing, std::move(layout)};
    }
    gfx.canvas->DrawTextLayout(Point2F(x, y), c.layout.Get(), ink(colour), D2D1_DRAW_TEXT_OPTIONS_CLIP);
}
void bookDrawer() {
    float x = bookX(), y = panelY, h = H - y - 112, w = panelW;
    box(x, y, w, h, 15, base, .98f, true);
    hit(x, y, w, h, None);
    const float leftEdge = x + 17, rightEdge = x + w - 17;
    const float escWidth = cueWidth(L"Esc") + 8;
    glyph(BookBack, leftEdge, y + 10, 32, 32, L"\uE72B", tr(L"Back"), !previousPages.empty());
    glyph(BookForward, leftEdge + 37, y + 10, 32, 32, L"\uE72A", tr(L"Forward"), !nextPages.empty());
    const float browseX = leftEdge + 77, escX = rightEdge - 37 - escWidth;
    button(BookIndex, browseX, y + 10, escX - 8 - browseX, 32, tr(L"Browse by category"), pageState.id == -1,
           14, 600);
    if (closeRightKey())
        keycap(escX, y + 16.5f, escWidth, L"Esc", VK_ESCAPE);
    glyph(BookClose, rightEdge - 32, y + 10, 32, 32, L"\uE8BB", tr(L"Close"));
    y += 53;
    box(leftEdge, y, rightEdge - leftEdge, 36, 8, edit == BookEdit ? active : raised, 1, true);
    text(L"\uE721", leftEdge + 5, y, 26, 36, 14, mint, 1, true);
    const auto& term = pageState.query;
    const float clearX = rightEdge - 34, inputX = leftEdge + 37;
    drawBookSearch(term.empty() && edit != BookEdit
                       ? tr(pageState.id == -2 && pageState.category >= 0 ? L"Filter here  /  Ctrl+F for all"
                                                                          : L"Find a place or historical name")
                       : term,
                   inputX, y, (term.empty() ? rightEdge - 10 : clearX - 6) - inputX,
                   bookSelectAll  ? gold
                   : term.empty() ? muted
                                  : white);
    hit(leftEdge, y, (term.empty() ? rightEdge : clearX) - leftEdge, 36, BookSearch);
    if (!term.empty())
        glyph(BookClear, clearX, y + 2, 32, 32, L"\uE711", tr(L"Clear"));
    y += 48;
    float hintY = y - 6;
    y += 23;
    bookPath(x, y, w);
    if (pageState.id == -2 || pageState.id == -3) {
        Str name = pageState.id == -3       ? tr(L"At this location")
                   : pageState.category < 0 ? tr(L"All entries")
                                            : facetName(pageState.category);
        text(name + L"  ·  " + to_wstring(bookRows.size()), x + 21, y, w - 108, 27, 13, mint, 600);
        if (pageState.category >= 0)
            button(BookAll, x + w - 86, y, 68, 27, tr(L"All"), false, 13, 600, {}, true);
        y += 34;
    }
    clipTop = bookY = y;
    clipBottom = panelY + h - 12;
    bookView = clipBottom - clipTop;
    gfx.canvas->PushAxisAlignedClip(RectF(x + 6, y, x + w - 6, clipBottom), D2D1_ANTIALIAS_MODE_ALIASED);
    if (!bookRows.empty() && pageState.id <= -2)
        pageState.scroll = min(pageState.scroll,
                               max(0.f, listPitch(pageState.category) * float(bookRows.size()) - bookView + 4));
    articleTop = clipTop - pageState.scroll;
    auto item = [&](int action, const Str& name, int count) {
        button(action, x + 18, articleTop, w - 36, 35, L"", hot == action, 13, 600, {}, true);
        int size = 14;
        while (size > 11 && cueWidth(name, size) > w - 135)
            --size;
        paintCaption(name, x + 29, articleTop, w - 135, 35, size, white, false);
        text(to_wstring(count), x + w - 102, articleTop, 56, 35, 13, mint, 600, true);
        text(L"\uE76C", x + w - 48, articleTop, 22, 35, 10, muted, 1, true);
        articleTop += 41;
    };
    if (pageState.id == -1) {
        articleTop += 2;
        if (!pageState.branch) {
            item(BookAll, tr(L"All entries"), int(directory.all.size()));
            articleTop += 9;
        }
        for (int target : children[pageState.branch]) {
            if (target >= BookGroup)
                item(target, branchName(target - BookGroup), branchTotals[target - BookGroup]);
            else
                item(target, facetName(target - BookCategory), facetTotals[target - BookCategory]);
        }
        if (!pageState.branch)
            articleParagraph(
                tr(L"Unnamed features follow named entries. Coordinates refer to index locations."), muted, 13);
    } else if (pageState.id >= 0)
        renderArticle(pageState.id);
    else {
        if (bookRows.empty())
            articleParagraph(tr(L"No matches. Try another name or clear the filter."), muted);
        const float r = listPitch(pageState.category);
        int i = max(0, int(pageState.scroll / r));
        for (int j = i; j < int(bookRows.size()) && articleTop + r * j < clipBottom; ++j) {
            int id = bookRows[j];
            auto& e = directory.all[id];
            float yy = articleTop + r * j;
            if (hot == BookEntry + id)
                box(x + 13, yy, w - 29, r - 2, 7, raised);
            if (compactDirectoryList(pageState.category)) {
                text(entryTitle(id), x + 21, yy + 1, w - 45, 25, 15, white, 600);
                Str detail = chinese && !e.en.empty()
                                 ? e.en
                                 : (e.directoryOnly() ? tr(L"Directory only") : coordinate(e.x, e.y));
                text(detail, x + 21, yy + 26, w - 45, 20, 12, muted);
                line(x + 21, yy + r - 1, x + w - 21, yy + r - 1, stroke);
                hit(x + 13, yy, w - 29, r - 1, BookEntry + id, entryTitle(id));
                continue;
            }
            text(entryTitle(id), x + 21, yy + 3, w - 45, 26, 15, white, 600);
            Str categoryLine = e.category >= 17 && e.category < 30 ? tr(directory.offshore.at(e.sourceRow).type)
                                                                   : facetName(facets[id]);
            const bool separateLocation =
                e.region.empty() && !e.directoryOnly() && e.category != Gazetteer::Settlement;
            if (!e.directoryOnly() && !separateLocation)
                categoryLine += L"  ·  " + coordinate(e.x, e.y);
            text(categoryLine, x + 21, yy + 29, w - 45, 20, 12, mint);
            Str line3 = separateLocation ? coordinate(e.x, e.y) : tr(Gazetteer::bi(e.region));
            if (e.category == 10)
                line3 = records.at(byId.at(e.source)).region;
            if (e.category == Gazetteer::Settlement) {
                const auto& record = directory.settlements.at(e.sourceRow);
                const auto& period = record.preferred(state.year);
                line3 =
                    tr(L"Display window") + L"  ·  " + labelYear(period.start) + L" – " + labelYear(period.end);
                if (record.phases.size() > 1)
                    line3 += L"  …";
            }
            if (e.directoryOnly())
                line3 = chinese ? e.en : tr(L"Directory only");
            if (!term.empty())
                for (int index : e.testimony) {
                    auto& a = directory.names[index];
                    if (Gazetteer::fold(a[1] + L" " + a[2]).find(Gazetteer::fold(term)) != Str::npos) {
                        line3 =
                            bookDates(a[5], a[6]) + L"  ·  " + directory.paired(e, a[1].empty() ? a[2] : a[1]);
                        break;
                    }
                }
            if (!term.empty() && chinese) {
                Str q = Gazetteer::fold(term);
                for (int k : e.indexNames) {
                    auto& a = directory.indexNames[k];
                    if (a[1] == L"alias" && (Gazetteer::fold(a[3]).find(q) != Str::npos ||
                                             Gazetteer::fold(a[2]).find(q) != Str::npos)) {
                        line3 = directory.paired(e, a[2]);
                        break;
                    }
                    if (a[1] == L"variant" && Gazetteer::fold(a[3]).find(q) != Str::npos)
                        line3 = tr(L"Other index forms") + L"  ·  " + a[3];
                }
            }
            text(line3, x + 21, yy + 49, w - 45, 22, 12, muted);
            line(x + 21, yy + r - 1, x + w - 21, yy + r - 1, stroke);
            hit(x + 13, yy, w - 29, r - 1, BookEntry + id, entryTitle(id));
        }
        articleTop += r * bookRows.size();
    }
    gfx.canvas->PopAxisAlignedClip();
    bookMax = max(0.f, articleTop + pageState.scroll - clipBottom + 4);
    bookHints(x + 12, hintY, w - 24);
    if (pageState.scroll > bookMax) {
        pageState.scroll = bookMax;
        animating = true;
    }
    if (bookMax > 0) {
        float grip = max(29.f, bookView * bookView / (bookView + bookMax));
        box(x + w - 9, bookY + (bookView - grip) * pageState.scroll / bookMax, 4, grip, 2, pale, .82f);
        hit(x + w - 15, bookY, 14, bookView, BookScroll);
    }
    clipBottom = clipTop = 0;
}
