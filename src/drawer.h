// Scrolling reading pane. Opening the pane never changes camera projection.
float left() {
    return panelX + 18;
}
float width() {
    return panelW - 36;
}
void para(Str s, unsigned c = white, int size = 14, int weight = 400) {
    if (!s.empty())
        top += paragraph(s, left(), top, width(), size, c, weight) + 11;
}
void title(Str s) {
    para(s, white, 21, 600);
}
void tag(Str s) {
    para(s, gold, 13, 600);
}
void command(int a, Str label, bool on = false) {
    button(a, left(), top, width(), 34, label, on, 14, 600, {}, true);
    top += 43;
}
void item(int id, Str name, Str sub) {
    if (top + 55 > clipTop && top < clipBottom) {
        if (hot == id)
            box(left() - 7, top, width() + 14, 54, 7, raised);
        text(name, left(), top + 2, width() - 18, 25, 14, white, 600);
        text(sub, left(), top + 27, width() - 11, 21, 12, muted);
        text(L"›", left() + width() - 12, top + 5, 12, 36, 18, mint);
        line(left(), top + 54, left() + width(), top + 54, stroke, .6f);
        hit(left() - 6, top, width() + 12, 54, id, name.size() > 35 ? name : L"");
    }
    top += 56;
}
void lists() {
    const wchar_t* tabs[] = {L"Landscapes", L"Records", L"Sources"};
    float tw = width() / 3;
    for (int i = 0; i < 3; i++)
        button(Tab + i, left() + tw * i, top, tw, 32, tr(tabs[i]), panel == Tours + i, 13);
    top += 43;
    if (panel != Tours) {
        box(left(), top, width(), 34, 7, raised, 1, edit == 2);
        text(query.empty() && edit != 2 ? tr(L"Search places, regions or studies")
                                        : query + (edit == 2 ? L"|" : L""),
             left() + 10, top, width() - 46, 34, 13, muted);
        hit(left(), top, width() - 32, 34, Find);
        glyph(Clear, left() + width() - 32, top, 32, 34, L"\uE711", tr(L"Clear"));
        top += 44;
    }
    if (panel == Places) {
        button(Only, left(), top, 161, 31, tr(L"Sample sites only"), state.direct, 13, 600, {}, true);
        button(DateFilter, left() + 170, top, width() - 170, 31, tr(L"Selected date"), filter, 13, 600, {},
               true);
        top += 40;
    }
    beginClip();
    int n = 0;
    float start = top;
    top += 30;
    if (panel == Tours) {
        for (int i = 0; i < (int)tours.size(); i++) {
            if (!enabled(i))
                continue;
            auto& t = tours[i];
            item(Tour0 + i, tr(t.title), tr(t.caption));
            n++;
        }
    } else if (panel == Places) {
        for (int i = 0; i < (int)records.size(); i++) {
            auto& r = records[i];
            if ((state.direct && !r.direct) || (filter && !r.covers(state.year)))
                continue;
            if (!query.empty() &&
                lower(r.title + r.region + r.kind + r.source + r.id).find(lower(query)) == Str::npos)
                continue;
            item(Place + i, r.title, r.region + L"   ·   " + r.period);
            n++;
        }
    } else {
        for (int i = 0; i < (int)sources.size(); i++) {
            auto& s = sources[i];
            if (!query.empty() &&
                lower(s.title + tr(s.status) + s.limits + s.grid + s.period).find(lower(query)) == Str::npos)
                continue;
            item(Paper + i, s.title, tr(s.status) + L"   ·   " + s.period);
            n++;
        }
    }
    text(to_wstring(n) + L"   " +
             tr(panel == Places    ? L"records"
                : panel == Sources ? L"references"
                                   : L"guided views"),
         left(), start, width(), 21, 13, mint, 600);
}
void study() {
    auto& s = sources[currentSource];
    tag(tr(s.status));
    title(s.title);
    tag(tr(L"Period and reference"));
    para(s.period);
    tag(tr(L"Spatial support"));
    para(s.grid);
    tag(tr(L"What it can tell us"));
    para(s.limits);
    tag(tr(L"Attribution and rights"));
    para(s.rights, muted);
    command(URL, tr(L"Open original source  ↗"));
}
void site() {
    auto& r = records[state.selected];
    tag(r.region);
    title(r.title);
    para(r.period, mint);
    if (!r.covers(state.year))
        para(labelYear(state.year) + L"   ·   " +
                 tr(L"Outside the dated evidence. The description refers to the study period."),
             gold, 13);
    para(r.kind, gold);
    para(r.text);
    if (r.covers(state.year) && fieldNotes.contains(r.id))
        para(fieldNotes.at(r.id), mint);
    command(Section, tr(L"Inspect this terrain"));
    if (available[2] && byId.contains(L"tyre") && byId.contains(L"tyre-old") &&
        (r.id == L"tyre" || r.id == L"tyre-old"))
        command(Variant, tr(L"Compare the other interpretation"));
    if (!r.covers(state.year))
        command(GoDate, tr(L"Go to evidence") + L"   ·   " + labelYear(r.jump(state.year)));
    else if (r.a || r.b)
        para(tr(L"The selected year falls within the study window. It need not be a measurement year."), muted,
             13);
    if (!r.dates.empty()) {
        int i = reading >= 0 ? reading : r.closest(state.year);
        auto& d = r.dates[i];
        tag(tr(reading >= 0 ? L"Selected reading" : L"Nearest reading") + L"    " + to_wstring(i + 1) + L" / " +
            to_wstring(r.dates.size()));
        para(labelYear(d.a) + (d.b == d.a ? L"" : L" – " + labelYear(d.b)), mint);
        para(d.text);
        button(PriorPage, left(), top, 90, 32, tr(L"Earlier"), false, 13, 600, {}, true);
        button(Read, left() + 98, top, 140, 32, tr(L"Follow date"), reading < 0, 13, 600, {}, true);
        button(NextPage, left() + 246, top, width() - 246, 32, tr(L"Later"), false, 13, 600, {}, true);
        top += 45;
    }
    tag(tr(r.direct ? L"Sample site" : L"Study area"));
    para(coordinate(r.x, r.y), mint);
    para(r.location, muted);
    command(Focus, tr(L"Centre on this location"));
    tag(tr(L"Source"));
    para(r.source);
    command(URL, tr(L"Open original source  ↗"));
}
void terrain() {
    auto& t = tours[currentTour];
    title(tr(t.title));
    tag(tr(t.caption));
    const wchar_t* key = currentTour == 0    ? L"etna2"
                         : currentTour == 2  ? L"ice"
                         : currentTour == 3  ? L"ravenna"
                         : currentTour == 4  ? L"bay"
                         : currentTour == 11 ? L"santorini"
                                             : L"olympus";
    if (currentTour < 13 && fieldNotes.contains(key))
        para(fieldNotes.at(key));
    command(Section, tr(L"Inspect this terrain"));
    if (currentTour >= 13) {
        waterNote(currentTour);
        if (currentTour == 13 || currentTour == 14) {
            int early = currentTour == 13 ? -800 : -950;
            command(Older, labelYear(early), state.year == early);
            command(Younger, labelYear(500), state.year == 500);
        }
        if (currentTour == 16)
            command(Variant, tr(L"Compare overlapping shore markers"));
        command(URL, tr(L"Open original source  ↗"));
    } else if (currentTour == 2) {
        para(tr(L"Play the timeline to follow ice growth and retreat. The ice surface moves in 50-year steps. "
                L"The 10 km PISM simulation uses 2000 CE as its reference."));
        para(tr(L"The height difference applies where both simulated surfaces have grounded ice. It fades "
                L"across coastal lowlands. Neither ice cliffs nor individual glacier fronts are resolved."),
             muted);
        command(URL, tr(L"Lauritzen et al.  /  model archive  ↗"));
    } else if (currentTour == 3) {
        para(tr(L"Sediment buried older ground beneath the plain. Researchers used boreholes, landforms and "
                L"estimated depths to model two buried surfaces. Choose either approximate date to inspect the "
                L"relief."));
        command(Older, labelYear(-1000), state.year == -1000);
        command(Younger, labelYear(100), state.year == 100);
        para(tr(L"Between dates the nearer buried surface persists. The switch has no event date. Compaction "
                L"and subsidence prevent reading these heights as ancient water depths."),
             muted);
        command(URL, tr(L"Abballe  /  PalaeoDEMs  ↗"));
    } else if (currentTour == 4) {
        para(tr(
            L"USGS tested three possible coastal configurations against one control. Cycle between a breach, a "
            L"land bridge and both together. The cases share a period and have no chronological order."));
        command(Variant, variantName());
        para(tr(L"The display separates water and land at zero NAVD88 for this experiment. The reference is "
                L"the study control. Neither is a surveyed ancient waterline."),
             muted);
        command(URL, tr(L"Passeri & Smith  /  USGS  ↗"));
    } else if (currentTour == 11) {
        kameniNote();
        command(URL, tr(L"Caldera drilling and seismic profiles  ↗"));
    } else {
        para(tr(L"Tilt the view to follow the valleys behind the ridges. Recent relief guides their shape. "
                L"Local changes in the summit and lava flows are unresolved."));
        para(tr(L"Land colours estimate past cover. The height scale changes only the view."), muted);
        command(URL, tr(L"Copernicus DEM  ↗"));
    }
    tag(tr(L"Vertical scale"));
    para(decimal(state.gain, 1) + L"×", mint);
    command(ResetGain, tr(L"Use true scale"));
}
Str variantName() {
    const wchar_t* variants[] = {L"Breach", L"Land bridge", L"Breach and bridge"};
    return tr(variants[state.variant % 3]) + L"   ›";
}
void location() {
    para(coordinate(gx, gy), mint, 16, 600);
    if (calderaBox.contains(gx, gy))
        kameniNote();
    if (int r = activeRegion(gx, gy))
        waterNote(r);
    profile(false);
    readingLink.clear();
    const WaterReading* best = nullptr;
    double nearestStudy = 1e9;
    for (auto& r : readings) {
        double km = separation(gx, gy, r.x, r.y) / 1000.;
        bool applicable = r.start <= state.year && state.year <= r.end;
        double cost = km / max(1., r.radius) + (applicable ? 0 : 2);
        if (km <= r.radius && cost < nearestStudy) {
            best = &r;
            nearestStudy = cost;
        }
    }
    if (best) {
        auto& r = *best;
        tag(chinese ? r.zh : r.en);
        para(labelYear(r.start) + L"  –  " + labelYear(r.end), mint, 13);
        if (state.year < r.start || state.year > r.end)
            para(tr(L"Outside the selected year. Shown for context only."), gold, 13);
        para(chinese ? r.local : r.note, white, 14);
        para(tr(L"Nearby study. Its spatial limits may not include this point."), muted, 12);
        readingLink = r.link;
        command(URL, tr(L"Open original source  ↗"));
    }
    auto editAt = changedGround.find(globalBox.index(gx, gy, 14400, 7200));
    if (editAt != changedGround.end()) {
        const wchar_t* changes[] = {L"",
                                    L"Mapped coastal fill nearby. Water is an estimate before construction. "
                                    L"The early shoreline and depth are unresolved.",
                                    L"A modern cut crosses this area. Adjacent relief guides the inferred "
                                    L"ground. Earlier canals and seasonal wetlands remain possible.",
                                    L"An unusual height within a mapped mining footprint was moderated using "
                                    L"the surrounding relief. The former ground is unknown.",
                                    L"An elevated step inside a screened impoundment was reduced. The original "
                                    L"channel bed and flood level remain unknown."};
        tag(tr(L"Nearby engineering adjustment"));
        para(tr(changes[editAt->second]), gold, 13);
        para(tr(L"The locator covers a 90 arcsecond cell. The same estimate is shared across the timeline."),
             muted, 12);
    }
    int grid = gfx.studyAt(gx, gy);
    if (grid >= 0 && !gfx.studies[grid].flags.empty()) {
        const auto& p = patches[grid];
        if (p.box.contains(gx, gy) && (gfx.studies[grid].flags[p.box.index(gx, gy, p.w, p.h)] >> 24) > 12)
            para(tr(L"Fine modern pond boundaries are unresolved here. The muted wet-ground tint does not "
                    L"establish ancient water or dry land."),
                 gold, 13);
    }
    if (gfx.deltaRisk(gx, gy))
        para(tr(L"Mobile delta plain. River branches may have shifted. Only a dated local reconstruction can "
                L"place them here."),
             gold, 13);
    environmentNote();
    nearby();
    if (gfx.area && ((gfx.area == 1 ? mobileBox : ravennaBox).contains(gx, gy))) {
        int k = gfx.area == 1 ? mobileBox.index(gx, gy, 441, 251) : ravennaBox.index(gx, gy, 2000, 1080);
        if (gfx.datum[k] != -32768 && gfx.old[k] != -32768) {
            tag(tr(gfx.area == 1 ? L"Mobile Bay  /  NAVD88" : L"Ravenna  /  buried ground"));
            para(tr(L"Reference") + L"   " + decimal(gfx.datum[k] * .01, 2) + L" m");
            if (gfx.scenario)
                para(tr(L"Model") + L"   " + decimal(gfx.old[k] * .01, 2) + L" m", mint);
            else
                para(tr(L"No local surface for this date."), muted);
            para(tr(L"These are cell values from the study. Decimal places describe storage, not field "
                    L"precision."),
                 muted);
        }
    }
    if (!gfx.iceDelta.empty() && iceBox.contains(gx, gy)) {
        auto dh = gfx.iceDelta[iceBox.index(gx, gy, 650, 250)];
        if (dh)
            para(tr(L"Ice model vs 2000 CE") + L"    " + decimal(dh * .1) + L" m", mint);
    }
    tag(tr(L"Visible surface  /  unscaled"));
    para(decimal(gfx.heightAt(gx, gy)) + L" m   ·   " + tr(L"Cell sample"), mint);
    para(tr(L"The height shown is a nearby grid value for land, ice or the visible water surface. Terrain "
            L"smoothing and different resolutions can shift the displayed edge."),
         muted);
    command(Focus, tr(L"Centre on this location"));
    if (activeRegion(gx, gy))
        return;
    tag(tr(L"Regional sea model") + L"   ·   " + to_wstring(500 * state.epoch()) + L" BP");
    para(decimal(gfx.relativeSea(gx, gy), 2) + L" m   ·   " + tr(L"Relative to model present"), mint);
    para(tr(L"The sea model has 0.2° spacing. A value on land describes regional sea-level change. It does not "
            L"imply that water reached this point or that a lake changed by this amount."),
         muted);
}
void keyPanel() {
    if (state.material >= 4)
        top += themeLegend(left(), top, false) + 8;
    top += mapControls(left(), top, width(), false) + 14;
    if (state.material >= 4) {
        para(tr(themes()[state.material].notes));
        para(tr(L"Colour follows the data scale. Small channels show estimated widths. Grey marks missing or "
                L"inapplicable coverage."),
             muted, 13);
        command(MapPicker, tr(L"Choose map"));
    }
    tag(tr(L"Evidence view"));
    para(tr(L"Filled mint points locate samples. Hollow gold circles locate a study area without tracing its "
            L"boundary. Grey marks are undated or fall outside the selected year. Zoom in or search Records to "
            L"separate overlapping sites."));
    para(tr(L"Hatching marks a diagram from a study. Cyan indicates water, sand indicates land, green "
            L"indicates a lagoon or wetland and blue marks a channel. Unmarked ground has no local historical "
            L"outline here."),
         muted);
    para(tr(L"Diagonal marks on regional water show modelled or interpreted outlines. A local study label "
            L"identifies the source. Other areas may rely on shared regional estimates."),
         muted, 13);
    if (state.material != 3)
        command(Only, tr(L"Sample sites only"), state.direct);
    para(tr(L"Only located samples remain in the evidence layer. Generalised study outlines are hidden. The "
            L"underlying terrain and regional models still estimate the selected period."),
         muted);
    para(tr(L"Gold hatching near fragmented pools marks an unresolved wet margin, not a surveyed shoreline."),
         muted, 13);
    tag(tr(L"River corridors"));
    command(RiverVisibility, tr(L"Indicative rivers  /  R"), gfx.showDrainage);
    para(tr(L"Possible channels follow relief. Widths use matched GRWL river reaches or indicative sizes. "
            L"Ancient widths, banks and courses remain uncertain. Evidence uses dashes."),
         muted, 13);
    para(tr(L"Dated routes replace selected reference reaches. A gap does not prove a dry "
            L"river."),
         muted, 13);
    tag(tr(L"Water view"));
    para(
        tr(L"Blue and orange show lower and higher relative sea level, respectively. Bright cyan and amber "
           L"mark model support for a shift towards water or land. Within terrain experiments the colours show "
           L"height differences where present."));
    tag(tr(L"Natural and relief views"));
    para(tr(L"Natural colour estimates potential vegetation, moisture and snow from dated models. Local forest "
            L"estimates use pollen. Relief shades elevation from green through ochre to white. All views share "
            L"one coast."));
    tag(tr(L"Time and limits"));
    para(tr(L"The year is a search cursor. Sea-level and land–water models use the nearest of four 500-year "
            L"snapshots, in years before 1950. A frame change does not date a local event."));
    para(tr(L"Local coastal drawings appear at their labelled snapshot only. They generalise cores and maps. "
            L"Neither the shape nor the visible water surface establishes ancient depths."),
         muted);
    para(tr(L"Recent relief guides unmeasured slopes. River corridors and screened lake outlines are "
            L"approximations. Local vegetation, land use and channels may have differed. No evidence of change "
            L"does not establish stability."),
         gold);
}
void options() {
    tag(tr(L"Language"));
    if (localeText.empty())
        para(L"English");
    else
        command(Language,
                chinese ? L"English" : localeText[L"Simplified Chinese"] + L"   /   Simplified Chinese",
                chinese);
    tag(tr(L"Vertical scale"));
    command(Gain, decimal(state.gain, 1) + L"×   ·   " + tr(L"Change height scale"));
    command(ResetGain, tr(L"Use true scale"), state.gain == 1);
    tag(tr(L"Navigation"));
    para(tr(L"Drag to rotate the globe. Scroll to zoom. Right-drag or Shift-drag to tilt and orbit. Click the "
            L"ground to inspect a grid cell."));
    para(tr(L"Space plays or pauses. Left and right step through years. Select the year to type, use the era "
            L"button and press Enter. C swaps dates. F11 toggles full screen. H hides controls. Esc returns."),
         muted);
    tag(tr(L"Rendering device"));
    para(gfx.adapter, muted);
    tag(tr(L"Terrain and classification credits"));
    para(L"© ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA "
         L"WorldCover consortium.",
         muted, 12);
    para(L"Produced using Copernicus WorldDEM-90 © DLR e.V. 2010–2014 and © Airbus Defence and Space GmbH "
         L"2014–2018 provided under COPERNICUS by the European Union and ESA. All rights reserved.",
         muted, 12);
    para(L"Produced using Copernicus WorldDEM-30 © DLR e.V. 2010–2014 and © Airbus Defence and Space GmbH "
         L"2014–2018 provided under COPERNICUS by the European Union and ESA. All rights reserved.",
         muted, 12);
}
void beginClip() {
    clipTop = top;
    clipBottom = panelY + panelH - 12;
    gfx.canvas->PushAxisAlignedClip(RectF(panelX + 5, clipTop, panelX + panelW - 5, clipBottom),
                                    D2D1_ANTIALIAS_MODE_ALIASED);
    top -= scroll;
}
void drawer() {
    panelH = H - panelY - 96;
    box(panelX, panelY, panelW, panelH, 15, base, .98f, true);
    hit(panelX, panelY, panelW, panelH, None);
    const wchar_t* names[] = {L"",         L"Explore",   L"Explore",         L"Research library",
                              L"Settings", L"Map key",   L"Evidence",        L"Research library",
                              L"Location", L"Landscape", L"Geographic names"};
    bool back = panel == Site || panel == Study || panel == Case;
    if (back)
        glyph(Back, left() - 6, panelY + 8, 32, 34, L"\uE72B", tr(L"Back"));
    text(tr(names[panel]), left() + (back ? 32 : 0), panelY + 7, width() - 65, 38, 18, white, 600);
    glyph(Close, left() + width() - 32, panelY + 8, 34, 34, L"\uE711", tr(L"Close"));
    top = panelY + 55;
    if (panel >= Tours && panel <= Sources)
        lists();
    else {
        beginClip();
        if (panel == Names)
            labelControls();
        if (panel == Options)
            options();
        if (panel == Key)
            keyPanel();
        if (panel == Study)
            study();
        if (panel == Site)
            site();
        if (panel == Case)
            terrain();
        if (panel == Point)
            location();
    }
    maxScroll = max(0.f, top + scroll - clipBottom + 7);
    gfx.canvas->PopAxisAlignedClip();
    if (maxScroll > 0) {
        float h = clipBottom - clipTop, b = max(25.f, h * h / (h + maxScroll));
        box(panelX + panelW - 7, clipTop + (h - b) * min(scroll / maxScroll, 1.f), 3, b, 2, pale, .7f);
    }
    if (scroll > maxScroll) {
        scroll = maxScroll;
        animating = true;
    }
    clipBottom = 0;
}
