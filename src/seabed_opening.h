// Included in UI. Morphology follows IHO-IOC B-6, edition 4.2.0, sections I and II.
// https://iho.int/en/bathymetric-publications
// Legacy local names and plate-model units retain their own source classifications.
// The article places the name anchor below this description, apart from any depth measurements.
Str seabedOpening(int row) {
    const auto& e = directory.all[row];
    const auto& type = directory.offshore.at(e.sourceRow).type;
    if (type == L"Trench")
        return tr(L"The trench cuts a long, deep groove in the seafloor. Its steep sides commonly differ in "
                  L"slope where one plate descends beneath another.");
    if (type == L"Ridge")
        return tr(L"The submarine ridge rises along an extended crest. Its flanks are usually steeper than "
                  L"those of a broad ocean rise.");
    if (type == L"Rise")
        return tr(L"The rise stands above the adjacent seafloor. Broad, gentle slopes lead up to its crest.");
    if (type == L"Basin")
        return tr(L"The basin is a low area enclosed by higher seafloor. Its length and width are more alike "
                  L"than those of a long trough.");
    if (type == L"Abyssal Plain")
        return tr(
            L"The abyssal plain is a broad expanse of deep seafloor with little change in depth over long "
            L"distances.");
    if (type == L"Plain")
        return tr(L"The seafloor plain extends over a wide area with only a gentle slope.");
    if (type == L"Seamount")
        return tr(
            L"The seamount rises distinctly above the surrounding seafloor. Its relief is the height from "
            L"base to summit, independent of the depth of water over the summit.");
    if (type == L"Seamount Chain")
        return tr(L"The seamount chain consists of separate underwater mountains arranged along a line or arc. "
                  L"Lower ground separates their summits.");
    if (type == L"Seamount Group" || type == L"Seamount Province")
        return tr(L"The seamounts form a cluster. Several peaks rise from the same area of seafloor without "
                  L"following a single crest.");
    if (type == L"Guyot" || type == L"Tablemount")
        return tr(L"The flat-topped seamount has a broad, relatively level summit above its steeper flanks.");
    if (type == L"Peak")
        return tr(L"The submarine peak forms a pointed summit on a larger underwater elevation.");
    if (type == L"Knoll")
        return tr(L"The knoll is a rounded rise on the seafloor. A section through its crest has a gently "
                  L"curved top.");
    if (type == L"Hill")
        return tr(L"The submarine hill rises above the adjacent seabed. Its outline is often less regular than "
                  L"that of a rounded knoll.");
    if (type == L"Canyon")
        return tr(
            L"The submarine canyon cuts a narrow valley between steep walls. Its floor generally descends "
            L"toward deeper water.");
    if (type == L"Canyon Province")
        return tr(L"The seafloor is dissected by a group of submarine canyons. Steep walls separate the narrow "
                  L"valley floors from the higher ground between them.");
    if (type == L"Channel" || type == L"Sea Channel")
        return tr(L"The submarine channel follows a winding depression in the seabed. Channels of this kind "
                  L"often cross gently sloping sediment deposits.");
    if (type == L"Sea Valley" || type == L"Valley" || type == L"Seabight")
        return tr(L"The submarine valley forms a long depression. Valleys of this kind generally widen and "
                  L"deepen downslope.");
    if (type == L"Shelf")
        return tr(L"The shelf is a gently sloping expanse of shallow seabed. Its outer edge lies where the "
                  L"bottom begins to descend more steeply.");
    if (type == L"Slope" || type == L"Continental Slope")
        return tr(L"The slope carries the sea floor down from the edge of the shelf to gentler ground at "
                  L"greater depth.");
    if (type == L"Bank" || type == L"Cap" || type == L"Ground")
        return tr(L"The bank is a raised part of the seabed with shallower water over its top than along its "
                  L"flanks.");
    if (type == L"Shoal")
        return tr(L"The shoal is a patch of shallow water over a rise of loose sediment.");
    if (type == L"Reef")
        return tr(L"The reef is a shallow rise of solid material. Its name alone gives no indication of how "
                  L"much of the reef, if any, consists of coral.");
    if (type == L"Trough")
        return tr(L"The trough is a long depression with broadly parallel sides. Its floor is typically wider "
                  L"and flatter than the floor of an ocean trench.");
    if (type == L"Rift")
        return tr(L"The submarine rift is a long depression formed as the crust pulled apart. Faults flank the "
                  L"lower ground along its axis.");
    if (type == L"Plateau")
        return tr(L"The submarine plateau has a broad, relatively flat top. At least one side drops steeply to "
                  L"the surrounding seabed.");
    if (type == L"Terrace")
        return tr(L"The submarine terrace is a long, gently sloping bench. Steeper slopes rise on one side and "
                  L"descend on the other.");
    if (type == L"Fracture Zone")
        return tr(L"The fracture zone is a long belt of uneven seafloor. Its ridges and hollows record an "
                  L"offset between segments of a spreading ridge.");
    if (type == L"Fracture Zone Province" || type == L"Fracture Zone System")
        return tr(L"Several fracture zones lie close together. Each marks a belt of broken relief associated "
                  L"with an offset in the seafloor spreading axis.");
    if (type == L"Deep")
        return tr(L"The deep is a local hollow within a larger submarine depression. The name position alone "
                  L"does not locate its deepest sounding.");
    if (type == L"Hole")
        return tr(L"The depression has a relatively flat floor enclosed by steep sides over a small area.");
    if (type == L"Plate")
        return tr(
            L"The tectonic plate is a block of the outer shell of the Earth that moves largely as a unit. "
            L"The model holds its position fixed across the timeline.");
    if (type == L"Diffuse zone")
        return tr(L"The deformation zone accommodates relative motion across a broad belt of crust. Different "
                  L"parts of the belt can deform at different rates.");
    if (type == L"Apron")
        return tr(L"The apron forms a broad, smooth slope around the base of higher submarine relief.");
    if (type == L"Bar")
        return tr(L"The submerged bars are elongated ridges of sediment. The water over their crests is "
                  L"shallower than in the intervening lows.");
    if (type == L"Basin and Ridge Province")
        return tr(L"The seafloor alternates between low basins and elongated ridges.");
    if (type == L"Borderland")
        return tr(L"The continental margin has an irregular pattern of highs and lows. Some depressions reach "
                  L"well below typical shelf depths.");
    if (type == L"Caldera")
        return tr(L"The submarine caldera is a rounded depression left by the collapse of part of a volcano. "
                  L"Steep walls commonly surround its floor.");
    if (type == L"Discordance")
        return tr(L"The ridge contains a stretch of rough seafloor where the usual pattern of ridges and "
                  L"valleys becomes irregular.");
    if (type == L"Escarpment" || type == L"Scarp")
        return tr(
            L"The submarine escarpment forms a long, steep step between two gentler surfaces at different "
            L"depths.");
    if (type == L"Fan" || type == L"Cone")
        return tr(L"The submarine fan is a spreading accumulation of sediment. Its surface slopes down away "
                  L"from the point where sediment enters the fan.");
    if (type == L"Finger")
        return tr(L"The name alone gives no reliable measure of this seabed feature’s height or extent.");
    if (type == L"Gap" || type == L"Passage")
        return tr(L"The gap is a narrow break in an underwater ridge or other area of high seafloor. The bed "
                  L"rises on both sides of the opening.");
    if (type == L"Hill Province")
        return tr(L"The seafloor consists of a cluster of submarine hills with lower ground between them.");
    if (type == L"Levee")
        return tr(L"The submarine levee is a ridge of deposited sediment along the side of an underwater "
                  L"channel or valley.");
    if (type == L"Lobe")
        return tr(L"The seabed feature is catalogued as a lobe, a rounded projection from a larger feature.");
    if (type == L"Mound")
        return tr(L"The mound is a small rise with a rounded top. Several different processes can produce this "
                  L"shape, including sediment accumulation.");
    if (type == L"Mud Volcano")
        return tr(L"The mud volcano is a mound built by mud and fluids escaping from beneath the seafloor. Its "
                  L"shape alone cannot date an eruption.");
    if (type == L"Pass" || type == L"Saddle")
        return tr(L"The submarine saddle is a broad low point between higher parts of an underwater ridge or "
                  L"rise.");
    if (type == L"Pingo")
        return tr(L"The seabed mounds have the rounded shape of pingos. Their names do not establish whether "
                  L"ice remains beneath them.");
    if (type == L"Promontory")
        return tr(L"The promontory projects from the continental slope into deeper water. Its crest typically "
                  L"descends seaward.");
    if (type == L"Province")
        return tr(L"The seabed forms a distinct region whose landforms share a pattern that sets them apart "
                  L"from the adjoining seabed.");
    if (type == L"Re-entrant")
        return tr(
            L"The shelf edge bends sharply landward, forming a pronounced indentation in the outer shelf.");
    if (type == L"Salt Dome Province")
        return tr(
            L"The seafloor contains a group of domes where buried salt has risen and pushed the overlying "
            L"layers upward.");
    if (type == L"Sand Ridge Province")
        return tr(L"The seabed carries a series of long, low ridges of loose sand with shallow depressions "
                  L"between them.");
    if (type == L"Sill")
        return tr(
            L"The sill forms a relatively shallow barrier between deeper basins. Its height can limit the "
            L"exchange of deep water.");
    if (type == L"Spur")
        return tr(L"The spur is a smaller ridge that branches off a larger underwater elevation.");
    if (type == L"Unclassified")
        return tr(L"The source does not assign this part of the seabed to a single landform type.");
    return {};
}
