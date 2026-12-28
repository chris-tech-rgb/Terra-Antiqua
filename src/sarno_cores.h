// Vogel & Märker (2011), Geoderma 160, table 1 and figure 3.
// Only the five preserved soils have tabulated positions. Italy zone 2
// is inferred from the grid. Treat the WGS84 positions as approximate.
struct BuriedSoil {
    const wchar_t *id, *survey, *label;
    double lon, lat;
    int ground, depth, thickness; // cm. Depth increases down from local ground.
    bool ironInPumice;
    const wchar_t* description;
    int top() const { return ground - depth; }
};
constexpr BuriedSoil sarnoSoils[] = {
    {L"sarno-11", L"DAI 11", L"West", 14.485308, 40.743865, 770, 610, 60, true,
     L"The thickest of these five soils contains pottery in sandy loam. Its lower part grades into loamy sand over older volcanic deposits."},
    {L"sarno-13", L"DAI 13", L"North", 14.491645, 40.746983, 890, 610, 50, false,
     L"River sediment underlies a fine silt loam containing pottery and charcoal. The soil starts at the same depth as in the west, but the ground here is 1.2 m higher."},
    {L"sarno-9", L"DAI 9", L"Middle", 14.492595, 40.745069, 760, 550, 30, false,
     L"Here the shallowest soil in the group contains pieces of travertine. An older layer begins 5.80 m down. Including it would overstate the Roman soil thickness."},
    {L"sarno-6", L"DAI 6", L"South", 14.492853, 40.743926, 610, 640, 30, true,
     L"This dark sandy loam is the deepest of the five buried surfaces. Pottery occurs near the top and base. Red and grey spots in the soil continue as much stronger staining in the pumice above."},
    {L"sarno-5", L"DAI 5", L"East", 14.494964, 40.743484, 570, 560, 30, true,
     L"Pottery lies below the top ten centimetres of a dark cultivated soil on river deposits. The strongest signs of fluctuating water occur above it in the volcanic cover."}
};
constexpr auto sarnoStudy = L"feature-sarno-plain";
constexpr auto soilReport = L"https://doi.org/10.1016/j.geoderma.2010.11.003";
Str soilMetres(int cm) {
    int n = abs(cm);
    return Str(cm < 0 ? L"−" : L"") + to_wstring(n / 100) + (n % 100 < 10 ? L".0" : L".") +
           to_wstring(n % 100) + L" m";
}
void appendSarnoSoils() {
    for (const auto& soil : sarnoSoils) {
        Record r;
        r.id = soil.id;
        r.x = soil.lon;
        r.y = soil.lat;
        r.span = .025;
        r.direct = true; // A sampled borehole, not a regional estimate.
        r.region = tr(L"Sarno plain");
        r.title = tr(L"Buried soil · Pompeii") + L" · " + tr(soil.label);
        r.kind = tr(L"Depth below local ground") + L"  " + soilMetres(soil.depth) +
                 L"  ·  " + tr(L"Soil thickness") + L"  " + to_wstring(soil.thickness) + L" cm";
        r.text = tr(soil.description);
        r.location = tr(soil.ironInPumice ? L"Iron staining in the overlying pumice"
                                         : L"No iron staining reported in the overlying pumice") +
                     (chinese ? L"\u3002" : L". ") + tr(L"The eruption dates the burial. Locations are approximate because the survey grid is inferred.");
        r.source = L"Vogel & Märker (2011) · " + Str(soil.survey) + L" · Table 1, Fig. 3";
        r.url = soilReport;
        r.a = r.b = 79;
        r.period = tr(L"Buried in 79 CE");
        ensure(byId.emplace(r.id, int(records.size())).second, "Duplicate Sarno soil");
        records.push_back(move(r));
    }
}
