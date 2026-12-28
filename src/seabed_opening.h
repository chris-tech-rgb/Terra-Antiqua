// Included in UI. Morphology follows IHO-IOC B-6, edition 4.2.0, sections I and II.
// https://iho.int/en/bathymetric-publications
// Legacy local names and plate-model units retain their own source classifications.
// These coordinates locate names, not depth extrema, limits or ancient surveys.
Str seabedOpening(int row) {
    const auto& e = directory.all[row];
    const auto& type = directory.offshore.at(e.sourceRow).type;
    auto describe = [&](const Str& text) {
        return readingPhrase(text, {coordinate(e.x, e.y)});
    };
    if (type == L"Trench")
        return describe(
            L"The trench near {0} cuts a long, deep groove in the seafloor. Its steep sides "
            L"commonly differ in slope where one plate descends beneath another.");
    if (type == L"Ridge")
        return describe(
            L"The submarine ridge near {0} rises along an extended crest. Its flanks are usually "
            L"steeper than those of a broad ocean rise.");
    if (type == L"Rise")
        return describe(
            L"The rise near {0} stands above the adjacent seafloor. Broad, gentle slopes lead up to"
            L" its crest.");
    if (type == L"Basin")
        return describe(
            L"The basin near {0} is a low area enclosed by higher seafloor. Its length and width "
            L"are more alike than those of a long trough.");
    if (type == L"Abyssal Plain")
        return describe(
            L"The abyssal plain near {0} is a broad expanse of deep seafloor with little change in "
            L"depth over long distances.");
    if (type == L"Plain")
        return describe(
            L"The seafloor plain near {0} extends over a wide area with only a gentle slope.");
    if (type == L"Seamount")
        return describe(
            L"The seamount near {0} rises distinctly above the surrounding seafloor. Its relief is "
            L"the height from base to summit, independent of the depth of water over the summit.");
    if (type == L"Seamount Chain")
        return describe(
            L"The seamount chain near {0} consists of separate underwater mountains arranged along "
            L"a line or arc. Lower ground separates their summits.");
    if (type == L"Seamount Group" || type == L"Seamount Province")
        return describe(
            L"The seamounts near {0} form a cluster. Several peaks rise from the same area of "
            L"seafloor without following a single crest.");
    if (type == L"Guyot" || type == L"Tablemount")
        return describe(
            L"The flat-topped seamount near {0} has a broad, relatively level summit above its "
            L"steeper flanks.");
    if (type == L"Peak")
        return describe(
            L"The submarine peak near {0} forms a pointed summit on a larger underwater elevation.");
    if (type == L"Knoll")
        return describe(
            L"The knoll near {0} is a rounded rise on the seafloor. A section through its crest has"
            L" a gently curved top.");
    if (type == L"Hill")
        return describe(
            L"The submarine hill near {0} rises above the adjacent seabed. Its outline is often "
            L"less regular than that of a rounded knoll.");
    if (type == L"Canyon")
        return describe(
            L"The submarine canyon near {0} cuts a narrow valley between steep walls. Its floor "
            L"generally descends toward deeper water.");
    if (type == L"Canyon Province")
        return describe(
            L"The seafloor near {0} is dissected by a group of submarine canyons. Steep walls "
            L"separate the narrow valley floors from the higher ground between them.");
    if (type == L"Channel" || type == L"Sea Channel")
        return describe(
            L"The submarine channel near {0} follows a winding depression in the seabed. Channels "
            L"of this kind often cross gently sloping sediment deposits.");
    if (type == L"Sea Valley" || type == L"Valley" || type == L"Seabight")
        return describe(
            L"The submarine valley near {0} forms a long depression. Valleys of this kind generally"
            L" widen and deepen downslope.");
    if (type == L"Shelf")
        return describe(
            L"The shelf near {0} is a gently sloping expanse of shallow seabed. Its outer edge lies"
            L" where the bottom begins to descend more steeply.");
    if (type == L"Slope" || type == L"Continental Slope")
        return describe(
            L"The slope near {0} carries the sea floor down from the edge of the shelf to gentler "
            L"ground at greater depth.");
    if (type == L"Bank" || type == L"Cap" || type == L"Ground")
        return describe(
            L"The bank near {0} is a raised part of the seabed with shallower water over its top "
            L"than along its flanks.");
    if (type == L"Shoal")
        return describe(
            L"The shoal near {0} is a patch of shallow water over a rise of loose sediment.");
    if (type == L"Reef")
        return describe(
            L"The reef near {0} is a shallow rise of solid material. Its name alone gives no "
            L"indication of how much of the reef, if any, consists of coral.");
    if (type == L"Trough")
        return describe(
            L"The trough near {0} is a long depression with broadly parallel sides. Its floor is "
            L"typically wider and flatter than the floor of an ocean trench.");
    if (type == L"Rift")
        return describe(
            L"The submarine rift near {0} is a long depression formed as the crust pulled apart. "
            L"Faults flank the lower ground along its axis.");
    if (type == L"Plateau")
        return describe(
            L"The submarine plateau near {0} has a broad, relatively flat top. At least one side "
            L"drops steeply to the surrounding seabed.");
    if (type == L"Terrace")
        return describe(
            L"The submarine terrace near {0} is a long, gently sloping bench. Steeper slopes rise "
            L"on one side and descend on the other.");
    if (type == L"Fracture Zone")
        return describe(
            L"The fracture zone near {0} is a long belt of uneven seafloor. Its ridges and hollows "
            L"record an offset between segments of a spreading ridge.");
    if (type == L"Fracture Zone Province" || type == L"Fracture Zone System")
        return describe(
            L"Several fracture zones lie close together near {0}. Each marks a belt of broken "
            L"relief associated with an offset in the seafloor spreading axis.");
    if (type == L"Deep")
        return describe(
            L"The deep near {0} is a local hollow within a larger submarine depression. The name "
            L"position alone does not locate its deepest sounding.");
    if (type == L"Hole")
        return describe(
            L"The depression near {0} has a relatively flat floor enclosed by steep sides over a "
            L"small area.");
    if (type == L"Plate")
        return describe(
            L"The tectonic plate shown near {0} is a block of the outer shell of the Earth that "
            L"moves largely as a unit. The model holds its position fixed across the timeline.");
    if (type == L"Diffuse zone")
        return describe(
            L"The deformation zone near {0} accommodates relative motion across a broad belt of "
            L"crust. Different parts of the belt can deform at different rates.");
    if (type == L"Apron")
        return describe(
            L"The apron near {0} forms a broad, smooth slope around the base of higher submarine "
            L"relief.");
    if (type == L"Bar")
        return describe(
            L"The submerged bars near {0} are elongated ridges of sediment. The water over their "
            L"crests is shallower than in the intervening lows.");
    if (type == L"Basin and Ridge Province")
        return describe(
            L"The seafloor near {0} alternates between low basins and elongated ridges.");
    if (type == L"Borderland")
        return describe(
            L"The continental margin near {0} has an irregular pattern of highs and lows. Some "
            L"depressions reach well below typical shelf depths.");
    if (type == L"Caldera")
        return describe(
            L"The submarine caldera near {0} is a rounded depression left by the collapse of part "
            L"of a volcano. Steep walls commonly surround its floor.");
    if (type == L"Discordance")
        return describe(
            L"The ridge near {0} contains a stretch of rough seafloor where the usual pattern of "
            L"ridges and valleys becomes irregular.");
    if (type == L"Escarpment" || type == L"Scarp")
        return describe(
            L"The submarine escarpment near {0} forms a long, steep step between two gentler "
            L"surfaces at different depths.");
    if (type == L"Fan" || type == L"Cone")
        return describe(
            L"The submarine fan near {0} is a spreading accumulation of sediment. Its surface "
            L"slopes down away from the point where sediment enters the fan.");
    if (type == L"Finger")
        return describe(
            L"The catalogue locates this seabed feature near {0}. The local term gives no reliable "
            L"measure of its height or its lateral extent.");
    if (type == L"Gap" || type == L"Passage")
        return describe(
            L"The gap near {0} is a narrow break in an underwater ridge or other area of high "
            L"seafloor. The bed rises on both sides of the opening.");
    if (type == L"Hill Province")
        return describe(
            L"The seafloor near {0} consists of a cluster of submarine hills with lower ground "
            L"between them.");
    if (type == L"Levee")
        return describe(
            L"The submarine levee near {0} is a ridge of deposited sediment along the side of an "
            L"underwater channel or valley.");
    if (type == L"Lobe")
        return describe(
            L"The seabed feature near {0} is catalogued as a lobe, a rounded projection from a "
            L"larger feature.");
    if (type == L"Mound")
        return describe(
            L"The mound near {0} is a small rise with a rounded top. Several different processes "
            L"can produce this shape, including sediment accumulation.");
    if (type == L"Mud Volcano")
        return describe(
            L"The mud volcano near {0} is a mound built by mud and fluids escaping from beneath the"
            L" seafloor. Its shape alone cannot date an eruption.");
    if (type == L"Pass" || type == L"Saddle")
        return describe(
            L"The submarine saddle near {0} is a broad low point between higher parts of an "
            L"underwater ridge or rise.");
    if (type == L"Pingo")
        return describe(
            L"The seabed mounds near {0} have the rounded shape of pingos. Their names do not "
            L"establish whether ice remains beneath them.");
    if (type == L"Promontory")
        return describe(
            L"The promontory near {0} projects from the continental slope into deeper water. Its "
            L"crest typically descends seaward.");
    if (type == L"Province")
        return describe(
            L"The seabed around {0} forms a distinct region whose landforms share a pattern that "
            L"sets them apart from the adjoining seabed.");
    if (type == L"Re-entrant")
        return describe(
            L"The shelf edge near {0} bends sharply landward, forming a pronounced indentation in "
            L"the outer shelf.");
    if (type == L"Salt Dome Province")
        return describe(
            L"The seafloor near {0} contains a group of domes where buried salt has risen and "
            L"pushed the overlying layers upward.");
    if (type == L"Sand Ridge Province")
        return describe(
            L"The seabed near {0} carries a series of long, low ridges of loose sand with shallow "
            L"depressions between them.");
    if (type == L"Sill")
        return describe(
            L"The sill near {0} forms a relatively shallow barrier between deeper basins. Its "
            L"height can limit the exchange of deep water.");
    if (type == L"Spur")
        return describe(
            L"The spur near {0} is a smaller ridge that branches off a larger underwater elevation.");
    if (type == L"Unclassified")
        return describe(
            L"The catalogue lists this area of seabed near {0} without assigning it a single "
            L"landform type.");
    return {};
}
