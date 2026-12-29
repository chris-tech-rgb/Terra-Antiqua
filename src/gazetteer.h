#pragma once
// The directory is independent of State. A witness dates a record, not a cursor.
struct Gazetteer {
    static constexpr int WorldRegion = 31;
    enum KeySubject {
        KeyRelief = WorldRegion + 1,
        KeyWater,
        KeyIce,
        KeyClimate,
        KeyCover,
        KeyStructure,
        KeyEvidence,
        GeographicReference,
        Settlement,
        Road,
        Voyage,
        Person,
        CategoryCount
    };
    enum class ReferenceType {
        Region, Poles, Currents, Glaciers, Lakes, Rivers, Valleys, Plains, Coasts, Lagoons, Islands,
        Straits, Bays, Waterworks, Peninsulas, Deltas, Mountains, Basins, Deserts, Aquifers, Plateaus, Harbours, Localities
    };
    struct Entry {
        Str key, en, zh, region, aliases, source, words;
        int category = 0;
        ReferenceType subject = ReferenceType::Region;
        double x = 0, y = 0;
        int sourceRow = -1;
        vector<int> testimony, works, related;
        bool referenceName = false, routed = false;
        bool hasStudyAnchor = false;
        vector<int> indexNames;
        // Manual review anchors have no permanent label or occupation phase.
        bool hasLocator() const {
            if (category != GeographicReference || (x == 0 && y == 0)) return false;
            if (hasStudyAnchor) return true;
            return subject == ReferenceType::Localities &&
                   (key.starts_with(L"feature-desert-") || key == L"feature-agilkia");
        }
        bool directoryOnly() const { return (category >= 30 && category != Settlement) || key == L"region-725"; }
        int shapes = 0;
        int waterKind = 0, lakeHeight = -9999;
        double lakeArea = 0;
        double west = 180., south = 90., east = -180., north = -90.;
    };
    struct Part {
        unsigned row, kind, first, count;
        int w, s, e, n;
    };
    struct XY {
        int x, y;
    };
    static_assert(sizeof(Part) == 32 && sizeof(XY) == 8);
    vector<Entry> all;
    map<Str, int> byKey;
    map<Str, pair<Str, Str>> polarNotes;
    vector<unsigned> offsets, refs;
    vector<Part> parts;
    vector<XY> points;
    vector<int> labels, river;
    vector<vector<Str>> names, works, changes, ports, indexNames;
    static bool hasHan(const Str& s) {
        return any_of(s.begin(), s.end(), [](wchar_t c) { return c >= 0x3400 && c <= 0x9fff; });
    }
    // Bind a translation to the full source spelling on this one object.
    // Search folding is intentionally more permissive than translation.
    Str paired(const Entry& e, const Str& raw) const {
        if (chinese && !raw.empty())
            for (int k : e.indexNames) {
                auto& a = indexNames[k];
                if (a[1] == L"alias" && lower(raw) == lower(a[2]))
                    return raw + L" · " + a[3];
            }
        return raw;
    }
    Str indexTitle(const Entry& e) const {
        if (e.en.empty() || e.en.starts_with(L"Unnamed "))
            return tr(L"No name in the source inventory.");
        return !hasHan(e.zh) || e.zh == e.en ? e.en : e.en + L" · " + (e.category >= KeyRelief ? e.zh : localized(e.zh));
    }
    // Only deduplicate display variants, never historical evidence or the search index.
    vector<Str> alternativesFor(const Entry& e) const {
        vector<Str> seen{fold(e.en), fold(e.zh)}, display;
        auto keep = [&](const Str& s) {
            auto key = fold(s);
            if (key.empty() || std::find(seen.begin(), seen.end(), key) != seen.end())
                return false;
            seen.push_back(key);
            return true;
        };
        for (int j : e.testimony) {
            auto& a = names[j];
            keep(a[1]);
            keep(a[2]);
        }
        for (int k : e.indexNames) {
            auto& a = indexNames[k];
            if (a[1] != L"alias")
                continue;
            if (keep(a[2]))
                display.push_back(paired(e, a[2]));
            keep(a[3]);
        }
        if (chinese)
            for (int k : e.indexNames) {
                auto& a = indexNames[k];
                if (a[1] == L"variant" && keep(a[3]))
                    display.push_back(a[3]);
            }
        wistringstream in(e.aliases);
        Str word;
        while (getline(in, word, L'|'))
            if (keep(word))
                display.push_back(word);
        return display;
    }
    vector<int> portIds;
    vector<pair<int, pair<double, double>>> alternatives;
    bool portVisible(const Entry& e, int year) const {
        if (e.category != 15)
            return true;
        auto& p = ports[e.sourceRow];
        return year >= stoi(p[3]) && year <= stoi(p[4]);
    }
    static Str precision(const Str& type) {
        return tr(type == L"basin"       ? L"Modelled harbour basin"
                  : type == L"structure" ? L"Recorded structure"
                  : type == L"site"      ? L"Harbour site"
                                         : L"Approximate harbour area");
    }
    map<int, vector<pair<Str, int>>> links;
    // This is a reference-geometry contact, not a dated flow direction.
    map<pair<int, int>, Str> contacts;
    map<int, pair<Str, Str>> gauges;
    int physical = 0;
    static Str fold(const Str& raw) {
        if (raw.empty())
            return {};
        Str text(raw.size() * 3 + 16, 0);
        int n = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE | LCMAP_HALFWIDTH, raw.c_str(),
                              int(raw.size()), text.data(), int(text.size()), nullptr, nullptr, 0);
        if (n)
            text.resize(n);
        else
            text = lower(raw);
        Str buf(text.size() * 4 + 8, 0);
        if (any_of(text.begin(), text.end(), [](wchar_t c) { return c >= 0x3400 && c <= 0x9fff; })) {
            int z = LCMapStringEx(L"zh-CN", LCMAP_SIMPLIFIED_CHINESE, text.c_str(), int(text.size()),
                                  buf.data(), int(buf.size()), nullptr, nullptr, 0);
            if (z)
                text.assign(buf.data(), z);
        }
        int count = FoldStringW(MAP_COMPOSITE | MAP_FOLDCZONE, text.c_str(), int(text.size()), buf.data(),
                                int(buf.size()));
        if (count)
            text.assign(buf.data(), count);
        Str result;
        for (auto c : text) {
            if (c >= 0x300 && c <= 0x36f)
                continue;
            if (c < 128 && !iswalnum(c))
                continue;
            if (c == 0x2019 || c == 0x2018 || c == 0x2010 || c == 0x2013 || c == 0x00b7 || c == 0x3000)
                continue;
            switch (c) {
            case 0x3c2:
                c = 0x3c3;
                break;
            case 0xf8:
                c = 'o';
                break;
            case 0x142:
                c = 'l';
                break;
            case 0x131:
                c = 'i';
                break;
            case 0xdf:
                result += L"ss";
                continue;
            case 0xe6:
                result += L"ae";
                continue;
            case 0x153:
                result += L"oe";
                continue;
            }
            result += c;
        }
        return result;
    }
    int find(const Str& id) const {
        auto i = byKey.find(id);
        if (i == byKey.end() && id == L"feature-journey-687917")
            i = byKey.find(L"settlement-pleiades-687917");
        return i == byKey.end() ? -1 : i->second;
    }
    static Str bi(const Str& value) {
        // A caption may itself contain [[id|display name]].
        bool inLink = false;
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] == L'[' && value.compare(i, 2, L"[[") == 0)
                inLink = true;
            else if (value[i] == L']' && value.compare(i, 2, L"]]") == 0)
                inLink = false;
            else if (value[i] == L'|' && !inLink) {
                auto translated = value.substr(i + 1);
                return chinese && !translated.empty() ? translated : value.substr(0, i);
            }
        }
        return value;
    }
    static Str localized(Str name) {
        if (!chinese || name.empty())
            return name;
        Str buf(name.size() * 2 + 1, 0);
        int n = LCMapStringEx(L"zh-CN", LCMAP_SIMPLIFIED_CHINESE, name.c_str(), int(name.size()), buf.data(),
                              int(buf.size()), nullptr, nullptr, 0);
        if (n)
            name.assign(buf.data(), n);
        return name;
    }
    static Str title(const Entry& e) {
        auto& name = (chinese || e.en.empty()) && !e.zh.empty() ? e.zh : e.en;
        // Key titles already come from the reviewed interface vocabulary. Keep
        // the spelling shown on the mark, while folding variants for search.
        if (e.category >= KeyRelief)
            return name;
        if (e.waterKind == 2 && name.starts_with(L"Unnamed "))
            return tr(L"Unnamed water body");
        if (name.starts_with(L"Unnamed "))
            return tr(name);
        return name.empty() ? tr(L"Unnamed feature") : localized(name);
    }
    static Str kind(int k) {
        static const wchar_t* group[] = {L"Oceans and seas",
                                         L"Bays, straits and fjords",
                                         L"Natural lakes",
                                         L"Rivers and falls",
                                         L"Islands and archipelagos",
                                         L"Peninsulas, coasts and capes",
                                         L"Mountains and ranges",
                                         L"Plateaus, plains and hills",
                                         L"Valleys and basins",
                                         L"Deserts, deltas and wetlands",
                                         L"Evidence",
                                         L"Water study",
                                         L"Waterworks",
                                         L"Landscape",
                                         L"Geographic changes",
                                         L"Ancient harbours",
                                         L"Ice records",
                                         L"Trenches",
                                         L"Ridges and rises",
                                         L"Basins and plains",
                                         L"Seamounts and hills",
                                         L"Canyons and valleys",
                                         L"Shelves, slopes and banks",
                                         L"Troughs and rifts",
                                         L"Plateaus and terraces",
                                         L"Fracture zones",
                                         L"Deeps and holes",
                                         L"Other seabed features",
                                         L"Tectonic plates",
                                         L"Diffuse deformation",
                                         L"Physical landmasses",
                                         L"World regions",
                                         L"Terrain and depth",
                                         L"Water and shores",
                                         L"Snow and ice",
                                         L"Climate measures",
                                         L"Land cover and biomes",
                                         L"Plate boundary types",
                                         L"Evidence and symbols",
                                         L"Geographic references",
                                         L"Settlements",
                                         L"Roads",
                                         L"Sea voyages",
                                         L"People"};
        static_assert(sizeof(group) / sizeof(group[0]) == CategoryCount);
        return tr(group[clamp(k, 0, CategoryCount - 1)]);
    }
    int add(Entry e) {
        int i = int(all.size());
        ensure(!e.key.empty() && abs(e.y) <= 90 && abs(e.x) <= 180 && e.category >= 0 &&
                   e.category < CategoryCount && byKey.emplace(e.key, i).second,
               "Invalid feature index");
        e.words = L"|" + fold(e.en) + L"|" + fold(e.zh) + L"|" + fold(e.key) + L"|";
        wistringstream in(e.aliases);
        Str word;
        while (getline(in, word, L'|'))
            e.words += fold(word) + L"|";
        all.push_back(std::move(e));
        return i;
    }
    template <class T> static void take(ifstream& f, vector<T>& v, unsigned n) {
        auto start = f.tellg();
        f.seekg(0, ios::end);
        ensure(start >= 0 && f.tellg() - start >= streamoff(size_t(n) * sizeof(T)), "Invalid feature block");
        f.seekg(start);
        v.resize(n);
        if (n)
            ensure(bool(f.read((char*)v.data(), size_t(n) * sizeof(T))), "Truncated feature block");
    }
    template <class F> void use(const Str& file, int n, F accept) {
        auto path = (file == L"hydro-notes" ? reconstruction : researchRoot) / (file + L".tsv");
        if (fs::exists(path))
            rows(path.wstring(), n, accept);
    }
    void connect(int a, int b) {
        if (a < 0 || b < 0 || a == b)
            return;
        for (auto [u, v] : {pair{a, b}, pair{b, a}}) {
            auto& related = all[u].related;
            if (std::find(related.begin(), related.end(), v) == related.end())
                related.push_back(v);
        }
    }
#include "ocean_index.h"
#include "physical_readings.h"
#include "people.h"
    // Source coverage belongs to a location, not to the individual dated
    // events in hydraulic.tsv. Later views can retain a site as a reference.
    struct WorkPhase {
        int first, last;
        const wchar_t* label;
    };
    struct WorkWindow {
        vector<WorkPhase> phases;
        bool visible(int y) const { return y >= phases.front().first; }
        const WorkPhase* active(int y) const {
            for (const auto& phase : phases) {
                if (y < phase.first) break;
                if (y <= phase.last) return &phase;
            }
            return nullptr;
        }
        bool covers(int y) const { return active(y) != nullptr; }
    };
    static constexpr int MaxWorkPhases = 32;
    map<int, WorkWindow> waterworkSites;
    map<int, Str> workNotes;
    bool showWork(int i, int y) const {
        auto it = waterworkSites.find(i);
        return it != waterworkSites.end() && it->second.visible(y);
    }
    void loadWaterworkSites() {
        auto site = [&](const Str& key, const Str& title, double x, double y,
                        initializer_list<WorkPhase> phases, const Str& body, const Str& credit, const Str& url,
                        initializer_list<const wchar_t*> links) {
            ensure(phases.size() && phases.size() <= MaxWorkPhases && abs(x) < 180 && abs(y) < 90,
                   "Waterwork site window");
            int previous = -1001;
            for (const auto& phase : phases) {
                ensure(phase.first && phase.last && phase.first > previous && phase.first <= phase.last &&
                       phase.last <= 500 && phase.label && phase.label[0], "Waterwork phase order or label");
                previous = phase.last;
            }
            int i = find(key);
            if (i < 0) {
                Entry e;
                e.key = key;
                e.category = 12;
                e.en = title;
                e.zh = translatedKey(title);
                e.x = x; e.y = y;
                i = add(move(e));
            }
            // Convert existing reference articles in place. This preserves
            // their citations, aliases, core records and inbound links.
            auto& entry = all[i];
            if (entry.category == GeographicReference && entry.subject == ReferenceType::Waterworks) {
                entry.category = 12;
                entry.x = x;
                entry.y = y;
                entry.words += fold(title) + L"|" + fold(translatedKey(title)) + L"|";
                workNotes[i] = body;
            }
            ensure(all[i].category == 12 && waterworkSites.emplace(i, WorkWindow{vector<WorkPhase>(phases)}).second,
                   "Duplicate waterwork site");
            addReading(key, workNotes.contains(i) ? Str{} : body, credit, url);
            for (auto other : links)
                connect(i, find(other));
        };
        #include "waterwork_sites.inc"
    }
    void lakeContext() {
        auto path = readingRoot / L"reading-lakes.tsv";
        if (!fs::exists(path))
            return;
        struct Fact {
            int id;
            double area;
            int height, kind;
        };
        vector<Fact> pending;
        try {
            rows(path.wstring(), 6, [&](auto& a) {
                int id = find(a[0]);
                if (id < 0)
                    return;
                auto& e = all[id];
                if (e.category != 2 || e.source != L"HL" || !e.key.starts_with(L"hydro-") ||
                    abs(stod(a[1]) - e.x) > 1e-7 || abs(stod(a[2]) - e.y) > 1e-7)
                    return;
                double area = stod(a[3]);
                int height = a[4].empty() ? -9999 : stoi(a[4]), kind = stoi(a[5]);
                ensure(area > 0 && area < 500000 && (height == -9999 || (height > -500 && height < 9000)) &&
                           kind >= 1 && kind <= 3,
                       "Lake context range");
                pending.push_back({id, area, height, kind});
            });
        } catch (const exception&) {
            return;
        }
        for (auto& v : pending) {
            auto& e = all[v.id];
            e.lakeArea = v.area;
            e.lakeHeight = v.height;
            e.waterKind = v.kind;
        }
    }
    #include "tiber_readings.h"
    #include "sarno_readings.h"
    void load() {
        auto loadObject = [&](auto& a) {
            Entry e;
            e.key = a[0];
            e.category = stoi(a[1]);
            e.x = stod(a[2]);
            e.y = stod(a[3]);
            e.en = a[4];
            e.zh = a[5];
            e.region = a[6];
            e.aliases = a[7];
            // Do not substitute a region's political shorthand or one
            // component plain for the physical whole in a base edition.
            if (e.key == L"region-725" && e.en == L"Indian subcontinent" && e.aliases == L"INDIA")
                e.aliases = L"South Asian subcontinent";
            if (e.key == L"region-689" && e.en == L"Indo-Gangetic Plain" && e.aliases == L"GANGES PLAIN")
                e.aliases.clear();
            e.source = a[8];
            // Retain HydroLAKES geometry, identifiers and previous names for lookup.
            // The small water body by Hawr al Malih is described only by proximity.
            if (e.source == L"HL") {
                struct BasinName { const wchar_t *id, *input, *title, *terms; };
                static constexpr BasinName names[]{
                    {L"hydro-15360",L"Unnamed lake",L"Lake Parishan",L"Fāmur|Famur|Parišān|Parishan Lake|Daryacheh-ye Parishan"},
                    {L"hydro-175140",L"Unnamed lake",L"Water near Hawr al Malih",L"Hawr al Malih|Hawr al Māliḩ|Hawr al Māliḥ"},
                    {L"hydro-14682",L"Hazar",L"Lake Hazar",L"Hazar|Hazar Gölü"},
                    {L"hydro-14677",L"Unnamed lake",L"Lake Marmara",L"Gygaia|Koloe|Coloe|Talaimenis|Marmara Gölü|Gygaean Lake"},
                    {L"hydro-1342",L"Burdur",L"Lake Burdur",L"Burdur|Burdur Gölü|Lake Ascania|Ascanius in Pisidia|Ascania"}
                };
                for (auto& n : names)
                    if (e.key == n.id && e.en == n.input) {
                        e.en = n.title;
                        e.zh = translatedKey(e.en);
                        if (e.zh.empty()) e.zh = e.en;
                        if (!e.aliases.empty()) e.aliases += L"|";
                        e.aliases += n.terms;
                        break;
                    }
            }
            // Homonymous streams. The indexed Yi lies in the eastern drainage,
            // not in the Luo catchment. Do not keep a wrong title as an alias.
            if (e.key == L"river-1071" && e.en == L"Yi" && e.x > 118 && e.x < 119 &&
                e.y > 35 && e.y < 36) {
                auto corrected = translatedKey(L"Yi River / eastern drainage");
                if (!corrected.empty())
                    e.zh = corrected;
            }
            add(std::move(e));
        };
        use(L"objects", 9, loadObject);
        physical = int(all.size());
        lakeContext();
        if (physical) {
            ifstream f(researchRoot / L"objects.bin", ios::binary);
            unsigned h[5] = {};
            ensure(bool(f.read((char*)h, sizeof(h))) && h[0] == 0x314f4154 && int(h[1]) == physical,
                   "Feature geometry edition mismatch");
            take(f, offsets, 64801);
            take(f, refs, h[4]);
            take(f, parts, h[2]);
            take(f, points, h[3]);
            ensure(offsets.front() == 0 && is_sorted(offsets.begin(), offsets.end()) &&
                       offsets.back() == refs.size() && f.peek() == EOF,
                   "Feature directory bounds");
            for (auto i : refs)
                ensure(i < parts.size(), "Invalid feature reference");
            for (auto& p : parts)
                ensure(p.row < h[1] && p.kind <= 2 && size_t(p.first) + p.count <= points.size(),
                       "Invalid feature shape");
            for (auto& p : parts) {
                auto& e = all[p.row];
                e.shapes++;
                e.west = min(e.west, p.w * 1e-6);
                e.east = max(e.east, p.e * 1e-6);
                e.south = min(e.south, p.s * 1e-6);
                e.north = max(e.north, p.n * 1e-6);
            }
            checkLakeRegions();
            use(L"objects-labels", 1, [&](auto& a) { labels.push_back(find(a[0])); });
        }
        use(L"lake-suggestions", 5, [&](auto& a) {
            int i = find(a[0]);
            ensure(i >= 0 && all[i].category == 2, "Invalid anchor");
            alternatives.push_back({i, {stod(a[1]), stod(a[2])}});
        });
        use(L"supplementary-objects", 9, loadObject);
        use(L"research-objects", 9, loadObject);
        use(L"ice-notes", 3, [&](auto& a) {
            ensure(find(a[0]) >= 0 && polarNotes.emplace(a[0], make_pair(a[1], a[2])).second,
                   "Invalid ice record");
        });
        use(L"river-ids", 1, [&](auto& a) {
            int row = find(a[0]);
            river.push_back(row);
            if (row >= 0)
                all[row].routed = true;
        });
        map<Str, Str> titles[2], regions;
        for (int i : {0, 1}) {
            Str path = i ? L"records.zh.tsv" : L"records.tsv";
            if (fs::exists(dataRoot / path))
                rows(path, 15, [&](auto& a) {
                    titles[i][a[0]] = a[8];
                    if (!i)
                        regions[a[0]] = a[7];
                });
        }
        for (auto& r : records) {
            // Supplementary sites are indexed after the original directory.
            if (r.id.starts_with(L"tiber-") || r.id.starts_with(L"sarno-")) continue;
            Entry e;
            e.key = L"site-" + r.id;
            e.category = 10;
            e.x = r.x;
            e.y = r.y;
            e.en = titles[0][r.id];
            e.zh = titles[1][r.id];
            e.region = regions[r.id];
            e.source = r.id;
            add(std::move(e));
        }
        int row = 0;
        use(L"hydro-notes", 10, [&](auto& a) {
            Entry e;
            e.sourceRow = row++;
            e.x = stod(a[0]);
            e.y = stod(a[1]);
            e.key = L"study-" + a[0] + L"-" + a[1] + L"-" + a[3];
            e.category = 11;
            e.en = a[5];
            e.zh = a[7];
            e.source = a[9];
            if (byKey.contains(e.key))
                e.key += L"-" + to_wstring(row);
            add(std::move(e));
        });
        use(L"ports", 17, [&](auto& a) {
            Entry e;
            e.key = a[0];
            e.category = 15;
            e.x = stod(a[1]);
            e.y = stod(a[2]);
            e.sourceRow = int(ports.size());
            e.en = a[5];
            e.zh = a[6];
            e.region = a[7];
            e.aliases = a[8];
            if(e.key == L"port-velsen-1" && e.aliases.find(L"|Oer-IJ|")!=Str::npos)
                e.aliases.erase(e.aliases.find(L"|Oer-IJ|"),7);
            e.source = a[9];
            ensure(stoi(a[3]) && stoi(a[4]) && stoi(a[3]) <= stoi(a[4]), "Bad harbour window");
            ports.push_back(a);
            portIds.push_back(add(std::move(e)));
        });
        use(L"changes", 16, [&](auto& a) {
            Entry e;
            e.sourceRow = int(changes.size());
            e.key = a[0];
            e.x = stod(a[2]);
            e.y = stod(a[3]);
            e.category = 14;
            e.en = a[7];
            e.zh = a[8];
            e.source = a[15];
            changes.push_back(a);
            int index = add(std::move(e));
            wistringstream refs(a[1]);
            Str key;
            while (getline(refs, key, L'|')) {
                int target = find(key);
                ensure(target >= 0, "Unknown change target");
                connect(index, target);
                all[index].words += fold(all[target].en) + L"|" + fold(all[target].zh) + L"|";
            }
        });
        loadOcean();
        loadRegionalIndex(true);
        loadReadings();
        loadTransport();
        if(physical)loadRoadNetwork();
        loadSettlements();
        loadKeyReadings();
        loadRegionalIndex(false);
        if (physical) {
            loadRoadStudies();
            loadSeaRecords();
            loadPeople();
            loadHellenistic();
        }
        for (const auto& core : deltaCores) {
            if (!byId.contains(core.id)) continue;
            Entry e;
            e.key = L"site-" + Str(core.id);
            e.category = 10;
            e.x = core.lon;
            e.y = core.lat;
            e.en = L"Tiber delta · " + Str(core.label);
            e.zh = translatedKey(e.en);
            e.region = L"Europe";
            e.source = core.id;
            e.aliases = core.code;
            add(std::move(e));
        }
        if (physical && byId.contains(deltaCores[0].id)) loadTiberStudy();
        if (byId.contains(sarnoSoils[0].id)) loadSarnoStudy(physical);
        if (physical) loadRiverGuides();
        use(L"index-names", 6, [&](auto& a) {
            int i = find(a[0]);
            ensure(i >= 0 && hasHan(a[3]) && !a[4].empty() &&
                       (a[5].starts_with(L"https://") || a[5].starts_with(L"http://")),
                   "Invalid name pairing");
            auto& e = all[i];
            if (a[1] == L"title" || a[1] == L"reference") {
                ensure(e.en == a[2], "Mismatched title");
                e.zh = a[3];
                e.referenceName = a[1] == L"reference";
            } else
                ensure((a[1] == L"alias" && !a[2].empty()) || (a[1] == L"variant" && a[2].empty()),
                       "Unknown name role");
            e.indexNames.push_back(int(indexNames.size()));
            e.words += fold(a[2]) + L"|" + fold(a[3]) + L"|";
            indexNames.push_back(a);
        });
        if (int subject = find(L"region-725"); subject >= 0) {
            auto& entry = all[subject];
            Str alias = L"South Asian subcontinent", local = translatedKey(alias);
            if (entry.en == L"Indian subcontinent" && entry.aliases.starts_with(alias) && hasHan(local) &&
                entry.aliases.find(local) != Str::npos &&
                none_of(entry.indexNames.begin(), entry.indexNames.end(),
                        [&](int n) { return indexNames[n][2] == alias; })) {
                entry.indexNames.push_back(int(indexNames.size()));
                indexNames.push_back(
                    {entry.key, L"alias", alias, local, L"Yang et al. (2023)",
                     L"https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml"});
            }
        }
        auto note = [&](auto& a) {
            int j = find(a[0]);
            ensure(j >= 0, "Unknown name reference");
            all[j].testimony.push_back(int(names.size()));
            for (int i : {1, 2})
                all[j].words += fold(a[i]) + L"|";
            names.push_back(a);
        };
        use(L"witnesses", 11, note);
        use(L"attestations", 11, note);
        use(L"hydraulic", 9, [&](auto& a) {
            int j = find(a[0]);
            ensure(j >= 0, "Unknown waterwork");
            all[j].works.push_back(int(works.size()));
            all[j].words += fold(a[3]) + L"|" + fold(a[4]) + L"|";
            works.push_back(a);
        });
        if (physical) loadWaterworkSites();
        use(L"gauge-sources", 3, [&](auto& a) { gauges[find(a[0])] = {a[1], a[2]}; });
        use(L"object-links", 3, [&](auto& a) {
            int i = find(a[0]), j = find(a[2]);
            if (i < 0 || j < 0 || i == j)
                return;
            // Quarantine this spurious contact in the imported reference graph.
            // The Semliki drains Lake Edward into Lake Albert (NBI, 2020).
            if (a[1] == L"lake-contact" && a[0] == L"river-223" && a[2] == L"lake-716")
                return;
            connect(i, j);
            if (a[1] == L"junction" || a[1] == L"lake-contact" || a[1] == L"headwaters")
                contacts[{min(i, j), max(i, j)}] = a[1];
        });
        use(L"article-links", 3, [&](auto& a) { linkPhrase(a[0], a[1], a[2]); });
        for (int i = 0; i < int(all.size()); ++i) {
            auto scan = [&](const Str& text) {
                size_t pos = 0;
                while ((pos = text.find(L"[[", pos)) != Str::npos) {
                    auto end = text.find(L"]]", pos + 2);
                    if (end == Str::npos)
                        break;
                    auto sep = text.find_first_of(L"|:", pos + 2);
                    if (sep < end && sep + 1 < end)
                        connect(i, find(text.substr(pos + 2, sep - pos - 2)));
                    pos = end + 2;
                }
            };
            for (int n : all[i].works) {
                scan(works[n][5]);
                scan(works[n][6]);
            }
            for (int n : all[i].testimony)
                scan(names[n][10]);
            if (auto note = polarNotes.find(all[i].key); note != polarNotes.end()) {
                scan(note->second.first);
                scan(note->second.second);
            }
            if (all[i].category == 15) {
                auto& a = ports[all[i].sourceRow];
                scan(a[12]);
                scan(a[13]);
                wistringstream to(a[14]);
                Str ref;
                while (getline(to, ref, L'|')) {
                    ensure(find(ref) >= 0, "Unknown harbour association");
                    connect(i, find(ref));
                }
            }
            if (all[i].category == 14) {
                auto& a = changes[all[i].sourceRow];
                scan(a[11]);
                scan(a[12]);
            }
        }
        auto year = [](const Str& value) { return value.empty() ? INT_MAX : stoi(value); };
        for (auto& e : all) {
            stable_sort(e.testimony.begin(), e.testimony.end(),
                        [&](int a, int b) { return year(names[a][5]) < year(names[b][5]); });
            stable_sort(e.works.begin(), e.works.end(),
                        [&](int a, int b) { return year(works[a][1]) < year(works[b][1]); });
        }
    }
    vector<int> search(const Str& query) const {
        vector<int> result[4];
        Str q = fold(query);
        if (q.empty())
            return {};
        Str exact = L"|" + q + L"|", start = L"|" + q;
        for (int i = 0; i < int(all.size()); ++i) {
            auto& e = all[i];
            if (e.words.find(q) == Str::npos)
                continue;
            int priority = e.words.find(exact) != Str::npos ? 0 : e.words.find(start) != Str::npos ? 2 : 3;
            if (priority == 0 && e.category >= 10)
                priority = 1;
            result[priority].push_back(i);
        }
        for (int i = 1; i < 4; i++)
            result[0].insert(result[0].end(), result[i].begin(), result[i].end());
        return std::move(result[0]);
    }
    vector<int> nearby(double lon, double lat, double tolerance) const {
        if (offsets.empty())
            return {};
        double aspect = max(.02, cos(lat * Rad)), dy = clamp(tolerance / 111195., .00025, .75),
               dx = min(3., dy / aspect);
        map<int, double> scores;
        auto remember = [&](int row, double score) {
            auto it = scores.find(row);
            if (it == scores.end() || score < it->second)
                scores[row] = score;
        };
        for (int y = max(0, int(90 - lat - dy)); y <= min(179, int(90 - lat + dy)); ++y)
            for (int x = int(floor(180 + lon - dx)); x <= int(180 + lon + dx); ++x) {
                int cell = y * 360 + (x + 360) % 360;
                double px = (lon + (x < 0 ? 360 : x >= 360 ? -360 : 0)) * 1e6, py = lat * 1e6;
                for (unsigned a = offsets[cell]; a < offsets[cell + 1]; a++) {
                    auto& p = parts[refs[a]];
                    if (px < p.w - dx * 1e6 || px > p.e + dx * 1e6 || py < p.s - dy * 1e6 ||
                        py > p.n + dy * 1e6)
                        continue;
                    auto& e = all[p.row];
                    if (e.directoryOnly())
                        continue;
                    double d = 1.e30;
                    bool inside = false, prior = false;
                    double ux = 0, uy = 0, fx = 0, fy = 0;
                    auto edge = [&](double vx, double vy) {
                        double u = vx - ux, v = vy - uy;
                        if ((vy > 0) != (uy > 0) && ux - u * uy / v > 0)
                            inside = !inside;
                        double t = clamp(-(ux * u + uy * v) / max(1.e-12, u * u + v * v), 0., 1.);
                        d = min(d, hypot(ux + t * u, uy + t * v));
                    };
                    for (unsigned k = 0; k < p.count; k++) {
                        auto pt = points[p.first + k];
                        if (pt.x == INT_MIN) {
                            if (prior)
                                edge(fx, fy);
                            prior = false;
                            continue;
                        }
                        double vx = (pt.x - px) * aspect, vy = pt.y - py;
                        if (prior)
                            edge(vx, vy);
                        else {
                            fx = vx;
                            fy = vy;
                            d = min(d, hypot(vx, vy));
                        }
                        ux = vx;
                        uy = vy;
                        prior = true;
                    }
                    if (p.kind == 2 && prior)
                        edge(fx, fy);
                    if (p.kind == 2 && inside)
                        remember(p.row, (e.category == 2 ? 1.1 : 2.) +
                                            log1p((p.e * 1. - p.w) * (p.n * 1. - p.s) * 1.e-12) * .1);
                    else if (d <= dy * 1e6)
                        remember(p.row, (p.kind == 2 ? 3. : 0.) + d / (dy * 1e6));
                }
            }
        vector<pair<double, int>> order;
        for (auto [row, score] : scores)
            order.push_back({score, row});
        sort(order.begin(), order.end());
        vector<int> res;
        for (auto [v, id] : order)
            res.push_back(id);
        return res;
    }
} directory;
