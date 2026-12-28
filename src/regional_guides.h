// Guides use the same index, link and reading paths as geographic objects.
// They have no location. Examples are references, not membership assignments.
void regionalGuides() {
    auto guide = [&](const Str& key, const Str& title) {
        if (find(key) >= 0)
            return;
        Entry e;
        e.key = key;
        e.category = WorldRegion;
        e.en = title;
        e.zh = translatedKey(title);
        add(std::move(e));
    };
    guide(L"world-asia", L"Asia");
    guide(L"world-europe", L"Europe");
    guide(L"world-africa", L"Africa");
    guide(L"world-north-america", L"North America");
    guide(L"world-south-america", L"South America");
    guide(L"world-oceania", L"Oceania");
    guide(L"world-antarctica", L"Antarctica");
    addReading(L"world-asia",
               L"Asia spans much of the [[reading-eurasia:Eurasian mainland]] and nearby islands such as "
               L"[[region-648:Sri Lanka]]. At the head of the [[marine-11:Bay of Bengal]], the "
               L"[[river-55:Ganges]] and [[river-47:Brahmaputra]] share a vast [[region-404:delta]].",
               L"National Geographic / Physical geography of Asia",
               L"https://education.nationalgeographic.org/resource/asia/?types=ENC");
    addReading(L"world-europe",
               L"Europe comprises the western part of the [[reading-eurasia:Eurasian mainland]] and islands "
               L"such as [[region-656:Iceland]]. In the northwest, glaciers carved deep valleys. Seawater now "
               L"fills many of them along the coast of [[region-726:Scandinavia]], forming narrow fjords.",
               L"National Geographic / Physical geography of Europe",
               L"https://education.nationalgeographic.org/resource/europe-physical-geography/");
    addReading(
        L"world-africa",
        L"Africa includes the [[reading-africa:African mainland]] and offshore islands such as "
        L"[[region-708:Madagascar]]. On the island’s northwest coast, the [[river-478:Betsiboka River]] enters "
        L"the [[marine-33:Mozambique Channel]] through an estuary. Erosion upstream supplies red sediment to "
        L"the floodplain.",
        L"NASA / Estuaries of Madagascar",
        L"https://science.nasa.gov/earth/earth-observatory/estuaries-northwest-coast-of-madagascar-50958/");
    addReading(L"world-north-america",
               L"North America includes the [[reading-north-america:North American mainland]], the "
               L"[[region-1011:Aleutian Islands]] in the northwest and [[region-707:Greenland]] in the "
               L"northeast. Across the [[region-709:Canadian Shield]], ancient ice sheets scoured the surface "
               L"and exposed very old bedrock.",
               L"National Geographic / North America and the Canadian Shield",
               L"https://education.nationalgeographic.org/resource/Continent/?hl=en_US");
    addReading(L"world-south-america",
               L"South America includes the [[reading-south-america:South American mainland]] and offshore "
               L"islands. At the southern tip, the [[marine-178:Strait of Magellan]] separates the mainland "
               L"from [[region-518:Tierra del Fuego]] and connects the [[marine-2:Atlantic]] with the "
               L"[[marine-3:Pacific]].",
               L"NASA / Tierra del Fuego",
               L"https://science.nasa.gov/earth/earth-observatory/tierra-del-fuego-3335/");
    addReading(L"world-oceania",
               L"Oceania groups the [[reading-australia:Australian mainland]] with thousands of islands across "
               L"the central and southern [[marine-3:Pacific]]. The region ranges from the mountains of "
               L"[[region-650:New Guinea]] to low coral atolls that barely rise above the sea.",
               L"National Geographic / Physical geography of Oceania",
               L"https://education.nationalgeographic.org/resource/oceania-physical-geography/");
    addReading(
        L"world-antarctica",
        L"Antarctica includes the [[reading-antarctica:Antarctic mainland]] and nearby islands. The "
        L"[[region-772:Antarctic Peninsula]] extends toward the tip of the [[reading-south-america:South "
        L"American mainland]]. The [[region-1028:South Shetland Islands]] off the peninsula include islands of "
        L"volcanic origin.",
        L"NASA / South Shetland Islands and Antarctica",
        L"https://science.nasa.gov/earth/earth-observatory/south-shetland-islands-and-antarctica-76583/");
    addReading(L"region-656",
               L"Iceland straddles the [[seabed-1990:Mid-Atlantic Ridge]]. Here the spreading ridge rises "
               L"above the [[marine-2:Atlantic]] as a volcanic island where the crust is pulling apart.",
               L"NASA Earth Observatory / Iceland and the Mid-Atlantic Ridge",
               L"https://science.nasa.gov/earth/earth-observatory/reykjavik-iceland-7652/");
    addReading(L"region-707",
               L"Greenland has a high interior ice sheet that feeds glaciers flowing towards the coast. On the "
               L"western side, icebergs can break away where these glaciers reach [[marine-20:Baffin Bay]].",
               L"NASA Earth Observatory / Greenland ice sheet and western outlet glaciers",
               L"https://science.nasa.gov/earth/earth-observatory/icebergs-off-western-greenland-78479/");
    addReading(L"region-524",
               L"Baffin Island lies west of [[region-707:Greenland]]. Deep fjords cut into the island’s "
               L"eastern shore, which faces [[marine-20:Baffin Bay]] and [[marine-54:Davis Strait]].",
               L"NASA Earth Observatory / Baffin Island and the eastern passages",
               L"https://science.nasa.gov/earth/earth-observatory/a-passage-through-nunavut-88343/");
    addReading(L"region-1011",
               L"The Aleutian Islands form a volcanic arc between the [[marine-111:Bering Sea]] to the north "
               L"and the [[marine-3:Pacific Ocean]] to the south. Water passes between the two through gaps in "
               L"the island chain.",
               L"NASA Earth Observatory / Aleutian island arc and currents",
               L"https://science.nasa.gov/earth/earth-observatory/the-aleutian-islands-83822/");
    addReading(
        L"region-708",
        L"Madagascar rises to a high central plateau. Rivers draining northwest carry reddish sediment towards "
        L"the [[marine-33:Mozambique Channel]]. In the estuaries, tides mix river water with seawater.",
        L"NASA Earth Observatory / Madagascar plateau and northwestern estuaries",
        L"https://science.nasa.gov/earth/earth-observatory/an-entanglement-of-land-and-sea-148427/");
    addReading(
        L"region-814",
        L"South Georgia is a mountainous island in the southern [[marine-2:Atlantic]]. Steep slopes descend "
        L"towards a deeply indented northern coast, and glaciers occupy valleys below the peaks.",
        L"NASA Earth Observatory / South Georgia mountains and northern shore",
        L"https://science.nasa.gov/earth/earth-observatory/south-georgia-island-5932/");
    addReading(L"region-1029",
               L"The Kerguelen Islands rise above the southern [[marine-5:Indian Ocean]]. They are high points "
               L"of the [[seabed-1565:Kerguelen Plateau]], most of which lies beneath the ocean surface.",
               L"NASA Earth Observatory / Kerguelen Islands and the plateau beneath them",
               L"https://science.nasa.gov/earth/earth-observatory/kerguelen-islands-89328/");
    addReading(L"region-988",
               L"Tahiti is a mountainous island in the [[region-916:Society Islands]] of the South "
               L"[[marine-3:Pacific]]. A narrow isthmus joins two old volcanic mountains, and coral reefs "
               L"fringe the coast.",
               L"NASA Earth Observatory / Tahiti and the Isthmus of Taravao",
               L"https://science.nasa.gov/earth/earth-observatory/isthmus-of-taravao-tahiti-147510/");
    addReading(L"region-884",
               L"Bora Bora is part of the [[region-916:Society Islands]]. Erosion has worn down much of the "
               L"original volcano, leaving steep rocky peaks inside a ring of coral reef.",
               L"NASA Earth Observatory / Volcanic islands and coral reefs in the Society Islands",
               L"https://science.nasa.gov/earth/earth-observatory/society-islands-french-polynesia-3215/");
    addReading(L"region-918",
               L"The Galapagos Islands are volcanic islands in the eastern [[marine-3:Pacific]], roughly a "
               L"thousand kilometres west of the [[reading-south-america:South American mainland]]. Several "
               L"craters stand out on [[region-987:Isabela]], the largest island.",
               L"NASA Earth Observatory / Volcanic origins of the Galapagos Islands",
               L"https://science.nasa.gov/earth/earth-observatory/galapagos-islands-2324/");
    addReading(L"region-987",
               L"Isabela Island is the largest of the [[region-918:Galapagos Islands]]. Six volcanoes built "
               L"the island as their flanks grew together above sea level.",
               L"NASA Earth Observatory / Isabela and the volcanoes of the Galapagos",
               L"https://science.nasa.gov/earth/earth-observatory/sierra-negra-volcano-5972/");
    addReading(L"region-845",
               L"New Zealand’s South Island has a mountainous spine, the [[region-844:Southern Alps]]. Rivers "
               L"on the west side descend through glacial valleys to the [[marine-10:Tasman Sea]] over short "
               L"distances. Eastern rivers cross much wider lowlands.",
               L"NASA Earth Observatory / South Island ranges and river valleys",
               L"https://science.nasa.gov/earth/earth-observatory/south-island-alps-148290/");
    addReading(
        L"region-390",
        L"Cyprus lies in the eastern [[marine-301:Mediterranean]]. A low plain separates the broad volcanic "
        L"highlands of the centre and west from a narrow limestone range along the northeastern coast.",
        L"NASA Earth Observatory / Cyprus landforms and geology",
        L"https://science.nasa.gov/earth/earth-observatory/cyprus-1343/");
    addReading(L"region-537",
               L"Sicily is an island in the central [[marine-301:Mediterranean]]. At its northeastern tip, the "
               L"[[strait-messina:Strait of Messina]] links the [[marine-61:Tyrrhenian Sea]] in the north with "
               L"the [[marine-78:Ionian Sea]] in the south.",
               L"NASA Earth Observatory / Sicily and the Strait of Messina",
               L"https://science.nasa.gov/earth/earth-observatory/strait-of-messina-150739/");
    addReading(L"river-5",
               L"The White Nile is the western of the two great branches that join to form the "
               L"[[river-4:Nile]]. Rain falls through much of the year in its equatorial headwaters, so its "
               L"flow varies less with the seasons than that of the [[river-67:Blue Nile]].",
               L"NASA / Confluence of the two Niles",
               L"https://science.nasa.gov/earth/earth-observatory/khartoum-sudan-5514/");
    addReading(L"river-59",
               L"The Niger River crosses the [[region-682:Sahel]] toward the southern edge of the "
               L"[[region-730:Sahara]]. On the low ground of its inland delta, floodwater spreads through "
               L"wetlands. Farther downstream, the river winds between long rows of dunes.",
               L"NASA / Inland delta of the Niger",
               L"https://science.nasa.gov/earth/earth-observatory/inland-delta-of-the-niger-river-84604/");
    addReading(L"river-75",
               L"The Orinoco in the northern part of the [[reading-south-america:South American mainland]] has "
               L"an unusual fork. Today the [[river-942:Casiquiare]] carries part of its water south into the "
               L"[[river-78:Negro]] and then the [[river-2:Amazon]]. The date when this connection opened "
               L"remains uncertain.",
               L"NASA / The Orinoco bifurcation",
               L"https://science.nasa.gov/earth/earth-observatory/when-rivers-take-a-weird-turn-154394/");
    addReading(L"river-56",
               L"The Indus rises on the [[region-733:Tibetan Plateau]] and winds through the "
               L"[[region-716:Himalayas]] on its way to the [[marine-13:Arabian Sea]]. On the coastal plain, a "
               L"bend can become an oxbow lake when the river cuts across its narrow neck.",
               L"NASA / Lower Indus meanders",
               L"https://science.nasa.gov/earth/earth-observatory/indus-river-pakistan-43890/");
    addReading(L"river-219",
               L"The Po flows east from the [[region-712:Alps]] across a broad lowland to the northern "
               L"[[marine-73:Adriatic Sea]]. The valley fixes the general direction of drainage, but the "
               L"present course alone cannot locate the ancient river mouths.",
               L"ESA / Po Valley and Adriatic outlet", L"https://www.esa.int/media/po-river-dries-up");
    addReading(L"river-255",
               L"The lower Rhône spreads across a delta on the northern shore of the "
               L"[[marine-301:Mediterranean]]. Today the larger branch reaches the sea east of the smaller "
               L"one. The positions of these two mouths cannot be assumed for antiquity.",
               L"NASA / Rhône River delta",
               L"https://science.nasa.gov/earth/earth-observatory/rhone-river-delta-91611/");
    addReading(L"marine-73",
               L"The Adriatic Sea is a long arm of the northern [[marine-301:Mediterranean]]. Its shallow "
               L"northern shelf gives way to deeper basins toward the south. A narrow strait connects the "
               L"southern basin with the [[marine-78:Ionian Sea]].",
               L"Frontiers in Climate / Adriatic bathymetry, section 2.1",
               L"https://www.frontiersin.org/journals/climate/articles/10.3389/fclim.2024.1368413/full");
    addReading(L"marine-91",
               L"The Taiwan Strait is the shallow passage west of [[region-530:Taiwan]] between the "
               L"[[marine-12:South China Sea]] and the [[marine-45:East China Sea]]. Modern soundings put most "
               L"of the strait in water less than 80 m deep.",
               L"Frontiers in Marine Science / Taiwan Strait, Fig. 1",
               L"https://www.frontiersin.org/journals/marine-science/articles/10.3389/fmars.2020.00368/full");
    addReading(
        L"marine-294",
        L"The Sargasso Sea lies within a ring of currents in the [[marine-2:North Atlantic]]. The Gulf Stream "
        L"runs along its western side. As the currents shift, the limits of this open sea shift with them.",
        L"NOAA / Sargasso Sea currents", L"https://oceanservice.noaa.gov/facts/sargassosea.html");
    addReading(L"marine-84",
               L"The Bay of Fundy opens southwest into the [[marine-95:Gulf of Maine]]. Water in the connected "
               L"basins naturally oscillates at nearly the rhythm of the [[marine-2:Atlantic]] tide. Each "
               L"pulse reinforces the next, producing an especially large tidal range at the head of the bay.",
               L"NASA / Bay of Fundy tidal resonance", L"https://science.nasa.gov/photojournal/bay-of-fundy/");
    addReading(L"marine-20",
               L"Baffin Bay lies between [[region-524:Baffin Island]] and [[region-707:Greenland]]. Cold water "
               L"from the [[marine-0:Arctic Ocean]] enters through narrow passages in the north and flows "
               L"south along the island toward [[marine-54:Davis Strait]].",
               L"Hamilton and Wu (2013) / Baffin Bay circulation",
               L"https://waves-vagues.dfo-mpo.gc.ca/Library/348087.pdf#page=11");
    addReading(L"marine-54",
               L"Davis Strait connects [[marine-20:Baffin Bay]] with the [[marine-17:Labrador Sea]]. Water "
               L"flows mainly south on the [[region-524:Baffin Island]] side. Along [[region-707:Greenland]] "
               L"the main coastal current runs north.",
               L"Hamilton and Wu (2013) / Davis Strait circulation",
               L"https://waves-vagues.dfo-mpo.gc.ca/Library/348087.pdf#page=11");
    addReading(L"marine-48",
               L"The Arafura Sea covers a broad shelf north of [[reading-australia:Australia]]. A submerged "
               L"river valley runs northwest across part of the shelf and deepens in that direction.",
               L"Biological Survey of the Arafura Sea / Seafloor relief",
               L"https://www.agriculture.gov.au/sites/default/files/documents/arafura-report.pdf#page=6");
    addReading(L"marine-65",
               L"The Gulf of Carpentaria indents the northern coast of [[reading-australia:Australia]]. Its "
               L"shallow floor slopes very gently. A submerged sill at the northwestern opening influences how "
               L"water and sediment pass between the gulf and the [[marine-48:Arafura Sea]].",
               L"Geoscience Australia / Gulf of Carpentaria and Arafura Sill",
               L"https://www.ga.gov.au/bigobj/GA8723.pdf#page=14");
}
