// A symbol points to a static concept. A concept has no map coordinate.
// Search words include legend wording but are not historical place names.
void loadKeyReadings() {
    struct Topic {
        const wchar_t* key;
        int group;
        const wchar_t *title, *terms, *body, *source, *url;
    };
    static constexpr Topic articles[] = {
        {L"legend-roads", KeyEvidence, L"Road evidence", L"Itiner-e|Certainty|Roads",
         L"Roads in the [[road-network:Itiner-e network]] are reconstructed from different kinds of evidence. "
         L"Solid lines follow better located stretches. Dashes show conjectural positions and optional dots "
         L"show hypotheses. Faint dots in close views flag a line over model water. Neither the position nor "
         L"the published date limits establish continuous use.",
         L"Itiner-e · de Soto et al. · CC BY 4.0", L"https://doi.org/10.1038/s41597-025-06140-z"},
        {L"legend-settlement", KeyEvidence, L"Settlement evidence",
         L"Settlement symbols|Villages|Towns|Block plans",
         L"Settlement symbols locate archaeological or textual evidence of occupation. A ring marks an "
         L"unmeasured site. Larger filled circles indicate larger survey estimates in hectares, sometimes "
         L"maxima for a whole phase. Compare dates within a site. Neither the symbol nor a street block "
         L"measures population. Only supported period names appear on the map. The "
         L"[[settlement-pompeii:Pompeii]] plan shows "
         L"selected blocks before burial in 79 CE, without roofs or heights.",
         L"P-LOD · Insulae, CC BY", L"https://p-lod.org/"},
        {L"legend-land", KeyWater, L"Land", L"Surface classes|Land and water|Land surface",
         L"Land is the part of the modelled surface outside [[legend-marine-water:marine]] and "
         L"[[legend-inland-water:inland water]]. The land and water map uses pale beige for land, deep blue "
         L"for sea and turquoise for inland water. Local lake and coastline reconstructions can shift this "
         L"boundary. A missing channel at this scale cannot establish that the ground was dry.",
         L"De Groeve et al. · Coastlines and shelf seas",
         L"https://dare.uva.nl/id/ae1df27f-b7dc-410f-b0f5-43120f5eb48d"},
        {L"legend-terrain-tint", KeyCover, L"Terrain tint", L"Ground colour|Terrain color|Surface tint",
         L"Terrain tint shows the underlying relief when [[legend-vegetation:vegetation tint]] is hidden. "
         L"Sandy to grey-brown tones vary with estimated moisture, exposed slopes and lighting. This display "
         L"choice gives no evidence that the ground was bare or that its soil had this colour.",
         L"Beyer et al. (2020) · Climate and vegetation grids",
         L"https://www.nature.com/articles/s41597-020-0552-1"},
        {L"legend-exposed-rock", KeyCover, L"Exposed rock", L"Outcrop|Bare rock|Rock exposure",
         L"Exposed rock reaches the surface where little soil or vegetation covers it. The natural globe gives "
         L"steep slopes and high ground more grey-brown rock tones, using [[legend-slope:slope]], elevation "
         L"and dryness as clues. The tint cannot identify a particular outcrop or rock type.",
         L"USGS · Outcrop", L"https://apps.usgs.gov/thesaurus/term-simple.php?code=155&thcode=61"},
        {L"legend-elevation", KeyRelief, L"Elevation", L"Height|Elevation and depth|Hypsometric tint",
         L"Elevation measures surface height in metres relative to a vertical datum. The default land scale "
         L"runs from green at 0 m through yellow-green at 650 m, ochre at 1,600 m and brown at 3,100 m to "
         L"cream at 4,700 m. Rescaling the colours or exaggerating relief leaves the heights unchanged. Modern "
         L"reference terrain underlies the surface, with local reconstructions where available.",
         L"NOAA NCEI · ETOPO 2022 global relief model",
         L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-contours", KeyRelief, L"Land contours",
         L"Contours|Index contour|Contour interval|Elevation contours",
         L"Land contours join points of equal [[legend-elevation:elevation]]. At a fixed vertical interval, "
         L"closer dark lines indicate steeper slopes and every fifth line is stronger. Auto adjusts the "
         L"interval in metres with zoom, while the contour map also accepts a fixed interval from 1 to 5,000 "
         L"m. Crowded lines fade and smaller intervals cannot add detail to the height grid.",
         L"USGS · Topographic contour conventions",
         L"https://www.usgs.gov/ngp-standards-and-specifications/cartographic-specifications-elevation-0"},
        {L"legend-isobaths", KeyRelief, L"Depth contours",
         L"Isobaths|Marine depth contours|Bathymetric contours",
         L"Depth contours join points at the same [[legend-marine-depth:seabed depth]] below the reference "
         L"zero. Light cyan lines use the selected interval in metres, with every fifth line stronger. The "
         L"overlay omits inland lakes and suppresses lines at mixed coastal cells. Reference depths cannot "
         L"resolve the bed of an ancient inlet filled by later sediment.",
         L"NOAA · Bathymetry and depth contours", L"https://oceanservice.noaa.gov/facts/bathymetry.html"},
        {L"legend-hillshade", KeyRelief, L"Hillshade", L"Shaded relief|Terrain illumination|Light azimuth",
         L"Hillshade reveals ridges and valleys by lighting the terrain from a chosen direction. Slopes facing "
         L"the light appear ivory and those facing away appear dark blue-grey. The azimuth runs clockwise from "
         L"north and the light angle rises from the horizon, both in degrees. This lighting is independent of "
         L"the selected month and time of day.",
         L"GDAL · Terrain analysis conventions", L"https://gdal.org/en/stable/programs/gdaldem.html"},
        {L"legend-slope", KeyRelief, L"Slope", L"Inclination|Steepness|Slope angle",
         L"Slope is the angle of the steepest descent from the horizontal. The map colours gentle ground pale "
         L"yellow to green, then turns ochre at 25°, orange at 40° and dark red from 60° upward. The "
         L"calculation uses the height grid before vertical exaggeration. A narrow cliff can be averaged out "
         L"within a coarse cell.",
         L"GDAL · Terrain analysis conventions", L"https://gdal.org/en/stable/programs/gdaldem.html"},
        {L"legend-aspect", KeyRelief, L"Aspect", L"Downslope direction|Aspect sector|Slope orientation",
         L"Aspect is the compass direction in which a slope descends most steeply. Eight 45° sectors run "
         L"clockwise from north, with blue for north, green for east, orange for south and purple-red for "
         L"west. Filtering dims other directions. [[legend-flat:Nearly flat ground]] has no assigned "
         L"direction.",
         L"GDAL · Terrain analysis conventions", L"https://gdal.org/en/stable/programs/gdaldem.html"},
        {L"legend-flat", KeyRelief, L"Flat or undefined", L"Flat terrain|Undefined aspect|Level ground",
         L"Nearly level ground has no reliable [[legend-aspect:aspect]] when small differences in height can "
         L"reverse the apparent descent. The aspect map uses grey for slopes below 1° and also where it cannot "
         L"assign a direction. This display threshold can hide slight gradients that still guide water across "
         L"a plain.",
         L"GDAL · Terrain analysis conventions", L"https://gdal.org/en/stable/programs/gdaldem.html"},
        {L"legend-tectonics", KeyStructure, L"Plate boundaries",
         L"Tectonic plates|Plate tectonics|Tectonic setting|Plate margins",
         L"Plate boundaries mark where neighbouring parts of the lithosphere move relative to one another. The "
         L"optional layer colours solid lines by the dominant type of motion and uses "
         L"[[legend-uncertain-plate:pale dashes]] for uncertain classifications. The same modern structural "
         L"model applies throughout the timeline. Its lines cannot locate the rupture of a particular "
         L"earthquake.",
         L"Hasterok et al. (2022) · Global tectonics, v1 · CC BY 4.0", L"https://zenodo.org/records/6586972"},
        {L"legend-subduction", KeyStructure, L"Subduction zone", L"Subduction|Convergent margin",
         L"A subduction zone forms where one plate descends beneath another. A coral-red line marks the "
         L"modelled [[legend-tectonics:plate boundary]], often near a deep ocean trench. It gives neither the "
         L"dip of the descending plate nor the precise position of the trench floor.",
         L"USGS · Understanding plate motions", L"https://pubs.usgs.gov/gip/dynamic/understanding.html"},
        {L"legend-collision", KeyStructure, L"Collision zone", L"Continental collision|Plate collision",
         L"A collision zone develops where converging crustal blocks shorten and thicken the crust, commonly "
         L"building mountains. Orange lines mark this class of [[legend-tectonics:plate boundary]]. The "
         L"deformation can span a belt much wider than the line, which gives no date for the uplift.",
         L"USGS · Understanding plate motions", L"https://pubs.usgs.gov/gip/dynamic/understanding.html"},
        {L"legend-spreading", KeyStructure, L"Spreading center",
         L"Spreading centre|Seafloor spreading|Spreading axis",
         L"A spreading center is a zone where plates separate and magma forms new oceanic crust. Mint-green "
         L"lines follow the modelled spreading axes, often along mid-ocean ridges. The symbol gives no "
         L"spreading rate, and [[legend-marine-depth:seabed depth]] must be read separately.",
         L"USGS · Understanding plate motions", L"https://pubs.usgs.gov/gip/dynamic/understanding.html"},
        {L"legend-extension", KeyStructure, L"Extension zone",
         L"Crustal extension|Rifting|Extensional boundary",
         L"An extension zone is a region where the crust stretches and thins, sometimes forming rift valleys. "
         L"Sky-blue lines mark this deformation in the plate model. Extension alone does not establish that a "
         L"[[legend-spreading:spreading center]] has begun to form oceanic crust.",
         L"USGS · Understanding plate motions", L"https://pubs.usgs.gov/gip/dynamic/understanding.html"},
        {L"legend-dextral", KeyStructure, L"Dextral transform",
         L"Right-lateral transform|Dextral strike-slip|Right-lateral slip",
         L"A dextral transform is a boundary where the opposite side moves to the right when viewed across it. "
         L"Pink lines identify this sense of slip in the [[legend-tectonics:plate model]]. Right refers to "
         L"relative movement across the boundary, regardless of map rotation, and gives no speed or distance.",
         L"USGS · Fault motion and slip direction, p. 26",
         L"https://pubs.usgs.gov/gip/2006/16/gip-16_intro.pdf#page=26"},
        {L"legend-sinistral", KeyStructure, L"Sinistral transform",
         L"Left-lateral transform|Sinistral strike-slip|Left-lateral slip",
         L"A sinistral transform is a boundary where the opposite side moves to the left when viewed across "
         L"it. Light violet lines mark this type of sliding in the [[legend-tectonics:plate model]]. The line "
         L"describes relative movement, without specifying which plate moves faster in a fixed reference "
         L"frame.",
         L"USGS · Fault motion and slip direction, p. 26",
         L"https://pubs.usgs.gov/gip/2006/16/gip-16_intro.pdf#page=26"},
        {L"legend-uncertain-plate", KeyStructure, L"Inferred or conflicting",
         L"Inferred boundary|Conflicting classifications|Dashed plate boundary",
         L"An uncertain [[legend-tectonics:plate boundary]] can be inferred from indirect evidence or carry "
         L"different classifications along the same mapped path. The layer draws both cases with pale "
         L"grey-green dashes. Gaps between dashes have no geographical meaning, and the line leaves the "
         L"mechanism open.",
         L"Hasterok et al. (2022) · Global tectonics, v1 · CC BY 4.0", L"https://zenodo.org/records/6586972"},
        {L"legend-diffuse", KeyStructure, L"Diffuse deformation zone",
         L"Diffuse zone|Distributed strain|Diffuse deformation",
         L"A diffuse deformation zone accommodates strain across a broad region, often on several structures. "
         L"With plate names enabled, a gold label identifies the zone without drawing a perimeter. Nearby "
         L"[[legend-tectonics:plate boundaries]] cannot delimit the entire area undergoing deformation.",
         L"Hasterok et al. (2022) · Global tectonics, v1 · CC BY 4.0", L"https://zenodo.org/records/6586972"},
        {L"legend-seafloor-names", KeyRelief, L"Seafloor names",
         L"Undersea feature names|Seafloor relief|GEBCO Gazetteer|Submarine features",
         L"Seafloor names identify underwater landforms such as trenches, ridges and seamounts. Pale blue "
         L"labels use entries from the IHO-IOC GEBCO gazetteer and can be filtered by feature type. A label "
         L"locates the feature approximately, without defining its outline or deepest point. The names are "
         L"modern references and do not establish ancient usage.",
         L"IHO-IOC GEBCO Gazetteer of Undersea Feature Names, www.gebco.net",
         L"https://www.gebco.net/data-products/undersea-feature-names"},
        {L"legend-vegetation", KeyCover, L"Vegetation tint",
         L"Estimated surface|Terrain tint|Vegetation tint hidden",
         L"Vegetation tint gives the natural map its greens, olive tones and ochres. It combines "
         L"[[legend-biome:potential vegetation]], available moisture and terrain, with pollen estimates where "
         L"available. Hiding it reveals a brown terrain tint while retaining rock and shading. Brown alone "
         L"tells us little about past plant cover.",
         L"Beyer, Krapp & Manica (2020) · BIOME4 vegetation",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-woodland", KeyCover, L"Wooded land", L"Woodland|Wooded terrain",
         L"Wooded land appears dark green in the natural view. Wetter valleys can also look green, and "
         L"topographic shade deepens the colour. Where pollen records permit an estimate, "
         L"[[legend-forest-cover:forest cover]] gives the share of an area occupied by forest.",
         L"Zanon et al. (2018) · European forest cover from pollen",
         L"https://doi.pangaea.de/10.1594/PANGAEA.886656"},
        {L"legend-open-vegetation", KeyCover, L"Open vegetation", L"Open plant cover",
         L"Open vegetation leaves gaps between trees or has few trees at all. Olive tones on the natural map "
         L"can represent [[legend-grassland:grassland]], shrubs or scattered woodland. The colour cannot "
         L"distinguish a natural clearing from land cleared for cultivation.",
         L"Beyer, Krapp & Manica (2020) · BIOME4 vegetation",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-dry-ground", KeyCover, L"Dry ground", L"Dry terrain|Aridity",
         L"Dry ground takes on sandy or ochre tones in the natural view. The tint reflects how much moisture "
         L"plants might have under the modelled temperature and [[legend-precipitation:precipitation]]. Sparse "
         L"scrub can grow on such ground, and the colour gives no direct measurement of soil moisture.",
         L"Beyer, Krapp & Manica (2020) · BIOME4 vegetation",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-biome", KeyCover, L"Potential vegetation",
         L"Modelled biomes|BIOME4|Source grid|Smooth colours",
         L"Potential vegetation describes the plant communities a reconstructed climate could support before "
         L"local clearing or cultivation. This map groups BIOME4 classes into nine colours and uses the "
         L"nearest of three model ages, roughly 3,000, 2,000 and 1,000 years before present. The Source grid "
         L"option shows the original half-degree cells north of 60° S. The Smooth colours option blends "
         L"adjacent hues without locating ancient forest edges more precisely.",
         L"Beyer, Krapp & Manica (2020) · BIOME4 vegetation",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-tropical-forest", KeyCover, L"Tropical forest",
         L"Tropical woodland|Tropical evergreen forest",
         L"Tropical forest ranges from evergreen stands to woodland that sheds leaves in the dry season. The "
         L"[[legend-biome:potential vegetation]] map groups all of these in deep emerald green. That colour "
         L"alone cannot identify rainforest or tell how long the dry season lasted.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-temperate-forest", KeyCover, L"Temperate forest",
         L"Temperate and mixed forest|Temperate conifer forest",
         L"Temperate forest appears in mid green on the [[legend-biome:potential vegetation]] map. This group "
         L"includes deciduous broadleaf stands, conifers and mixed forests under both warmer and cooler "
         L"conditions. A continuous green belt can therefore contain very different kinds of trees.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-boreal-forest", KeyCover, L"Boreal forest", L"Taiga|Cold forest",
         L"Boreal forest includes cold mixed forest and both evergreen and deciduous taiga. Dark teal on the "
         L"[[legend-biome:potential vegetation]] map also includes mountain forests in similarly cold "
         L"climates. The colour can therefore appear well south of the northern forest belt at high "
         L"[[legend-elevation:elevations]].",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-open-woodland", KeyCover, L"Open woodland", L"Savanna|Open conifer woodland",
         L"Open woodland has scattered trees with space for grasses or shrubs between their crowns. The "
         L"yellow-green group on the [[legend-biome:potential vegetation]] map combines savannas, hard-leaved "
         L"woodland and open conifer stands. The shade gives no fixed tree-cover percentage.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-dry-scrub", KeyCover, L"Dry scrub", L"Dry shrubland|Xerophytic shrubland",
         L"Dry scrub consists of low woody plants adapted to limited moisture. The [[legend-biome:potential "
         L"vegetation]] map uses ochre for both tropical and temperate dry shrubland. The same colour can "
         L"occur in regions with very different winter temperatures.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-grassland", KeyCover, L"Grassland", L"Tropical grassland|Temperate grassland",
         L"Grassland has a mainly herbaceous cover with few trees. The straw-yellow group on the "
         L"[[legend-biome:potential vegetation]] map combines tropical and temperate grasslands. It gives no "
         L"evidence on its own for grazing, mowing or cultivation.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-desert-bare", KeyCover, L"Desert or bare", L"Desert|Barren ground",
         L"Desert and barren surfaces share a light sand colour on the [[legend-biome:potential vegetation]] "
         L"map. Both have scant vegetation, yet the ground beneath them can differ. It cannot locate a sand "
         L"dune or distinguish gravel from exposed rock.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-tundra", KeyCover, L"Tundra", L"Shrub tundra|Steppe tundra",
         L"Tundra supports low vegetation under cold conditions that limit tree growth. The grey-violet group "
         L"on the [[legend-biome:potential vegetation]] map includes dwarf shrubs, grasses, mosses and "
         L"lichens. A tundra cell can support plants even where [[legend-land-snow:seasonal snow]] covers them "
         L"for much of the year.",
         L"BIOME4 · Model class definitions (M. Krapp)",
         L"https://github.com/mkrapp/biome4/blob/f863845fdcdae2cf8547b4405105e121ca311219/biome4.f#L982-L1009"},
        {L"legend-ice-class", KeyCover, L"Ice class", L"BIOME4 ice|Land ice class",
         L"Ice class marks land cells shown in pale blue-white on the [[legend-biome:potential vegetation]] "
         L"map. Beyer and colleagues used the ICE-6G ice-sheet reconstruction to supplement BIOME4 climate "
         L"estimates. A half-degree cell cannot fix a glacier margin or give the thickness of "
         L"[[legend-land-ice:land ice]].",
         L"Beyer, Krapp & Manica (2020) · BIOME4 vegetation",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-forest-cover", KeyCover, L"Forest cover",
         L"Forest area (%)|European forest cover|Pollen reconstruction",
         L"Forest cover estimates how much of an area was wooded, from pale yellow at 0% to deep green at "
         L"100%. Zanon and colleagues compared fossil pollen with modern pollen from places of known forest "
         L"cover in Europe and nearby regions. The map interpolates seven 250-year windows on a five-arcminute "
         L"grid. A [[legend-missing:gap in coverage]] cannot be read as zero forest.",
         L"Zanon et al. (2018) · European forest cover from pollen",
         L"https://doi.pangaea.de/10.1594/PANGAEA.886656"},
        {L"legend-mean-temp", KeyClimate, L"Mean temperature",
         L"Annual mean (°C)|Mean annual air temperature|BIO01",
         L"Mean annual temperature averages the near-surface air temperatures of all twelve months. Blue and "
         L"violet mark colder areas, orange and red warmer ones, in degrees Celsius. The map interpolates four "
         L"CHELSA-TraCE21k century averages spaced 500 years apart on a five-arcminute grid. The selected year "
         L"gives a climate estimate, too coarse to recover individual weather events.",
         L"Karger (2025) · CHELSA-TraCE21k centennial climate",
         L"https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim"},
        {L"legend-warm-quarter", KeyClimate, L"Warmest quarter",
         L"Warmest 3 months (°C)|Mean temperature of warmest quarter|BIO10",
         L"The warmest quarter is the run of three consecutive months with the highest average air temperature "
         L"at a location. The blue-to-red scale shows that mean in °C using CHELSA-TraCE21k century averages. "
         L"The three months vary by region, and switching between March and September leaves this definition "
         L"unchanged.",
         L"Karger (2025) · CHELSA-TraCE21k centennial climate",
         L"https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim"},
        {L"legend-precipitation", KeyClimate, L"Precipitation",
         L"Precipitation (mm / year)|Annual precipitation|BIO12",
         L"Annual precipitation totals the water reaching the surface as rain, snow and other forms of "
         L"precipitation. Snow contributes its melted water equivalent. Ochre and deep blue mark lower and "
         L"higher totals in millimetres per year, calculated from CHELSA-TraCE21k century averages. Equal "
         L"totals can hide very different rainy seasons and river flows.",
         L"Karger (2025) · CHELSA-TraCE21k centennial climate",
         L"https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim"},
        {L"legend-contrast", KeyClimate, L"Warm-season contrast",
         L"Warm quarter minus annual (°C)|BIO10 minus BIO01",
         L"Warm-season contrast measures how far the [[legend-warm-quarter:warmest quarter]] rises above the "
         L"[[legend-mean-temp:annual mean]] in °C. The map subtracts the two CHELSA-TraCE21k estimates for the "
         L"same location and period. Blue marks small differences and orange-red larger ones. A large "
         L"difference can reflect a cold rest of the year even when summers are mild.",
         L"Karger (2025) · CHELSA-TraCE21k centennial climate",
         L"https://www.chelsa-climate.org/datasets/chelsa-trace21k-centennial-bioclim"},
        {L"legend-open-water", KeyWater, L"Open water", L"Water outside the land scale|Water surface",
         L"Open water is the blue surface of seas and lakes in Natural view. Depth, reflected light and the "
         L"angle of view all affect its shade. Dark water alone cannot establish ice-free conditions, "
         L"especially where [[legend-sea-ice:sea ice cover]] is hidden or unknown.",
         L"NSIDC / Sea ice and open water",
         L"https://nsidc.org/learn/parts-cryosphere/sea-ice/quick-facts-about-sea-ice"},
        {L"legend-marine-water", KeyWater, L"Marine water", L"Sea|Land and water|Ocean water",
         L"Marine water appears blue on the Land and water map, distinct from turquoise "
         L"[[legend-inland-water:inland water]]. The model uses coastal geography to separate the two. In an "
         L"estuary or a [[legend-lagoon:lagoon]], the colour alone cannot tell how salty the water was or how "
         L"freely tides entered.",
         L"Natural Earth / Ocean reference geometry",
         L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-ocean/"},
        {L"legend-inland-water", KeyWater, L"Inland water", L"Inland|Lake water|Lake ice",
         L"Inland water includes lakes and river water shown in turquoise on the Land and water map. The class "
         L"can include salt lakes as well as freshwater. The model does not simulate lake ice, so a lake "
         L"beside a sea with [[legend-sea-ice:ice cover]] may still look open in winter.",
         L"HydroSHEDS / HydroLAKES lake outlines", L"https://www.hydrosheds.org/products/hydrolakes"},
        {L"legend-marine-depth", KeyRelief, L"Ocean depth", L"Bathymetry|Depth (m)|Seabed",
         L"Ocean depth measures the distance in metres below the reference sea level to the modelled seabed. "
         L"Pale shallows give way to darker blues as depth increases, and [[legend-isobaths:depth contours]] "
         L"join places of equal depth. The reference relief cannot recover an ancient harbour floor. The depth "
         L"scale excludes lakes and areas where the reference bed lies above sea level.",
         L"NOAA / ETOPO 2022 global relief model",
         L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-relative-sea", KeyWater, L"Relative sea level",
         L"Lower sea level|Higher sea level|Sea-level change (m)|Sea model",
         L"Relative sea level describes the height of the sea in relation to the local land. Blue indicates a "
         L"lower sea and warm colours a higher sea than at the model reference of 0 BP. The map uses the "
         L"nearest of 3,000, 2,500, 2,000 and 1,500 years before 1950. Even a large difference in metres need "
         L"not cause a [[legend-transition-water:shift to water]] along a steep coast.",
         L"University of Amsterdam / Spatial relative sea level",
         L"https://dare.uva.nl/id/76840ec8-6091-4393-a3a9-87f2db7448b2"},
        {L"legend-transition-water", KeyWater, L"Shift to water", L"Land to shelf water|Inundation",
         L"A shift to water marks a coast where the selected model period has shallow sea over land in the 0 "
         L"BP reference. Turquoise highlights the water side of this comparison where local relief permits it. "
         L"The change is relative to the same baseline as [[legend-transition-land:shift to land]], even when "
         L"the year slider moves backwards.",
         L"University of Amsterdam / Shelf sea extent rasters",
         L"https://dare.uva.nl/id/37a6d124-39c1-46ed-a537-d992a6d798b4"},
        {L"legend-transition-land", KeyWater, L"Shift to land", L"Shelf water to land|Emergence",
         L"A shift to land marks land in the selected period where the 0 BP model shows shallow sea. Amber "
         L"highlights this difference on the Water map, opposite to the turquoise "
         L"[[legend-transition-water:shift to water]]. The comparison cannot date the emergence of a sandbank "
         L"or establish how a delta grew.",
         L"University of Amsterdam / Shelf sea extent rasters",
         L"https://dare.uva.nl/id/37a6d124-39c1-46ed-a537-d992a6d798b4"},
        {L"legend-tidal-flats", KeyWater, L"Possible tidal water and flats",
         L"Tidal flats|Tidal reach|Former shore",
         L"Tidal flats are low coastal surfaces that flood and emerge with the tides. The grey-green zone on a "
         L"reconstructed coast combines possible tidal channels, shallow water and flats where their "
         L"individual edges are unknown. This [[legend-inferred-water:inferred extent]] shows how far the sea "
         L"may have reached, without specifying the tide or a depth at any point.",
         L"Wang et al. (2022) / Former delta and coastal deposits",
         L"https://www.frontiersin.org/journals/marine-science/articles/10.3389/fmars.2022.1073961/full"},
        {L"legend-inferred-water", KeyWater, L"Inferred water", L"Grey-green · inferred water|Inferred extent",
         L"Inferred water appears grey-green where evidence supports a possible lake or inlet but leaves its "
         L"shoreline open to interpretation. A low basin can hold water at several plausible levels, each "
         L"giving a different outline. The tint may cover a whole scenario or only its fringe, unlike an "
         L"[[legend-unknown-water:unresolved extent]] where even the water state is uncertain.",
         L"Mischke et al. (2017) / Lake sediments and past inflow",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC5327390/"},
        {L"legend-unknown-water", KeyWater, L"Unresolved water extent",
         L"Unresolved extent · no wet or dry inference|Uncertain extent",
         L"An unresolved extent marks a basin where the available evidence cannot distinguish open water from "
         L"an exposed bed for that period. The muted grey-brown tint identifies the area in question. It "
         L"carries no assumed water level, and unlike [[legend-inferred-water:inferred water]] it makes no "
         L"claim that the basin was wet.",
         L"Mischke et al. (2017) / Reading lake sediment records",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC5327390/"},
        {L"legend-wet-margin", KeyWater, L"Unresolved wet margin", L"Wet fringe|Uncertain shore",
         L"A wet margin is the fringe where shallow water, saturated soil and exposed ground can alternate. "
         L"Ochre hatching on the Evidence map flags places where that transition is poorly resolved. Unlike a "
         L"mapped [[legend-wetland:wetland]], the band does not assign the entire strip to one environment or "
         L"give the width of an ancient shore.",
         L"US EPA / Wetland soils and water regimes", L"https://www.epa.gov/wetlands/what-wetland"},
        {L"legend-study-water", KeyWater, L"Interpreted regional water",
         L"Water|Local study outlines|Regional water",
         L"Interpreted regional water is a surface reconstructed for a particular coast, river or lake. On the "
         L"Evidence map, turquoise diagonal marks follow the estimated water itself. For example, fitting a "
         L"reconstructed level to the available basin relief yields one possible [[legend-inland-water:lake "
         L"area]], even when the ancient bed is poorly known.",
         L"Guédron et al. (2023) / Lake-level reconstruction",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC9926255/"},
        {L"legend-lagoon", KeyWater, L"Lagoon", L"Coastal lagoon|Barrier lagoon",
         L"A coastal lagoon is a shallow body of water sheltered from the sea by a barrier such as a sand "
         L"spit. Its exchange with [[legend-marine-water:marine water]] depends on openings through that "
         L"barrier. Green hatching identifies a lagoon in a local interpretation, without fixing the inlet "
         L"position or the salinity at the selected date.",
         L"NOAA / Coastal lagoons", L"https://oceanservice.noaa.gov/facts/lagoon.html"},
        {L"legend-wetland", KeyWater, L"Wetland", L"Marsh|Seasonal wetland",
         L"A wetland has water at or near the ground surface long enough to influence its soils and "
         L"vegetation. Yellow-green hatching indicates a wetland in a local reconstruction. A marsh can flood "
         L"and drain seasonally, so the pattern does not imply year-round [[legend-open-water:open water]].",
         L"US EPA / Wetland characteristics", L"https://www.epa.gov/wetlands/what-wetland"},
        {L"legend-channel", KeyWater, L"Study channel", L"Channel trace|Study river",
         L"A study channel marks a course proposed in a local reconstruction. A blue trace can follow a buried "
         L"channel identified from sediments or surviving relief. It may differ from the "
         L"[[legend-rivers:indicative river network]] and cannot by itself establish bank positions, water "
         L"depth or continuous flow.",
         L"Smithsonian / Evidence for a buried delta channel",
         L"https://repository.si.edu/bitstream/handle/10088/2847/Stanley2006.pdf#page=1"},
        {L"legend-rivers", KeyWater, L"Indicative rivers",
         L"Indicative river lines|Indicative rivers  /  R|River width",
         L"Indicative rivers show possible flow paths. Some dated routes replace reference reaches where "
         L"evidence supports a different course. Lines have a dashed accent alongside [[legend-channel:study "
         L"channels]] on the Evidence map and appear solid elsewhere. Widths draw on modern measurements or "
         L"drawing classes, so neither thickness nor gaps can locate ancient banks or establish seasonal "
         L"drying.",
         L"USGS / Global River Widths from Landsat",
         L"https://water.usgs.gov/catalog/datasets/120270a9-e0b6-42d8-9b1f-17db852fd2b4/"},
        {L"legend-highlight", KeyWater, L"Highlight inferred extents",
         L"Inferred water and channels|Gold hatching",
         L"Gold hatching draws attention to selected [[legend-inferred-water:inferred waters]], margins and "
         L"tentative channel routes. Switching the emphasis off leaves the underlying colours and water "
         L"geometry intact. Areas with [[legend-unknown-water:unresolved extent]] do not receive a water "
         L"estimate from this overlay. Unmarked areas may still have uncertain shores.",
         L"Yu et al. (2023) / Example of changing river courses, Fig. 1",
         L"https://pmc.ncbi.nlm.nih.gov/articles/PMC9946347/"},
        {L"legend-surface", KeyCover, L"Estimated natural surface", L"Natural|Estimated land cover and sea",
         L"Natural land cover is the mix of rock, soil, plants, water and ice at the surface. The globe "
         L"combines relief and water reconstructions with [[legend-vegetation:vegetation tint]] and seasonal "
         L"shading. Nearby materials can blend into one colour. No photograph records this landscape in the "
         L"selected year.",
         L"Beyer et al. / Past climate and vegetation", L"https://pmc.ncbi.nlm.nih.gov/articles/PMC7360617/"},
        {L"legend-relief", KeyRelief, L"Relief and reference heights", L"Relief|Elevation and depth",
         L"Relief describes differences in surface height. The land colours show "
         L"[[legend-elevation:elevation]] in metres, whereas darker marine blues usually show greater "
         L"[[legend-marine-depth:depth]]. The reference terrain includes modern measurements. Local "
         L"reconstructions alter some surfaces, and adjusting the colour range changes neither height nor "
         L"depth.",
         L"NOAA / ETOPO relief model", L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-local-relief", KeyRelief, L"Local relief", L"Local height range|Grid radius",
         L"Local relief is the difference in metres between the highest and lowest sampled surfaces. The map "
         L"compares the centre and eight neighbours at the selected radius in kilometres. A higher value can "
         L"reflect a deep valley or submarine slope. Changing the radius changes the question, and a sampled "
         L"range can miss a narrow crest.",
         L"USGS / Digital elevation models", L"https://www.usgs.gov/faqs/what-a-digital-elevation-model-dem"},
        {L"legend-coordinates", KeyRelief, L"Coordinates and vertical scale",
         L"Latitude|Longitude|Vertical exaggeration|Relief factor",
         L"Latitude measures position north or south of the equator. Longitude measures angular position east "
         L"or west of the prime meridian. The compact key reports the view centre. The multiplier stretches "
         L"visible relief vertically without scaling [[legend-elevation:measured heights]] or contour "
         L"intervals.",
         L"NOAA / Latitude and longitude", L"https://oceanservice.noaa.gov/facts/latitude.html"},
        {L"legend-surface-classes", KeyWater, L"Land and water", L"Surface classes|Estimated shores",
         L"The displayed surface distinguishes [[legend-land:land]], [[legend-marine-water:marine water]] and "
         L"[[legend-inland-water:inland water]]. Sea ice still overlies marine water. The mapped shore depends "
         L"on reference terrain and available regional evidence. A grey-green transition can indicate "
         L"[[legend-inferred-water:estimated extent]].",
         L"NOAA / ETOPO relief model", L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-outside-land", KeyWater, L"Water outside the land scale", L"Water mask",
         L"The dark water backdrop separates water from the land values being mapped. It says nothing about "
         L"the temperature, rainfall or vegetation of the bed. Use [[legend-marine-depth:ocean depth]] to read "
         L"the seabed where that reference applies.",
         L"NOAA / ETOPO relief model", L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-outside-marine", KeyWater, L"Outside the marine scale",
         L"Land, inland water or no marine data",
         L"A marine measurement needs a valid ocean cell. Grey can mark dry land, inland water or missing "
         L"marine support. For [[legend-marine-depth:depth]] it also excludes beds above the reference sea "
         L"level. This colour cannot establish zero depth or zero [[legend-relative-sea:sea-level change]].",
         L"NOAA / ETOPO relief model", L"https://www.ncei.noaa.gov/products/etopo-global-relief-model"},
        {L"legend-missing", KeyEvidence, L"Missing data and coverage",
         L"Grey / outside coverage|No local climate grid|No data|Missing values",
         L"A map can lack a valid value even where the landscape is visible. A grey patch outside the pollen "
         L"study gives no [[legend-forest-cover:forest estimate]]. A temperature difference needs both "
         L"temperature fields. A missing value cannot establish zero, and a dimmed range or class can instead "
         L"be a display filter.",
         L"NOAA / Paleoclimatology data", L"https://www.ncei.noaa.gov/products/paleoclimatology"},
        {L"legend-terrain-change", KeyRelief, L"Local surface change",
         L"Buried surface model|Local terrain and ice changes",
         L"A river plain can gain sediment while a glacier can thicken or thin. In Water view a supported "
         L"local surface difference over 0.1 m can replace the regional [[legend-relative-sea:sea-level "
         L"tint]]. For example, [[change-greenland:western Greenland]] uses modelled ice heights. These "
         L"differences need not reflect a movement of the sea.",
         L"Lauritzen et al. / Greenland ice sheet", L"https://tc.copernicus.org/articles/19/3599/2025/"},
        {L"legend-lake-stage", KeyWater, L"Lake level scenarios",
         L"Lake scenario|Highstand scenario|Shore scenario|Local reconstruction",
         L"A lake level is a height relative to a specified datum, distinct from depth below that surface. A "
         L"highstand records or suggests a relatively high lake. In the [[change-titicaca:southern Titicaca "
         L"basin]], a stage combined with a basin model can indicate shallow margins. A flat surface alone "
         L"cannot recover the former bed.",
         L"Guédron et al. / Lake level evidence", L"https://pmc.ncbi.nlm.nih.gov/articles/PMC9926255/"},
        {L"legend-exposed-bed", KeyWater, L"Exposed lake bed", L"Exposed bed scenario|Lake retreat",
         L"A falling lake can expose sediment previously under water. Wind-blown layers at a sampled site can "
         L"support local exposure, as at [[change-lop:Lop Nur]]. A dry-bed scenario is an interpretation of a "
         L"time window. One exposed site cannot date the disappearance of the whole lake. An "
         L"[[legend-unknown-water:unresolved extent]] makes no such claim.",
         L"Shao et al. / Lop Nur shorelines and exposure",
         L"https://www.sciencedirect.com/science/article/pii/S2214581822000155"},
        {L"legend-land-snow", KeyIce, L"Land snow cover", L"Seasonal snow|Snow water equivalent|SWE",
         L"Seasonal snow is snow held on the land surface. A pale tint combines modelled snow water "
         L"equivalent, temperature and relief for a typical March or September. Water equivalent is the depth "
         L"of water after melting, in metres. It cannot specify snow depth at a site. Hiding the tint leaves "
         L"[[legend-land-ice:land ice]] visible.",
         L"NCAR / TraCE-21ka land model", L"https://gdex.ucar.edu/datasets/d651050/"},
        {L"legend-land-ice", KeyIce, L"Land ice and glaciers",
         L"Land snow and ice|Ice sheet|Ice cap|Permanent snow",
         L"Snow that survives successive summers can compact into glacier ice. Gravity moves ice from "
         L"accumulation areas into lower valleys. White land can also include persistent snow, so shading "
         L"alone cannot define an ice margin. [[ice-agassiz:Agassiz ice cores]] sample the ice cap at specific "
         L"sites.",
         L"NSIDC / Glaciers", L"https://nsidc.org/learn/parts-cryosphere/glaciers"},
        {L"legend-sea-ice", KeyIce, L"Sea ice cover", L"Sea ice concentration|March|September|Seasonal sea ice",
         L"Sea ice forms when seawater freezes. Sea ice concentration is the fraction of a marine cell covered "
         L"by ice. A paler surface suggests more ice in a typical March or September, averaged across many "
         L"model years. The sea remains water in the map classification. The colour cannot give thickness or "
         L"the position of individual floes.",
         L"NSIDC / Sea ice", L"https://nsidc.org/learn/parts-cryosphere/sea-ice"},
        {L"legend-ice-shelf", KeyIce, L"Possible ice shelf", L"Ice shelves|Floating shelf",
         L"An ice shelf is a floating extension of land ice, fed from glaciers or an ice sheet. It can remain "
         L"when [[legend-sea-ice:seasonal sea ice]] retreats. The pale Antarctic shelf tint uses a broad "
         L"modern reference. Its edge cannot locate the ice front in a particular ancient year.",
         L"SCAR / Antarctic Digital Database 7.12",
         L"https://data.bas.ac.uk/items/c9c6d671-ad19-4a78-96b2-7d47e9bac46a/"},
        {L"legend-ice-supplement", KeyIce, L"Supplemental ice estimate",
         L"Marine fallback|Adjacent ice estimate",
         L"Narrow coasts and islands can be smaller than a model cell. Where the main grid has insufficient "
         L"ocean area, another model or nearby marine cells may contribute a blue-grey estimate. The change in "
         L"tint marks a change in support for [[legend-sea-ice:sea ice]], not a measured ice edge.",
         L"University of Wisconsin / TraCE simulations", L"https://trace-21k.nelson.wisc.edu/portal.html"},
        {L"legend-no-marine", KeyIce, L"No marine estimate", L"No ice estimate|Missing marine support|Lake ice",
         L"A coarse grid can have no usable ocean sample at a displayed coast. The dark water tint then leaves "
         L"the presence of ice unresolved. This differs from a supported [[legend-ice-zero:zero ice value]]. "
         L"The marine model supplies no estimate of ice on inland lakes.",
         L"University of Wisconsin / TraCE simulations", L"https://trace-21k.nelson.wisc.edu/portal.html"},
        {L"legend-ice-zero", KeyIce, L"Zero modelled sea ice", L"Open sea|Zero ice|Ice-free water",
         L"Where a marine sample is valid, a zero value indicates no resolvable ice fraction in the stored "
         L"monthly field. Very small values can round to zero. Dark water can also mean "
         L"[[legend-no-marine:missing marine data]] or a hidden overlay. It cannot rule out a short freeze.",
         L"University of Wisconsin / TraCE simulations", L"https://trace-21k.nelson.wisc.edu/portal.html"},
        {L"legend-evidence", KeyEvidence, L"Geographic evidence", L"Evidence|Sites and study areas",
         L"Evidence can locate a sample, describe an area or constrain a change in time. In this view a "
         L"[[legend-sample-site:solid point]] and a [[legend-study-area:ring]] have different spatial "
         L"meanings. A hatched reconstruction combines observations with interpretation. The date of a record "
         L"and the precision of its location are separate questions.",
         L"NOAA / Paleoclimatology data", L"https://www.ncei.noaa.gov/products/paleoclimatology"},
        {L"legend-sample-site", KeyEvidence, L"Sample site", L"Sample sites only|Sites only|Core|Observation",
         L"A sample site locates material recovered from a particular place. A solid dot can mark a core, for "
         L"example the sediment sequence at [[port-ostia:Ostia]]. Its diameter is a display symbol. The sample "
         L"can identify conditions there without fixing an entire shoreline.",
         L"Salomon et al. / Harbour deposits at Ostia",
         L"https://journals.plos.org/plosone/article?id=10.1371/journal.pone.0162587"},
        {L"legend-study-area", KeyEvidence, L"Study area", L"Study outlines|Study area|Local study outlines",
         L"A study area can encompass many cores or a landscape described only in broad terms. A ring "
         L"identifies the study location, with no scale implied by its radius. Where hatching is available, it "
         L"shows interpreted land or water rather than the footprint of the ring.",
         L"Stanley et al. / Buried Canopic channel",
         L"https://repository.si.edu/bitstream/handle/10088/2847/Stanley2006.pdf"},
        {L"legend-dating", KeyEvidence, L"Record dates and gaps",
         L"Undated record|Outside the year or undated|Grey records|Other dates",
         L"A dated deposit can bound an environmental change without fixing its exact year. Grey symbols can "
         L"mean the record falls outside the selected year or lacks a usable date. With the time filter on, "
         L"out-of-period records are omitted and grey retains undated ones. None of these states establishes "
         L"absence of the feature.",
         L"Salomon et al. / Harbour deposits at Ostia",
         L"https://journals.plos.org/plosone/article?id=10.1371/journal.pone.0162587"},
        {L"legend-bp", KeyEvidence, L"Years before present", L"BP|Before present|Calibration|Model age",
         L"BP expresses age relative to 1950 in the model dates used here. For example, 2,000 calendar years "
         L"BP falls around 50 BCE. A value beside a colour bar dates the underlying data slice. Uncalibrated "
         L"radiocarbon ages need calibration before comparison with calendar dates.",
         L"University of Oxford / Radiocarbon calibration", L"https://c14.arch.ox.ac.uk/calibration.html"},
        {L"legend-study-land", KeyWater, L"Interpreted land", L"Study land|Reconstructed land",
         L"Sediment and landform evidence may indicate where ground once stood above a local water surface. "
         L"Warm hatching in a study shows interpreted land at the mapped stage. It does not measure soil "
         L"moisture or exclude flooding. Nearby [[legend-wetland:wetlands]] can straddle that transition.",
         L"Stanley et al. / Buried Canopic channel",
         L"https://repository.si.edu/bitstream/handle/10088/2847/Stanley2006.pdf"},
        {L"legend-waterworks", KeyEvidence, L"Waterworks and their dates", L"Waterworks|Irrigation|Canal",
         L"Waterworks divert, store or drain water. A blue symbol places an installation within the period supported by the entry. A grey symbol keeps its location visible between or after dated phases without assuming it was still in use. The year an account records a work, such as the completion of the [[work-lingqu:Lingqu Canal]], can differ from the span of its use.",
         L"Lingqu Canal · UNESCO tentative list", L"https://whc.unesco.org/en/tentativelists/5814/"},
        {L"legend-harbour-site", KeyEvidence, L"Harbour site",
         L"Ancient harbours|Ancient ports|Harbour location",
         L"A harbour site identifies a local setting for landing or shelter. The solid harbour point gives a "
         L"reference position, as at [[port-ostia:Ostia]]. A dated harbour deposit can show where sheltered "
         L"water once lay, without establishing the position of every berth or uninterrupted use.",
         L"Salomon et al. / Harbour deposits at Ostia",
         L"https://journals.plos.org/plosone/article?id=10.1371/journal.pone.0162587"},
        {L"legend-harbour-structure", KeyEvidence, L"Harbour structure",
         L"Quay|Harbour entrance|Port structure",
         L"A quay, shed or entrance installation can fix part of a waterfront. A square indicates a recorded "
         L"structure. The investigations at [[port-pharos:Pharos]] illustrate how remains can constrain the "
         L"approach to a harbour. The square cannot define the surrounding water depth or full harbour "
         L"outline.",
         L"Centre for Alexandrian Studies / Pharos excavations",
         L"https://pharos.cealex.org/archaeological-excavations/"},
        {L"legend-harbour-basin", KeyEvidence, L"Modelled harbour basin",
         L"Harbour scenario|Port basin|Harbour basin",
         L"A harbour basin is a sheltered body of water used by vessels. The ring with a central dot "
         L"identifies a basin with a mapped footprint. At [[port-portus:Portus]], quay alignments constrain "
         L"the inner basin. The edge closing the model at the entrance need not represent a physical wall or "
         L"navigable depth.",
         L"Salomon et al. / Portus canals and basins",
         L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/ItalyWest/Portus/"
         L"PortusCanals-Salomon2023.pdf"},
        {L"legend-harbour-area", KeyEvidence, L"Approximate harbour area", L"Approximate port|Harbour area",
         L"An inlet may be known to have supported harbour activity while its individual landing places remain "
         L"uncertain. An open harbour circle locates this broader setting. At [[port-berenike:Berenike]] the "
         L"reconstructed bay draws on deposits and shore features. The symbol cannot supply an exact quay "
         L"position.",
         L"Kotarba-Morley / Berenike harbour",
         L"https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/RedSea/"
         L"RedSea-Kotarba2019.pdf#page=23"},
        {L"legend-upstream", KeyWater, L"Upstream reaches", L"Upstream|Tributaries|Contributing reaches",
         L"An upstream reach can carry water toward the selected reach or lake. Blue tracing follows "
         L"documented network connections. It cannot outline a drainage basin or identify every seasonal "
         L"tributary. A break can reflect a missing direction.",
         L"USGS / Watersheds and drainage basins",
         L"https://www.usgs.gov/special-topics/water-science-school/science/watersheds-and-drainage-basins"},
        {L"legend-downstream", KeyWater, L"Downstream reaches", L"Downstream|Outlet",
         L"Water moves downstream toward a receiving reach, lake or sea. Amber tracing follows the supported "
         L"flow direction from the selection. A route can divide. An end of the trace can mean the next "
         L"connection is unknown, even if the river continued.",
         L"USGS / Watersheds and drainage basins",
         L"https://www.usgs.gov/special-topics/water-science-school/science/watersheds-and-drainage-basins"},
        {L"legend-trace", KeyWater, L"Water connections",
         L"Selected reach or lake|Period routes|Catchment|Watershed",
         L"A reach is a section of a river. A gold feature identifies the selected reach or lake. "
         L"[[legend-upstream:Upstream]] and [[legend-downstream:downstream]] colours follow known links. "
         L"Period routes can replace parts of the reference network. A drainage divide would require separate "
         L"evidence of the surrounding terrain.",
         L"USGS / Watersheds and drainage basins",
         L"https://www.usgs.gov/special-topics/water-science-school/science/watersheds-and-drainage-basins"},
    };
    for (auto& a : articles) {
        Entry e;
        e.category = a.group;
        e.key = a.key;
        e.en = a.title;
        e.zh = translatedKey(L"Map key / " + e.en);
        const int row = add(std::move(e));
        auto& entry = all[row];
        entry.words += fold(a.terms) + L"|" + fold(translatedKey(L"Legend search / " + entry.en)) + L"|";
    }
    // Resolve inline links only after the complete vocabulary is indexed.
    for (auto& a : articles)
        addReading(a.key, a.body, a.source, a.url);
}
