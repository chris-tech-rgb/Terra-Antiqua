// Included by Gazetteer. Curated phrases are scoped to ONE article. Matching
// a name in an audit never changes a link without a reviewed destination.
void linkPhrase(const Str& article, const Str& phrase, const Str& target) {
    int i = find(article), j = find(target);
    if (i < 0 || j < 0 || i == j || phrase.empty())
        return;
    auto& rules = links[i];
    auto prev = find_if(rules.begin(), rules.end(), [&](auto& r) { return r.first == phrase; });
    if (prev == rules.end())
        rules.push_back({phrase, j});
    else if (prev->second != j)
        prev->second = -1; // never choose between competing homonyms
    connect(i, j);
}

// Test the existing indexed rings, including holes. A bounding box is
// only a rejection test. Do not attach a lake to the nearest island.
bool containsAnchor(const Part& p, double x, double y) const {
    if (p.kind != 2 || x < p.w || x > p.e || y < p.s || y > p.n)
        return false;
    bool inside = false, prior = false;
    XY first{}, last{};
    auto edge = [&](XY v) {
        if ((last.y > y) != (v.y > y) &&
            x < last.x + (double(v.x) - last.x) * (y - last.y) / (double(v.y) - last.y))
            inside = !inside;
        last = v;
    };
    for (unsigned i = 0; i < p.count; ++i) {
        XY v = points[p.first + i];
        if (v.x == INT_MIN) {
            if (prior)
                edge(first);
            prior = false;
        } else if (prior) {
            edge(v);
        } else {
            first = last = v;
            prior = true;
        }
    }
    if (prior)
        edge(first);
    return inside;
}

// Some HydroLAKES area tags follow source-group assignments, putting
// even Baikal in Europe. Audit only that import, without modifying source
// files. Island evidence takes precedence. For ambiguous interior sites
// retain the shared landmass rather than drawing a Europe/Asia boundary.
void checkLakeRegions() {
    int ural = find(L"region-714");
    if (ural < 0 || all[ural].en != L"Ural Mountains" || !all[ural].shapes || offsets.empty())
        return;
    const auto& range = all[ural];
    for (auto& e : all) {
        if (e.category != 2 || (e.source != L"HL" && e.source != L"NE-L+HL") ||
            (e.region != L"Europe" && e.region != L"Oceania"))
            continue;
        if (e.key == L"hydro-9826" && abs(e.x + 68.2723283) < .00001 && abs(e.y - 12.0667740) < .00001) {
            e.region = L"Bonaire";
            continue;
        }
        int cell = clamp(int(90 - e.y), 0, 179) * 360 + clamp(int(e.x + 180), 0, 359);
        Str island;
        bool inPlain = false;
        for (unsigned j = offsets[cell]; j < offsets[cell + 1]; ++j) {
            auto& p = parts[refs[j]];
            auto& f = all[p.row];
            if ((f.category != 4 && f.key != L"region-643" && f.key != L"region-658") ||
                !containsAnchor(p, e.x * 1e6, e.y * 1e6))
                continue;
            if (f.category != 4)
                inPlain = true;
            else if (f.key == L"region-1029")
                island = f.en;
            else if (f.region == L"Europe" || f.region == L"Asia")
                island = f.region;
        }
        if (e.region == L"Oceania") {
            if (island == L"Kerguelen Islands")
                e.region = island;
            continue;
        }
        if (e.y < 42 || e.y > 82 || !e.shapes)
            continue;
        if (!island.empty()) {
            e.region = island;
        } else if (inPlain || (e.y < 70 && ((e.west > range.east) || e.east < -165))) {
            e.region = L"Asia";
        } else if (e.east >= range.west || e.east < -165) {
            e.region = e.y >= 70 ? L"Arctic region" : L"Eurasia";
        }
    }
}

void loadRegionalIndex(bool registerOnly) {
    if (!physical)
        return;
    using Kind = ReferenceType;
    struct Summit {
        double longitude, latitude;
        const wchar_t* region;
    };
    struct Page {
        const wchar_t *id, *title;
        Kind subject;
        const wchar_t *aliases, *text, *source, *url;
        Summit summit{}; // Only explicit, sourced mountain anchors enter the map label index.
    };
    static constexpr Page pages[] = {
#include "regional_pages.inc"
#include "reading_supplement.inc"
#include "routes.inc"
    };
    // Register every new subject first. Keep the original map IDs, layers,
    // and source positions on existing subjects. Never fabricate an anchor.
    if (registerOnly) {
        for (const auto& p : pages) {
            int i = find(p.id);
            const Str id = p.id;
            if (i < 0) {
                if (!id.starts_with(L"phys-") && !id.starts_with(L"feature-"))
                    continue;
                Entry e;
                e.category = GeographicReference;
                e.subject = p.subject;
                e.key = id;
                e.en = p.title;
                e.zh = translatedKey(p.title);
                if (p.summit.region) {
                    ensure(p.subject == Kind::Mountains, "Invalid summit subject");
                    e.category = 6;
                    e.x = p.summit.longitude;
                    e.y = p.summit.latitude;
                    e.region = p.summit.region;
                }
                i = add(std::move(e));
            }
            auto& entry = all[i];
            auto append = [&](const Str& word) {
                const Str norm = fold(word);
                if (norm.empty() || entry.words.find(L"|" + norm + L"|") != Str::npos)
                    return;
                if (!entry.aliases.empty())
                    entry.aliases += L"|";
                entry.aliases += word;
                entry.words += norm + L"|";
            };
            for (const Str& aliases : {Str(p.aliases), translatedKey(L"Other names / " + id)}) {
                wistringstream in(aliases);
                Str name;
                while (getline(in, name, L'|'))
                    append(name);
            }
            Str revised = translatedKey(L"Display name / " + id);
            if (!revised.empty()) {
                entry.zh = revised;
                entry.words += fold(revised) + L"|";
            }
        }
        // A volcano search should reach the flooded caldera. The islands
        // inside it keep the original search terms, not false synonyms.
        if (int i = find(L"feature-santorini-caldera"); i >= 0) {
            all[i].words += fold(L"Santorini volcano") + L"|" + fold(translatedKey(L"Santorini volcano")) + L"|";
            if (int k = find(L"volcano-kameni"); k >= 0) {
                auto& aliases = all[k].aliases;
                if (aliases == L"Kameni|Santorini" ||
                    aliases == L"Kameni|Santorini|" + translatedKey(L"Search term / Santorini"))
                    aliases = L"Kameni";
            }
        }
        return;
    }
    for (const auto& p : pages)
        addReading(p.id, p.text, p.source, p.url);
    addReading(
        L"region-683",
        L"The Pontic-Caspian steppe is a belt of temperate grassland stretching east from the plains "
        L"north of the [[marine-7:Black Sea]] towards the [[marine-19:Caspian Sea]]. To the northwest, "
        L"the grassland gradually gives way to forest-steppe. The [[river-116:Dnieper]] and "
        L"[[river-277:Don]] carry water from farther north across the steppe, while many small streams "
        L"in its western part dry up in summer.",
        L"Sukhodolov et al. / Rivers of Europe (2022), ch. 17",
        L"https://www.sciencedirect.com/science/article/abs/pii/B9780081026120000171");
    addReading(L"region-683", L"", L"Encyclopedia of Ukraine / Steppe",
               L"https://www.encyclopediaofukraine.com/display.asp?linkpath=pages%5CS%5CT%5CSteppe");
    addReading(L"region-683", L"", L"One Earth / Pontic Steppe",
               L"https://www.oneearth.org/ecoregions/pontic-steppe/");
    addReading(L"feature-vesuvius", L"", L"INGV · Deposits at Pompeii, 79 CE",
               L"https://www.ingv.it/en/stampa-urp/ufficio-stampa/comunicati-stampa/"
               L"pompei-determinata-la-durata-delle-correnti-piroclastiche-generate-dall-eruzione-del-vesuvio-del-79-d-c");
    addReading(L"feature-etna", L"", L"INGV · Historical eruptions, FG tephra",
               L"https://www.ct.ingv.it/risorse-e-servizi/database-of-etna-s-historical-eruptions?id=18&view=category");
    addReading(L"feature-etna", L"", L"Branca et al. · Geological map of Etna",
               L"https://www.ct.ingv.it/images/documenti/geological_map_Etna.pdf");
    addReading(L"feature-etna", L"", L"Pleiades · Aetna (mountain)", L"https://pleiades.stoa.org/places/462077");
    addReading(L"feature-taupo-volcano", L"", L"GeoNet · Lake and caldera",
               L"https://www.geonet.org.nz/about/volcano/taupo");
    addReading(L"feature-taupo-volcano", L"", L"Piva et al. · Eruption dating",
               L"https://doi.org/10.1038/s41598-023-42602-3");
    addReading(L"feature-santorini-caldera", L"", L"Smithsonian GVP · Santorini, 212040",
               L"https://volcano.si.edu/volcano.cfm?vn=212040");
    addReading(L"feature-chad-basin", L"", L"NASA / Lake Chad and its tributaries",
               L"https://science.nasa.gov/earth/earth-observatory/lake-chads-water-wetlands-and-dunes-154407/");
    addReading(L"feature-south-pole", L"", L"NSF / Interior ice sheet",
               L"https://www.nsf.gov/od/opp/ail/amundson-scott-south-pole-station");
    addReading(L"feature-gulf-stream", L"", L"NASA / The Gulf Stream",
               L"https://science.nasa.gov/earth/earth-observatory/the-gulf-stream-5432/");
    addReading(L"phys-west-antarctica", L"", L"Australian Antarctic Program / Antarctic geology",
               L"https://www.antarctica.gov.au/about-antarctica/geography-and-geology/geology/");
    addReading(L"lake-474", L"", L"NASA / Lake Baikal and its outlet",
               L"https://science.nasa.gov/earth/earth-observatory/melting-ice-on-lake-baikal-83646/");
    addReading(L"hydro-1457", L"", L"Ahlborn et al. · UIC3518", L"https://doi.pangaea.de/10.1594/PANGAEA.869941");
    addReading(L"road-appia", L"", L"Bordeaux itinerary · 611–612", L"https://topostext.org/work/231#611");
    addReading(L"road-appia", L"", L"Procopius · Wars V.14 · later description",
               L"https://www.gutenberg.org/files/20298/20298-h/20298-h.htm");
    addReading(L"road-appia", L"", L"UNESCO · Via Appia", L"https://whc.unesco.org/en/list/1708/");
    addReading(L"road-coptos", L"", L"Desert Networks · DN_ITI012",
               L"https://desertnetworks.huma-num.fr/itineraries/DN_ITI012");
    addReading(L"road-coptos", L"", L"Desert Networks · DN_ITI013",
               L"https://desertnetworks.huma-num.fr/itineraries/DN_ITI013");
    addReading(L"road-coptos", L"", L"Desert Networks · DN_ITI014",
               L"https://desertnetworks.huma-num.fr/itineraries/DN_ITI014");
    addReading(L"voyage-miletus", L"", L"Tuna · Knidos and the island passage",
               L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Turkey/Knidos-Tuna2012.pdf#page=23");
    addReading(L"voyage-miletus", L"", L"Acts 20:15–17, 38", L"https://bible.usccb.org/bible/acts/20");
    addReading(
        L"voyage-miletus", L"", L"Cambridge · Chronology, p. xx",
        L"https://assets.cambridge.org/97805217/81558/frontmatter/9780521781558_frontmatter.pdf#page=19");
    struct Mention {
        const wchar_t *article, *target, *name;
    };
    static constexpr Mention phrases[] = {
#include "regional_mentions.inc"
#include "reading_supplement_links.inc"
    };
    for (const auto& [article, target, name] : phrases) {
        linkPhrase(article, name, target);
        const auto label = translatedKey(Str(L"Mention / ") + article + L" / " + name);
        if (!label.empty() && label != name)
            linkPhrase(article, label, target);
    }
}
