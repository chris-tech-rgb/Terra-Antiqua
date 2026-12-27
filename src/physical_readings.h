// Included by Gazetteer. Six conventional physical mainlands are index subjects.
// They have no anchor, outlines, coordinate pick or date-specific geometry.
struct Reading {
    Str prose;
    vector<pair<Str, Str>> references;
};
map<int, Reading> readings;
void addReading(const Str& key, const Str& text, const Str& title, const Str& url) {
    const int row = find(key);
    if (row < 0)
        return;
    auto& item = readings[row];
    if (!text.empty()) {
        item.prose = text;
        // A reference is scoped to a whole entry. Never infer relationships from proximity.
        size_t start = 0;
        while ((start = text.find(L"[[", start)) != Str::npos) {
            auto end = text.find(L"]]", start + 2), sep = text.find(L':', start + 2);
            if (end == Str::npos || sep >= end)
                break;
            connect(row, find(text.substr(start + 2, sep - start - 2)));
            start = end + 2;
        }
    }
    if (url.starts_with(L"https://") || url.starts_with(L"http://"))
        item.references.emplace_back(title, url);
}
#include "ocean_reading.h"
#include "lake_reading.h"
void loadReadings() {
    if (!physical)
        return;
    auto mainland = [&](const Str& key, const Str& name) {
        if (find(key) >= 0)
            return;
        Entry e;
        e.key = key;
        e.category = 30;
        e.en = name;
        e.zh = translatedKey(e.en);
        if (key == L"reading-eurasia")
            e.aliases = L"Eurasia|" + translatedKey(L"Eurasian landmass");
        add(std::move(e));
    };
    mainland(L"reading-eurasia", L"Eurasian mainland");
    mainland(L"reading-africa", L"African mainland");
    mainland(L"reading-north-america", L"North American mainland");
    mainland(L"reading-south-america", L"South American mainland");
    mainland(L"reading-australia", L"Australian mainland");
    mainland(L"reading-antarctica", L"Antarctic mainland");
    addReading(L"reading-eurasia",
               L"Continuous land stretches from the [[marine-2:Atlantic]] to the [[marine-3:Pacific]]. This "
               L"mainland spans multiple tectonic plates and has no single plate outline.",
               L"Natural Earth 1:10M",
               L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/");
    addReading(L"reading-eurasia", L"", L"Hasterok et al. (2022)", L"https://zenodo.org/records/6586972");
    addReading(L"reading-africa",
               L"The [[river-4:Nile]] runs north to a delta on the [[marine-301:Mediterranean Sea]]. Off the "
               L"southeast coast, the [[marine-33:Mozambique Channel]] separates the mainland from "
               L"[[region-708:Madagascar]].",
               L"NASA Earth Observatory",
               L"https://science.nasa.gov/earth/earth-observatory/dust-sweeps-over-the-red-sea-5500/");
    addReading(
        L"reading-africa", L"", L"NASA Earth Observatory / Madagascar",
        L"https://science.nasa.gov/earth/earth-observatory/estuaries-northwest-coast-of-madagascar-50958/");
    addReading(L"reading-north-america",
               L"The [[region-722:Great Plains]] stretch east from the [[region-718:Rocky Mountains]]. The "
               L"mainland narrows to the south, where the [[region-634:Isthmus of Panama]] connects it to the "
               L"[[reading-south-america:South American mainland]].",
               L"USGS / Great Plains", L"https://www.usgs.gov/publications/geologic-story-great-plains");
    addReading(L"reading-north-america", L"", L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"reading-south-america",
               L"The [[region-634:Isthmus of Panama]] joins this landmass to the [[reading-north-america:North "
               L"American mainland]]. The [[river-2:Amazon]] drains the eastern slopes of the "
               L"[[region-717:Andes]] towards the [[marine-2:Atlantic]].",
               L"NASA / Amazon", L"https://science.nasa.gov/photojournal/mouth-of-the-amazon/");
    addReading(L"reading-south-america", L"", L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"reading-australia",
               L"The [[region-711:Great Dividing Range]] runs along the eastern side of the mainland. "
               L"[[marine-114:Bass Strait]] separates its southern coast from [[region-649:Tasmania]]. This "
               L"entry excludes the surrounding islands.",
               L"Geoscience Australia / Landforms",
               L"https://www.ga.gov.au/scientific-topics/national-location-information/geography/"
               L"largest-longest-highest");
    addReading(L"reading-australia", L"", L"Geoscience Australia / Bass Basin",
               L"https://www.ga.gov.au/bigobj/GA9148.pdf#page=7");
    addReading(
        L"reading-antarctica",
        L"The [[marine-24:Weddell Sea]] lies east of the [[region-772:Antarctic Peninsula]]. As grounded ice "
        L"flows out to sea it can form floating ice shelves. Their seaward fronts extend beyond the mainland.",
        L"NASA Earth Observatory / Weddell Sea",
        L"https://science.nasa.gov/earth/earth-observatory/antarctic-ice-north-of-the-weddell-sea-80548/");
    addReading(
        L"reading-antarctica", L"", L"Australian Antarctic Program / Ice shelves",
        L"https://www.antarctica.gov.au/about-antarctica/ice-and-atmosphere/sea-ice/fast-ice/ice-shelves/");
    addReading(L"region-714",
               L"The narrow mountain belt runs roughly north to south for about 2,500 km. Its highest peaks "
               L"are in the north. The [[river-111:Ural River]] rises in the southern part of the range.",
               L"NASA / Ural Mountains",
               L"https://science.nasa.gov/earth/earth-observatory/the-ural-mountains-87198/");
    addReading(L"region-714", L"", L"UNECE / Ch. 9",
               L"https://unece.org/DAM/env/epr/epr_studies/kazakhstan%20II.pdf#page=165");
    oceanReadings();
    lakeReadings();
    addReading(L"marine-203",
               L"This lower estuary receives fresh water from the [[river-23:St. Lawrence River]]. Seawater "
               L"enters from the [[marine-79:Gulf of Saint Lawrence]]. The river and its estuary have separate "
               L"reference locations.",
               L"Fisheries and Oceans Canada / Estuary and gulf",
               L"https://waves-vagues.dfo-mpo.gc.ca/Library/214822.pdf#page=22");
    addReading(L"marine-85",
               L"The [[river-99:Paraná]] and [[river-293:Uruguay]] discharge into this broad estuary. River "
               L"sediment mixes with salt water as the estuary widens towards the [[marine-2:Atlantic]].",
               L"NASA Earth Observatory / Rio de la Plata",
               L"https://science.nasa.gov/earth/earth-observatory/rio-de-la-plata-4028/");
    addReading(
        L"marine-228",
        L"The [[river-130:Oder]] enters this coastal lagoon before reaching the [[marine-36:Baltic Sea]]. The "
        L"present connection does not establish the positions of ancient outlets.",
        L"HELCOM / Oder basin, section 10.1",
        L"https://helcom.fi/wp-content/uploads/2025/05/"
        L"Inputs-of-nutrients-by-eleven-selected-rivers-in-the-Baltic-Sea-region-in-1995-to-2021.pdf#page=39");
    addReading(
        L"marine-254",
        L"This coastal lagoon opens into the [[marine-2:Atlantic]]. Along its inner shores, waves and currents "
        L"redistribute sediment into repeated pointed spits.",
        L"NASA / Lagoa dos Patos",
        L"https://science.nasa.gov/photojournal/where-on-earth-misr-mystery-image-quiz-6lagoa-dos-patos/");
    addReading(L"lake-1292",
               L"A long sand spit separates the lagoon from the [[marine-36:Baltic Sea]]. The "
               L"[[lake-1293:southwestern part]] shares this basin. Two index locations do not indicate two "
               L"separate lakes.",
               L"HELCOM / Vistula Lagoon", L"https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86");
    addReading(
        L"lake-1293",
        L"This southwestern reach continues into the [[lake-1292:northeastern part]] behind the same sand spit "
        L"on the [[marine-36:Baltic Sea]] coast. The index split does not mark a natural barrier.",
        L"HELCOM / Vistula Lagoon", L"https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86");

    addReading(L"region-840",
               L"The [[lake-465:Superior]], [[lake-466:Michigan]] and [[lake-467:Huron]] basins drain towards "
               L"[[lake-9:Erie]] and then [[lake-10:Ontario]]. From there the [[river-23:St. Lawrence River]] "
               L"carries water towards the ocean.",
               L"IJC / Great Lakes profile, Fig. 2", L"https://www.ijc.org/sites/default/files/M4.pdf");
    addReading(L"region-634",
               L"This narrow land bridge connects the [[reading-north-america:North American mainland]] with "
               L"the [[reading-south-america:South American mainland]] between the [[marine-15:Caribbean Sea]] "
               L"and the [[marine-3:Pacific]].",
               L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"region-748",
               L"This index part follows the range to the 180th meridian. The [[region-802:adjoining part]] "
               L"represents the same mountain system across that meridian.",
               L"Natural Earth 1:10M", L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
    addReading(L"region-802",
               L"The reference data split this range at the 180th meridian. The [[region-748:adjoining part]] "
               L"on the other side continues the same range.",
               L"Natural Earth 1:10M", L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
    for (auto key : {L"marine-0", L"marine-1", L"marine-2", L"marine-3", L"marine-5"})
        addReading(key, L"", L"NOAA / Ocean names", L"https://oceanservice.noaa.gov/facts/howmanyoceans.html");
    // Named points mark passage interiors. Their location is independent of any edge.
    auto strait = [&](const Str& key, const Str& text) {
        int row = find(key);
        if (row >= 0 && all[row].category == 1)
            addReading(key, text, L"Passage reference", all[row].source);
    };
    strait(L"strait-bering", L"This passage links the [[marine-111:Bering Sea]] in the south with the "
                             L"[[marine-46:Chukchi Sea]] in the north.");
    strait(L"strait-hormuz", L"Water entering or leaving the [[marine-25:Persian Gulf]] passes this "
                             L"constriction at its connection with the [[marine-60:Gulf of Oman]].");
    strait(L"strait-dover", L"The [[marine-69:English Channel]] narrows here before opening northeast into the "
                            L"[[marine-38:North Sea]].");
    strait(L"strait-messina", L"Along the northeastern tip of [[region-537:Sicily]], this narrow passage "
                              L"connects the [[marine-61:Tyrrhenian Sea]] and the [[marine-78:Ionian Sea]].");
    strait(L"strait-sunda", L"Between [[region-527:Java]] and [[region-652:Sumatra]], this passage leads from "
                            L"the [[marine-42:Java Sea]] into the [[marine-5:Indian Ocean]].");
    strait(L"strait-lombok", L"Water passes between [[region-143:Bali]] and [[region-142:Lombok]] from the "
                             L"[[marine-261:Bali Sea]] towards the [[marine-5:Indian Ocean]].");
    strait(L"strait-kerch",
           L"The [[marine-63:Sea of Azov]] opens south through the strait into the [[marine-7:Black Sea]]. "
           L"Shallow margins complicate reconstruction of its former width.");
    strait(L"strait-fram", L"Between [[region-707:Greenland]] and [[region-997:Svalbard]], this passage opens "
                           L"south from the [[marine-0:Arctic Ocean]] into the [[marine-29:Greenland Sea]].");
    strait(L"strait-luzon", L"North of [[region-529:Luzon]], channels between islands connect the "
                            L"[[marine-12:South China Sea]] to the [[marine-8:Philippine Sea]].");
}