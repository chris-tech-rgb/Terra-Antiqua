// Inside UI. Browse facets are independent of map classes and label preferences.
// Stable source IDs, never the localized title, disambiguate mixed source classes.
enum Branch {
    Root,
    Physical,
    Human,
    EvidenceSources,
    Changes,
    Drainage,
    Marine,
    TerrainForms,
    Offshore,
    Structure,
    Regional,
    MapConcepts,
    BranchCount
};
enum Facet {
    WorldRegions = Gazetteer::WorldRegion,
    Reservoirs = Gazetteer::CategoryCount,
    Reefs,
    Deltas,
    Wetlands,
    HydroClimate,
    LakeArchives,
    SeaArchives,
    EngineeredChange,
    RiverChange,
    LakeChange,
    IceChange,
    CoastChange,
    VolcanicChange,
    Waterfalls,
    Oceans,
    Straits,
    Isthmuses,
    Estuaries,
    PhysicalRegions,
    PolarReferences,
    OceanCurrents,
    LandGlaciers,
    Aquifers,
    ReferenceLocalities,
    SingleRoadNames,
    ReferenceRoadNames,
    NamedRoads,
    FacetCount
};
static Str branchName(int id) {
    static constexpr const wchar_t* titles[] = {
        L"Browse by category", L"Physical geography", L"Human geography",    L"Evidence & sources",
        L"Geographic changes", L"Water systems",      L"Seas and coasts",    L"Landforms",
        L"Seafloor relief",    L"Tectonic setting",   L"Regional geography", L"Map key guide"};
    return tr(titles[id]);
}
static int branchParent(int id) {
    return id >= Drainage && id <= Structure ? Physical : Root;
}
static int parentOfFacet(int k) {
    if (k >= Gazetteer::KeyRelief && k <= Gazetteer::KeyEvidence)
        return MapConcepts;
    switch (k) {
    case WorldRegions:
        return Regional;
    case PolarReferences:
    case LandGlaciers:
    case PhysicalRegions:
        return TerrainForms;
    case Aquifers:
    case 2:
    case 3:
    case Waterfalls:
    case Deltas:
    case Wetlands:
        return Drainage;
    case 0:
    case 1:
    case 4:
    case 5:
    case Reefs:
    case OceanCurrents:
    case Oceans:
    case Straits:
    case Estuaries:
    case Isthmuses:
        return Marine;
    case 12:
    case 15:
    case SingleRoadNames:
    case ReferenceRoadNames:
    case NamedRoads:
    case Gazetteer::Road:
    case Gazetteer::Voyage:
    case Gazetteer::Settlement:
    case Gazetteer::Person:
    case ReferenceLocalities:
    case Reservoirs:
        return Human;
    case 10:
    case 11:
    case 16:
    case HydroClimate:
    case LakeArchives:
    case SeaArchives:
        return EvidenceSources;
    case 28:
    case 29:
        return Structure;
    case 14:
        return Changes;
    default:
        if (k >= EngineeredChange)
            return Changes;
        return k >= 17 && k <= 27 ? Offshore : TerrainForms;
    }
}
static Str facetName(int k) {
    if (k == NamedRoads)
        return tr(L"Roads by name");
    if (k == SingleRoadNames)
        return tr(L"Road index · one date limit");
    if (k == ReferenceRoadNames)
        return tr(L"Road index · undated");
    if(k==ReferenceLocalities) return tr(L"Reference localities");
    if (k == PolarReferences)
        return tr(L"Poles and parallels");
    if (k == OceanCurrents)
        return tr(L"Ocean currents");
    if (k == Aquifers)
        return tr(L"Aquifers");
    if (k == LandGlaciers)
        return tr(L"Glaciers");
    if (k == PhysicalRegions)
        return tr(L"Physical regions");
    if (k == 2)
        return tr(L"Lakes and lake basins");
    if (k == 30)
        return tr(L"Mainlands");
    if (k == 0)
        return tr(L"Seas");
    if (k == 1)
        return tr(L"Bays, fjords and inlets");
    if (k == 5)
        return tr(L"Peninsulas, coasts and capes");
    if (k == Oceans)
        return tr(L"Oceans");
    if (k == Straits)
        return tr(L"Straits and passages");
    if (k == Estuaries)
        return tr(L"Estuaries and lagoons");
    if (k == Isthmuses)
        return tr(L"Isthmuses");
    if (k == 9)
        return tr(L"Deserts and landscapes");
    if (k == 10)
        return tr(L"Field sites");
    if (k == 14)
        return tr(L"Landscape transitions");
    if (k == 11)
        return tr(L"Water studies");
    if (k == 3)
        return tr(L"Rivers");
    if (k < Reservoirs)
        return Gazetteer::kind(k);
    static constexpr const wchar_t* names[] = {L"Reservoirs",
                                               L"Reefs and shoals",
                                               L"Deltas",
                                               L"Wetlands and lake districts",
                                               L"Hydroclimate records",
                                               L"Lake records",
                                               L"Sea level and corals",
                                               L"Waterworks and harbours",
                                               L"Rivers and floodplains",
                                               L"Lakes and lake beds",
                                               L"Glaciers and ice shelves",
                                               L"Coasts and lagoons",
                                               L"Volcanic landforms",
                                               L"Waterfalls"};
    return tr(names[k - Reservoirs]);
}
static int facetOf(const Gazetteer::Entry& e) {
    if (e.category == Gazetteer::Road) {
        if (e.key.starts_with(L"road-named-"))
            return NamedRoads;
        if (e.key.starts_with(L"road-limit-"))
            return SingleRoadNames;
        if (e.key.starts_with(L"road-reference-"))
            return ReferenceRoadNames;
    }
    const auto& id = e.key;
    if (e.category == Gazetteer::GeographicReference) {
        using R = Gazetteer::ReferenceType;
        switch (e.subject) {
        case R::Harbours:
            return 15;
        case R::Localities:
            return ReferenceLocalities;
        case R::Region:
            return PhysicalRegions;
        case R::Poles:
            return PolarReferences;
        case R::Currents:
            return OceanCurrents;
        case R::Glaciers:
            return LandGlaciers;
        case R::Lakes:
            return 2;
        case R::Rivers:
            return 3;
        case R::Valleys:
        case R::Basins:
            return 8;
        case R::Aquifers:
            return Aquifers;
        case R::Plateaus:
        case R::Plains:
            return 7;
        case R::Peninsulas:
        case R::Coasts:
            return 5;
        case R::Lagoons:
            return Estuaries;
        case R::Islands:
            return 4;
        case R::Straits:
            return Straits;
        case R::Bays:
            return 1;
        case R::Waterworks:
            return 12;
        case R::Deltas:
            return Deltas;
        case R::Mountains:
            return 6;
        case R::Deserts:
            return 9;
        }
    }
    // Cross-landform regions have one directory home. Preserve the underlying
    // index and map classes, including the catalogue-only Indian subcontinent.
    if (id == L"region-725" || id == L"region-736" || id == L"region-706" || id == L"region-319" ||
        id == L"region-682" || id == L"region-843" || id == L"region-686")
        return PhysicalRegions;
    if (e.category == 0 &&
        (id == L"marine-0" || id == L"marine-1" || id == L"marine-2" || id == L"marine-3" || id == L"marine-5"))
        return Oceans;
    if (e.category == 1 && (id == L"marine-203" || id == L"marine-85" || id == L"marine-228" ||
                            id == L"marine-254" || id == L"lake-1292" || id == L"lake-1293"))
        return Estuaries;
    if (e.category == 1 && id == L"marine-169")
        return 0;
    if (e.category == 5 && e.en.find(L"Isthmus") != Str::npos)
        return Isthmuses;
    if (e.category == 1 || e.category == 0) {
        static const vector<Str> passages = {L"marine-134", L"marine-192", L"marine-193", L"marine-210",
                                             L"marine-291", L"marine-139", L"marine-116"};
        if (e.en.find(L"Strait") != Str::npos || e.en.find(L"Passage") != Str::npos ||
            e.en.find(L"Channel") != Str::npos || find(passages.begin(), passages.end(), id) != passages.end())
            return Straits;
    }
    if (e.category == 2 && (id == L"water-sudarsana" || id == L"water-corriental"))
        return Reservoirs;
    if (e.category == 3 &&
        (id == L"point-104" || id == L"point-163" || id == L"point-177" || id == L"point-178"))
        return Waterfalls;
    if (e.category == 9) {
        if (id == L"marine-9" || id == L"region-885")
            return Reefs;
        if (id == L"region-358" || id == L"region-363" || id == L"region-641" || id == L"region-645")
            return Wetlands;
        if (id.size() == 10 &&
            ((id >= L"region-399" && id <= L"region-404") || (id >= L"region-582" && id <= L"region-587")))
            return Deltas;
    }
    if (e.category == 10) {
        if (id.starts_with(L"site-hydro") || id.starts_with(L"site-sahel-"))
            return HydroClimate;
        if (id.starts_with(L"site-lakes") || id.starts_with(L"site-paired"))
            return LakeArchives;
        if (id.starts_with(L"site-sea") || id.starts_with(L"site-coral-") || id.starts_with(L"site-vacchi-"))
            return SeaArchives;
    }
    if (e.category != 14)
        return e.category;
    if (id.starts_with(L"change-work-") || id == L"change-portus" || id == L"change-water-fucino")
        return EngineeredChange;
    const Str key = id.substr(id.starts_with(L"change-place-") ? 13 : id.starts_with(L"change-") ? 7 : 0);
    static const map<Str, int> subjects = [] {
        map<Str, int> out;
        auto assign = [&](int k, const wchar_t* ids) {
            wistringstream stream(ids);
            Str target;
            while (stream >> target)
                out[target] = k;
        };
        assign(IceChange, L"greenland chuya larsen-b ward-hunt hajeren");
        assign(VolcanicChange, L"kameni study-175.917--38.783-222");
        assign(RiverChange,
               L"yellow rhine ravenna pearl nile canopic bengal yangtze-sd kanto nakdong songhong mekong "
               L"syr-darya-delta muskegon kura-margin volga-margin "
               L"study-62.6-45.1--750 study-62.1718-45.2783-20 study-57.57339-42.30148-410 "
               L"study-89.330933-23.44477--700 study-89.884603-23.180806--760 study--89.9-29.9--1000 "
               L"study--90.8-29.8-400 study-30.26-31.34--500 study-30.97-31.2--100");
        assign(LakeChange, L"lop bodele longmu titicaca flevo toko teli edward-e965m dead-sea-sill "
                           L"balkhash-bka aral-regression blanca lop-early lop-core caspian "
                           L"study-59.5-45--150 study-13.64875-13.000722--1000 study-36.41--0.765-355 "
                           L"study-35.40833-31.34167-215 study-116.744-43.438-100");
        assign(CoastChange, L"baltic miletus tyre tyre-old mobile ephesus pharos bafa gilbert zhupai lohja "
                            L"kasmu westergo larsemann mussafah hasan-gholi rottnest keppel");
        return out;
    }();
    auto found = subjects.find(key);
    return found == subjects.end() ? 14 : found->second;
}
vector<int> facets;
array<int, FacetCount> facetTotals{};
array<int, BranchCount> branchTotals{};
array<vector<int>, BranchCount> children;
void catalogTree() {
    facets.clear();
    facetTotals.fill(0);
    branchTotals.fill(0);
    for (auto& list : children)
        list.clear();
    for (auto& e : directory.all) {
        int k = facetOf(e);
        facets.push_back(k);
        ++facetTotals[k];
        for (int b = parentOfFacet(k); b != Root; b = branchParent(b))
            ++branchTotals[b];
    }
    branchTotals[Root] = int(facets.size());
    for (int k = 0; k < FacetCount; ++k)
        if (facetTotals[k])
            children[parentOfFacet(k)].push_back(BookCategory + k);
    for (int b = 1; b < BranchCount; ++b)
        if (branchTotals[b])
            children[branchParent(b)].push_back(BookGroup + b);
    for (auto& list : children)
        sort(list.begin(), list.end(), [](int a, int b) {
            auto name = [](int id) {
                return sortText(id >= BookGroup ? branchName(id - BookGroup) : facetName(id - BookCategory));
            };
            Str first = name(a), second = name(b);
            return first == second ? a < b : first < second;
        });
}
int currentFacet() const {
    return pageState.id >= 0 ? facets[pageState.id] : pageState.category;
}
int currentBranch() const {
    int k = currentFacet();
    return k >= 0 ? parentOfFacet(k) : pageState.branch;
}
static bool compactDirectoryList(int category) {
    return (category >= Gazetteer::KeyRelief && category <= Gazetteer::KeyEvidence) || category == 30 ||
           category == WorldRegions || category == PhysicalRegions || category == Oceans;
}
static float listPitch(int category) {
    return compactDirectoryList(category) ? 50.f : 79.f;
}
void moveUpDirectory() {
    PageState next;
    int k = currentFacet();
    if (pageState.id >= 0) {
        next.id = -2;
        next.category = k;
        auto it = find(alphabet.begin(), alphabet.end(), pageState.id);
        next.scroll =
            listPitch(k) * float(count_if(alphabet.begin(), it, [&](int i) { return facets[i] == k; }));
    } else {
        if (pageState.id != -3)
            next.query = pageState.query;
        next.branch = k >= 0 ? parentOfFacet(k) : branchParent(pageState.branch);
    }
    navigate(next);
}
void bookPath(float x, float& y, float width) {
    const int b = currentBranch(), k = currentFacet();
    if (!b)
        return;
    vector<Str> path;
    if (branchParent(b))
        path.push_back(branchName(branchParent(b)));
    path.push_back(branchName(b));
    if (pageState.id >= 0)
        path.push_back(facetName(k));
    const float left = x + 54, end = x + width - 19;
    float cursor = left;
    glyph(BookParent, x + 16, y, 30, 29, L"\uE74A", tr(L"Up one level"));
    for (auto& label : path) {
        float length = cueWidth(label, 12);
        if (cursor > left && cursor + 16 + length > end) {
            cursor = left;
            y += 20;
        }
        if (cursor > left) {
            text(L"\uE76C", cursor, y, 16, 29, 9, muted, 1, true);
            cursor += 16;
        }
        paintCaption(label, cursor, y, min(length, end - cursor), 29, 12, &label == &path.back() ? gold : muted,
                     false);
        cursor += length;
    }
    y += 34;
}
