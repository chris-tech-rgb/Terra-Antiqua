// A modern river guide supplies geographic context only while reading a
// related route or river. No channel width, ford or drainage edge is inferred.
struct RiverGuide {
    int article = -1;
    Box bounds{180,90,-180,-90};
    vector<vector<NetworkRow::XY>> reaches;
};
vector<RiverGuide> guideRivers;
map<int, unsigned> riverContext;
void loadRiverGuides() {
    hellenicGroups.at(find(L"road-east-mes-arbela-plain")).comparisonNote =
        L"The Manquba alternative passes Eski Kelek. The proposed course via Gaetli remains unplaced. The map leaves a gap at the river in each case.";
    auto& resources = guideRivers;
    resources.resize(2);
    auto guide = [&](int i, Str key, Str title, Str aliases, Str prose, Str chapter) {
        Entry e;
        e.key = key;
        e.category = GeographicReference;
        e.subject = ReferenceType::Rivers;
        e.en = title;
        e.zh = translatedKey(title);
        e.aliases = aliases;
        e.region = L"Asia";
        const int index = add(move(e));
        resources[i].article = index;
        riverContext[index] = 1u << i;
        addReading(key, prose, L"UN-ESCWA and BGR, Inventory of Shared Water Resources in Western Asia, chapter 4",
                   L"https://waterinventory.org/sites/waterinventory.org/files/chapters/"
                   L"Chapter-04-Shared-Tributaries-of-the-Tigris-web_0.pdf#page=" + chapter);
        addReading(key, L"", L"Source: EC JRC/Google · Global Surface Water 1.4, occurrence, simplified",
                   L"https://developers.google.com/earth-engine/datasets/catalog/JRC_GSW1_4_GlobalSurfaceWater");
        addReading(key, L"", L"Pekel et al. (2016) · Landsat water mapping",
                   L"https://doi.org/10.1038/nature20584");
    };
    guide(0, L"feature-greater-zab", L"Greater Zab", L"Great Zab|Upper Zab|Greater Zab River",
          L"The Greater Zab flows southwest to the [[river-120:Tigris]]. Its valley lies across approaches to the plain of [[feature-journey-874341:Arbela]]. Only the lower reach is shown. The river line follows satellite observations from 1984–2021. It cannot locate an ancient crossing.", L"12");
    guide(1, L"feature-lesser-zab", L"Lesser Zab", L"Little Zab|Lower Zab|Lesser Zab River",
          L"The Lesser Zab flows west from the [[region-664:Zagros Mountains]] into the [[river-120:Tigris]], downstream from the [[feature-greater-zab:Greater Zab]]. Three stretches show the course recorded in 1984–2021. Modern water regulation has altered the flow. The gaps include the reach around the Dibis barrage.", L"14");
    // Derived by tools/river_axes.py --zab-context. Preserve the breaks.
    resources[0].reaches = {
        {
            {44.18688, 36.63762}, {44.18737, 36.63537}, {44.18512, 36.63188}, {44.18362, 36.63038},
            {44.17987, 36.63012}, {44.17612, 36.62738}, {44.17437, 36.62562}, {44.17412, 36.62162},
            {44.17188, 36.62087}, {44.16837, 36.61762}, {44.15787, 36.61688}, {44.15487, 36.61587},
            {44.15263, 36.61337}, {44.14537, 36.61137}, {44.14187, 36.60862}, {44.13762, 36.60462},
            {44.13362, 36.59537}, {44.12987, 36.59262}, {44.12662, 36.59287}, {44.11988, 36.59937},
            {44.11937, 36.60412}, {44.12087, 36.60762}, {44.11937, 36.60912}, {44.10787, 36.61287},
            {44.10387, 36.61287}, {44.08987, 36.60537}, {44.08037, 36.60762}, {44.07662, 36.60612},
            {44.07437, 36.60362}, {44.07388, 36.60162}, {44.07362, 36.58912}, {44.07037, 36.58512},
            {44.06812, 36.58413}, {44.06587, 36.58462}, {44.06212, 36.58787}, {44.05712, 36.59512},
            {44.05738, 36.59787}, {44.05937, 36.60213}, {44.06362, 36.60737}, {44.06338, 36.61187},
            {44.06062, 36.61287}, {44.05162, 36.61287}, {44.04688, 36.60862}, {44.03687, 36.60887},
            {44.03012, 36.61262}, {44.02712, 36.61562}, {44.02587, 36.62337}, {44.02313, 36.62637},
            {44.02062, 36.62637}, {44.01737, 36.62288}, {44.01637, 36.61662}, {44.02062, 36.61212},
            {44.02637, 36.60912}, {44.02637, 36.60512}, {44.02313, 36.60262}, {44.02013, 36.60213},
            {44.01562, 36.60437}, {44.01212, 36.61037}, {44.00962, 36.61037}, {44.00562, 36.60862},
            {44.00238, 36.60387}, {44.00137, 36.59937}, {43.99362, 36.59013}, {43.97762, 36.57987},
            {43.97187, 36.57887}, {43.96862, 36.57687}, {43.96762, 36.57537}, {43.96762, 36.57137},
            {43.96963, 36.56662}, {43.95763, 36.55537}, {43.95162, 36.55562}, {43.95062, 36.55412},
            {43.95262, 36.54862}, {43.94737, 36.54487}, {43.93862, 36.54062}, {43.93538, 36.53537},
            {43.93287, 36.53312}, {43.92912, 36.53213}, {43.92387, 36.53312}, {43.91962, 36.53687},
            {43.91637, 36.54237}, {43.91163, 36.54688}, {43.90637, 36.54737}, {43.90462, 36.54662},
            {43.89963, 36.54012}, {43.89963, 36.53813}, {43.90563, 36.53187}, {43.90687, 36.52137},
            {43.90487, 36.51387}, {43.90012, 36.50688}, {43.89687, 36.50612}, {43.88662, 36.50637},
            {43.87537, 36.51187}, {43.87012, 36.51062}, {43.85087, 36.51187}, {43.84712, 36.51037},
            {43.84537, 36.50862}, {43.84487, 36.50612}, {43.84812, 36.50162}, {43.84862, 36.49812},
            {43.84537, 36.49537}, {43.84537, 36.49362}, {43.85262, 36.48962}, {43.85712, 36.48912},
            {43.85887, 36.48738}, {43.85987, 36.48387}, {43.85862, 36.48062}, {43.85962, 36.46937},
            {43.85912, 36.46587}, {43.85312, 36.46037}, {43.84737, 36.45737}, {43.83537, 36.45613},
            {43.82987, 36.45362}, {43.81962, 36.45387}, {43.81687, 36.45463}, {43.81387, 36.45687},
            {43.81012, 36.45737}, {43.80512, 36.45613}, {43.80012, 36.45162}, {43.80037, 36.44762},
            {43.80262, 36.44462}, {43.81162, 36.43737}, {43.81112, 36.43112}, {43.80962, 36.42662},
            {43.81062, 36.42112}, {43.81312, 36.41862}, {43.81662, 36.41787}, {43.81788, 36.41612},
            {43.81788, 36.41362}, {43.81512, 36.40713}, {43.81137, 36.40212}, {43.80612, 36.39862},
            {43.79862, 36.39762}, {43.79662, 36.39312}, {43.79112, 36.39213}, {43.78787, 36.38887},
            {43.78762, 36.38312}, {43.78012, 36.37837}, {43.77862, 36.37337}, {43.77812, 36.36662},
            {43.77487, 36.36137}, {43.76937, 36.35612}, {43.76187, 36.35262}, {43.75562, 36.34613},
            {43.75187, 36.34562}, {43.74762, 36.34137}, {43.74362, 36.34037}, {43.73962, 36.33687},
            {43.73662, 36.33312}, {43.73637, 36.32762}, {43.73512, 36.32512}, {43.73187, 36.32287},
            {43.73087, 36.31912}, {43.72737, 36.31587}, {43.71363, 36.31137}, {43.70212, 36.31137},
            {43.69888, 36.31038}, {43.69487, 36.30662}, {43.69662, 36.30387}, {43.69562, 36.29962},
            {43.69312, 36.29712}, {43.68412, 36.29287}, {43.68187, 36.28963}, {43.67488, 36.28737},
            {43.66062, 36.28687}, {43.64762, 36.28137}, {43.64213, 36.27562}, {43.64262, 36.27112},
            {43.64162, 36.26737}, {43.63612, 36.26262}, {43.63537, 36.25987}, {43.63512, 36.24412},
            {43.63262, 36.24188}, {43.62762, 36.24188}, {43.62412, 36.24038}, {43.61388, 36.23062},
            {43.60912, 36.23062}, {43.60012, 36.22387}, {43.59613, 36.22162}, {43.59437, 36.22162},
            {43.58912, 36.21762}, {43.58863, 36.21437}, {43.58937, 36.21137}, {43.58662, 36.20362},
            {43.58337, 36.20012}, {43.57963, 36.20037}, {43.57737, 36.19687}, {43.57762, 36.18812},
            {43.57963, 36.18512}, {43.57937, 36.18312}, {43.57337, 36.17938}, {43.56387, 36.17862},
            {43.56112, 36.17762}, {43.55937, 36.17587}, {43.55812, 36.17062}, {43.55487, 36.16712},
            {43.54812, 36.16637}, {43.54587, 36.16763}, {43.54137, 36.16787}, {43.53787, 36.16512},
            {43.53612, 36.16112}, {43.53587, 36.15737}, {43.53837, 36.15487}, {43.53887, 36.15312},
            {43.53887, 36.14663}, {43.53063, 36.13662}, {43.52662, 36.13487}, {43.52187, 36.13012},
            {43.51887, 36.12888}, {43.51262, 36.12112}, {43.51262, 36.11887}, {43.51412, 36.11737},
            {43.51362, 36.10437}, {43.51262, 36.10312}, {43.50737, 36.10087}, {43.50737, 36.09887},
            {43.50887, 36.09737}, {43.50912, 36.09062}, {43.51037, 36.08662}, {43.51287, 36.08387},
            {43.51187, 36.07537}, {43.50887, 36.07162}, {43.50212, 36.07112}, {43.49612, 36.06938},
            {43.49512, 36.05138}, {43.49137, 36.04737}, {43.48987, 36.04362}, {43.48537, 36.04012},
            {43.48137, 36.04012}, {43.47737, 36.04187}, {43.47312, 36.04212}, {43.45913, 36.03937},
            {43.45587, 36.03513}, {43.45237, 36.03337}, {43.44962, 36.03037}, {43.44837, 36.02862},
            {43.44837, 36.02362}, {43.44588, 36.02137}, {43.44562, 36.01912}, {43.44138, 36.01587},
            {43.43088, 36.01412}, {43.42137, 36.01387}, {43.41237, 36.01537}, {43.41013, 36.01737},
            {43.40713, 36.01637}, {43.40037, 36.01687}, {43.38937, 36.00838}, {43.37812, 36.00862},
            {43.37512, 36.00612}, {43.37262, 35.99938}, {43.36962, 35.99712}, {43.36737, 35.99712},
            {43.36388, 36.00062}, {43.35787, 36.00088}, {43.34062, 35.99387}, {43.33937, 35.99188},
            {43.34887, 35.98237}, {43.35112, 35.97837}, {43.35213, 35.97413}, {43.35213, 35.96087},
            {43.34613, 35.95237},
        },
    };
    resources[1].reaches = {
        {
            {44.44188, 35.86013}, {44.43763, 35.86113}, {44.43363, 35.86538}, {44.43188, 35.86563},
            {44.42338, 35.86013}, {44.42138, 35.85988}, {44.41963, 35.86113}, {44.41887, 35.86013},
            {44.41913, 35.85688}, {44.41287, 35.85063}, {44.40388, 35.85188}, {44.39688, 35.84838},
            {44.38963, 35.84763}, {44.38612, 35.84263}, {44.38013, 35.83788}, {44.37938, 35.83613},
            {44.37988, 35.83088}, {44.37713, 35.82963}, {44.37538, 35.82963}, {44.37363, 35.83138},
            {44.36738, 35.83363}, {44.36263, 35.83288}, {44.36163, 35.83638}, {44.35988, 35.83813},
            {44.35063, 35.83738}, {44.34538, 35.83863}, {44.34338, 35.84013}, {44.34013, 35.84038},
            {44.33738, 35.84213}, {44.33488, 35.84213}, {44.33263, 35.84363}, {44.32938, 35.84388},
            {44.32888, 35.84263}, {44.33413, 35.83413}, {44.33313, 35.83188}, {44.32763, 35.83088},
            {44.32212, 35.82713}, {44.31688, 35.82563}, {44.30963, 35.82812}, {44.30613, 35.82812},
            {44.30363, 35.82488}, {44.30013, 35.82463}, {44.29588, 35.82563}, {44.29288, 35.82838},
            {44.28563, 35.82688}, {44.28338, 35.83013}, {44.28063, 35.83013}, {44.27738, 35.82788},
            {44.27288, 35.82838}, {44.26463, 35.83463}, {44.25838, 35.83438}, {44.25662, 35.83288},
            {44.25238, 35.83238}, {44.24988, 35.83438}, {44.24813, 35.84013}, {44.24363, 35.83963},
            {44.23963, 35.83638}, {44.23263, 35.83613}, {44.22513, 35.84188}, {44.21788, 35.84313},
            {44.21588, 35.84163}, {44.21313, 35.83538}, {44.21363, 35.82738}, {44.21188, 35.82488},
            {44.19988, 35.81963}, {44.18988, 35.81163}, {44.18763, 35.81188}, {44.18538, 35.81088},
            {44.18363, 35.80663}, {44.17463, 35.80663}, {44.17163, 35.80488}, {44.17163, 35.80163},
            {44.17713, 35.79413}, {44.17763, 35.78838}, {44.17463, 35.78688}, {44.16838, 35.78688},
            {44.16238, 35.78463}, {44.16088, 35.78263},
        },
        {
            {44.05913, 35.65538}, {44.04913, 35.65063}, {44.04563, 35.65063}, {44.04188, 35.65263},
            {44.03688, 35.65238}, {44.03413, 35.64988}, {44.03338, 35.64688}, {44.03213, 35.64588},
            {44.02138, 35.64563}, {44.01013, 35.64213}, {44.00513, 35.64313}, {44.00413, 35.64213},
            {44.00388, 35.63762}, {44.00013, 35.63588}, {43.99563, 35.63088}, {43.98838, 35.63163},
            {43.97813, 35.62563}, {43.97413, 35.62488}, {43.97213, 35.62313}, {43.97363, 35.61663},
            {43.96888, 35.61188}, {43.96788, 35.60663}, {43.96613, 35.60413}, {43.96313, 35.60313},
            {43.95738, 35.60363}, {43.95388, 35.60138}, {43.94988, 35.60113}, {43.94813, 35.60213},
            {43.94688, 35.60513}, {43.94412, 35.60538}, {43.94013, 35.60238}, {43.93713, 35.59663},
            {43.93163, 35.59638}, {43.93063, 35.59538}, {43.93063, 35.59213}, {43.93413, 35.58863},
            {43.93238, 35.58588}, {43.92613, 35.58563}, {43.92363, 35.58363}, {43.91587, 35.58288},
            {43.91338, 35.58163}, {43.91263, 35.57963}, {43.91763, 35.57613}, {43.91838, 35.57338},
            {43.91338, 35.56963}, {43.91263, 35.56338},
        },
        {
            {43.83063, 35.51863}, {43.83338, 35.51663}, {43.83138, 35.51138}, {43.82963, 35.50988},
            {43.82388, 35.51138}, {43.82163, 35.50913}, {43.82313, 35.50663}, {43.82313, 35.50463},
            {43.81988, 35.50313}, {43.81663, 35.50313}, {43.81263, 35.49963}, {43.81163, 35.49463},
            {43.80988, 35.49388}, {43.79713, 35.48038}, {43.79763, 35.47713}, {43.79413, 35.47113},
            {43.79087, 35.46938}, {43.78513, 35.47013}, {43.78338, 35.46888}, {43.78338, 35.46738},
            {43.78763, 35.46288}, {43.78663, 35.46113}, {43.77963, 35.45663}, {43.76513, 35.45162},
            {43.76138, 35.44488}, {43.75913, 35.44288}, {43.75238, 35.44063}, {43.74763, 35.44038},
            {43.74463, 35.43888}, {43.73338, 35.43888}, {43.72888, 35.43613}, {43.72488, 35.43588},
            {43.71963, 35.43313}, {43.71788, 35.43163}, {43.71863, 35.42488}, {43.71613, 35.42213},
            {43.71188, 35.42163}, {43.70963, 35.42388}, {43.70763, 35.42363}, {43.70738, 35.42037},
            {43.70838, 35.41763}, {43.70763, 35.40788}, {43.69862, 35.40288}, {43.69538, 35.39788},
            {43.69213, 35.39788}, {43.68888, 35.40213}, {43.68563, 35.40288}, {43.68338, 35.40113},
            {43.68163, 35.39588}, {43.67838, 35.39338}, {43.67413, 35.39538}, {43.66587, 35.39563},
            {43.66287, 35.39163}, {43.66163, 35.38738}, {43.65338, 35.38263}, {43.64488, 35.38338},
            {43.64363, 35.38238}, {43.64338, 35.37738}, {43.63888, 35.37163}, {43.62938, 35.36663},
            {43.62238, 35.36588}, {43.61538, 35.36913}, {43.60588, 35.36863}, {43.60288, 35.36488},
            {43.60163, 35.35988}, {43.59688, 35.35713}, {43.59413, 35.34763}, {43.59413, 35.34513},
            {43.59588, 35.34238}, {43.60313, 35.34213}, {43.60413, 35.34113}, {43.60463, 35.33713},
            {43.60263, 35.33413}, {43.60238, 35.33088}, {43.59688, 35.32638}, {43.59138, 35.32413},
            {43.58913, 35.31988}, {43.58338, 35.32013}, {43.58188, 35.31913}, {43.58163, 35.31663},
            {43.58388, 35.31463}, {43.58388, 35.31363}, {43.57812, 35.30913}, {43.57263, 35.30813},
            {43.57163, 35.30363}, {43.56838, 35.29838}, {43.56013, 35.29463}, {43.55413, 35.29488},
            {43.55038, 35.29363}, {43.54963, 35.29288}, {43.55038, 35.28838}, {43.54588, 35.28463},
            {43.53438, 35.27938}, {43.52663, 35.27838}, {43.52213, 35.27188}, {43.51213, 35.26863},
            {43.50713, 35.26538}, {43.50338, 35.26538}, {43.49888, 35.26763}, {43.49638, 35.26738},
            {43.49513, 35.26538}, {43.49738, 35.26262}, {43.49713, 35.26112}, {43.48863, 35.25888},
            {43.48463, 35.25238}, {43.46938, 35.25613}, {43.46738, 35.25288}, {43.46213, 35.24888},
            {43.45788, 35.24338}, {43.45188, 35.24163}, {43.44913, 35.23963}, {43.44113, 35.24188},
        },
    };
    for (auto& river : resources) {
        auto& b = river.bounds;
        for (const auto& reach : river.reaches) {
            ensure(reach.size() > 1, "Empty context line");
            for (auto [x,y] : reach) {
                b.w = min(b.w, x); b.e = max(b.e, x);
                b.n = max(b.n, y); b.s = min(b.s, y);
            }
        }
    }
    const int zapatas = find(L"place-xenophon-zapatas");
    connect(resources[0].article,zapatas);
    connect(find(L"road-east-mes-larissa"),zapatas);
    for (auto [key,mask] : {pair{L"mes-arbela-plain",1u}, {L"mes-royal-zab",1u}, {L"mes-larissa",1u},
                            {L"mes-kalhu-quwair",1u}, {L"mes-balawat-kilizu",1u},
                            {L"mes-royal-arbela",3u}, {L"mes-arbela-babylon",2u}}) {
        const int article = find(L"road-east-" + Str(key));
        ensure(article >= 0, "Missing route for a river comparison");
        riverContext[article] = mask;
        for (int i = 0; i < int(resources.size()); ++i)
            if (mask & (1u << i)) connect(article, resources[i].article);
    }
}

// An account dates a journey or a phase of use. It cannot establish
// construction dates. Keep the series outside the Itiner-e inventory.
void loadHellenistic() {
    bool eastern = false;
    int parent = -1;
    auto page = [&](const Str& key, const Str& title, const Str& prose, const Str& citation, const Str& url) {
        Entry e;
        e.key = (eastern ? L"road-east" : L"road-hellenistic") + key;
        e.category = Road;
        e.en = title;
        e.zh = translatedKey(title);
        if (!eastern && key.empty()) e.aliases = L"Hellenistic roads|" + translatedKey(L"Hellenistic roads");
        int i = add(move(e));
        // A collection heading is a search term, not an alternative name
        // for each road in it.
        if (eastern)
            all[i].words += fold(L"Eastern roads") + L"|" + fold(translatedKey(L"Eastern roads")) + L"|";
        else all[i].words += fold(L"Hellenistic roads") + L"|" + fold(L"Hellenistic routes") + L"|" +
                        fold(translatedKey(L"Hellenistic routes")) + L"|" +
                        fold(translatedKey(L"Hellenistic roads")) + L"|";
        addReading(all[i].key, prose, citation, url);
        return i;
    };
    auto grow = [](Box& b, double x, double y) {
        b.w = min(b.w, x); b.e = max(b.e, x);
        b.n = max(b.n, y); b.s = min(b.s, y);
    };
    vector<int> models;
    // Match only authored controls, at the precision of the route inventory.
    // Interpolated drawing vertices and nearby endpoints cannot create links.
    map<pair<int,int>,set<pair<int,int>>> anchorOwners;
    auto group = [&](const Str& key, const Str& title, int a, int b, const Str& kind,
                     const Str& prose, const Str& citation, const Str& url,
                     const vector<vector<NetworkRow::XY>>& legs,
                     const vector<RouteAlternative>& alternatives = {}) {
        ensure(((a && b) || (eastern && !a && !b)) && a <= b && !legs.empty() &&
               (eastern ? (a >= -1000 && b <= 500) : (a >= -323 && b <= -30)), "Route evidence interval");
        int index = page(L"-" + key, title, prose, citation, url);
        const int section = eastern ? parent : hellenicIndex;
        connect(index, section);
        auto& study = hellenicGroups[index];
        study.eastern = eastern; study.parent = section;
        study.first = a; study.last = b; study.kind = kind;
        if (study.modelled()) {
            ensure(eastern && !a && !b && legs.size() == 1 && alternatives.empty(), "Invalid terrain link");
            models.push_back(index);
            all[index].words += fold(L"Modelled roads") + L"|" + fold(translatedKey(L"Modelled roads")) + L"|";
        }
        // Stroke IDs within a study are contiguous, even if it has only one approach.
        study.firstId = (eastern ? easternBase : hellenicBase) + int(hellenicNetwork.size());
        if (!alternatives.empty()) {
            int assigned = 0;
            for (const auto& option : alternatives) {
                ensure(!option.via.empty() && option.legs > 0, "Empty route alternative");
                assigned += option.legs;
            }
            ensure(alternatives.size() > 1 && alternatives.size() <= 24 && assigned == int(legs.size()),
                   "Each mapped stroke must belong to one route alternative");
            study.alternatives = alternatives;
        }
        for (auto& path : legs) {
            ensure(path.size() >= 2, "Empty Hellenistic guide");
            NetworkRow r{};
            r.id = (eastern ? easternBase : hellenicBase) + int(hellenicNetwork.size());
            ensure(r.id < (eastern ? 32000 : easternBase), "Route pick range");
            r.article = index; r.first = a; r.last = b;
            r.grade = study.modelled() ? 3 : 1; r.mainRoad = true; r.name = title; r.credit = citation;
            for (auto [x,y] : path) {
                ensure(isfinite(x) && isfinite(y) && abs(x) <= 180 && abs(y) <= 90, "Guide coordinate");
                if (!r.points.empty()) {
                    const auto [u,v] = r.points.back();
                    if (x == u && y == v) continue;
                    int pieces = max(1, int(ceil(hypot(x - u,y - v) * 112)));
                    for (int k = 1; k < pieces; ++k)
                        r.points.emplace_back(lerp(u,x,double(k)/pieces),lerp(v,y,double(k)/pieces));
                }
                if (eastern)
                    anchorOwners[{int(nearbyint(x*1e5)),int(nearbyint(y*1e5))}].emplace(index,study.choiceFor(r.id));
                r.points.emplace_back(x,y);
                grow(r.bounds,x,y); grow(study.bounds,x,y); grow(hellenicGroups.at(section).bounds,x,y);
                if (eastern) grow(hellenicGroups.at(easternIndex).bounds,x,y);
            }
            ensure(r.points.size() >= 2, "Collapsed Hellenistic guide");
            r.reduce();
            ++study.count;
            ++hellenicGroups.at(section).count;
            if (eastern) ++hellenicGroups.at(easternIndex).count;
            hellenicNetwork.emplace(r.id,move(r));
        }
    };
    #include "hellenistic_routes.inc"
    eastern = true;
    auto easternSection = [&](const Str& key, const Str& title, const Str& prose, const Str& citation, const Str& url) {
        parent = page(key, title, prose, citation, url);
        auto& h = hellenicGroups[parent];
        h.eastern = true;
        h.parent = easternIndex;
        if (key.empty()) easternIndex = parent;
        else connect(parent, easternIndex);
    };
    // A source itinerary groups existing articles across region boundaries. It
    // owns no polylines. Member order follows the account, including lacunae.
    auto itinerary = [&](const Str& key, const Str& title, const Str& prose, const Str& citation, const Str& url,
                         const vector<pair<Str,Str>>& ordered) {
        const int index = page(L"-" + key,title,prose,citation,url);
        auto& overview = hellenicGroups[index];
        overview.eastern = true;
        overview.kind = L"Written itinerary";
        overview.parent = easternIndex;
        connect(index,easternIndex);
        all[index].words += L"isidore of charax|isidoros of charax|stathmoi parthikoi|";
        ensure(!ordered.empty(), "No sections in itinerary");
        for (const auto& [name,section] : ordered) {
            const int row = find(L"road-east-" + name);
            auto& leg = hellenicGroups.at(row);
            ensure(leg.eastern && leg.count && leg.first && leg.sourceItinerary < 0 && !section.empty(),
                   "Invalid or repeated itinerary article");
            if (overview.passages.empty()) {
                overview.first = leg.first;
                overview.last = leg.last;
            }
            ensure(leg.first == overview.first && leg.last == overview.last, "Inconsistent dating of one itinerary");
            overview.passages.push_back(row);
            overview.count += leg.count;
            grow(overview.bounds,leg.bounds.w,leg.bounds.s);
            grow(overview.bounds,leg.bounds.e,leg.bounds.n);
            leg.sourceItinerary = index;
            leg.sourceSection = section;
            connect(index,row);
        }
    };
    // References to an unlocated place stay in the directory. A modern
    // landmark can be visited explicitly but gets no historical place marker.
    auto placeNote = [&](const Str& key, ReferenceType subject, const Str& title,
                         const Str& synonyms, double x, double y) {
        ensure(find(key) < 0, "Duplicate route reference");
        Entry e;
        e.key = key;
        e.category = GeographicReference;
        e.subject = subject;
        e.en = title;
        e.zh = translatedKey(title);
        e.aliases = synonyms;
        e.region = L"Asia";
        e.x = x;
        e.y = y;
        e.hasStudyAnchor = (x != 0 || y != 0);
        add(move(e));
    };
    auto detailView = [&](const Str& key, Box area, const Str& label, const Str& note) {
        auto& item = hellenicGroups.at(find(L"road-east-" + key));
        ensure(area.e > area.w && area.n > area.s && !label.empty(), "Invalid route detail extent");
        item.detailBounds = area;
        item.detailLabel = label;
        item.comparisonNote = note;
    };
    #include "eastern_routes.inc"
    // A second way into the same regional records. No duplicate geometry or dates.
    if (!models.empty()) {
        easternSection(L"-models", L"Modelled roads",
            L"Blue dots suggest possible links across gaps in Mesopotamia and Iran. Pink dots compare approaches across river valleys where the crossing site is uncertain. Terrain and nearby tracks help test each path. All these links are undated.",
            L"Terrain reference · NOAA NCEI, ETOPO 2022", L"https://doi.org/10.25921/fd45-gt74");
        modelIndex = parent;
        auto& index = hellenicGroups.at(parent);
        for (int child : models) {
            const auto& h = hellenicGroups.at(child);
            grow(index.bounds, h.bounds.w, h.bounds.s);
            grow(index.bounds, h.bounds.e, h.bounds.n);
            index.count += h.count;
            connect(parent, child);
        }
    }
    for (const auto& [point, owners] : anchorOwners)
        for (const auto& [a, local] : owners)
            for (const auto& [b, remote] : owners)
                if (a != b) hellenicGroups.at(a).sharedAnchors[b].emplace(local,remote);
    // Some notes are defined after the road whose paragraph references them.
    for (const auto& [index, group] : hellenicGroups)
        if (group.eastern && readings.contains(index)) connectReading(index, readings.at(index).prose);
}
