// The open drawer and the compact scale read the same material and settings.
// Display samples are drawn in screen coordinates, never as geographic data.
enum class KeyMark { Fill, Solid, Both, Ring, Basin, Square, Hatch, Margin, River, Dashes, Minor, Major };
struct KeyItem {
    Str label;
    unsigned colour;
    KeyMark mark = KeyMark::Fill;
    ConceptId topic = nullptr;
};
void keyItems(const KeyItem& first, const KeyItem& second = {L"", 0, KeyMark::Fill}) {
    bool pair = !second.label.empty();
    float cell = pair ? width() * .5f : width(), height = 20;
    auto put = [&](float x, const KeyItem& item) {
        float y = top + 9;
        auto c = item.colour;
        switch (item.mark) {
        case KeyMark::Both:
            dot(x + 4, y, 3.6f, c);
            dot(x + 16, y, 3.6f, c, true);
            break;
        case KeyMark::Solid:
            dot(x + 10, y, 4, c);
            break;
        case KeyMark::Ring:
            dot(x + 10, y, 4.5f, c, true);
            break;
        case KeyMark::Basin:
            dot(x + 10, y, 5, c, true);
            dot(x + 10, y, 2, c);
            break;
        case KeyMark::Square:
            box(x + 6, y - 4, 8, 8, 1, c, 1);
            break;
        case KeyMark::River:
            line(x, y, x + 20, y, c, 3);
            break;
        case KeyMark::Dashes:
            for (int j = 0; j < 3; ++j)
                line(x + 7 * j, y, x + 7 * j + 4, y, c, 2.5f);
            break;
        case KeyMark::Minor:
        case KeyMark::Major:
            box(x, y - 6, 20, 12, 2, 0xC3C778, 1);
            line(x, y, x + 20, y, 0x302D28, item.mark == KeyMark::Minor ? 1.f : 2.f,
                 item.mark == KeyMark::Minor ? .34f : .65f);
            break;
        case KeyMark::Hatch:
        case KeyMark::Margin:
            box(x, y - 6, 20, 12, 2, 0x364A4B, 1);
            for (int j = 0; j <= 10; j += 5) {
                float sign = item.mark == KeyMark::Margin ? -5.f : 5.f;
                line(x + 1 + j, y + sign, x + 9 + j, y - sign, c, 2);
            }
            break;
        default:
            box(x, y - 6, 20, 12, 3, c, 1);
            break;
        }
        height = max(height,
                     keyText(item.topic, item.label, x + 28, top, cell - 34, 0, 13, white, 400, false, 28, 22));
    };
    put(left(), first);
    if (pair)
        put(left() + cell, second);
    top += height + 7;
}
void naturalKey() {
    const auto display = gfx.surfaceLayers();
    if (display.vegetation) {
        keyItems({tr(L"Open water"), 0x0E354D, KeyMark::Fill, L"open-water"},
                 {tr(L"Wooded land"), 0x2D4A3F, KeyMark::Fill, L"woodland"});
        keyItems({tr(L"Open vegetation"), 0x808044, KeyMark::Fill, L"open-vegetation"},
                 {tr(L"Dry ground"), 0xCAA576, KeyMark::Fill, L"dry-ground"});
    } else
        keyItems({tr(L"Open water"), 0x0E354D, KeyMark::Fill, L"open-water"},
                 {tr(L"Terrain tint"), 0x958269, KeyMark::Fill, L"terrain-tint"});
    keyItems({tr(L"Exposed rock"), 0x837465, KeyMark::Fill, L"exposed-rock"},
             {tr(L"Land ice and glaciers"), 0xEEF4F9, KeyMark::Fill, L"land-ice"});
    if (display.snow && gfx.hasFloe)
        keyItems({tr(L"Land snow cover") + L"   ·   " + tr(state.march ? L"March" : L"September"), 0xEEF4F9,
                  KeyMark::Fill, L"land-snow"});
    if (gfx.hasFloe && gfx.seaIceVisible())
        keyItems({tr(L"Sea ice cover") + L"   ·   " + tr(state.march ? L"March" : L"September"), 0xD7E9EE,
                  KeyMark::Fill, L"sea-ice"});
    if (gfx.hasIceSupport && state.camera.y - state.camera.dist / 80000. < -60) {
        keyItems({tr(L"Possible ice shelf"), 0xD1E1EF, KeyMark::Fill, L"ice-shelf"});
        para(tr(L"Shelf tint uses broad modern support. Ancient edges are unknown. Ice shelves are separate "
                L"from seasonal sea ice."),
             muted, 12);
    }
    if (!physicalVisible()) {
        para(tr(L"Physical overlays hidden. Terrain colours do not establish bare ground or ice-free water."),
             muted, 13);
        return;
    }
    if (display.vegetation && display.snow && gfx.hasFloe)
        para(tr(L"Colours blend modelled vegetation, moisture and terrain. Seasonal snow is estimated from "
                L"coarse "
                L"climate and local temperatures."),
             muted, 13);
    else {
        if (!display.vegetation)
            keyNote(L"vegetation", tr(L"Vegetation tint hidden. Brown terrain does not imply bare ground."),
                    gold, 13);
        if (!display.snow && gfx.hasFloe)
            keyNote(L"land-snow", tr(L"Seasonal snow hidden. Persistent snow and land ice remain visible."),
                    gold, 13);
        if (display.snow && gfx.hasFloe)
            keyNote(L"land-snow", tr(L"Seasonal snow is estimated from model climate and terrain."), muted, 13);
    }
    if (gfx.hasFloe && !gfx.seaIceVisible()) {
        keyNote(L"sea-ice", tr(L"Sea ice cover hidden. Water colour cannot establish ice-free conditions."),
                gold, 13);
    } else if (!gfx.marineContext.empty()) {
        keyItems({tr(L"Supplemental ice estimate"), 0x477F94, KeyMark::Fill, L"ice-supplement"},
                 {tr(L"No marine estimate"), 0x213D4B, KeyMark::Fill, L"no-marine"});
        para(tr(L"Blue-grey ice tint uses a second model or adjacent cells. The grid spans hundreds of "
                L"kilometres. Colour changes at lake mouths cannot locate ice edges."),
             muted, 13);
        keyNote(L"ice-zero", tr(L"Dark sea can indicate zero model ice. Inland ice is not simulated."), muted,
                13);
    } else if (gfx.hasFloe)
        para(tr(L"Paler water indicates more sea ice in a typical month. Ice-covered sea remains water."),
             muted, 13);
}
void reliefKey() {
    auto v = state.mapValues[1];
    vector<Str> ticks;
    for (int k : {0, 650, 1600, 3100, 4700})
        ticks.push_back(decimal(k * v[0] * .01, (k * v[0]) % 100 ? 1 : 0));
    keyNote(L"elevation", tr(L"Elevation (m)"), gold, 13, 600);
    keyScale(left(), top, width(), {0x386B4D, 0xA6AB61, 0xBF8A4F, 0x826654, 0xF0EBDB}, ticks, 1);
    keyZone(L"elevation", left(), top, width(), 38);
    top += 43;
    keyNote(L"marine-depth", tr(L"Depth (m)"), gold, 13, 600);
    vector<unsigned> shades;
    ticks.clear();
    for (int k : {0, 100, 300, 540, 1000, 2000}) {
        double f = exp(-k / 540.);
        shades.push_back(keyMix(0x0F2F4F, 0x268296, f));
        ticks.push_back(decimal(k * v[1] * .01, (k * v[1]) % 100 ? 1 : 0));
    }
    keyScale(left(), top, width(), shades, ticks, 1);
    keyZone(L"marine-depth", left(), top, width(), 38);
    top += 43;
    para(tr(L"The two scales adjust colour only. Lighting and local water models affect the final shade. "
            L"Ancient depths are often unknown."),
         muted, 13);
}
// Renderer::visible is a broad loading gate, including far off-screen
// regions. Test both a lattice in the source and one in the open part of
// the viewport. The second covers close views entirely inside a large grid.
template <class Matches> bool keyFootprint(const Box& bounds, double elevation, Matches matches) const {
    if (!gfx.visible(bounds))
        return false;
    float l = (panelX + panelW) * scale, r = (bookOpen ? bookX() : W) * scale;
    float topEdge = panelY * scale, bottom = (H - 96) * scale;
    if (printing) {
        l = topEdge = 0;
        r = float(gfx.width);
        bottom = float(gfx.height);
    }
    if (r <= l || bottom <= topEdge)
        return false;
    double h = elevation * state.gain;
    for (int j = 0; j <= 12; ++j)
        for (int i = 0; i <= 16; ++i) {
            double x = lerp(bounds.w, bounds.e, (i + .05) / 16.1);
            double y = lerp(bounds.s, bounds.n, (j + .05) / 12.1);
            float u, v;
            if (gfx.camera.project(x, y, h, u, v) && u >= l && u <= r && v >= topEdge && v <= bottom &&
                matches(x, y))
                return true;
        }
    for (int j = 0; j <= 8; ++j)
        for (int i = 0; i <= 12; ++i) {
            double x, y;
            if (gfx.camera.unproject(lerp(l, r, i / 12.f), lerp(topEdge, bottom, j / 8.f), h, x, y) &&
                bounds.contains(x, y) && matches(x, y))
                return true;
        }
    return false;
}
bool keyFootprint(const Box& bounds, double elevation = 0) const {
    return keyFootprint(bounds, elevation, [](double, double) { return true; });
}
void waterKey() {
    auto v = state.mapValues[2];
    keyNote(L"relative-sea", themeDate(10) + L"   ·   ±" + to_wstring(v[0]) + L" m", gold, 13, 600);
    keyItems({tr(L"Lower sea level"), 0x247DC4, KeyMark::Fill, L"relative-sea"},
             {tr(L"Higher sea level"), 0xD46630, KeyMark::Fill, L"relative-sea"});
    para(tr(L"Colour strengthens up to the selected limit on either side of the model reference. The sea model "
            L"uses 500-year steps."),
         muted, 13);
    if (v[1] > 0)
        keyItems({tr(L"Shift to water"), 0x3DD6D1, KeyMark::Fill, L"transition-water"},
                 {tr(L"Shift to land"), 0xF0A83C, KeyMark::Fill, L"transition-land"});
    if ((gfx.area == 1 && keyFootprint(mobileBox)) || (gfx.area == 2 && keyFootprint(ravennaBox)) ||
        (!gfx.iceDelta.empty() && keyFootprint(iceBox)))
        keyNote(L"terrain-change",
                tr(L"Local terrain and ice changes over 0.1 m replace the sea-level tint where available."),
                muted, 13);
}
void evidenceKey() {
    if (state.direct)
        keyItems({tr(L"Sample site"), mint, KeyMark::Solid, L"sample-site"});
    else
        keyItems({tr(L"Sample site"), mint, KeyMark::Solid, L"sample-site"},
                 {tr(L"Study area"), gold, KeyMark::Ring, L"study-area"});
    keyItems({tr(filter ? L"Undated record" : L"Outside the year or undated"), pale,
              state.direct ? KeyMark::Solid : KeyMark::Both, L"dating"});
    if (state.direct)
        para(tr(L"Only sample sites are shown. Generalised study outlines and river corridors are hidden."),
             muted, 13);
    else
        para(
            tr(L"Rings locate a study without defining its boundary. Zoom in to separate overlapping records."),
            muted, 13);
}
void localWaterKey(int mode) {
    bool inferred = false, unknown = false, stage = false, exposed = false;
    for (int k : gfx.lakeSlots) {
        if (k < 0)
            break;
        auto& lake = gfx.historicalLakes[k];
        bool wet = false, dry = false, margin = false;
        bool reference = lake.mode == L"reference";
        bool inferredStage = lake.possible() || lake.mode == L"highstand" || reference;
        if (lake.exposed && !lake.unknown()) {
            exposed |= keyFootprint(lake.box, 0, [&](double x, double y) {
                double bed;
                return gfx.lakeAt(x, y, bed) == k;
            });
            continue;
        }
        if (!inferredStage && !lake.unknown() && mode != 3)
            continue;
        bool match = keyFootprint(lake.box, lake.level, [&](double x, double y) {
            double bed;
            if (gfx.lakeAt(x, y, bed) != k)
                return false;
            if (lake.unknown())
                return true;
            double z = bed - lake.level;
            wet |= z <= .001;
            dry |= z > .001;
            // The reference scenario colours only a narrow shore. A
            // transition between sampled wet and dry points can also
            // straddle this fringe at a scale coarser than the shore.
            margin |= reference ? (z > -4 && z < 2.1) || (wet && dry) : z < (lake.possible() ? .7 : 1.6);
            return wet && (!inferredStage || margin);
        });
        unknown |= lake.unknown() && match;
        inferred |= inferredStage && margin;
        stage |= wet;
    }
    if (gfx.currentEstuary >= 0 && keyFootprint(gfx.estuaries[gfx.currentEstuary].box, 0,
                                                [&](double x, double y) { return gfx.formerBay(x, y); })) {
        keyItems({tr(L"Possible tidal water and flats"), mode == 0 ? 0x497067u : 0x4A948Fu, KeyMark::Fill,
                  L"tidal-flats"});
        para(tr(L"Generalized former coastal reach. No surveyed edge or depth."), muted, 13);
    }
    if (inferred)
        keyItems({tr(L"Grey-green · inferred water"), mode == 0 ? 0x497067u : 0x4A948Fu, KeyMark::Fill,
                  L"inferred-water"});
    if (exposed)
        keyNote(L"exposed-bed", tr(L"Exposed bed scenario"), gold);
    if (unknown)
        keyItems(
            {tr(L"Unresolved extent · no wet or dry inference"), 0x7F7A63, KeyMark::Fill, L"unknown-water"});
    if (mode != 2 && mode != 3)
        return;
    bool study = false, damp = false, channel = false;
    for (size_t i = 0; i < patches.size(); ++i) {
        auto& page = gfx.studies[i];
        auto& p = patches[i];
        if (page.weight <= 0 || page.flags.empty())
            continue;
        bool zone = p.file == L"nile" || p.file == L"canopic";
        if (page.version > 0 && (zone || mode == 3) && keyFootprint(p.box))
            study = true;
        if (mode == 3 || (mode == 2 && page.version > 0 && !zone))
            keyFootprint(p.box, 0, [&](double x, double y) {
                unsigned value = page.flags[p.box.index(x, y, p.w, p.h)];
                unsigned kind = page.version > 0 ? (value >> (8 * page.version)) & 255 : 0;
                damp |= (zone || !kind) && (value >> 24) > 12;
                channel |= kind == 5;
                return mode == 3 ? damp : channel;
            });
    }
    if (study) {
        keyNote(L"study-area", tr(L"Local study outlines"), gold, 13, 600);
        keyItems({tr(L"Water"), 0x33B5DE, KeyMark::Hatch, L"study-water"},
                 {tr(L"Land"), 0xF2C77A, KeyMark::Hatch, L"study-land"});
        keyItems({tr(L"Lagoon"), 0x21D999, KeyMark::Hatch, L"lagoon"},
                 {tr(L"Wetland"), 0xABC757, KeyMark::Hatch, L"wetland"});
        keyItems({tr(L"Study channel"), 0x1FADE6, KeyMark::River, L"channel"});
        para(tr(L"Hatching shows a published interpretation at the selected date. It cannot resolve precise "
                L"banks."),
             muted, 13);
    } else if (channel)
        keyItems({tr(L"Study channel"), 0x268CAD, KeyMark::River, L"channel"});
    if (mode == 3 && damp)
        keyItems({tr(L"Unresolved wet margin"), 0xB3A65C, KeyMark::Margin, L"wet-margin"});
    if (mode == 3 && (stage || (gfx.seaAge && keyFootprint(balticBox)) ||
                      (!gfx.bed.empty() && keyFootprint(titicacaBox, gfx.levelNow())) ||
                      (!gfx.survey.empty() && keyFootprint(nubiaBox)) ||
                      (!gfx.plateau.empty() && keyFootprint(longmuBox, gfx.plateauLevel()))))
        keyItems({tr(L"Interpreted regional water"), 0x47D1C7, KeyMark::Hatch, L"study-water"});
}
bool legendChannels() const {
    return gfx.drainageVisible() && !state.direct && state.camera.dist < 5200000 &&
           gfx.args.channels.z > gfx.args.channels.x;
}
void overlayKey(int mode) {
    if (shownRiverContext && (!hidden || printing)) {
        for (int i = 0; i < int(directory.guideRivers.size()); ++i) {
            if (!(shownRiverContext & (1u << i))) continue;
            const int id = directory.guideRivers[i].article;
            line(left()+1,top+11,left()+44,top+11,contextBlue,2.f);
            keyText((L"@" + directory.all[id].key).c_str(), entryTitle(id), left()+56, top,
                    width()-58, 22, 13, mint, 600, false, 54);
            top += 23;
        }
        para(tr(L"Modern channel · 1984–2021"), muted, 13);
        if (printing) para(L"Source: EC JRC/Google · Global Surface Water 1.4", muted, 12);
    }
    if (humanVisible() && waterworkNames && !directory.waterworkSites.empty() && (!hidden || printing)) {
        drawWaterwork(left()+10, top+12, false);
        drawWaterwork(left()+32, top+12, true);
        keyText(L"waterworks", tr(L"Waterworks"), left()+56, top, width()-58, 24, 13, mint, 600, false, 54);
        top += 26;
        para(tr(L"Blue marks a source period. Grey shows a site between or after dated phases."), muted, 13);
    }
    if (showRoads() && (!hidden || printing)) {
        if (showItiner && mode != State::Roads) {
            keyNote(L"roads", tr(L"Road evidence"), gold, 13, 600);
            for (int k = 0; k < 2; ++k) {
                roadSample(left() + 1, top + 11, 43, k);
                keyText(L"roads", tr(themes()[State::Roads].labels[k]), left() + 56, top, width() - 60, 23, 13,
                        white, 400, false, 54);
                top += 26;
            }
        }
        if (showHellenistic && directory.hellenicIndex >= 0 && !(mode == State::Roads && state.documentedRoadsOnly())) {
            if (mode != State::Roads || printing) {
                for (int j = 0; j < 3; ++j)
                    line(left()+1+16*j,top+10,left()+11+16*j,top+10,HellenicColour,2.f);
                keyText(L"@road-hellenistic", tr(L"Hellenistic routes"), left()+56, top, width()-58, 22, 13, mint, 600, false, 54);
                top += 25;
            }
            keyNote(L"@road-hellenistic", tr(networkReference ?
                L"Source period in violet. Pale lines are cross-period comparisons." :
                L"Violet dashes show inferred corridors in the source period."), muted, 13);
            if (printing) para(tr(L"See Hellenistic routes for individual texts and dating."), muted, 12);
            if (waterOverlap && !showItiner)
                keyNote(L"@road-hellenistic", tr(L"Faint dots · trace over model water"), mint, 13);
        }
        if (modelledRoads && directory.modelIndex >= 0 && !(mode == State::Roads && state.documentedRoadsOnly())) {
            if (mode != State::Roads || printing) {
                for (int j = 0; j < 7; ++j)
                    dot(left()+2+7*j,top+11,1.15f,j < 4 ? ModelColour : SpanColour);
                keyText(L"@road-east-models", tr(L"Modelled roads"), left()+56,top,width()-58,22,13,mint,600,false,54);
                top += 25;
            }
            keyNote(L"@road-east-models", tr(L"Blue dots show possible links without dates."), ModelColour,13);
            keyNote(L"@road-east-models", tr(L"Pink dots show possible approaches near uncertain crossings or shores."), SpanColour,13);
        }
        if (showEastern && directory.easternIndex >= 0 && !(mode == State::Roads && state.documentedRoadsOnly())) {
            if (mode != State::Roads || printing) {
                for (int j = 0; j < 3; ++j)
                    line(left()+1+16*j,top+10,left()+11+16*j,top+10,EasternColour,2.f);
                keyText(L"@road-east", tr(L"Eastern roads"), left()+56, top, width()-58, 22, 13, mint, 600, false, 54);
                top += 25;
            }
            keyNote(L"@road-east", tr(networkReference ?
                L"Turquoise dashes mark inferred corridors in period. Pale lines compare other periods." :
                L"Turquoise dashes mark possible corridors within the source dates."), muted, 13);
            if (alternativeArticle >= 0) {
                const auto& item = directory.all[alternativeArticle];
                const auto& study = directory.hellenicGroups.at(alternativeArticle);
                const int pick = bookOpen && pageState.id == alternativeArticle ? study.choiceFor(pageState.roadId) : 0;
                Str caption = tr(L"Alternative routes") + L" · " + entryTitle(alternativeArticle);
                if (pick) caption += L" · " + tr(study.alternatives[pick - 1].via);
                keyNote((L"@" + item.key).c_str(), caption, mint, 13);
            }
            if (waterOverlap && !showItiner && !showHellenistic)
                keyNote(L"@road-east", tr(L"Faint dots · trace over model water"), mint, 13);
        }
        if (showItiner && (!directory.network.empty() || !directory.roadParts.empty())) {
            keyNote(L"@road-network", tr(L"Itiner-e road network"), mint, 13, 600);
            auto swatch = [&](unsigned colour, const wchar_t* caption) {
                line(left() + 1, top + 10, left() + 40, top + 10, colour, 2.4f);
                keyText(L"@road-network", tr(caption), left() + 52, top, width() - 54, 22, 13, white, 400,
                        false, 50);
                top += 25;
            };
            swatch(RoadDated, L"Two date limits");
            if (singleDateRoads)
                swatch(RoadOpen, L"One date limit");
            if (networkReference)
                swatch(RoadUnknown, referenceCaption());
            if (!directory.network.empty() && networkHypotheses &&
                !(mode == State::Roads && state.documentedRoadsOnly())) {
                for (int j = 0; j < 6; ++j)
                    dot(left() + 2 + 6.5f * j, top + 11, 1.1f, RoadHypothesis);
                keyText(L"@road-network", tr(L"Hypothetical alignments"), left() + 52, top, width() - 54,
                        22, 13, white, 400, false, 50);
                top += 25;
            }
            if (waterOverlap)
                keyNote(L"@road-network", tr(L"Faint dots · trace over model water"), mint, 13);
            keyNote(L"@road-network", tr(L"Reference lines do not establish travel in the selected year."),
                    muted, 13);
        }
        if (!showItiner) {
            if (!showHellenistic && !showEastern && !modelledRoads) para(tr(L"All road collections are hidden."), muted, 13);
        } else if (directory.roadParts.empty())
            keyNote(L"roads", tr(L"Corridor examples unavailable"), gold, 13);
        else {
            keyNote(L"@road-appia", tr(L"Via Appia · from 312 BCE · 334 CE itinerary"), mint, 13);
            keyNote(L"@road-coptos", tr(L"Desert road · 200 BCE to 250 CE, with gaps"), mint, 13);
            if (!printing && !hellenicVisible && !easternVisible && visibleRoads.empty() && roadTally == array<int, 4>{})
                para(tr(L"No matching segments in this view. Open a road above for examples."), muted, 13);
        }
        if (printing && showItiner && (!directory.roadParts.empty() || !directory.network.empty())) {
            para(L"Itiner-e 2024 · de Soto et al. / Redon & Manière · selected and reprojected · CC BY 4.0 "
                 L"· doi:10.5281/zenodo.17122148",
                 muted, 12);
        }
    }
    if (humanVisible() && seaTravel && !voyages.empty() && (!hidden || printing)) {
        bool passed = false, explained = false;
        for (const auto& picked : voyages) {
            int row = picked.row;
            if (!showsVoyage(row))
                continue;
            const Str skey = L"@" + directory.all[row].key;
            const auto ink = voyageColours[picked.colour % std::size(voyageColours)];
            if (!explained) {
                keyNote(skey.c_str(), tr(courseTitle), gold, 13, 600);
                keyNote(skey.c_str(), tr(seaCaution), muted, 13);
                explained = true;
            }
            seaKeyLine(left() + 1, top + 11, ink);
            top += keyText(skey.c_str(), entryTitle(row), left() + 56, top, width() - 60, 0, 13, ink,
                           600, false, 54, 23) + 3;
            Str span = row == directory.voyage ? tr(L"The sailing example is available in 50–60 CE.")
                                                : seaWindow(row);
            if (!sailingPeriod(row))
                span = tr(L"Other date") + L" · " + span;
            keyNote(skey.c_str(), span, muted, 13);
            if (row != directory.voyage) {
                auto& stops = directory.seaRecords.at(row).calls;
                if (!passed && any_of(stops.begin(), stops.end(), [](auto& p) { return p.passed; })) {
                    keyNote(skey.c_str(), tr(L"Amber squares mark places passed offshore."), gold, 13);
                    passed = true;
                }
            }
            if (printing)
                para(row == directory.voyage ? tr(L"Acts 20–21 · order of calls")
                                              : directory.seaRecords.at(row).cite, muted, 12);
        }
    }
    personKey();
    if (humanVisible() && settlementDisplay && (!shownSites.empty() || drawnBlocks)) {
        keyNote(L"settlement", tr(L"Settlement evidence"), gold, 13, 600);
        bool measured = false, unknown = false;
        for (int id : shownSites) {
            auto p = directory.settlements[directory.all[id].sourceRow].at(state.year);
            if (p)
                (p->area > 0 ? measured : unknown) = true;
        }
        if (unknown)
            keyItems({tr(L"Site · size unresolved"), 0xffce78, KeyMark::Ring, L"settlement"});
        if (measured)
            keyItems({tr(L"Survey extent · ha"), 0xffce78, KeyMark::Solid, L"settlement"});
        keyNote(L"settlement",
                tr(L"Periods need not imply continuous occupation. Only verified period names appear."), muted,
                13);
        if (printing)
            para(L"Pleiades · CC BY 3.0 · pleiades.stoa.org", muted, 12);
        if (drawnBlocks)
            keyItems({tr(L"79 CE · blocks · P-LOD"), 0xffe3a5, KeyMark::River, L"settlement"});
    }
    if (legendChannels()) {
        unsigned c = mode == 0   ? 0x34705F
                     : mode == 1 ? 0x144D73
                     : mode == 2 ? 0x2477A2
                     : mode == 3 ? 0x30B0DB
                     : mode == 9 ? 0x40BBC1
                                 : 0x1D5D8C;
        keyItems({tr(printing || !globeKeys() ? L"Indicative rivers" : L"Indicative rivers  /  R"), c,
                  mode == 3 ? KeyMark::Dashes : KeyMark::River, L"rivers"});
        para(tr(L"Widths are indicative. Dated routes replace some reference reaches. Gaps do not establish "
                L"dry ground."),
             muted, 13);
    }
    if (humanVisible() && portNames && !visiblePorts.empty()) {
        keyNote(L"harbour-site", tr(L"Ancient harbours"), gold, 13, 600);
        bool site = false, structure = false, basin = false, area = false;
        for (int i : visiblePorts) {
            auto& p = directory.all[i].source;
            site |= p == L"site";
            basin |= p == L"basin";
            structure |= p == L"structure";
            area |= p != L"site" && p != L"structure" && p != L"basin";
        }
        if (site)
            keyItems({tr(L"Harbour site"), 0x83F5E2, KeyMark::Solid, L"harbour-site"});
        if (structure)
            keyItems({tr(L"Harbour structure"), 0x83F5E2, KeyMark::Square, L"harbour-structure"});
        if (basin)
            keyItems({tr(L"Modelled harbour basin"), gold, KeyMark::Basin, L"harbour-basin"});
        if (area)
            keyItems({tr(L"Approximate harbour area"), 0x83F5E2, KeyMark::Ring, L"harbour-area"});
    }
}
Str lineCaption(bool depth) {
    return tr(depth ? L"Depth contour interval" : L"Land contour interval") + L"   /   " +
           to_wstring(gfx.overlayPitch()) + L" m";
}
void displayKey(int mode) {
    const auto v = gfx.surfaceLayers();
    bool land = v.contours && mode != 4;
    if (land)
        keyItems({lineCaption(false), 0x63341A, KeyMark::River, L"contours"});
    if (v.isobaths)
        keyItems({lineCaption(true), 0x75ECFF, KeyMark::River, L"isobaths"});
    if (land || v.isobaths) {
        if (land)
            para(tr(L"Land contours use surface heights before vertical exaggeration."), muted, 12);
        if (v.isobaths)
            para(tr(L"Depth below reference sea level. No lake depths or ancient soundings."), muted, 12);
        para(tr(L"Every fifth line is stronger. Crowded lines fade."), muted, 12);
        if (state.camera.dist / gfx.height > 2900.)
            para(tr(L"At this scale the lines use locally averaged relief."), muted, 12);
    }
    if (v.highlight) {
        keyItems({tr(L"Inferred water and channels"), 0xFFB83D, KeyMark::Hatch, L"highlight"});
        para(tr(L"Gold hatching marks selected interpretations. Unmarked areas may also be uncertain."), muted,
             12);
    }
}
void keyPanel() {
    int mode = state.material;
    auto& theme = themes()[mode];
    keyText(mapConcept(mode), tr(theme.title), left(), top, width() - 117, 30, 17, gold, 600);
    text(labelYear(state.year), left() + width() - 112, top, 112, 30, 13, mint, 600, true);
    top += 37;
    displayKey(mode);
    if (mode == 0)
        naturalKey();
    else if (mode == 1)
        reliefKey();
    else if (mode == 2)
        waterKey();
    else if (mode == 3) {
        if (!hidden)
            evidenceKey();
    } else {
        top += themeLegend(left(), top, false) + 10;
        if (mode == 4) {
            int step = state.contourInterval();
            keyItems({to_wstring(step) + L" m", 0, KeyMark::Minor, L"contours"},
                     {to_wstring(step * 5) + L" m", 0, KeyMark::Major, L"contours"});
        }
        if (mode != 8 && mode != 9 && mode != 10 && mode != State::Roads)
            keyItems({tr(L"Water outside the land scale"), 0x183C52, KeyMark::Fill, L"outside-land"});
    }
    if ((mode == 11 || mode == 12 || mode == 13 || mode == 16) && state.camera.y < -46)
        keyNote(L"missing",
                tr(L"Annual and warm-quarter fields extend to the South Pole. The rain model stops at 80° S."),
                muted, 13);
    localWaterKey(mode);
    if (mode == 8)
        para(tr(L"Bed shading shows relief from reference elevations. The sea surface stays in place."), muted,
             13);
    if (!hidden && oceanBits)
        keyNote(L"seafloor-names", L"IHO-IOC GEBCO Gazetteer of Undersea Feature Names, www.gebco.net", muted,
                12);
    if (!hidden && physicalVisible() && platesOn) {
        keyNote(L"tectonics", tr(L"Plate boundaries"), gold, 13, 600);
        auto platePair = [&](const wchar_t* a, ConceptId first, const wchar_t* b, ConceptId second) {
            keyItems({tr(a), marginInk(a), KeyMark::River, first},
                     {tr(b), marginInk(b), KeyMark::River, second});
        };
        platePair(L"subduction zone", L"subduction", L"collision zone", L"collision");
        platePair(L"spreading center", L"spreading", L"extension zone", L"extension");
        platePair(L"dextral transform", L"dextral", L"sinistral transform", L"sinistral");
        keyItems({tr(L"Inferred or conflicting"), 0xD4DECE, KeyMark::Dashes, L"uncertain-plate"});
        keyNote(L"diffuse",
                tr(L"Diffuse zones have distributed strain. Lines indicate a structural model, not individual "
                   L"ruptures."),
                muted, 13);
        para(L"Hasterok et al. 2022 · 10.5281/zenodo.6586972 · CC BY 4.0", muted, 12);
    }
    overlayKey(mode);
    if (printing)
        return;
    top += mapControls(left(), top, width(), false) + 13;
    if (mode >= 4 && (mode != 9 || legendChannels()))
        para(tr(theme.notes), muted, 13);
    if (mode != 3 && state.direct)
        command(Only, tr(L"Sample sites only"), true);
    if (mode == 10)
        para(tr(L"Enter limits in centimetres. The colour scale shows metres."), muted, 13);
    if (mode == 2 || mode == 10 || (mode >= 11 && mode <= 16))
        keyNote(L"bp", tr(L"BP counts years before 1950."), muted, 13);
}
