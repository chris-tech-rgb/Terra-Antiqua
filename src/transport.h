// Catalogue records and source polylines have different lifetimes. No route
// is created from an endpoint, a distance or a pair of catalogue anchors.
#include "road_network.h"
struct RoadPart {
    int fid, article, start, end, style;
    vector<pair<double, double>> path;
};
vector<RoadPart> roadParts;
int appia = -1, desertRoad = -1, voyage = -1;
static bool applies(const RoadPart& part, int year, bool includeReference) {
    if (!part.start && !includeReference)
        return false;
    // The Appian corridor is attested into late antiquity. Its partial dates
    // constrain a reference display, not the service history of each surface.
    return year >= (part.start ? part.start : -312) && (!part.end || year <= part.end);
}
struct Call {
    const wchar_t* name;
    const wchar_t* ref;
    double x, y;
    bool passed = false;
};
static constexpr Call calls[] = {{L"Miletus", L"port-miletus", 27.2796, 37.5308},
                                 {L"Cos", L"feature-cos-call", 27.2859, 36.8914},
                                 {L"Rhodes", L"region-160", 28.2244, 36.4408},
                                 {L"Patara", L"feature-patara", 29.3160, 36.2618},
                                 {L"Tyre", L"port-tyre", 35.19583, 33.27417}};
void loadTransport() {
    if (!physical)
        return;
    auto record = [&](int group, Str id, Str name, Str aliases) {
        Entry e;
        e.key = id;
        e.en = name;
        e.zh = translatedKey(name);
        e.category = group;
        e.aliases = aliases;
        int i = add(std::move(e));
        all[i].words += fold(translatedKey(L"Route search / " + name)) + L"|";
        return i;
    };
    appia = record(Road, L"road-appia", L"Via Appia", L"Appian Way|Appia");
    desertRoad = record(Road, L"road-coptos", L"Coptos to Myos Hormos", L"Koptos|Myos Hormos|Coptos");
    voyage = record(Voyage, L"voyage-miletus", L"Miletus to Tyre",
                    L"Cos|Kos|Rhodes|Patara|Acts 21|Illustrative sailing course|Sea voyages");
    networkIndex = record(Road, L"road-network", L"Itiner-e road network",
                          L"Ancient road network|Reference roads|Itiner-e");
    addReading(L"road-network",
               L"Itiner-e brings together roads recorded across the Mediterranean and adjacent inland regions. "
               L"Gold lines have two date limits. Ochre lines have only one. Pale lines show undated "
               L"routes or sections outside their recorded periods. A gold edge marks the selection. "
               L"Solid and dashed lines distinguish better located and conjectured routes. Optional "
               L"dotted lines are hypotheses and can be straight approximations. Neither "
               L"dates nor alignments establish continuous use. Coastal traces can overlap model water or "
               L"lagoons. They have not been moved to fit the shore.",
               L"Itiner-e · de Soto et al. · CC BY 4.0", L"https://doi.org/10.5281/zenodo.17122148");
    addReading(L"road-network", L"", L"Itiner-e · methods", L"https://doi.org/10.1038/s41597-025-06140-z");
    connect(networkIndex, desertRoad);
    connect(networkIndex, appia);
    if (!fs::exists(dataRoot / L"itiner-e.tsv"))
        return;
    map<int, bool> used;
    rows(L"itiner-e.tsv", 6, [&](auto& a) {
        int kind = a[4] == L"Certain" ? 0 : a[4] == L"Conjectured" ? 1 : a[4] == L"Hypothetical" ? 2 : -1;
        if (kind < 0 || (a[0] != L"appia" && a[0] != L"desert"))
            return;
        RoadPart r{0, a[0] == L"appia" ? appia : desertRoad, 0, 0, kind};
        wistringstream ids(a[1] + L" " + a[2] + L" " + a[3]);
        if (!(ids >> r.fid >> r.start >> r.end) || r.fid <= 0 || !used.emplace(r.fid, true).second ||
            abs(double(r.start)) > 1000 || abs(double(r.end)) > 1000 || (r.end && r.start > r.end))
            return;
        wistringstream in(a[5]);
        double x, y;
        wchar_t c;
        while (in >> ws && !in.eof()) {
            if (!(in >> x >> c >> y) || c != L',' || !(abs(x) <= 180 && abs(y) <= 90))
                return;
            r.path.emplace_back(x, y);
        }
        if (r.path.size() >= 2)
            roadParts.push_back(std::move(r));
    });
}
#include "road_studies.h"
#include "sea_records.h"
