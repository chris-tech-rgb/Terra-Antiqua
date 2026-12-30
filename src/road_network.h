// Optional source extract. Preserve the curated comparisons and do not
// interpret missing numeric limits as an attested start or last use.
struct NetworkRow {
    int id, first, last, grade;
    int article = -1;
    bool mainRoad;
    Str name, credit;
    Box bounds{180, 90, -180, -90};
    using XY = pair<double, double>;
    vector<XY> points;
    array<vector<unsigned>, 3> keep;
    bool undated() const { return !first && !last; }
    bool open() const { return bool(first) != bool(last); }
    bool overlaps(int y) const { return (!first || first <= y) && (!last || last >= y); }
    void reduce() {
        // Simplify only within each feature. Preserve both ends and use
        // an angular error bound for every removed vertex.
        const unsigned n = unsigned(points.size());
        vector<double> error(n);
        error.front() = error.back() = 1.e6;
        vector<pair<unsigned, unsigned>> spans = {{0, n - 1}};
        while (!spans.empty()) {
            auto [a, b] = spans.back();
            spans.pop_back();
            if (b <= a + 1)
                continue;
            auto [x, y] = points[a];
            auto [u, v] = points[b];
            double dx = u - x, dy = v - y, d2 = max(1.e-20, dx * dx + dy * dy), peak = 0;
            unsigned at = a;
            for (unsigned j = a + 1; j < b; ++j) {
                double ex = points[j].first - x, ey = points[j].second - y;
                double t = clamp((ex * dx + ey * dy) / d2, 0., 1.);
                ex -= t * dx;
                ey -= t * dy;
                if (ex * ex + ey * ey > peak) {
                    at = j;
                    peak = ex * ex + ey * ey;
                }
            }
            if (peak < .000001)
                continue;
            error[at] = min(peak, min(error[a], error[b]));
            spans.push_back({a, at});
            spans.push_back({at, b});
        }
        const double step[3] = {.001, .006, .022};
        for (unsigned j = 0; j < n; ++j)
            for (int k = 0; k < 3; ++k)
                if (error[j] >= step[k] * step[k])
                    keep[k].push_back(j);
    }
};
map<int, NetworkRow> network;
// The earlier literary and archaeological series has distinct IDs, sources
// and date semantics. Never count a reconstructed leg as an Itiner-e record.
static constexpr int hellenicBase = 16000, easternBase = 20000;
map<int, NetworkRow> hellenicNetwork;
struct RouteAlternative {
    Str via;
    int legs;
};
struct HellenicGroup {
    int first = 0, last = 0;
    Box bounds{180,90,-180,-90};
    int count = 0;
    Str kind;
    bool eastern = false;
    bool modelled() const { return kind == L"Modelled road"; }
    int parent = -1;
    // Alternatives share one article, one source window and one map extent.
    // Each may span several strokes with deliberate gaps at unknown crossings.
    int firstId = -1;
    vector<RouteAlternative> alternatives;
    // Neighbouring study -> (local alternative, remote alternative). Choice 0
    // is an unbranched route, or all alternatives when browsing a study.
    map<int, set<pair<int,int>>> sharedAnchors;
    bool sharesWith(int neighbour, int choice) const {
        auto p = sharedAnchors.find(neighbour);
        return p != sharedAnchors.end() && (!choice ||
            any_of(p->second.begin(), p->second.end(), [choice](auto v) { return v.first == choice; }));
    }
    enum class Dates { Overlap, Separate, Incomplete };
    Dates compareDates(const HellenicGroup& other) const {
        if (!first || !other.first) return Dates::Incomplete;
        return max(first,other.first) <= min(last,other.last) ? Dates::Overlap : Dates::Separate;
    }
    Str comparisonNote;
    // A reading may explain a particular gap or coast within the full itinerary.
    // Its review extent carries no assertion about an ancient site.
    Str detailLabel;
    Box detailBounds{};
    // Source order is independent of location in the regional catalogue.
    int sourceItinerary = -1;
    Str sourceSection;
    vector<int> passages;
    bool isItinerary() const { return !passages.empty(); }
    int firstLeg(int choice) const {
        if (choice <= 0 || choice > int(alternatives.size())) return -1;
        int id = firstId;
        for (int i = 1; i < choice; ++i) id += alternatives[i - 1].legs;
        return id;
    }
    int choiceFor(int id) const {
        if (id < firstId) return 0;
        int next = firstId;
        for (int i = 0; i < int(alternatives.size()); ++i) {
            next += alternatives[i].legs;
            if (id < next) return i + 1;
        }
        return 0;
    }
    bool highlights(int pick, int id) const {
        if (pick < 0 || pick == id) return true;
        return !alternatives.empty() && choiceFor(pick) && choiceFor(pick) == choiceFor(id);
    }
};
int hellenicIndex = -1, easternIndex = -1, modelIndex = -1;
map<int, HellenicGroup> hellenicGroups;
#include "hellenistic.h"
int networkIndex = -1;
bool roadFileError = false;
void loadRoadNetwork() {
    if (!fs::exists(dataRoot / L"road-network.tsv"))
        return;
    map<int, bool> skip;
    // These temporary water links have secondary road codes in the archive.
    skip[14768] = skip[14769] = true;
    for (const auto& part : roadParts)
        skip[part.fid] = true;
    try {
        ifstream stream(dataRoot / L"road-network.tsv");
        string line;
        ensure(getline(stream, line) && line == "fid\tstart\tend\tlocation\ttype\tname\tcredit\tpoints",
               "Road schema");
        int count = 0;
        while (getline(stream, line)) {
            if (line.empty())
                continue;
            size_t a = 0;
            auto cell = [&]() {
                auto b = line.find('\t', a);
                ensure(b != string::npos, "Short road row");
                auto value = line.substr(a, b - a);
                a = b + 1;
                return value;
            };
            int fid = stoi(cell());
            ensure(fid == ++count, "Road sequence");
            if (skip.count(fid))
                continue;
            NetworkRow r;
            r.id = fid;
            r.first = stoi(cell());
            r.last = stoi(cell());
            auto grade = cell();
            r.grade = grade == "Certain" ? 0 : grade == "Conjectured" ? 1 : grade == "Hypothetical" ? 2 : -1;
            r.mainRoad = cell() == "Main Road";
            r.name = widen(cell());
            r.credit = widen(cell());
            ensure(r.grade >= 0 && fid > 0 && fid < 20000 && abs(double(r.first)) <= 1000 &&
                       abs(double(r.last)) <= 1000 && !(r.first && r.last && r.first > r.last),
                   "Road fields");
            const char *p = line.data() + a, *end = line.data() + line.size();
            while (p < end) {
                double x = 0, y = 0;
                auto X = from_chars(p, end, x);
                ensure(X.ec == errc{} && X.ptr < end && *X.ptr == ',', "Road longitude");
                auto Y = from_chars(X.ptr + 1, end, y);
                ensure(Y.ec == errc{} && abs(x) <= 180 && abs(y) <= 90 && (Y.ptr == end || *Y.ptr == ' '),
                       "Road latitude");
                p = Y.ptr;
                if (p < end)
                    ++p;
                r.bounds.w = min(r.bounds.w, x);
                r.bounds.s = min(r.bounds.s, y);
                r.bounds.e = max(r.bounds.e, x);
                r.bounds.n = max(r.bounds.n, y);
                r.points.emplace_back(x, y);
            }
            ensure(r.points.size() >= 2, "Short polyline");
            r.reduce();
            ensure(network.emplace(fid, move(r)).second, "Duplicate road identifier");
        }
        ensure(count == 14769 && network.size() + skip.size() == 14769, "Incomplete Itiner-e release");
    } catch (const exception&) {
        network.clear();
        roadFileError = true;
    }
}
