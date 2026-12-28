// Physical relationships in the reference geography. Where a dated study
// supports a change, link to the entry with its evidence and limits.
void lakeReadings() {
    // Great Lakes
    addReading(L"lake-465",
               L"Lake Superior is the largest and highest of the [[region-840:Great Lakes]] in "
               L"[[reading-north-america:North America]]. The St. Marys River drains it into [[lake-467:Lake "
               L"Huron]]. A short stretch of rapids accounts for most of the drop between the two lakes.",
               L"IJC / Great Lakes profile, Fig. 2", L"https://www.ijc.org/sites/default/files/M4.pdf");
    addReading(
        L"lake-466",
        L"Lake Michigan stretches north to south, west of [[lake-467:Lake Huron]]. A deep channel at its "
        L"northern end connects the two basins. Water passes freely between them, so their levels generally "
        L"rise and fall together.",
        L"IJC / Great Lakes water levels, p. 4",
        L"https://ijc.org/sites/default/files/Great%20Lakes%20Water%20Levels%20Brochure_1993_e.pdf#page=4");
    addReading(L"lake-467",
               L"Lake Huron lies southeast of [[lake-465:Lake Superior]] and receives its outflow. The outlet "
               L"at the southern tip also drains [[lake-466:Lake Michigan]]. Water flows down the "
               L"[[river-89:St. Clair River]] into [[lake-11:Lake Saint Clair]].",
               L"IJC / Great Lakes basins, pp. 14-15",
               L"https://www.ijc.org/sites/default/files/M4.pdf#page=26");
    addReading(L"lake-9",
               L"Lake Erie is the shallowest of the [[region-840:Great Lakes]]. Its broad western shallows "
               L"contrast with deeper water to the east. At the eastern end the [[river-88:Niagara River]] "
               L"drains the lake into [[lake-10:Lake Ontario]].",
               L"IJC / Great Lakes basins and relief",
               L"https://www.ijc.org/sites/default/files/M4.pdf#page=26");
    addReading(L"lake-10",
               L"Lake Ontario is the easternmost of the [[region-840:Great Lakes]] and the smallest by area. "
               L"The [[river-88:Niagara River]] brings water from [[lake-9:Lake Erie]]. The [[river-23:St. "
               L"Lawrence River]] drains the lake toward the [[marine-79:Gulf of Saint Lawrence]].",
               L"IJC / Lake Ontario and its outlet",
               L"https://ijc.org/en/building-resilience-along-lake-ontario-and-st-lawrence-river-shorelines");

    // Waterfalls
    addReading(L"point-104",
               L"Victoria Falls lies on the [[river-70:Zambezi]] in southern [[reading-africa:Africa]]. The "
               L"broad river plunges into a narrow gorge in basalt. The zigzag gorges downstream mark earlier "
               L"positions of the falls.",
               L"UNESCO / Victoria Falls", L"https://whc.unesco.org/en/list/509/");
    addReading(L"point-163",
               L"Niagara Falls is a group of waterfalls on the [[river-88:Niagara River]], between "
               L"[[lake-9:Lake Erie]] and [[lake-10:Lake Ontario]]. Erosion has moved the brink upstream, "
               L"leaving a gorge that now stretches about 11 km downstream.",
               L"Niagara Parks / River and gorge",
               L"https://www.niagaraparks.com/media/2023/01/2022-23_NP_Study-Guide_EN_FINAL_Pages.pdf#page=5");
    addReading(L"point-177",
               L"Angel Falls drops from the rim of Auyán Tepui, a flat-topped mountain in the "
               L"[[region-412:Guiana Highlands]]. The mountain is a remnant of a sandstone plateau. Much of "
               L"the water breaks into spray before reaching the foot of the cliff.",
               L"UNESCO / Canaima table mountains", L"https://whc.unesco.org/en/documents/6425");
    addReading(L"point-177", L"", L"NASA / Sandstone plateaus",
               L"https://science.nasa.gov/earth/earth-observatory/venezuelas-flat-topped-mountains-148520/");
    addReading(L"point-178",
               L"Iguaçu Falls is a series of cascades on the Iguaçu River, upstream of its junction with the "
               L"[[river-99:Paraná River]]. Water drops across a curved basalt ledge at a bend in the river. "
               L"The map point locates only the general area.",
               L"UNESCO / Iguazu National Park", L"https://whc.unesco.org/en/list/303/");

    // Rivers
    addReading(L"river-4",
               L"The Nile flows north across northeastern [[reading-africa:Africa]] to the "
               L"[[marine-301:Mediterranean Sea]]. The [[river-5:White Nile]] supplies a relatively steady "
               L"flow, while summer rains swell the [[river-67:Blue Nile]]. Downstream the narrow valley opens "
               L"into the fan-shaped [[region-400:Nile Delta]].",
               L"NASA / Nile confluence and rainfall",
               L"https://science.nasa.gov/earth/earth-observatory/khartoum-sudan-5514/");
    addReading(L"river-4", L"", L"NASA / Lower Nile valley and delta",
               L"https://science.nasa.gov/earth/earth-observatory/dust-sweeps-over-the-red-sea-5500/");
    addReading(
        L"river-2",
        L"The Amazon flows east from the [[region-717:Andes]] across the [[region-724:Amazon basin]] to the "
        L"[[marine-2:Atlantic Ocean]]. Most of the sediment it carries to sea comes from the western "
        L"mountains. Suspended mud gives the main channel its brown colour.",
        L"NASA / Andean sediment in the Amazon",
        L"https://science.nasa.gov/earth/earth-observatory/mud-from-the-andes-carried-by-the-amazon-147327/");
    addReading(L"river-23",
               L"The St. Lawrence River is the outlet of the [[region-840:Great Lakes]] to the "
               L"[[marine-2:Atlantic]]. It flows from [[lake-10:Lake Ontario]] and receives the "
               L"[[river-206:Ottawa River]]. Its freshwater reaches give way to a long [[marine-203:estuary]] "
               L"opening into the [[marine-79:Gulf of Saint Lawrence]].",
               L"IJC / Lake Ontario and its outlet",
               L"https://ijc.org/en/building-resilience-along-lake-ontario-and-st-lawrence-river-shorelines");
    addReading(L"river-23", L"", L"ECCC / St. Lawrence waters",
               L"https://www.canada.ca/en/environment-climate-change/services/environmental-indicators/"
               L"nutrients-st-lawrence-river.html");
    addReading(
        L"river-25",
        L"The Danube flows from central Europe to the [[marine-7:Black Sea]]. It cuts through gorges between "
        L"the [[region-565:Carpathians]] to the north and the [[region-445:Balkan Mountains]] to the south. "
        L"Farther downstream the river splits into branches across the [[region-585:Danube Delta]].",
        L"NASA / Danube gorges",
        L"https://science.nasa.gov/earth/earth-observatory/the-danubes-iron-gates-6819/");
    addReading(L"river-25", L"", L"ICPDR / Danube basin and delta",
               L"https://www.icpdr.org/sites/default/files/nodes/documents/icpdr_facts_figures.pdf#page=7");
    addReading(
        L"river-3",
        L"The Mississippi flows south through central [[reading-north-america:North America]] to the "
        L"[[marine-16:Gulf of Mexico]]. The [[river-8:Missouri]] and [[river-92:Ohio]] are major tributaries. "
        L"As the lower river changed course, sediment built up different parts of the [[region-582:Mississippi "
        L"Delta]] in turn.",
        L"NASA / Mississippi drainage and delta",
        L"https://science.nasa.gov/earth/earth-observatory/long-view-of-the-mississippi-river-delta-145286/");
    addReading(L"river-3", L"", L"USGS / Mississippi delta growth",
               L"https://pubs.usgs.gov/of/1994/0275/report.pdf#page=26");
    addReading(L"river-1",
               L"The Yangtze flows east from the [[region-733:Tibetan Plateau]] to the [[marine-45:East China "
               L"Sea]]. Three sediment cores record [[change-place-yangtze-sd:southward growth of the northern "
               L"delta]] around 20 to 520 CE. They cannot locate a shoreline for any single year.",
               L"Nian et al. (2022), Fig. 2 and section 3.1", L"https://doi.org/10.1029/2021EF002461");
    addReading(L"river-1", L"", L"Yangtze basin geography",
               L"https://sthjt.hunan.gov.cn/sthjt/xxgk/zcfg/zcfgjd/202112/t20211221_21319935.html");
    addReading(
        L"river-66",
        L"The Yellow River carries fine silt from the [[region-496:Loess Plateau]] onto the [[region-719:North "
        L"China Plain]]. Sediment built up the bed, leaving the lower river prone to [[change-yellow:changes "
        L"of course]]. The routes to the [[marine-103:Bohai Sea]] around 11 CE remain approximate.",
        L"Yu et al. (2023), Fig. 1", L"https://doi.org/10.1126/sciadv.adf8576");
    addReading(L"river-66", L"", L"NASA / Yellow River sediment",
               L"https://science.nasa.gov/earth/earth-observatory/building-up-the-yellow-river-delta-148145/");
    addReading(L"river-68",
               L"The Volga flows south into the northwestern [[marine-19:Caspian Sea]]. The gentle slope of "
               L"the [[region-584:Volga Delta]] favours branching. Even small [[change-caspian:changes in lake "
               L"level]] can shift the shore far across the flats. Many lower channels formed after 500 CE.",
               L"Richards et al. (2014), Fig. 2", L"https://doi.org/10.1177/0959683614540961");
    addReading(L"river-68", L"", L"NASA / Volga delta and wetlands",
               L"https://science.nasa.gov/earth/earth-observatory/volga-river-delta-7047/");
}
