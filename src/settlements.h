// Included in Gazetteer. Windows select archaeological scenarios, not dated borders.
// Site codes are permanent. The search index never supplies a caption to the map.
struct Occupation {
    int start, end, type, sample;
    Str period, name, note, role;
    float area;
    bool seasonal;
};
struct SettlementRecord {
    int entry;
    Str code;
    vector<Occupation> phases;
    bool imported = false, neighbour = false;
    Str accuracy;
    vector<pair<int, int>> periods;
    const Occupation* at(int year) const {
        for (const auto& phase : phases)
            if (phase.start <= year && year <= phase.end)
                return &phase;
        return nullptr;
    }
    // For an off-period search, suggest the closest documented window. There
    // is no year zero. A tie keeps the earlier window. This never creates an
    // extra occupation or fills the intervening gap on the map.
    const Occupation& preferred(int year) const {
        auto ordinal = [](int y) { return y > 0 ? y - 1 : y; };
        const Occupation* best = &phases.front();
        int distance = INT_MAX;
        for (const auto& p : phases) {
            int delta = abs(ordinal(year) - ordinal(clamp(year,p.start,p.end)));
            if (delta < distance) {
                distance = delta;
                best = &p;
                if (!distance) break;
            }
        }
        return *best;
    }
};
vector<SettlementRecord> settlements;
struct Insula {
    Str urn;
    vector<pair<double, double>> ring;
};
vector<Insula> blocks;
static const wchar_t* settlementKind(int type) {
    static constexpr const wchar_t* names[]{L"Village", L"Town", L"City", L"Undetermined"};
    return names[clamp(type, 0, 3)];
}
void loadSettlements() {
    if (!physical)
        return;
    auto site = [&](Str id, Str code, Str title, Str aliases, Str search, double lon, double lat, Str intro,
                    vector<Occupation> phases, vector<pair<Str, Str>> sources) {
        Entry e;
        e.key = L"settlement-" + id;
        e.category = Settlement;
        e.en = title;
        e.zh = code.starts_with(L"P") && title != L"Settlement site" ? Str{} : translatedKey(title);
        e.aliases = aliases;
        e.x = lon;
        e.y = lat;
        e.sourceRow = int(settlements.size());
        int i = add(std::move(e));
        auto& entry = all[i];
        entry.words += fold(search) + L"|" + fold(translatedKey(L"Site search / " + title)) + L"|";
        int prev = -1001;
        for (const auto& p : phases) {
            ensure(p.start > prev && p.start <= p.sample && p.sample <= p.end && p.sample != 0 && p.type >= 0 &&
                       p.type <= 3 && p.area >= 0,
                   "Invalid occupation sequence");
            prev = p.end;
            if (!p.name.empty())
                entry.words += fold(p.name) + L"|" + fold(translatedKey(p.name)) + L"|";
        }
        settlements.push_back({i, code, std::move(phases)});
        addReading(entry.key, intro, L"", L"");
        for (auto& [caption, url] : sources)
            addReading(entry.key, L"", caption, url);
    };
#include "occupation.inc"
#include "road_towns.inc"
#include "place_index.inc"
#include "oasis_settlements.inc"
    // Optional, local CC BY extract. Retain each source identifier. Reject
    // incomplete or conflicting rings instead of connecting gaps.
    ifstream f(dataRoot / L"pompeii-blocks.tsv");
    string row;
    while (getline(f, row)) {
        istringstream tokens(row);
        Insula block;
        string urn;
        if (!(tokens >> urn) || !urn.starts_with("urn:p-lod:id:r"))
            continue;
        block.urn = widen(urn);
        double x, y;
        char c;
        while (tokens >> ws && !tokens.eof()) {
            if (!(tokens >> x >> c >> y) || c != ',' || !(x > 14.46 && x < 14.51 && y > 40.73 && y < 40.77)) {
                block.ring.clear();
                break;
            }
            block.ring.emplace_back(x, y);
        }
        if (block.ring.size() >= 4 && block.ring.front() == block.ring.back() &&
            none_of(blocks.begin(), blocks.end(), [&](auto& b) { return b.urn == block.urn; }))
            blocks.push_back(std::move(block));
    }
}
