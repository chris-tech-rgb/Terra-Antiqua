// Included by Gazetteer. Six conventional physical mainlands are index subjects.
// They have no anchor, outlines, coordinate pick or date-specific geometry.
struct Reading {
    Str prose;
    vector<pair<Str, Str>> references;
};
map<int, Reading> readings;
void connectReading(int row, const Str& text) {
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
void addReading(const Str& key, const Str& text, const Str& title, const Str& url) {
    const int row = find(key);
    if (row < 0)
        return;
    auto& item = readings[row];
    if (!text.empty()) {
        item.prose = text;
        connectReading(row, text);
    }
    if (url.starts_with(L"https://") || url.starts_with(L"http://"))
        item.references.emplace_back(title, url);
}
#include "ocean_reading.h"
#include "lake_reading.h"
#include "harbour_reading.h"
#include "mainland_relief.h"
#include "area_readings.h"
#include "regional_guides.h"
#include "reading_batch.h"
#include "key_readings.h"
#include "regional_index.h"
#include "settlements.h"
#include "transport.h"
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
    addReading(
        L"reading-eurasia",
        L"The Eurasian mainland is Earth’s largest continuous landmass. It extends from the "
        L"[[marine-2:Atlantic]] in the west to the [[marine-3:Pacific]] in the east. Across the "
        L"[[region-643:West Siberian Plain]], the [[river-24:Ob]] flows north towards the [[marine-0:Arctic "
        L"Ocean]]. Farther south, the [[region-716:Himalayas]] rise along the southern edge of the "
        L"[[region-733:Tibetan Plateau]], above the lowlands of the [[region-725:Indian subcontinent]].",
        L"Natural Earth / Land", L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/");
    addReading(L"reading-eurasia", L"", L"NASA / West Siberian Plain",
               L"https://science.nasa.gov/earth/earth-observatory/west-siberian-plain-6160/");
    addReading(L"reading-eurasia", L"", L"NASA / Ob River",
               L"https://science.nasa.gov/earth/earth-observatory/flooding-on-the-ob-river-18558/");
    addReading(L"reading-eurasia", L"", L"USGS / Himalayan collision",
               L"https://pubs.usgs.gov/gip/dynamic/himalaya.html");
    addReading(L"reading-eurasia", L"", L"Yang et al. / Regional geography and names",
               L"https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml");
    addReading(
        L"reading-africa",
        L"The African mainland straddles the equator between the [[marine-2:Atlantic]] and [[marine-5:Indian "
        L"Ocean]]. The [[region-730:Sahara]] occupies much of the north. On its eastern side the "
        L"[[river-4:Nile]] crosses the desert to the [[marine-301:Mediterranean]]. Farther south, the "
        L"[[region-723:Congo Basin]] spans the equator and drains west to the [[marine-2:Atlantic]].",
        L"NASA / Nile", L"https://science.nasa.gov/photojournal/the-nile/");
    addReading(L"reading-africa", L"", L"NASA / Congo Basin",
               L"https://science.nasa.gov/earth/earth-observatory/cloudy-congo-river-basin-144608/");
    addReading(L"reading-africa", L"", L"NASA / Relief of Africa",
               L"https://science.nasa.gov/photojournal/srtm-data-release-for-africa-colored-height/");
    addReading(L"reading-north-america",
               L"The North American mainland stretches from the [[marine-0:Arctic Ocean]] to the "
               L"[[region-634:Isthmus of Panama]], where it joins the [[reading-south-america:South American "
               L"mainland]]. The [[region-722:Great Plains]] slope east from the [[region-718:Rocky "
               L"Mountains]]. The [[river-3:Mississippi]] system drains much of the interior between those "
               L"mountains and the [[region-675:Appalachians]] into the [[marine-16:Gulf of Mexico]].",
               L"USGS / Great Plains", L"https://www.usgs.gov/publications/geologic-story-great-plains");
    addReading(L"reading-north-america", L"", L"USGS / Mississippi basin",
               L"https://www.usgs.gov/educational-resources/"
               L"fragile-fringe-mississippi-river-draining-a-majority-united-states");
    addReading(L"reading-north-america", L"", L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"reading-south-america",
               L"The South American mainland lies between the [[marine-3:Pacific]] and the "
               L"[[marine-2:Atlantic]]. Its northern end joins the [[reading-north-america:North American "
               L"mainland]] at the [[region-634:Isthmus of Panama]]. The [[region-717:Andes]] run close to the "
               L"western coast. On their eastern side, tributaries spread across the broad [[region-724:Amazon "
               L"Basin]] and feed the [[river-2:Amazon]] on its way to the [[marine-2:Atlantic]].",
               L"NASA / Andes",
               L"https://science.nasa.gov/earth/earth-observatory/south-americas-west-coast-wonders-150767/");
    addReading(L"reading-south-america", L"", L"NASA / Amazon",
               L"https://science.nasa.gov/earth/earth-observatory/amazon-river-in-the-atlantic-ocean-7021/");
    addReading(L"reading-south-america", L"", L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"reading-australia",
               L"The Australian mainland lies between the [[marine-5:Indian Ocean]] and the "
               L"[[marine-3:Pacific]]. Inland lowlands separate the [[region-731:Western Plateau]] from the "
               L"eastern highlands. The [[region-711:Great Dividing Range]] separates short rivers flowing to "
               L"the east coast from inland drainage, including the [[region-635:Murray–Darling basin]] in the "
               L"southeast. [[marine-114:Bass Strait]] separates the mainland from [[region-649:Tasmania]].",
               L"Geoscience Australia / Landforms",
               L"https://www.ga.gov.au/scientific-topics/national-location-information/geography/"
               L"history-of-australian-landforms");
    addReading(L"reading-australia", L"", L"Bureau of Meteorology / Murray basin",
               L"https://awo.bom.gov.au/assets/notes/publications/"
               L"Murray_Basin_National_Hydrological_Projections_Assessment_Report.pdf#page=12");
    addReading(L"reading-australia", L"", L"Geoscience Australia / Bass Basin",
               L"https://www.ga.gov.au/bigobj/GA9148.pdf#page=7");
    addReading(
        L"reading-antarctica",
        L"The Antarctic mainland surrounds the South Pole and is encircled by the [[marine-1:Southern Ocean]]. "
        L"An ice sheet covers most of the land. The [[region-748:Transantarctic Mountains]] extend from the "
        L"[[marine-302:Ross Sea]] to the [[marine-24:Weddell Sea]], separating East Antarctica and West Antarctica. Where "
        L"the ice flows out over the sea, it can form floating shelves whose fronts lie beyond the coast.",
        L"Australian Antarctic Program / Geology",
        L"https://www.antarctica.gov.au/about-antarctica/geography-and-geology/geology/");
    addReading(L"reading-antarctica", L"", L"Australian Antarctic Program / Geography",
               L"https://www.antarctica.gov.au/about-antarctica/geography-and-geology/geography/");
    addReading(
        L"reading-antarctica", L"", L"Australian Antarctic Program / Ice shelves",
        L"https://www.antarctica.gov.au/about-antarctica/ice-and-atmosphere/sea-ice/fast-ice/ice-shelves/");
    addReading(L"region-725",
               L"The Indian subcontinent projects south from the [[reading-eurasia:Eurasian mainland]] into "
               L"the [[marine-5:Indian Ocean]]. Below the [[region-716:Himalayas]] lies the "
               L"[[region-689:Indo-Gangetic Plain]]. Farther south, the [[region-693:Deccan Plateau]] occupies "
               L"much of the peninsula. This physical region extends beyond the peninsula. Some wider uses "
               L"include nearby islands such as [[region-648:Sri Lanka]]. The [[plate-indian:Indian Plate]] "
               L"also carries ocean floor and has a different extent.",
               L"Yang et al. / Regional geography and names",
               L"https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml");
    addReading(L"region-725", L"", L"IGNOU / Geography of the plains",
               L"https://egyankosh.ac.in/bitstream/123456789/29596/1/Unit-1.pdf#page=6");
    addReading(L"region-725", L"", L"Hasterok et al. / Tectonic plates",
               L"https://doi.org/10.5281/zenodo.6586972");
    addReading(L"region-689",
               L"The Indo-Gangetic Plain is a broad belt of low ground along the southern foot of the "
               L"[[region-716:Himalayas]]. Rivers descending from the mountains deposit sediment here. Water "
               L"drains west through the [[river-56:Indus]] system and east through the [[river-55:Ganges]] "
               L"system across the northern [[region-725:Indian subcontinent]].",
               L"IGNOU / Geography of the plains",
               L"https://egyankosh.ac.in/bitstream/123456789/29596/1/Unit-1.pdf#page=6");
    addReading(L"region-689", L"", L"Yang et al. / Regional geography and names",
               L"https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml");
    addReading(L"region-689", L"", L"NATMO / River basins",
               L"https://geoportal.natmo.gov.in/sites/default/files/RIVER%20BASINS.pdf#page=1");
    addReading(L"region-693",
               L"The Deccan Plateau forms much of the upland interior of the southern [[region-725:Indian "
               L"subcontinent]]. The western rim rises above the coastal plain. The [[river-179:Godavari]] and "
               L"[[river-279:Krishna]] cross the plateau eastward towards the [[marine-11:Bay of Bengal]].",
               L"Yang et al. / Regional geography and names",
               L"https://www.anthropol.ac.cn/article/2023/1000-3193/1000-3193-42-03-398.shtml");
    addReading(L"region-693", L"", L"NATMO / River basins",
               L"https://geoportal.natmo.gov.in/sites/default/files/RIVER%20BASINS.pdf#page=1");
    addReading(L"region-716",
               L"The Himalayas form a mountain arc along the southern edge of the [[region-733:Tibetan "
               L"Plateau]]. The range rose as the [[plate-indian:Indian Plate]] collided with the "
               L"[[plate-eurasian:Eurasian Plate]]. Streams cutting through its southern slopes carry sediment "
               L"onto the [[region-689:Indo-Gangetic Plain]].",
               L"USGS / Himalayan collision", L"https://pubs.usgs.gov/gip/dynamic/himalaya.html");
    addReading(L"region-716", L"", L"IGNOU / Geography of the plains",
               L"https://egyankosh.ac.in/bitstream/123456789/29596/1/Unit-1.pdf#page=6");
    addReading(L"region-714",
               L"The narrow mountain belt runs roughly north to south for about 2,500 km. Its highest peaks "
               L"are in the north. The [[river-111:Ural River]] rises in the southern part of the range.",
               L"NASA / Ural Mountains",
               L"https://science.nasa.gov/earth/earth-observatory/the-ural-mountains-87198/");
    addReading(L"region-714", L"", L"UNECE / Ch. 9",
               L"https://unece.org/DAM/env/epr/epr_studies/kazakhstan%20II.pdf#page=165");
    oceanReadings();
    lakeReadings();
    harbourReadings();
    mainlandReliefReadings();
    areaReadings();
    regionalGuides();
    readingBatch();
    addReading(L"region-705",
               L"Anatolia, also called Asia Minor, is a peninsula in the west of [[reading-eurasia:Eurasia]]. "
               L"The [[marine-7:Black Sea]] lies to the north, the [[marine-100:Aegean Sea]] to the west and "
               L"the [[marine-301:Mediterranean]] to the south. The [[region-241:Taurus Mountains]] rise along "
               L"the southern edge of the interior plateau.",
               L"WHRO / Anatolian Peninsula and Taurus Mountains",
               L"https://digitallearning.whro.org/courses/worldgeography/mod8/top1/documents/"
               L"mod8top1_content_physical.pdf#page=3");
    addReading(L"region-848",
               L"The North Island Volcanic Plateau occupies the centre of New Zealand’s [[region-846:North "
               L"Island]]. Volcanic cones rise above the plateau and [[lake-1323:Lake Taupo]] fills a large "
               L"volcanic depression.",
               L"Te Ara / Volcanic Plateau", L"https://teara.govt.nz/en/volcanic-plateau-region");
    addReading(
        L"region-356",
        L"The Bodélé Depression is a low part of the northern Chad basin, south of the [[region-542:Tibesti "
        L"Mountains]]. Wind can lift fine sediment from the exposed floor of the [[basin-bodele:former lake]].",
        L"NASA / Dust from the Bodele Depression",
        L"https://science.nasa.gov/earth/earth-observatory/dust-plumes-from-the-bodele-depression-36266/");
    addReading(
        L"region-637",
        L"The Tarim Basin is an inland drainage basin between the [[region-713:Tian Shan]] in the north and "
        L"the [[region-673:Kunlun Mountains]] in the south. The [[region-466:Taklamakan]] fills much of its "
        L"interior. Water has no outlet to the ocean, so salts accumulate as water evaporates.",
        L"NASA / Tarim Basin and Taklimakan",
        L"https://science.nasa.gov/earth/earth-observatory/dust-and-clouds-over-the-taklimakan-desert-50040/");
    addReading(
        L"region-466",
        L"The Taklamakan is a sand desert in the [[region-637:Tarim Basin]]. High mountains limit the supply "
        L"of moisture from outside the basin. Wind shifts the sand, forming extensive fields of mobile dunes.",
        L"NASA / Tarim Basin and Taklimakan",
        L"https://science.nasa.gov/earth/earth-observatory/dust-and-clouds-over-the-taklimakan-desert-50040/");

    connect(find(L"region-508"), find(L"river-1"));
    connect(find(L"river-111"), find(L"marine-19"));
    connect(find(L"water-tae-rak"), find(L"reading-australia"));
    connect(find(L"site-chilika"), find(L"hydro-1506"));
    connect(find(L"site-chad-ng29"), find(L"lake-479"));
    connect(find(L"site-chad-ng32"), find(L"lake-479"));
    connect(find(L"site-aral-regression"), find(L"lake-1346"));
    addReading(
        L"basin-lop",
        L"Lop Nur occupies a low, saline basin at the eastern end of the [[region-637:Tarim Basin]]. As inflow "
        L"varied, shallow water spread across the lake floor or retreated, exposing salt-rich sediments. The "
        L"central section records [[change-lop-early:earlier wet phases]] without fixing the shores.",
        L"Liu et al. (2016), section YKD0301", L"https://doi.org/10.1016/j.quascirev.2016.07.016");
    addReading(L"basin-bodele",
               L"The Bodélé palaeolake lay in the [[region-356:Bodélé Depression]], northeast of "
               L"[[lake-479:Lake Chad]]. Delta sediments record inflow from the south. How long water "
               L"persisted across the [[change-bodele:floor of the northern basin]] remains uncertain.",
               L"Armitage et al. (2015), CH62, figure 1c", L"https://doi.org/10.1073/pnas.1417655112");
    addReading(L"volcano-kameni",
               L"The Kameni islands are volcanic islands in the flooded caldera of Santorini in the "
               L"[[marine-100:Aegean Sea]]. Successive eruptions built up the central cones. The "
               L"[[change-kameni:early islets]] had different outlines from the islands seen today.",
               L"Smithsonian, Global Volcanism Program", L"https://volcano.si.edu/volcano.cfm?vn=212040");
    addReading(
        L"plain-ravenna",
        L"The Ravenna coastal plain lies along the western [[marine-73:Adriatic Sea]]. Low ridges alternate "
        L"with shallow depressions. Later sediment buried parts of this [[change-ravenna:earlier relief]].",
        L"Abballe (2025), palaeosurfaces", L"https://doi.org/10.5281/zenodo.14534157");

    addReading(L"marine-203",
               L"The lower St. Lawrence Estuary widens toward the [[marine-79:Gulf of Saint Lawrence]] "
               L"on the eastern side of [[reading-north-america:North America]]. Fresh water from the "
               L"[[river-23:St. Lawrence River]] meets salt water entering from the gulf.",
               L"Fisheries and Oceans Canada / Estuary and gulf",
               L"https://waves-vagues.dfo-mpo.gc.ca/Library/214822.pdf#page=22");
    addReading(L"marine-85",
               L"The Río de la Plata is a broad estuary on the southeastern coast of "
               L"[[reading-south-america:South America]]. The [[river-99:Paraná]] and "
               L"[[river-293:Uruguay]] rivers meet at its head. Their sediment-laden water mixes with "
               L"seawater as the estuary widens toward the [[marine-2:Atlantic]].",
               L"NASA Earth Observatory / Rio de la Plata",
               L"https://science.nasa.gov/earth/earth-observatory/rio-de-la-plata-4028/");
    addReading(
        L"marine-228",
        L"Szczecin Lagoon lies at the mouth of the [[river-130:Oder]] on the southern coast of "
        L"the [[marine-36:Baltic Sea]]. Three channels now drain the lagoon into the sea. Their "
        L"present positions do not establish where the ancient outlets lay.",
        L"HELCOM / Oder basin, section 10.1",
        L"https://helcom.fi/wp-content/uploads/2025/05/"
        L"Inputs-of-nutrients-by-eleven-selected-rivers-in-the-Baltic-Sea-region-in-1995-to-2021.pdf#page=39");
    addReading(
        L"marine-254",
        L"Patos Lagoon is a long coastal lagoon on the [[marine-2:Atlantic]] shore of "
        L"southeastern [[reading-south-america:South America]]. Waves and currents move sand "
        L"along the inner shores, building a series of pointed spits that project into the "
        L"lagoon.",
        L"NASA / Lagoa dos Patos",
        L"https://science.nasa.gov/photojournal/where-on-earth-misr-mystery-image-quiz-6lagoa-dos-patos/");
    addReading(L"lake-1292",
               L"The northeastern part of the Vistula Lagoon lies behind a long sand spit on the "
               L"southeastern shore of the [[marine-36:Baltic Sea]]. Its shallow waters continue into "
               L"the [[lake-1293:southwestern part]] of the same lagoon.",
               L"HELCOM / Vistula Lagoon", L"https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86");
    addReading(L"lake-1293",
               L"The southwestern part of the Vistula Lagoon extends along the landward side of a sand "
               L"spit on the [[marine-36:Baltic Sea]] coast. The lagoon continues into its "
               L"[[lake-1292:northeastern part]] without a natural divide between the two mapped "
               L"sections.",
               L"HELCOM / Vistula Lagoon", L"https://helcom.fi/wp-content/uploads/2019/10/BSEP91.pdf#page=86");

    addReading(L"region-840",
               L"The Great Lakes form a chain of freshwater basins in eastern "
               L"[[reading-north-america:North America]]. [[lake-465:Lake Superior]] drains into the "
               L"connected waters of [[lake-466:Michigan]] and [[lake-467:Huron]]. Water flows on to "
               L"[[lake-9:Erie]], then through the [[river-88:Niagara River]] to [[lake-10:Ontario]] "
               L"and out through the [[river-23:St. Lawrence River]].",
               L"IJC / Great Lakes profile, Fig. 2", L"https://www.ijc.org/sites/default/files/M4.pdf");
    addReading(L"region-634",
               L"The Isthmus of Panama is the narrow land bridge joining [[reading-north-america:North "
               L"America]] to [[reading-south-america:South America]]. Its northern coast faces the "
               L"[[marine-15:Caribbean Sea]], while its southern coast curves around the "
               L"[[marine-105:Gulf of Panama]] on the [[marine-3:Pacific]] side.",
               L"Smithsonian / Panama",
               L"https://nationalzoo.si.edu/sites/default/files/documents/facts_about_panama_2018.pdf#page=1");
    addReading(L"region-748",
               L"The Transantarctic Mountains form a divide between the eastern and western ice sheets "
               L"of [[reading-antarctica:Antarctica]]. This section borders the [[marine-302:Ross Sea]]"
               L" and continues into the [[region-802:adjoining section]] across the 180th meridian.",
               L"Natural Earth 1:10M", L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
    addReading(L"region-802",
               L"The Transantarctic Mountains extend across [[reading-antarctica:Antarctica]] between "
               L"its eastern and western ice sheets. Across the 180th meridian, the "
               L"[[region-748:adjoining section]] follows the shore of the [[marine-302:Ross Sea]].",
               L"Natural Earth 1:10M", L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
    for (auto key : {L"marine-0", L"marine-1", L"marine-2", L"marine-3", L"marine-5"})
        addReading(key, L"", L"NOAA / Ocean names", L"https://oceanservice.noaa.gov/facts/howmanyoceans.html");
    // Named points mark passage interiors. Their location is independent of any edge.
    auto strait = [&](const Str& key, const Str& text) {
        int row = find(key);
        if (row >= 0 && all[row].category == 1)
            addReading(key, text, L"Passage reference", all[row].source);
    };
    strait(L"strait-bering",
           L"Bering Strait is the narrow passage between the [[region-470:Chukchi Peninsula]] and "
           L"the [[region-296:Seward Peninsula]]. Water from the [[marine-111:Bering Sea]] flows "
           L"mainly north into the [[marine-46:Chukchi Sea]], linking the [[marine-3:Pacific]] and "
           L"[[marine-0:Arctic]] oceans.");
    strait(L"strait-hormuz",
           L"The Strait of Hormuz bends around the tip of the [[region-284:Musandam Peninsula]]. It"
           L" is the only marine passage from the [[marine-25:Persian Gulf]] into the "
           L"[[marine-60:Gulf of Oman]].");
    strait(L"strait-dover",
           L"The Strait of Dover is the narrowest part of the [[marine-69:English Channel]]. It "
           L"separates southeastern [[region-655:Great Britain]] from the "
           L"[[reading-eurasia:Eurasian mainland]] and opens northeast into the [[marine-38:North "
           L"Sea]].");
    strait(L"strait-messina",
           L"The Strait of Messina runs along the northeastern shore of [[region-537:Sicily]], "
           L"linking the [[marine-61:Tyrrhenian Sea]] in the north with the [[marine-78:Ionian "
           L"Sea]] in the south. Tides generate waves below the surface where layers of different "
           L"density meet.");
    strait(L"strait-sunda",
           L"Sunda Strait is the tidal passage between [[region-652:Sumatra]] and "
           L"[[region-527:Java]]. It opens northeast into the [[marine-42:Java Sea]] and southwest "
           L"into the [[marine-5:Indian Ocean]]. Strong tides can rapidly alter the surface "
           L"currents.");
    strait(L"strait-lombok",
           L"Lombok Strait is a passage between [[region-143:Bali]] to the west and "
           L"[[region-142:Lombok]] to the east. It carries water south from the [[marine-261:Bali "
           L"Sea]] into the [[marine-5:Indian Ocean]] along one branch of the flow through the "
           L"archipelago.");
    strait(L"strait-kerch",
           L"Kerch Strait runs along the eastern tip of the [[region-592:Crimean Peninsula]]. It is"
           L" the only marine outlet of the [[marine-63:Sea of Azov]] into the [[marine-7:Black "
           L"Sea]]. Shallow banks make the width of the ancient channel difficult to reconstruct.");
    strait(L"strait-fram", L"Fram Strait is the deep passage between [[region-707:Greenland]] and "
                           L"[[region-997:Svalbard]]. Along its western side, drifting ice from the "
                           L"[[marine-0:Arctic Ocean]] moves south into the [[marine-29:Greenland Sea]].");
    strait(L"strait-luzon",
           L"Luzon Strait lies between [[region-530:Taiwan]] and [[region-529:Luzon]]. A chain of "
           L"islands divides it into several passages linking the [[marine-12:South China Sea]] in "
           L"the west with the [[marine-8:Philippine Sea]] in the east.");
    for (auto key : {L"region-748", L"region-802"})
        addReading(key, L"", L"NASA / Antarctic ice divide",
                   L"https://science.nasa.gov/blogs/notes-from-the-field/2014/11/19/"
                   L"east-and-west-the-geography-of-antarctica/");
    addReading(L"marine-228", L"", L"HELCOM / Oder outlets",
               L"https://helcom.fi/wp-content/uploads/2019/08/BSEP126B-PL.pdf#page=27");
    addReading(L"strait-messina", L"", L"NASA / Internal waves",
               L"https://science.nasa.gov/earth/earth-observatory/strait-of-messina-150739/");
    addReading(L"strait-lombok", L"", L"Fritz et al. (2023) / Indonesian Throughflow",
               L"https://os.copernicus.org/articles/19/1203/2023/");
    addReading(L"strait-fram", L"", L"WHOI / Arctic Ocean circulation",
               L"https://www.whoi.edu/science/PO/arcticedge/arctic_west03/facts/facts_oceanography.html");
}
