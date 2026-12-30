void open(Panel p) {
    dismissMaps();
    panel = p;
    scroll = maxScroll = 0;
    hot = edit = 0;
    hint.clear();
    invalid = false;
}
void toggle(Panel p) {
    open(panel == p ? Closed : p);
}
void changeLanguage(bool zh, bool save = true) {
    if (zh && localeText.empty())
        return;
    Str id = state.selected < 0 ? L"" : records[state.selected].id;
    chinese = zh;
    loadCatalog();
    loadSources();
    groupDirectory();
    state.selected = byId.count(id) ? byId.at(id) : -1;
    if (save) {
        error_code error;
        fs::create_directories(preferences.parent_path(), error);
        ofstream(preferences) << (zh ? "zh" : "en");
    }
}
void showSite(int n, bool focus = true) {
    state.selected = n;
    reading = -1;
    auto& r = records[n];
    if (focus) {
        state.camera = {r.x, r.y, clamp(r.span * 97000., NearDistance, 2400000.), 25, 0};
        state.camera.bound();
        state.gain = 1;
        if (r.id == L"tyre" || r.id == L"tyre-old")
            state.variant = r.id == L"tyre-old";
    }
    open(Site);
}
void visit(int i) {
    auto& t = tours[i];
    state.camera = t.pos;
    state.camera.bound();
    state.gain = t.gain;
    state.direct = false;
    state.variant = 0;
    state.selected = -1;
    state.playing = false;
    currentTour = i;
    reading = -1;
    if (t.date)
        state.changeYear(t.date);
    if (byId.count(t.record))
        state.selected = byId.at(t.record);
    if (state.selected < 0 || i == 4)
        open(Case);
    else
        open(Site);
}
void sampleDate(int value) {
    state.playing = state.direct = false;
    state.changeYear(value);
    reading = -1;
}
void step(int d) {
    state.playing = false;
    state.changeYear(fromIndex(yearIndex(state.year) + d));
    reading = -1;
}
// The map can move without a continuous animation (e.g. sparse wheel events).
// Always schedule a stationary draw, including after the last such event.
double settleAt = 0;
// Accumulate wheel detents on the exact bounded destination, independently
// of refresh rate. Interpolate log distance over a short burst of presents.
double zoomStart = 0, zoomFrom = 0, zoomTo = 0;
bool inMotion() const { return gfx.cameraInMotion && !printing; }
void noteMotion() {
    gfx.cameraInMotion = true;
    settleAt = timeNow() + .115;
}
void endMotion() {
    gfx.cameraInMotion = false;
    settleAt = zoomTo = 0;
}
bool stepZoom(double now) {
    if (!zoomTo)
        return false;
    const double u = clamp(1. - (now - zoomStart) / .085, 0., 1.);
    if (u == 0) {
        state.camera.dist = zoomTo;
        zoomTo = 0;
    } else {
        state.camera.dist = zoomTo * pow(zoomFrom / zoomTo, u * u);
    }
    return true;
}
void zoom(double d) {
    state.camera.dist *= exp(-.215 * d);
    state.camera.bound();
}
void slider() {
    state.playing = false;
    state.changeYear(fromIndex(int(round(1499 * (mx - trackX) / trackW))));
    reading = -1;
}
void browse() {
    Str url;
    if (panel == Point)
        url = readingLink;
    if (panel == Site)
        url = records[state.selected].url;
    if (panel == Study)
        url = sources[currentSource].url;
    if (panel == Case)
        url = currentTour == 2    ? L"https://zenodo.org/records/15681862"
              : currentTour == 3  ? L"https://doi.org/10.5281/zenodo.14534157"
              : currentTour == 4  ? L"https://doi.org/10.5066/P9WGJO0S"
              : currentTour == 13 ? L"https://doi.org/10.1073/pnas.2215882120"
              : currentTour == 14
                  ? L"https://resource.sgu.se/dokument/produkter/strandforskjutningsmodell-beskrivning.pdf"
              : currentTour == 15 ? L"https://doi.org/10.57804/8zx7-dg82"
              : currentTour == 16 ? L"https://doi.org/10.1177/09596836241254474"
              : currentTour == 11 ? L"https://doi.org/10.1038/s41561-024-01392-7"
                                  : L"https://doi.org/10.5270/ESA-c5d3d65";
    if (url.starts_with(L"https://") || url.starts_with(L"http://"))
        ShellExecuteW(gfx.hwnd, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
void acceptDial() {
    if (!editingDial())
        return;
    int mode = state.material, j = edit - 4;
    auto d = State::dial(mode, j);
    auto& values = state.mapValues[mode];
    dialError = true;
    if (dialDraft.empty() || dialDraft == L"-" || dialDraft.size() > 6)
        return;
    size_t start = dialDraft[0] == L'-' ? 1 : 0;
    if (dialDraft.find_first_not_of(L"0123456789", start) != Str::npos)
        return;
    int number = stoi(dialDraft); // at most six digits and an optional sign
    if (number < d.low || number > d.high)
        return;
    if (State::hasRange(mode) && (j ? number < values[0] : number > values[1]))
        return;
    if (mode == 4)
        state.contourMetres = number;
    else
        values[j] = number;
    edit = 0;
    dialError = false;
}
void adjustDial(int j, int direction) {
    int mode = state.material;
    auto& values = state.mapValues[mode];
    auto d = State::dial(mode, j);
    if (mode == State::Roads) {
        values[0] = direction > 0;
        return;
    }
    if (State::hasClass(mode)) {
        int count = d.high + 1;
        values[0] = (values[0] + (direction < 0 ? -1 : 1) + count) % count;
        return;
    }
    if (!direction) {
        edit = 4 + j;
        dialDraft.clear();
        dialError = false;
        return;
    }
    if (mode == 4) {
        constexpr int choices[]{1, 2, 5, 10, 20, 25, 50, 100, 200, 250, 500, 1000, 2000, 5000};
        int current = state.contourInterval(), next = current;
        for (int pitch : choices) {
            if (direction < 0 && pitch < current)
                next = pitch;
            if (direction > 0 && pitch > current) {
                next = pitch;
                break;
            }
        }
        state.contourMetres = next;
        return;
    }
    int value = values[j];
    if (State::hasRange(mode)) {
        // Start a new filter near the labels rather than many steps away.
        if (value == d.initial) {
            if ((j == 0 && direction < 0) || (j == 1 && direction > 0))
                return;
            int bounds[2] = {0, 0};
            if (mode == 6)
                bounds[1] = 60;
            if (mode == 8)
                bounds[1] = 6000;
            if (mode == 10)
                bounds[0] = -1000, bounds[1] = 1000;
            if (mode == 11 || mode == 12)
                bounds[0] = -30, bounds[1] = 40;
            if (mode == 13)
                bounds[1] = 4000;
            if (mode == 15)
                bounds[1] = 100;
            if (mode == 16)
                bounds[1] = 25;
            value = bounds[j];
        }
        if (j == 0)
            d.high = values[1];
        if (j == 1)
            d.low = values[0];
    }
    value += direction * d.step;
    if (mode == 5 && j == 0)
        value = (value + 360) % 360;
    values[j] = clamp(value, d.low, d.high);
}
void accept() {
    if (edit != 1)
        return;
    int v = typed.empty() ? 0 : stoi(typed);
    if (v < 1 || v > (ce ? 500 : 1000)) {
        invalid = true;
        return;
    }
    edit = 0;
    state.changeYear(ce ? v : -v);
    reading = -1;
    invalid = false;
}
void action(int id) {
    if (voyageAction(id) || personAction(id))
        return;
    if (id == TraceTool || id == CutTool) {
        if (id == TraceTool && panel != Trace && bookOpen && traceable(pageState.id)) {
            focusNetwork(pageState.id, false);
            return;
        }
        toggle(id == CutTool ? Transect : Trace);
        return;
    }
    if (id >= TraceRow && id < BookToggle) {
        traceAction(id - TraceRow);
        return;
    }
    if (id == TraceClear) {
        traceId = -1;
        traceCandidates.clear();
        traceHistory.clear();
        traceMiss = false;
        scroll = 0;
        return;
    }
    if (id == TraceBack) {
        if (!traceHistory.empty()) {
            auto p = traceHistory.back();
            traceHistory.pop_back();
            focusNetwork(p.first, false, p.second);
        }
        return;
    }
    if (id == TraceView) {
        fitTrace();
        return;
    }
    if (id == CutRange) {
        if (isfinite(cutDatum))
            cutDatum = NAN;
        else if (!cut.empty())
            cutDatum = cut[cutIndex].value.z;
        return;
    }
    if (id == CutReset) {
        clearCut();
        return;
    }
    if (id == CutInspect) {
        cutCursor();
        drag = 5;
        return;
    }
    if (id == CutMinus || id == CutPlus) {
        cutIndex = clamp(cutIndex + (id == CutMinus ? -1 : 1), 0, int(cut.size()) - 1);
        return;
    }
    if (id == CutFlip) {
        reverse(cut.begin(), cut.end());
        cutIndex = int(cut.size()) - 1 - cutIndex;
        return;
    }
    if (id == ExportMap) {
        exportRequested = true;
        return;
    }
    if (id == MonthMarch || id == MonthSeptember) {
        if (gfx.hasFloe)
            state.march = id == MonthMarch;
        return;
    }
    if (id >= BookToggle) {
        if (mapOpen && id >= BookEntry)
            dismissMaps();
        bookAction(id);
        return;
    }
    if (edit == BookEdit)
        edit = 0;
    if (id == MapPicker) {
        if (mapOpen)
            dismissMaps();
        else {
            edit = 0;
            invalid = false;
            mapOpen = true;
            hint.clear();
        }
        return;
    }
    if (id == MapSearch || id == MapClear) {
        if (id == MapClear)
            mapQuery.clear();
        edit = 3;
        mapPage = 0;
        return;
    }
    if (id == MapEarlier || id == MapLater) {
        mapPage = clamp(mapPage + (id == MapLater ? 1 : -1), 0, mapPages - 1);
        return;
    }
    if (mapOpen && id == None)
        return;
    if (mapOpen)
        dismissMaps();
    if (id == DialApply) {
        acceptDial();
        return;
    }
    if (editingDial())
        edit = 0;
    if (id == Screen) {
        windowMode.toggle(gfx.hwnd);
        hint.clear();
        hot = 0;
        return;
    }
    if (id == ExitApp) {
        PostMessageW(gfx.hwnd, WM_CLOSE, 0, 0);
        return;
    }
    if (id != Year && id != Era && id != Find) {
        edit = 0;
        invalid = false;
    }
    if (id >= DialDown && id <= DialUp2) {
        adjustDial((id - DialDown) / 3, (id - DialDown) % 3 - 1);
        return;
    }
    if (scopeAction(id))
        return;
    if (id == OceanAll ||
        (id >= NaturalGroup && id < NaturalGroup + 3) || (id >= OceanGroup && id < OceanGroup + 11) ||
        (id >= GroupName && id < GroupName + 10))
        rememberLabels();
    if (naturalAction(id))
        return;
    if (id == HellenicLayer || id == ItinerLayer || id == EasternLayer || id == ModelLayer) {
        auto& layer = id == ModelLayer ? modelledRoads : id == EasternLayer ? showEastern :
                      id == HellenicLayer ? showHellenistic : showItiner;
        layer = !layer;
        transportSaved = saveTransport();
        return;
    }
    if (id == ReferenceGrid || id == SpeculativeGrid || id == SingleDate) {
        auto& flag = id == ReferenceGrid ? networkReference
                     : id == SingleDate  ? singleDateRoads
                                         : networkHypotheses;
        flag = !flag;
        transportSaved = saveTransport();
        return;
    }
    if (id == RoadSwitch || id == SeaTravelSwitch) {
        auto& option = id == RoadSwitch ? roadDisplay : seaTravel;
        option = !option;
        transportSaved = saveTransport();
        return;
    }
    if (id == SettlementSwitch || id == SettlementPlanSwitch ||
        (id >= SettlementFilter && id < SettlementFilter + 4)) {
        if (id == SettlementSwitch) {
            settlementDisplay = !settlementDisplay;
            if (settlementDisplay && !settlementMask)
                settlementMask = 15;
        } else if (id == SettlementPlanSwitch) {
            if (settlementDisplay)
                settlementPlans = !settlementPlans;
        } else if (settlementDisplay) {
            unsigned next = settlementMask ^ (1u << (id - SettlementFilter));
            if (next)
                settlementMask = next;
            else
                settlementDisplay = false; // Resume with the last nonempty selection.
        }
        siteSettingSaved = saveSettlements();
        return;
    }
    if (id == SeaIceSwitch && gfx.hasFloe) {
        gfx.showSeaIce = !gfx.showSeaIce;
        iceSettingSaved = saveSeaIce();
        return;
    }
    if (id >= SnowSwitch && id <= OverlaySpacing) {
        auto& layer = gfx.layers;
        if (id == OverlaySpacing) {
            const auto& values = DisplayLayers::choices;
            auto index = find(begin(values), end(values), layer.spacing);
            layer.spacing = index == end(values) || index + 1 == end(values) ? values[0] : index[1];
        } else {
            if (id == SnowSwitch && !gfx.hasFloe)
                return;
            bool* options[] = {&layer.snow, &layer.vegetation, &layer.contours, &layer.isobaths,
                               &layer.highlight};
            bool& enabled = *options[id - SnowSwitch];
            enabled = !enabled;
        }
        overlaySettingSaved = saveOverlays();
        return;
    }
    if (id == PlateText && platesOn) {
        plateText = !plateText;
        saveGroupChoices();
        return;
    }
    if (id == PlateSwitch) {
        platesOn = !platesOn;
        saveGroupChoices();
        return;
    }
    if (id == OceanMap) {
        state.material = 8;
        return;
    }
    if (id == OceanAll || (id >= OceanGroup && id < OceanGroup + 11)) {
        if (id == OceanAll)
            oceanBits = oceanBits == allOcean ? 0 : allOcean;
        else
            oceanBits ^= 1u << (id - OceanGroup);
        return;
    }
    if (id >= GroupName && id < GroupName + 10) {
        nameBits ^= 1u << (id - GroupName);
        return;
    }
    if (id >= Marker) {
        auto& r = records[id - Marker];
        int row = directory.find(L"site-" + r.id);
        if (row >= 0)
            bookPick(r.x, r.y, row);
        else
            showSite(id - Marker, false);
        return;
    }
    if (id >= Paper) {
        currentSource = id - Paper;
        open(Study);
        return;
    }
    if (id >= Place) {
        showSite(id - Place);
        return;
    }
    if (id >= Tour0) {
        visit(id - Tour0);
        return;
    }
    if (id >= Tab) {
        query.clear();
        open(Panel(Tours + id - Tab));
        return;
    }
    if (id >= Layer) {
        if (id >= Layer + int(themes().size()))
            return;
        state.material = id - Layer;
        if (panel == Key)
            scroll = 0;
        return;
    }
    switch (id) {
    case MapControls:
        expandedMaps[state.material] = !expandedMaps[state.material];
        break;
    case MapReset:
        if (state.material == State::Roads) {
            networkReference = singleDateRoads = networkHypotheses = modelledRoads = false;
            showItiner = showHellenistic = showEastern = true;
            transportSaved = saveTransport();
        }
        state.mapValues[state.material] = State::defaults(state.material);
        if (state.material == 3)
            state.direct = filter = false;
        if (state.material == 4)
            state.contourMetres = 0;
        break;
    case MapAuto:
        state.contourMetres = 0;
        break;
    case MapSmooth:
    case MapRaw:
        state.mapValues[14][1] = id == MapSmooth;
        break;
    case Start:
        state.play();
        reading = -1;
        break;
    case Rate:
        state.speed = (state.speed + 1) % 5;
        break;
    case Year:
        edit = 1;
        typed.clear();
        ce = state.year > 0;
        invalid = false;
        state.playing = false;
        break;
    case Era:
        if (edit == 1) {
            ce = !ce;
            invalid = false;
        } else if (state.year < -500) {
            action(Year);
            ce = true;
        } else {
            state.playing = false;
            state.changeYear(-state.year);
            reading = -1;
        }
        break;
    case Prev:
        step(-1);
        break;
    case Next:
        step(1);
        break;
    case Slider:
        drag = 3;
        slider();
        break;
    case Compare: {
        int previous = state.year;
        state.playing = false;
        if (state.year == state.bookmark)
            state.bookmark = state.year == -1000 ? 500 : -1000;
        state.changeYear(state.bookmark);
        state.bookmark = previous;
        reading = -1;
        break;
    }
    case RiverVisibility:
        gfx.showDrainage = !physicalVisible() || !gfx.showDrainage;
        revealGroup(PhysicalGroup);
        hot = 0;
        hint.clear();
        break;
    case NameMenu:
        toggle(Names);
        return;
    case HarbourNames:
        portNames = !portNames;
        saveGroupChoices();
        break;
    case NamesAll:
        previousOcean = oceanBits = directory.marineCount ? allOcean : 0;
        previousNames = nameBits = labels.empty() ? 0 : 1023;
        break;
    case NamesNone:
        hideLabels();
        break;
    case Settings:
        toggle(Options);
        break;
    case Explore:
        query.clear();
        toggle(Tours);
        break;
    case Library:
        query.clear();
        toggle(Sources);
        break;
    case KeyBackground:
    case Legend:
        toggle(Key);
        break;
    case Home:
        state.camera = {};
        state.gain = 1;
        open(Closed);
        break;
    case In:
        zoom(2);
        break;
    case Out:
        zoom(-2);
        break;
    case TiltUp:
        state.camera.tilt += 10;
        break;
    case TiltDown:
        state.camera.tilt -= 10;
        break;
    case North:
        state.camera.tilt = state.camera.heading = 0;
        break;
    case Close:
        open(Closed);
        return;
    case Back:
        open(panel == Site ? Places : panel == Study ? Sources : Tours);
        break;
    case Find:
        edit = 2;
        break;
    case Clear:
        query.clear();
        scroll = 0;
        break;
    case Only:
        state.direct = !state.direct;
        if (state.direct) {
            state.material = 3;
        }
        scroll = 0;
        break;
    case DateFilter:
        filter = !filter;
        scroll = 0;
        break;
    case Language:
        changeLanguage(!chinese);
        break;
    case Gain:
        state.gain = state.gain < 1.5  ? 1.5f
                     : state.gain < 2  ? 2
                     : state.gain < 4  ? 4
                     : state.gain < 10 ? 10
                     : state.gain < 30 ? 30
                                       : 1;
        break;
    case ResetGain:
        state.gain = 1;
        break;
    case GoDate:
        sampleDate(records[state.selected].jump(state.year));
        break;
    case URL:
        browse();
        break;
    case Older:
        sampleDate(currentTour == 13 ? -800 : currentTour == 14 ? -950 : -1000);
        break;
    case Younger:
        sampleDate(currentTour >= 13 ? 500 : 100);
        break;
    case Variant:
        if (panel == Case && currentTour == 16) {
            state.playing = false;
            for (int j = 1; j <= 6; j++)
                if (gfx.applies((gfx.ridge + j) % 6)) {
                    state.ridgeChoice = (gfx.ridge + j) % 6;
                    break;
                }
        } else if (panel == Case) {
            state.variant = (state.variant + 1) % 3;
            sampleDate(min(state.year, -350));
        } else {
            state.variant = records[state.selected].id == L"tyre";
            sampleDate(-332);
            showSite(byId.at(state.variant ? L"tyre-old" : L"tyre"), false);
        }
        break;
    case Focus:
        if (panel == Site)
            showSite(state.selected);
        else {
            state.camera.x = gx;
            state.camera.y = gy;
            open(Closed);
        }
        break;
    case Section:
        if (panel == Site) {
            gx = records[state.selected].x;
            gy = records[state.selected].y;
        } else {
            gx = state.camera.x;
            gy = state.camera.y;
        }
        open(Point);
        break;
    case Read:
        reading = -1;
        break;
    case PriorPage:
    case NextPage: {
        auto& r = records[state.selected];
        reading = clamp((reading < 0 ? r.closest(state.year) : reading) + (id == NextPage ? 1 : -1), 0,
                        int(r.dates.size()) - 1);
        break;
    }
    }
    state.camera.bound();
}
int under(int* roadPart = nullptr) {
    hint.clear();
    for (auto i = buttons.rbegin(); i != buttons.rend(); ++i)
        if (i->has(mx, my)) {
            if (i->footprint) {
                int index = closestMark();
                if (index < 0)
                    continue;
                return BookEntry + markStop(personMarks[index]).row;
            }
            hint = i->hint;
            if (roadPart)
                *roadPart = i->roadPart;
            return i->action;
        }
    return -1;
}
void down(int x, int y, bool right) {
    // Grab the displayed pose. An outstanding wheel target must not move
    // the map underneath a drag, selection or a new catalogue camera.
    zoomTo = 0;
    mx = x / scale;
    my = y / scale;
    int part = -1;
    int id = under(&part);
    hint.clear();
    if (hidden && my >= H - keyStripHeight())
        return;
    if (mapOpen && id < 0) {
        dismissMaps();
        return;
    }
    if (id >= BookEntry && id < BookEntry + int(directory.all.size()) && (!bookOpen || mx < bookX()) &&
        (panel == Closed || mx > panelX + panelW)) {
        if (panel == Transect && cutArmed)
            id = -1;
        if (panel == Trace) {
            if (gfx.pick(x, y, gx, gy))
                tracePick(gx, gy, id - BookEntry);
            return;
        }
    }
    if (id >= 0) {
        if (part >= 0) {
            PageState dest;
            dest.id = id - BookEntry;
            dest.roadId = part;
            dest.roadPickYear = state.year;
            navigate(dest);
        } else
            action(id);
        return;
    }
    edit = 0;
    invalid = false;
    drag = right ? 2 : 1;
    moved = false;
    ax = px = mx;
    ay = py = my;
}
bool move(int x, int y) {
    mx = x / scale;
    my = y / scale;
    if (drag == 5) {
        cutCursor();
        return true;
    }
    if (drag == 4) {
        bookBar();
        return true;
    }
    if (!drag) {
        int id = under();
        if (id < 0 && !networkPicks.empty()) {
            int road = networkAt(mx, my);
            if (road >= 0) {
                id = RoadArchive + road;
                hoveredRoadYear = state.year;
                if (auto h = directory.hellenicNetwork.find(road); h != directory.hellenicNetwork.end())
                    hint = entryTitle(h->second.article) + L" · " +
                           tr(h->second.overlaps(state.year) ? L"Source period" : L"Cross-period reference");
                else {
                    const auto& segment = directory.network.at(road);
                    hint = tr(roadStatus(segment.first, segment.last, state.year));
                }
            }
        }
        SetCursor(LoadCursor(nullptr, id > 0 ? IDC_HAND : IDC_ARROW));
        if (hot == id)
            return !personMarks.empty() && closestMark() != enlarged;
        hot = id;
        return true;
    }
    if (drag == 3) {
        slider();
        return true;
    }
    if (abs(mx - ax) + abs(my - ay) < 3 && !moved)
        return false;
    moved = true;
    double dx = mx - px, dy = my - py;
    px = mx;
    py = my;
    auto& p = state.camera;
    if (drag == 2) {
        p.heading += dx * .35;
        p.tilt -= dy * .32;
    } else {
        double a = p.heading * Rad, s = p.dist * 2 * gfx.camera.angle / (H * Earth * Rad);
        dy /= max(.3, cos(p.tilt * Rad));
        p.x += (-dx * cos(a) + dy * sin(a)) * s / max(.08, cos(p.y * Rad));
        p.y += (dx * sin(a) + dy * cos(a)) * s;
    }
    p.bound();
    noteMotion();
    if (drag == 1) {
        if (panel == Point) {
            gx = p.x;
            gy = p.y;
            scroll = 0;
        }
        if (panel == Site || panel == Case)
            open(Closed);
    }
    return true;
}
void up(int x, int y) {
    if (drag == 1 || drag == 2)
        endMotion();
    if (drag == 1 && !moved && !(GetKeyState(VK_CONTROL) & 0x8000)) {
        int road = networkAt(x / scale, y / scale);
        if (road >= 0) {
            PageState dest;
            dest.id = directory.roadPage(road);
            dest.roadId = road;
            dest.roadPickYear = state.year;
            navigate(dest);
            drag = 0;
            hint.clear();
            return;
        }
    }
    if (drag == 1 && !moved && gfx.pick(x, y, gx, gy)) {
        if (panel == Transect && cutArmed)
            placeCut(gx, gy);
        else if (panel == Trace)
            tracePick(gx, gy);
        else if ((GetKeyState(VK_CONTROL) & 0x8000) || !bookPick(gx, gy))
            open(Point);
    }
    drag = 0;
    hint.clear();
}
void wheel(int x, int y, double d, bool ease = false) {
    mx = x / scale;
    my = y / scale;
    if (mapOpen) {
        mapPage = clamp(mapPage - (d > 0 ? 1 : -1), 0, mapPages - 1);
        return;
    }
    if (bookOpen && !hidden && mx >= bookX() && mx < bookX() + panelW && my >= panelY && my < H - 112) {
        pageState.scroll = clamp(pageState.scroll - float(d) * 77, 0.f, bookMax);
        return;
    }
    if (panel != Closed && !hidden && mx >= panelX && mx < panelX + panelW && my >= panelY &&
        my < panelY + panelH)
        scroll = clamp(scroll - float(d) * 75, 0.f, maxScroll);
    else {
        const double before = state.camera.dist;
        if (zoomTo)
            state.camera.dist = zoomTo;
        zoom(d);
        zoomTo = 0;
        if (state.camera.dist != before) {
            noteMotion();
            if (ease && !drag) {
                zoomTo = state.camera.dist;
                zoomFrom = before;
                // Give the first frame an immediate response even when
                // multiple deltas arrive before the next vertical blank.
                zoomStart = timeNow() - .012;
                state.camera.dist = before;
            }
        }
    }
    hint.clear();
}
bool rememberLabels() {
    if (!(nameBits || oceanBits))
        return false;
    previousOcean = oceanBits;
    previousNames = nameBits;
    return true;
}
bool hideLabels() {
    if (!rememberLabels())
        return false;
    oceanBits = nameBits = 0;
    hot = 0;
    hint.clear();
    return true;
}
void key(int k, bool ctrl = false) {
    if (zoomTo) {
        state.camera.dist = zoomTo;
        endMotion();
    }
    if (k == 'E' && ctrl && canExportKey()) {
        exportRequested = true;
        return;
    }
    if (k == VK_ESCAPE && toolEscape()) {
        open(Closed);
        return;
    }
    if (toolKeys() && !ctrl && (k == 'T' || k == 'F')) {
        action(k == 'T' ? CutTool : TraceTool);
        return;
    }
    if (directoryKeys() && bookKey(k, ctrl))
        return;
    // Modified letters belong to editing and explicit shortcuts only.
    if (ctrl && !edit && k != VK_ESCAPE)
        return;
    if (mapOpen) {
        if (k == VK_ESCAPE || (mapCloseKey() && k == 'M')) {
            dismissMaps();
            return;
        }
        MapGroups groups{};
        collectMaps(groups);
        if (k == VK_RETURN && !matchedMaps.empty()) {
            action(Layer + matchedMaps.front());
            return;
        }
        if (k == VK_BACK && !mapQuery.empty()) {
            mapQuery.pop_back();
            mapPage = 0;
        }
        if (k == VK_NEXT)
            action(MapLater);
        if (k == VK_PRIOR)
            action(MapEarlier);
        return;
    }
    if (k == 'M' && toolKeys()) {
        action(MapPicker);
        return;
    }
    if (k == VK_ESCAPE) {
        if (hidden)
            hidden = false;
        else if (edit) {
            edit = 0;
            invalid = false;
        } else
            open(Closed);
        return;
    }
    if (editingDial()) {
        if (k == VK_RETURN)
            acceptDial();
        if (k == VK_BACK && !dialDraft.empty()) {
            dialDraft.pop_back();
            dialError = false;
        }
        return;
    }
    if (edit) {
        if (k == VK_RETURN) {
            if (edit == 1)
                accept();
            else
                edit = 0;
        }
        if (k == VK_BACK) {
            auto& s = edit == 1 ? typed : query;
            if (!s.empty())
                s.pop_back();
            invalid = false;
            scroll = 0;
        }
        return;
    }
    if (k == VK_LEFT)
        step(-1);
    if (k == VK_RIGHT)
        step(1);
    if (k == VK_UP)
        action(TiltUp);
    if (k == VK_DOWN)
        action(TiltDown);
    if (k == VK_HOME)
        action(Home);
    if (k == VK_SPACE)
        action(Start);
    if (k == 'C')
        action(Compare);
    if (k == 'R')
        action(RiverVisibility);
    if (k == 'L' && !hideLabels()) {
        nameBits = previousNames;
        oceanBits = previousOcean;
    }
    if (k == 'H')
        hidden = !hidden;
    if (quickMapKey(k))
        action(Layer + k - '1');
    if (k == VK_ADD || k == VK_OEM_PLUS)
        zoom(1);
    if (k == VK_SUBTRACT || k == VK_OEM_MINUS)
        zoom(-1);
}
void character(wchar_t c) {
    if (edit == BookEdit) {
        if (c >= 32 && c != 127 && (bookSelectAll || pageState.query.size() < 100)) {
            if (bookSelectAll) {
                pageState.query.clear();
                bookSelectAll = false;
            }
            pageState.query += c;
            updateSearch();
        }
        return;
    }
    if (editingDial()) {
        // Never turn a negative or fractional entry into a different integer.
        if (c >= 32 && dialDraft.size() < 7) {
            dialDraft.push_back(c);
            dialError = false;
        }
        return;
    }
    if (mapOpen && edit == 3 && c >= 32 && mapQuery.size() < 34) {
        mapQuery.push_back(c);
        mapPage = 0;
        return;
    }
    if (edit == 1) {
        if (c >= '0' && c <= '9' && typed.size() < 5) {
            typed.push_back(c);
            invalid = false;
        }
        if (c == 'B' || c == 'b')
            ce = false;
        if (c == 'C' || c == 'c')
            ce = true;
    }
    if (edit == 2 && c >= 32 && query.size() < 60) {
        query.push_back(c);
        scroll = 0;
    }
}
bool advance(double now, double) {
    bool redraw = stepZoom(now) || animating;
    if (inMotion() && now >= settleAt) {
        endMotion();
        redraw = true;
    }
    animating = false;
    return redraw;
}
