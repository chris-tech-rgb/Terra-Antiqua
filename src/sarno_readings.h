// WMD-CAM / XHY-VES. The soil survey belongs to the plain, not to
// the settlement with the same name. No point geometry for former inlets.
map<int, vector<Str>> sarnoNotes;
void loadSarnoStudy(bool physical) {
    for (const auto& soil : sarnoSoils) {
        Entry e;
        e.key = L"site-" + Str(soil.id);
        e.en = L"Buried soil at Pompeii · " + Str(soil.label);
        e.zh = translatedKey(e.en);
        e.region = L"Europe";
        e.category = 10;
        e.x = soil.lon;
        e.y = soil.lat;
        e.source = soil.id;
        e.aliases = soil.survey;
        add(std::move(e));
    }
    if (!physical) return;
    auto page = [&](const Str& key, const Str& title, ReferenceType subject, const Str& aliases) {
        Entry e;
        e.key = key;
        e.en = title;
        e.zh = translatedKey(e.en);
        e.category = GeographicReference;
        e.subject = subject;
        e.aliases = aliases;
        add(std::move(e));
    };
    page(L"feature-sarno-plain", L"Sarno plain", ReferenceType::Plains,
         L"Sarno River plain|Pompeii paleosols|Pompeii palaeosols|Pompeii buried soils|Moreggine");
    page(L"feature-sarno-river", L"Sarno River", ReferenceType::Rivers,
         L"River Sarno|Paleo-Sarno|Sarno floodplain");
    page(L"feature-pompeii-hill", L"Pompeii hill", ReferenceType::Mountains,
         L"Pompeii lava plateau|Pompeii volcanic hill|Pompei hill");
    page(L"feature-bottaro", L"Bottaro dune ridges", ReferenceType::Coasts,
         L"Bottaro coastal ridge|Bottaro dunal ridge");
    page(L"feature-curati", L"Masseria Curati depression", ReferenceType::Basins,
         L"Masseria Curati|Pompeii back-ridge depression");
    const int plain = find(sarnoStudy);
    for (const auto& soil : sarnoSoils) {
        auto key = L"site-" + Str(soil.id);
        addReading(key, soil.description, records.at(byId.at(soil.id)).source, soilReport);
        connect(plain, find(key));
    }
    auto more = [&](const Str& key, const Str& body) {
        int row = find(key);
        sarnoNotes[row].push_back(body);
        connectReading(row, body);
    };
    addReading(L"feature-sarno-plain",
               L"The Sarno plain opens onto the [[feature-journey-433059:Bay of Naples]]. In 79 CE [[settlement-pompeii:Pompeii]] stood on a [[feature-pompeii-hill:volcanic hill]] above the plain. South of the city, five drill cores preserve soil buried by the eruption of [[feature-vesuvius:Vesuvius]].",
               L"Vogel & Märker (2011) · Table 1, Figs. 1–3", soilReport);
    addReading(L"feature-sarno-plain", L"",
               L"Vogel et al. (2011) · Fig. 3, p. 14", L"https://geologicacarpathica.com/data/articles/540.pdf");
    addReading(L"feature-sarno-plain", L"",
               L"Vignola et al. (2022) · Figs. 2–5", L"https://link.springer.com/article/10.1007/s00334-021-00847-w");
    addReading(L"feature-sarno-plain", L"",
               L"Aiello et al. (2024) · Tables 3–4, Fig. 8", L"https://www.mdpi.com/2073-445X/13/8/1198");
    addReading(L"feature-sarno-plain", L"",
               L"Seismic microzonation of Pompeii (2022) · Geology", L"https://www.mdpi.com/2076-3263/12/7/275");
    more(L"feature-sarno-plain",
         L"The west and north soils both lie 6.10 m below ground. The northern drilling started 1.20 m higher, so the buried surface there also lies 1.20 m higher today.");
    more(L"feature-sarno-plain",
         L"In three cores, rusty patches extend into the pumice above the soil. Water moved through those layers after the eruption. These patches alone cannot tell us which fields were wet before burial.");
    more(L"feature-sarno-plain",
         L"Away from the sampled fields, the [[feature-sarno-river:Sarno River]] floodplain had patches of freshwater marsh. Farther west, marine fossils point to shallow water behind the [[feature-bottaro:Bottaro dunes]].");
    more(L"feature-sarno-plain",
         L"A regional model places the ancient shore 1.1–1.3 km inland in the middle of the plain, but only 50–150 m inland near the flanking slopes. The test error in burial depth averaged 1.68 m in absolute terms. Applying a single offset would move the coast too far in some places.");
    addReading(L"feature-sarno-river",
               L"The Sarno River crosses the [[feature-sarno-plain:Sarno plain]] south of [[settlement-pompeii:Pompeii]] on its way to the [[feature-journey-433059:Bay of Naples]]. Fine sediment on its floodplain trapped plant remains where water collected in low hollows.",
               L"Vignola et al. (2022) · Figs. 2–5", L"https://link.springer.com/article/10.1007/s00334-021-00847-w");
    addReading(L"feature-sarno-river", L"",
               L"Vogel & Märker (2011) · Table 1, Figs. 1–3", soilReport);
    addReading(L"feature-sarno-river", L"",
               L"Vogel et al. (2011) · Fig. 3, p. 14", L"https://geologicacarpathica.com/data/articles/540.pdf");
    addReading(L"feature-sarno-river", L"",
               L"Aiello et al. (2024) · Tables 3–4, Fig. 8", L"https://www.mdpi.com/2073-445X/13/8/1198");
    more(L"feature-sarno-river",
         L"Near the foot of [[feature-pompeii-hill:Pompeii hill]], pollen and sediments indicate a patchwork of freshwater marsh and dry ground. A separate pair of cores farther south contained rounded pumice in mud. This could record standing water or a channel where the material was reworked.");
    more(L"feature-sarno-river",
         L"The cores do not trace a continuous navigable channel to the city. The shallow marine deposits in the [[feature-curati:Masseria Curati depression]] come from a different part of the plain.");
    addReading(L"feature-pompeii-hill",
               L"Pompeii hill rises above the [[feature-sarno-plain:Sarno plain]]. Older lava forms the bedrock under [[settlement-pompeii:Pompeii]]. The eruption of [[feature-vesuvius:Vesuvius]] in 79 CE buried a town that already stood on high ground.",
               L"Seismic microzonation of Pompeii (2022) · Geology", L"https://www.mdpi.com/2076-3263/12/7/275");
    addReading(L"feature-pompeii-hill", L"",
               L"Vignola et al. (2022) · Figs. 2–5", L"https://link.springer.com/article/10.1007/s00334-021-00847-w");
    addReading(L"feature-pompeii-hill", L"",
               L"Aiello et al. (2024) · Tables 3–4, Fig. 8", L"https://www.mdpi.com/2073-445X/13/8/1198");
    more(L"feature-pompeii-hill",
         L"At the foot of the hill, the [[feature-sarno-river:river floodplain]] and the [[feature-curati:coastal depression]] preserve different traces of water. The city blocks on the hill give a useful point of comparison with these lower settings.");
    addReading(L"feature-bottaro",
               L"The Bottaro dune ridges are belts of coastal sand southwest of [[settlement-pompeii:Pompeii]]. They grew in several stages before 79 CE, leaving lower ground between the dunes and [[feature-pompeii-hill:the hill beneath the town]].",
               L"Seismic microzonation of Pompeii (2022) · Geology", L"https://www.mdpi.com/2076-3263/12/7/275");
    addReading(L"feature-bottaro", L"",
               L"Aiello et al. (2024) · Tables 3–4, Fig. 8", L"https://www.mdpi.com/2073-445X/13/8/1198");
    more(L"feature-bottaro",
         L"Marine shells in the [[feature-curati:Masseria Curati depression]] suggest that seawater reached behind the ridges. The dunes alone cannot locate an opening to the sea.");
    addReading(L"feature-curati",
               L"The Masseria Curati depression lies between [[feature-pompeii-hill:Pompeii hill]] and the [[feature-bottaro:Bottaro dune ridges]]. Marine fossils in buried sands suggest shallow seawater occupied part of this hollow when the eruption began in 79 CE.",
               L"Aiello et al. (2024) · Tables 3–4, Fig. 8", L"https://www.mdpi.com/2073-445X/13/8/1198");
    more(L"feature-curati",
         L"Aiello and colleagues interpret the fossil assemblages as ranging from the water’s edge to about 5 m deep. That range describes habitats sampled at several points. It gives no safe minimum depth for a ship.");
    more(L"feature-curati",
         L"The connection with the open sea and the site of a harbour serving [[settlement-pompeii:Pompeii]] remain open questions. No port basin or entrance has been drawn here.");
}
