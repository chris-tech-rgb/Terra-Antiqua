// Salomon et al., The Portus to Ostia Canal, tables 5.1 and 5.2.
// Field coordinates converted from EPSG:32633. Each date is an interval
// for one sample, with its elevation below the present Genoa datum in cm.
// Preserve ranges crossing the calendar and the left edge of the atlas.
struct DeltaCore {
    const wchar_t *id, *code;
    double lon, lat;
    const wchar_t *label, *description;
    struct Sample {
        int first, last, belowDatum;
        const wchar_t* material;
    };
    vector<Sample> samples;
};
const DeltaCore deltaCores[] = {
    {L"tiber-cpo2", L"CPO-2", 12.264681, 41.771468, L"Northern canal · west",
     L"Sand and gravel give way to fine sediment in the channel. The dated wood could have been carried in from older deposits.",
     {{-170, 15, 457, L"Wood"}}},
    {L"tiber-cpo3", L"CPO-3", 12.265295, 41.771769, L"Northern canal · east",
     L"Sand and gravel accumulated here as the channel may have shifted west. A bar on a bend forms inside a channel. It says little about a shoal at sea.",
     {{-45, 115, 258, L"Wood"}}},
    {L"tiber-isn1", L"ISN-1", 12.276392, 41.756484, L"Southern canal",
     L"The upper samples come from the canal fill. The much older plant remains below it predate the canal. Two shells rejected by the authors are excluded.",
     {{80, 240, 197, L"Wood"},
      {85, 245, 238, L"Charcoal"},
      {85, 245, 425, L"Plant remains"},
      {75, 235, 483, L"Charcoal"},
      {-805, -675, 595, L"Plant remains"},
      {-840, -795, 682, L"Plant remains"}}},
    {L"tiber-isf1", L"ISF-1", 12.276406, 41.75443, L"Former river mouth",
     L"Alternating gravel, sand and finer layers suggest the inner part of the old river mouth. This core does not locate the crest of an offshore bar.",
     {{-205, -45, 384, L"Charcoal"},
      {-395, -205, 471, L"Wood"},
      {-365, -190, 512, L"Seagrass"},
      {-455, -220, 561, L"Seagrass"},
      {-1160, -930, 1074, L"Shell"},
      {-1090, -880, 1109, L"Shell"}}},
};
constexpr auto deltaStudy = L"feature-portus-ostia-canal";
constexpr auto deltaReport =
    L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/ItalyWest/Portus/PortusOstiaCanal-Salomon2020.pdf";
void appendDeltaCores() {
    for (auto& core : deltaCores) {
        Record r;
        r.id = core.id;
        r.x = core.lon;
        r.y = core.lat;
        r.span = .085;
        r.direct = true;
        r.region = tr(L"Tiber delta");
        r.title = r.region + L" · " + tr(core.label);
        r.kind = tr(L"Sediment core · calibrated radiocarbon, 2σ");
        r.text = tr(core.description);
        r.location = tr(L"Depths below the modern Genoa datum. The dates apply to samples, not to navigation.");
        r.source = Str(L"Salomon et al. · ") + core.code + L" · Tables 5.1–5.2";
        r.url = Str(deltaReport) + L"#page=8";
        r.a = 500;
        r.b = -1000;
        for (auto& s : core.samples) {
            r.a = min(r.a, s.first);
            r.b = max(r.b, s.last);
            int cm = s.belowDatum;
            auto depth = to_wstring(cm / 100) + (cm % 100 < 10 ? L".0" : L".") + to_wstring(cm % 100);
            r.dates.push_back({s.first, s.last, tr(s.material) + L"  ·  −" + depth + L" m  ·  " +
                               labelYear(s.first) + L" – " + labelYear(s.last)});
        }
        stable_sort(r.dates.begin(), r.dates.end(), [](const Detail& a, const Detail& b) {
            return a.a < b.a;
        });
        r.period = tr(L"Sample ages") + L" · " + to_wstring(r.dates.size());
        ensure(byId.emplace(r.id, int(records.size())).second, "Duplicate Tiber core");
        records.push_back(move(r));
    }
}
