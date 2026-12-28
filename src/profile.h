// A geodesic transect across the selected position, oriented to the view.
// Numerical samples use native cells. The renderer smooths between some cells.
static double separation(double x, double y, double a, double b) {
    double u = sin((b - y) * Rad * .5), v = sin((a - x) * Rad * .5);
    return 2 * Earth * asin(sqrt(clamp(u * u + v * v * cos(y * Rad) * cos(b * Rad), 0., 1.)));
}
int activeRegion(double x, double y) {
    if (!gfx.bed.empty() && titicacaBox.contains(x, y) && gfx.bed[titicacaBox.index(x, y, 660, 600)] != -32768)
        return 13;
    if (gfx.seaAge && balticBox.contains(x, y))
        return 14;
    if (!gfx.survey.empty() && nubiaBox.contains(x, y) &&
        gfx.survey[nubiaBox.index(x, y, 1440, 1980)].weight > 16383)
        return 15;
    if (!gfx.plateau.empty() && longmuBox.contains(x, y))
        return 16;
    return 0;
}
Str waterCaption(int r) {
    if (r == 13)
        return tr(L"Lake scenario") + L"   ·   " + decimal(gfx.levelNow(), 1) + L" m";
    if (r == 14)
        return tr(L"SGU shoreline") + L"   ·   " + to_wstring(gfx.seaAge) + L" BP";
    if (r == 15)
        return tr(L"Pre-dam survey proxy");
    return tr(L"Shore scenario") + L"   ·   " + ridges[gfx.ridge].id;
}
void waterNote(int r) {
    tag(waterCaption(r) + L"   /   " + labelYear(state.year));
    if (r == 13) {
        auto v = gfx.levels[gfx.lakeRow];
        para(tr(L"Nearest core-based mean") + L"   ·   " + (v.label ? labelYear(v.label) : tr(L"Era boundary")),
             mint);
        para(tr(L"Published level range") + L"    " + decimal(v.low * .01) + L" – " + decimal(v.high * .01) +
                 L" m",
             mint, 13);
        para(tr(L"Water retreats from shallow shelves first. The 50- or 100-year means intersect the same "
                L"basin bed, aligned approximately to 3810 m. Sediment accumulation and the original depth "
                L"datum are unresolved."),
             muted, 13);
    } else if (r == 14) {
        para(tr(L"As the crust rose, inlets narrowed and some bays became lakes. SGU models water every 100 "
                L"years from 2900 to 1500 BP. The first and last masks persist at the ends of the timeline."),
             mint, 13);
        para(tr(L"The local sea is the display zero. Inland lakes are approximate filled depressions. Neither "
                L"their heights nor isolation dates are measured here."),
             muted, 13);
    } else if (r == 15) {
        para(tr(L"Surveyed contours and banks reveal the Nile valley beneath the later reservoir. The "
                L"corrected survey heights guide the slopes and islands. Water level and channel form are "
                L"shared by all years."),
             mint, 13);
        para(tr(L"The 1950s survey predates impoundment but cannot establish ancient channels, flood stages or "
                L"bed depths."),
             muted, 13);
    } else if (r == 16) {
        auto a = ridges[gfx.ridge];
        para(Str(a.id) + L"    " + to_wstring(a.age) + L" ± " + to_wstring(a.span) + L" BP    /    " +
                 to_wstring(a.z) + L" m",
             mint);
        para(tr(L"Shore deposits suggest several possible lake levels. Their dating ranges overlap. The "
                L"nearest central age selects an example. Changes between examples have no event date."),
             muted, 13);
        para(tr(L"The scenario transfers height above the reported 5004 m lake to a grid with water at 5010 m. "
                L"Only low terrain connected to this basin can flood. Depth below the lake is unknown."),
             muted, 13);
        tag(tr(L"Other markers within their reported age ranges"));
        for (int i = 0; i < 6; i++)
            if (i != gfx.ridge && gfx.applies(i)) {
                auto b = ridges[i];
                para(Str(b.id) + L"    " + to_wstring(b.age) + L" ± " + to_wstring(b.span) + L" BP    /    " +
                         to_wstring(b.z) + L" m",
                     mint, 13);
            }
    }
}
void profile(bool overlay) {
    double direction = fmod(state.camera.heading + 90, 360.);
    double half = clamp(state.camera.dist * .19, 150., 130000.);
    constexpr int N = 80;
    double lo = 1e5, hi = -1e5, z[N + 1], baseZ[N + 1];
    int water[N + 1], refWater = 0;
    double lat = gy * Rad, az = direction * Rad;
    for (int i = 0; i <= N; i++) {
        double arc = (i * 2. / N - 1) * half / Earth;
        double a = asin(clamp(sin(lat) * cos(arc) + cos(lat) * sin(arc) * cos(az), -1., 1.));
        double b = atan2(sin(az) * sin(arc) * cos(lat), cos(arc) - sin(lat) * sin(a));
        double x = fmod(gx + b / Rad + 540., 360.) - 180., y = a / Rad;
        z[i] = gfx.heightAt(x, y, -1, &water[i]);
        if (overlay) {
            float u, v;
            if (i % 2 == 0 && gfx.camera.project(x, y, z[i] * state.gain, u, v)) {
                u /= scale;
                v /= scale;
                dot(u, v, i == N / 2 ? 7 : 2.1f, 0x081520, false, .85f);
                dot(u, v, i == N / 2 ? 4 : 1.35f, i == N / 2 ? gold : mint);
                if (i == 0 || i == N) {
                    box(u - 10, v - 25, 20, 20, 5, base);
                    text(i ? L"B" : L"A", u - 10, v - 25, 20, 20, 12, white, 600, true);
                }
            }
            continue;
        }
        baseZ[i] = gfx.heightAt(x, y, 1, i == N / 2 ? &refWater : nullptr);
        lo = min({lo, z[i], baseZ[i]});
        hi = max({hi, z[i], baseZ[i]});
    }
    if (overlay)
        return;
    int mid = N / 2;
    bool fine = gfx.detailAt(gx, gy) >= 0;
    bool local = false;
    if (gfx.area) {
        Box bounds = gfx.area == 1 ? mobileBox : ravennaBox;
        if (bounds.contains(gx, gy)) {
            int q = gfx.area == 1 ? bounds.index(gx, gy, 441, 251) : bounds.index(gx, gy, 2000, 1080);
            local = gfx.datum[q] != -32768 && gfx.old[q] != -32768;
        }
    }
    bool ice = !gfx.iceDelta.empty() && iceBox.contains(gx, gy) &&
               gfx.iceDelta[iceBox.index(gx, gy, 650, 250)] != 0 && !water[mid];
    int layer = 0;
    int grid = gfx.studyAt(gx, gy);
    if (grid >= 0 && gfx.studies[grid].version) {
        auto& p = patches[grid];
        layer =
            (gfx.studies[grid].flags[p.box.index(gx, gy, p.w, p.h)] >> (8 * gfx.studies[grid].version)) & 255;
    }
    Str meaning = water[mid] ? tr(L"Water surface") : tr(L"Ground");
    int hydrology = activeRegion(gx, gy);
    if (hydrology)
        meaning = water[mid] ? tr(L"Water surface") : tr(L"Ground");
    else if (local && gfx.scenario)
        meaning = tr(gfx.area == 2 ? L"Buried surface model" : L"Mobile Bay  /  scenario");
    else if (ice)
        meaning = tr(L"Ice model");
    else if (layer) {
        const wchar_t* zones[] = {L"",
                                  L"Inferred water",
                                  L"Inferred land",
                                  L"Possible lagoon",
                                  L"Possible wetland",
                                  L"Channel trace"};
        meaning = tr(zones[min(layer, 5)]);
    }
    double localBed = 0;
    int basinRow = gfx.lakeAt(gx, gy, localBed);
    if (water[mid] == 3)
        meaning = tr(L"Indicative route");
    bool usesPast = basinRow >= 0 || water[mid] == 3 || hydrology || kameniBox.contains(gx, gy) ||
                    (layer || ice || (local && gfx.scenario) || water[mid] == 1 || refWater != water[mid]);
    para(meaning + L"    " + decimal(z[mid]) + L" m   ·   " + (usesPast ? tr(L"Model") : tr(L"Reference")),
         gold, 15, 600);
    if (usesPast) {
        para(tr(L"Reference") + L"    " + tr(refWater ? L"Water surface" : L"Ground") + L"   " +
                 decimal(baseZ[mid]) + L" m",
             muted, 13);
    }
    bool ocean = water[mid] && water[mid] != 2 && gfx.marineAt(gx, gy) > .5;
    const auto surface = gfx.surfaceLayers();
    if (!water[mid] && surface.contours && state.material != 4)
        para(lineCaption(false), muted, 13);
    if (ocean && surface.isobaths)
        para(tr(L"Depth below reference sea level. No lake depths or ancient soundings."), muted, 13);
    if (surface.highlight && (layer || water[mid] == 3 || basinRow >= 0 || gfx.formerBay(gx, gy)))
        para(tr(L"Gold hatching marks selected interpretations. Unmarked areas may also be uncertain."), muted,
             13);
    if (gfx.formerBay(gx, gy)) {
        para(tr(L"Possible tidal water and flats"), mint, 13);
        para(tr(L"Generalized former coastal reach. No surveyed edge or depth."), muted, 13);
    }
    if (basinRow >= 0) {
        auto& stage = gfx.historicalLakes[basinRow];
        para(tr(stage.mode == L"reference"                 ? L"Approximate water margin"
                : stage.unknown()                          ? L"Lake extent unknown"
                : stage.possible()                         ? L"Possible lake extent"
                : stage.exposed                            ? L"Exposed bed scenario"
                : directory.find(L"port-" + stage.id) >= 0 ? L"Harbour scenario"
                                                           : L"Lake scenario") +
                 L"   ·   " + labelYear(stage.start) + L" – " + labelYear(stage.end),
             mint, 13);
        if (stage.possible())
            para(tr(L"Water inferred from local deposits. The edge is not a surveyed shoreline."), mint, 13);
        else if (stage.mode == L"reference")
            para(tr(L"Shore or duration uncertain. The contour is a terrain sensitivity test."), mint, 13);
        else if (!stage.exposed)
            para(tr(L"Model stage") + L"    " + decimal(stage.level, 1) + L" m", muted, 13);
    } else if (water[mid] == 3) {
        para(tr(L"Indicative surface follows local relief. Channel depth and banks are unknown."), mint, 13);
    } else if (hydrology) {
        para(waterCaption(hydrology), mint, 13);
        if (hydrology == 13 && gfx.bedGap[titicacaBox.index(gx, gy, 660, 600)])
            para(tr(L"Small gap estimated from adjacent soundings."), gold, 13);
    } else if (kameniBox.contains(gx, gy))
        para(tr(L"High ground is a proxy for surviving lava. Gold shows the later surface for comparison. No "
                L"ancient depth or surveyed coastline is implied."),
             muted, 13);
    else if (layer)
        para(tr(L"The shape is interpreted. Land heights are modern. Water is shown at model level. No ancient "
                L"depths are known."),
             muted, 13);
    else if (ice)
        para(tr(L"Ice model") + L"   ·   " + to_wstring(gfx.iceIdx * 50) + tr(L" years before 2000") +
                 L"   /   10 km",
             mint, 13);
    else if (local && gfx.scenario)
        para(gfx.area == 1
                 ? variantName() + L"   /   3500–2300 BP"
                 : tr(L"Buried surface model") + L"   ·   ~" + labelYear(gfx.scenario == 1 ? -1000 : 100),
             mint, 13);
    else if (!local) {
        bool high = gfx.basin.includes(gx, gy) && gfx.basin.z[gfx.basin.cell(gx, gy)] != -32768;
        int spacing = fine   ? 1
                      : high ? 3
                      : gfx.relief.includes(gx, gy) && gfx.relief.z[gfx.relief.cell(gx, gy)] != -32768
                          ? gfx.relief.seconds
                          : 90;
        para(tr(fine || high ? L"Modern surface  /  Copernicus DSM" : L"Modern grid  /  ETOPO 2022") +
                 L"   ·   " + to_wstring(spacing) + L"″",
             muted, 13);
        if ((water[mid] != refWater || water[mid] == 1))
            para(tr(L"Coarse sea model only. No local ancient waterline is established at this cell."), muted,
                 13);
        else
            para(tr(L"No local ancient elevation applied at this cell."), muted, 13);
    }
    double span = max(.1, hi - lo), length = half * .002;
    Str summary =
        L"A  →  B     " + decimal(direction, 0) + L"°    /    " + decimal(length, length < 10 ? 2 : 1) + L" km";
    text(summary, left(), top, width(), 24, 14, white, 600);
    top += 29;
    float x0 = left() + 53, w = width() - 59;
    auto height = [&](double z) { return float(top + 6 + (hi - z) * 83 / span); };
    for (int j = 0; j < 3; j++) {
        float y = top + 6 + j * 41.5f;
        line(x0, y, x0 + w, y, stroke);
        text(decimal(hi - (hi - lo) * j * .5, span < 8 ? 1 : 0), left(), y - 10, 52, 20, 11, muted);
    }
    for (int i = 1; i <= N; i++) {
        float leftX = x0 + (i - 1) * w / N, rightX = x0 + i * w / N;
        line(leftX, height(baseZ[i - 1]), rightX, height(baseZ[i]), gold, 2);
        line(leftX, height(z[i - 1]), rightX, height(z[i]), water[i] ? 0x66bbff : mint, 1.7f);
    }
    line(x0 + w * .5f, top + 3, x0 + w * .5f, top + 93, white, 1, .48f);
    dot(x0 + w * .5f, height(z[mid]), 3.5f, white);
    text(L"A", x0 - 5, top + 92, 18, 20, 12, muted);
    text(L"B", x0 + w - 6, top + 92, 18, 20, 12, muted);
    text(L"m", left(), top + 92, 35, 20, 12, muted);
    top += 119;
    para(tr(L"Mint shows land, blue shows water and gold shows the reference. Heights use the original scale. "
            L"The line connects cell samples."),
         muted, 12);
    if (hi - lo < .1)
        para(tr(L"No resolved relief across this section."), gold, 13);
    else
        para(tr(L"Sampled range") + L"    " + decimal(lo) + L" – " + decimal(hi) + L" m", white, 13);
}
Str kameniLabel() {
    return tr(state.year < -197  ? L"Caldera before reported emergence"
              : state.year < 46  ? L"Early islet  /  position unresolved"
              : state.year <= 47 ? L"Palea Kameni  /  eruption interval"
                                 : L"Palea Kameni  /  schematic remnant");
}
void kameniNote() {
    tag(kameniLabel() + L"   ·   " + labelYear(state.year));
    para(tr(state.year < -197 ? L"The first reported island appeared around 197 BCE. Earlier submarine "
                                L"eruptions are possible. No earlier island is resolved here."
            : state.year < 46
                ? L"An island was reported between Thera and Therasia around 197 BCE. Its position and "
                  L"lifetime are unclear. The water here leaves that island unmapped."
            : state.year <= 47 ? L"Lava formed high ground in 46–47 CE. The order of growth within that window "
                                 L"is unknown. Its outline is withheld through the interval."
                               : L"Only the high core of Palea Kameni represents the 46–47 CE lava. Later "
                                 L"flanks and Nea Kameni are omitted. The outline is illustrative."),
         mint, 13);
    para(tr(L"Ancient depths are unknown. Compare the Kameni studies in Sources."), muted, 13);
}
// Match atlasCover and the key. At a midpoint the older BIOME4 snapshot wins.
static constexpr int biomeFrame(int bp) {
    return bp >= 2500 ? 0 : bp >= 1500 ? 1 : 2;
}
// Match atlasForest's two valid, spatially normalised samples. Negative means
// unavailable. A real zero is a valid pollen estimate.
static double pollenPercent(double lon, double lat, double frame) {
    constexpr Box area{-11, 29, 43, 71.5};
    constexpr int w = 648, h = 510;
    if (!area.contains(lon, lat))
        return -1;
    int cell = area.index(lon, lat, w, h), first = int(floor(frame)), last = int(ceil(frame));
    if (gfx.forest[first][cell] == 255 || gfx.forest[last][cell] == 255)
        return -1;
    double x = (lon - area.w) / (area.e - area.w) * w - .5;
    double y = (area.n - lat) / (area.n - area.s) * h - .5;
    int left = int(floor(x)), top = int(floor(y));
    auto sample = [&](int period) {
        double total = 0, weight = 0;
        for (int j = top; j <= top + 1; ++j)
            for (int i = left; i <= left + 1; ++i) {
                int value = gfx.forest[period][clamp(j, 0, h - 1) * w + clamp(i, 0, w - 1)];
                if (value == 255)
                    continue;
                double part = (1 - abs(x - i)) * (1 - abs(y - j));
                total += part * value;
                weight += part;
            }
        // The containing cell is valid and contributes at least a quarter.
        return total / weight;
    };
    double a = sample(first);
    return (first == last ? a : lerp(a, sample(last), frame - first)) * 100. / 254.;
}
void vegetationNote() {
    int k = biomeFrame(state.bp());
    unsigned v = gfx.biome[k][globalBox.index(gx == 180 ? -180 : gx, gy, 720, 360)], id = v & 255;
    if (id && id <= 28 && (v >> 24)) {
        // Zero-based legend rows for BIOME4 classes 1 through 28, as in atlasGroup.
        static constexpr int groups[] = {0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 3, 4, 4,
                                         3, 3, 3, 3, 5, 5, 6, 7, 7, 7, 7, 7, 6, 8};
        const auto& theme = themes()[14];
        para(tr(theme.labels[groups[id - 1]]) + L"    ·    BIOME4    " + to_wstring(3000 - 1000 * k) + L" BP",
             mint);
        if (id == 28)
            para(tr(L"Regional ice signal only. Snow colour follows summer temperature and local relief. The "
                    L"glacier margin is unknown."),
                 gold, 13);
        para(tr(theme.notes), muted, 13);
    } else
        para(tr(L"No local BIOME4 cell. Any land colour here is a visual estimate."), muted, 13);
    double frame = state.forestFrame();
    double cover = pollenPercent(gx, gy, frame);
    if (cover >= 0) {
        int first = int(floor(frame)), last = int(ceil(frame));
        Str age = to_wstring(3000 - 250 * first);
        if (first != last)
            age += L"–" + to_wstring(3000 - 250 * last);
        para(tr(L"Pollen-based forest cover") + L"    ·    " + decimal(cover, 1) + L"%    /    " + age +
                 L" cal BP    ·    Zanon et al.  5′",
             mint, 13);
    } else if (state.material == 15)
        para(tr(L"Pollen-based forest cover") + L"    ·    " + tr(L"No coverage"), muted, 13);
}
void environmentNote() {
    const auto surface = gfx.surfaceLayers();
    tag(tr(L"Environment") + L"   ·   " + labelYear(state.year));
    if (state.material == 0 && !surface.vegetation)
        para(tr(L"Vegetation tint hidden. Brown terrain does not imply bare ground."), gold, 13);
    if ((state.material != 0 || surface.vegetation) && gx > 29.1 && gx < 33.7 && gy > 24 && gy < 31.8)
        para(tr(L"Near the lower Nile the greener lowlands suggest seasonal water and alluvium. Valley height "
                L"and river proximity guide colour. Only dated study drawings indicate former channels."),
             mint, 13);
    vegetationNote();
    int c = globalBox.index(gx, gy, 4320, 2160);
    if (gfx.hasFloe) {
        int wet = 0;
        gfx.heightAt(gx, gy, -1, &wet);
        if (wet && (wet == 2 || gfx.marineAt(gx, gy) <= .5)) {
            tag(tr(L"Ice and snow") + L"   ·   " + tr(state.march ? L"March" : L"September"));
            para(tr(L"Inland water. Lake and river ice is not simulated. Dark water does not establish open "
                    L"water."),
                 muted, 13);
        } else if ((wet && gfx.marineAt(gx, gy) > .5 && abs(gy) > 35) ||
                   (!wet && (abs(gy) > 20 || gfx.packAt(gx, gy, false) > .001))) {
            double value = gfx.packAt(gx, gy, wet != 0);
            tag(tr(L"Ice and snow") + L"   ·   " + tr(state.march ? L"March" : L"September"));
            if (!wet && state.material == 0 && !surface.snow)
                para(tr(L"Seasonal snow hidden. Persistent snow and land ice remain visible."), gold, 13);
            if (wet && (state.material != 0 || !gfx.seaIceVisible()))
                para(tr(state.material != 0
                            ? L"This map does not draw sea ice. Model values remain available."
                            : L"Sea ice cover hidden. Water colour cannot establish ice-free conditions."),
                     gold, 13);
            auto origin = gfx.provenance(gx, gy);
            if (wet && gfx.shelfAt(gx, gy))
                para(tr(L"Possible floating shelf. Ancient front and ice thickness unknown."), mint, 13);
            if (wet && !gfx.marineContext.empty()) {
                if (origin.missing >= .5)
                    para(tr(L"No marine estimate. Ice conditions unknown."), gold, 13);
                else if (origin.nearby > 0 || origin.missing > 0)
                    para(tr(L"Only partial or neighbouring support. No local ice edge can be placed."), gold,
                         13);
                else {
                    if (origin.secondary > .999)
                        para(tr(L"TraCE-21ka only. The primary run lacks marine coverage here."), gold, 13);
                    else if (origin.secondary > 0)
                        para(tr(L"Mixed marine support from TraCE-21K-II and TraCE-21ka."), gold, 13);
                    else
                        para(L"TraCE-21K-II", muted, 13);
                    if (value <= 0)
                        para(tr(origin.trace ? L"Trace ice below display precision."
                                             : L"Model mean zero. Local freezing is unresolved."),
                             mint, 13);
                    else
                        para(tr(L"Sea ice concentration") + L"   " +
                                 (value < .005 ? Str(L"<1") : decimal(value * 100., 0)) + L"%",
                             mint, 13);
                    if (origin.footprint < .25)
                        para(tr(L"Mostly land in the source grid. The marine fraction covers only a small "
                                L"area."),
                             muted, 13);
                }
            } else if (wet && gfx.iceUnsupported(gx, gy))
                para(tr(L"No local marine cell. Only a neighbouring estimate may be available."), gold, 13);
            else
                para(wet ? tr(L"Sea ice concentration") + L"   " + decimal(value * 100., 0) + L"%"
                         : tr(L"Regional snow water equivalent") + L"   " + decimal(value * 1000., 0) + L" mm",
                     mint, 13);
            if (value < .0005 &&
                !(wet && (!gfx.marineContext.empty() || gfx.iceUnsupported(gx, gy) || gfx.shelfAt(gx, gy))))
                para(tr(L"A zero can also mean insufficient land or sea in the model cell."), muted, 13);
            para(tr(L"Model grid near 3.75 degrees. A typical month, independent of the exact year. No local "
                    L"ice edge is known."),
                 muted, 13);
        }
    }
    if (gfx.climateReady && c / 4320 >= 72) {
        double position = state.climateFrame();
        int j = min(2, int(position));
        auto at = [&](int f) {
            return lerp(double(gfx.climate[f][c * 4 + j]), double(gfx.climate[f][c * 4 + j + 1]), position - j);
        };
        Str age = to_wstring(3000 - 500 * j);
        if (position == j + 1)
            age = to_wstring(2500 - 500 * j);
        else if (position > j)
            age += L"–" + to_wstring(2500 - 500 * j);
        para(L"CHELSA-TraCE21k   ·   " + age + L" BP    /    5′", gold, 13);
        para(decimal(at(0) * .1, 1) + L" °C     /     " +
                 (gfx.climateCoverage[c] == 15 ? decimal(at(1), 0) + L" mm"
                                               : tr(L"Precipitation outside model coverage")) +
                 L"    ·    " + tr(L"Annual means"),
             mint);
        if (gfx.hasWarm) {
            para(tr(L"Warmest quarter") + L"    " + decimal(at(2) * .1, 1) + L" °C", mint, 13);
            para(tr(L"Difference from annual mean") + L"    " + decimal((at(2) - at(0)) * .1, 1) + L" °C", mint,
                 13);
        }
        para(tr(L"Temperature and precipitation blend century averages spaced 500 years apart. The last field "
                L"holds beyond 1500 BP. These are regional estimates, not annual observations."),
             muted, 13);
    } else
        para(tr(L"No local climate reading. Colour alone cannot identify an ancient habitat."), muted, 13);
}
void nearby() {
    vector<pair<double, int>> candidates;
    double radius = clamp(state.camera.dist * .23, 5000., 80000.);
    for (int i = 0; i < (int)records.size(); i++) {
        auto& r = records[i];
        if (state.direct && !r.direct)
            continue;
        double distance = separation(gx, gy, r.x, r.y);
        if (distance <= radius && r.covers(state.year) && (r.a || r.b))
            candidates.push_back({distance, i});
    }
    sort(candidates.begin(), candidates.end());
    tag(tr(L"Nearby studies") + L"   ·   " + decimal(radius / 1000., 0) + L" km   /   " +
        labelYear(state.year));
    if (candidates.empty())
        para(tr(L"No indexed record in this radius covers this date. Regional estimates may still apply."),
             muted, 13);
    else {
        para(tr(L"Distance is to the study marker. Its findings may stop short of this location."), muted, 12);
        for (int i = 0; i < min(4, (int)candidates.size()); i++) {
            auto [d, k] = candidates[i];
            auto& r = records[k];
            item(Place + k, r.title, decimal(d / 1000.) + L" km    ·    " + r.period);
        }
    }
}
