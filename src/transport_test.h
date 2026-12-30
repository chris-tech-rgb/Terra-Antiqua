// Replay pointer input against the real hit table, without touching user settings.
void verifyTransport(fs::path root) {
    fs::create_directories(root);
    ofstream log(root / L"checks.txt");
    auto test = [&](bool ok, const char* msg) {
        log << (ok ? "PASS " : "FAIL ") << msg << endl;
        ensure(ok, msg);
    };

    test(!IsWindowVisible(gfx.hwnd) && transportPreference.empty(), "Isolated renderer");
    transportPreference = root / L"transport-test.txt";
    auto legacy = [&](const char* record) {
        ofstream(transportPreference) << record;
        readTransport(transportPreference);
    };
    legacy("v1 1 0 1");
    test(roadDisplay && !seaTravel && !networkReference && !singleDateRoads, "Ignore former local v1 flag");
    legacy("v2 0 1 1 0 1 1");
    test(!roadDisplay && seaTravel && !networkReference && networkHypotheses && singleDateRoads,
         "Old local flag cannot turn on the whole network");
    legacy("v2 1 0 0 1 0 0");
    test(roadDisplay && !seaTravel && networkReference && !networkHypotheses && !singleDateRoads,
         "Old local flag cannot suppress cross-period lines");
    legacy("v3 1 0 0 1 0 1 0 0");
    test(!showEastern && !showItiner && !showHellenistic, "Migration honours hidden networks");
    legacy("v3 1 0 0 1 0 1 1 1");
    test(showEastern && showItiner && showHellenistic && singleDateRoads && networkReference, "Migrate source layers");
    legacy("v5 1 0 0 0 0 0 0 0 0 1");
    test(modelledRoads && !showEastern && !networkReference, "Terrain links independent of the archive");
    legacy("v4 1 0 0 1 0 0 1 1 1");
    test(!modelledRoads && showEastern && networkReference, "Existing profiles do not enable estimates");
    readTransport(root / L"no-settings");
    test(!roadDisplay && !networkReference && !seaTravel && !singleDateRoads, "Opt-in default");
    using Time = UI::RoadTime;
    for (bool context : {false, true}) {
        auto faint = context ? Time::Reference : Time::Hidden;
        for (bool emphasis : {false, true}) {
            auto single = emphasis ? Time::Single : faint;
            auto status = [&](int a, int b, int y) { return UI::roadTime(a, b, y, emphasis, context); };
            test(status(-312, 0, -313) == faint && status(-312, 0, -312) == single &&
                     status(-312, 0, 334) == single, "Inclusive start only");
            test(status(0, 12, -1) == single && status(0, 12, 12) == single &&
                     status(0, 12, 13) == faint, "Inclusive end only");
            test(status(-200, 250, -201) == faint && status(-200, 250, -200) == Time::Bounded &&
                     status(-200, 250, 250) == Time::Bounded && status(-200, 250, 251) == faint &&
                     status(0, 0, -500) == faint && status(0, 0, 1) == faint, "Independent bounds and gaps");
        }
    }
    test(directory.roadParts.size() == 27 && directory.appia >= 0 && directory.desertRoad >= 0 &&
             directory.voyage >= 0,
         "Inventory");
    auto shot = [&](Str s = L"") {
        frame(s.empty() ? fs::path{} : root / (s + (chinese ? L"-zh.png" : L"-en.png")));
        ensure(!ui.cueOverflow, "Shortcuts clipped");
    };
    auto hit = [&](int id, int side) {
        for (auto b : ui.buttons)
            if (b.action == id && b.h >= 9 &&
                (side == 0 || (side > 0 ? b.x >= ui.bookX() : b.x < ui.panelX + ui.panelW))) {
                int x = int((b.x + .5f * b.w) * ui.scale), y = int((b.y + .5f * b.h) * ui.scale);
                ui.mx = x / ui.scale;
                ui.my = y / ui.scale;
                if (ui.under() == id)
                    return pair{x, y};
            }
        return pair{-1, -1};
    };
    auto click = [&](int id, int side = 0) {
        for (int j = 0; j < 24; ++j) {
            auto [x, y] = hit(id, side);
            if (x >= 0) {
                ui.down(x, y, false);
                ui.up(x, y);
                shot();
                return;
            }
            if (side == 0)
                break;
            ui.wheel(int(((side > 0 ? ui.bookX() : ui.panelX) + ui.panelW / 2) * ui.scale),
                     int(ui.H * .45f * ui.scale), side < 0 && !j ? 16 : -1);
            shot();
        }
        log << "No action " << id << " on article " << ui.pageState.id << " scroll " << (side > 0 ? ui.pageState.scroll : ui.scroll) << endl;
        ensure(false, "Missing transport action");
    };
    for (bool zh : {false, true}) {
        ui.testDpi = zh ? 1.5f : 1.f;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, zh ? 1280 : 1536, zh ? 720 : 864,
                            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) != FALSE,
               "Resize");
        ui.changeLanguage(zh, false);
        ui.open(UI::Closed);
        ui.bookOpen = false;
        ui.pageState = {};
        state.playing = false;

        state.material = 0;
        state.mapValues[State::Roads][0] = 0;
        state.camera = {33.53, 26.02, 245000., 0, 0};
        state.changeYear(-100);
        roadDisplay = seaTravel = networkReference = singleDateRoads = settlementDisplay = false;
        ui.action(UI::NamesAll);
        ui.action(UI::NaturalMenu);
        shot();
        test(!roadDisplay && !seaTravel && !networkReference && ui.visibleRoads.empty() && !ui.shownCalls,
             "Independent of names");
        ui.action(UI::NamesNone);
        // Outer junctions can hide missing middle spans from the isolated-stroke count.
        // Reproduce the Palmyra view on the natural map with the reference roads enabled.
        {
            const auto pose = state.camera;
            const bool march = state.march, hypotheses = networkHypotheses;
            const bool source = showEastern, showModels = modelledRoads;
            roadDisplay = networkReference = networkHypotheses = showEastern = true;
            state.changeYear(-300);
            state.march = false;
            state.camera = {40.461, 34.116, 490000., 0, 0};
            auto groupBy = [&](const Str& name) -> const auto& {
                return directory.hellenicGroups.at(directory.find(L"road-east-" + name));
            };
            for (const Str& name : vector<Str>{L"mes-desert-dura", L"mes-qaara", L"mes-apamea"}) {
                const auto& approach = groupBy(name);
                const auto& link = groupBy(L"geo-" + name);
                const auto& path = directory.hellenicNetwork.at(link.firstId).points;
                test(link.modelled() && !link.first && !link.last && approach.count == 2 &&
                     directory.hellenicNetwork.at(approach.firstId).points.back() == path.front() &&
                     directory.hellenicNetwork.at(approach.firstId + 1).points.front() == path.back(),
                     "Palmyra model meets both inner ends of the source study");
            }
            for (bool enabled : {false, true}) {
                modelledRoads = enabled;
                shot();
                shot(enabled ? L"palmyra-models" : L"palmyra-reference");
                auto visible = [&](int id) {
                    return any_of(ui.networkPicks.begin(), ui.networkPicks.end(),
                                  [id](const auto& edge) { return edge.id == id; });
                };
                for (const Str& name : vector<Str>{L"mes-desert-dura", L"mes-qaara"}) {
                    int first = groupBy(name).firstId;
                    test(state.year == -300 && visible(first) && visible(first + 1) &&
                         visible(groupBy(L"geo-" + name).firstId) == enabled,
                         "Palmyra inner link follows its switch with both approaches in view");
                }
                test(visible(groupBy(L"geo-mes-qaara-south").firstId) == enabled,
                     "Southern water comparison remains separate");
            }
            state.camera = pose;
            state.march = march;
            state.changeYear(-100);
            modelledRoads = showModels;
            showEastern = source;
            networkHypotheses = hypotheses;
            roadDisplay = networkReference = false;
        }
        ui.open(UI::Names);
        shot();
        click(UI::OverlayTab);
        click(UI::RoadSwitch, -1);
        test(roadDisplay && !settlementDisplay && !seaTravel, "Road switch");
        click(UI::ReferenceGrid, -1);
        click(UI::SeaTravelSwitch, -1);
        shot(L"layers");
        roadDisplay = seaTravel = networkReference = false;
        readTransport(transportPreference);
        test(roadDisplay && seaTravel && networkReference && !singleDateRoads, "Separate saved choices");
        click(UI::ReferenceGrid, -1);
        click(UI::SeaTravelSwitch, -1);
        click(UI::RoadSwitch, -1);
        ui.open(UI::Closed);
        shot();
        test(ui.visibleRoads.empty() && !networkReference && !seaTravel && !roadDisplay, "All three off");
        click(UI::MapPicker);
        shot(L"families");
        click(UI::MapSearch);
        for (auto c : tr(L"Roads"))
            ui.character(c);
        shot(L"picker");
        click(UI::Layer + State::Roads);
        test(!ui.mapOpen && state.material == State::Roads && state.year == -100 &&
                 abs(state.camera.x - 33.53) < .001 && !roadDisplay,
             "Dedicated road mode");
        auto parts = [&](int y, int want, Str file = L"") {
            state.changeYear(y);
            shot(file);
            log << y << " CE  visible " << ui.visibleRoads.size() << ":";
            for (int n : ui.visibleRoads)
                log << " " << n;
            log << endl;
            test(int(ui.visibleRoads.size()) == want, "Road time filter");
        };
        ui.hidden = true;
        shot(L"plain");
        test(ui.visibleRoads.size() == 11 && hit(UI::BookEntry + directory.desertRoad, 0).first < 0,
             "Hidden controls preserve the road map");
        ui.hidden = false;
        parts(-201, 0);
        parts(-100, 11, L"early");
        parts(10, 9, L"gap");
        parts(150, 12, L"late");
        parts(251, 0, L"outside");
        click(UI::ReferenceGrid);
        parts(-201, 14, L"reference-before");
        parts(-100, 14, L"reference-early");
        parts(10, 14);
        parts(150, 14, L"reference-late");
        parts(251, 14, L"reference-after");
        click(UI::BookEntry + directory.desertRoad);
        test(ui.bookOpen && ui.pageState.roadId > 0 && ui.pageState.roadPickYear == 251,
             "Out-of-period example opens its own dates");
        shot(L"outside-detail");
        ui.bookOpen = false;
        click(UI::ReferenceGrid);
        parts(251, 0);
        parts(150, 12);
        click(UI::DialUp);
        shot(L"secure");
        test(state.documentedRoadsOnly() && ui.visibleRoads == vector<int>{1813}, "Location filter");
        click(UI::DialDown);
        test(!state.documentedRoadsOnly() && ui.visibleRoads.size() == 12, "Restore all grades");
        ui.open(UI::Key);
        shot(L"key");
        ui.open(UI::Closed);
        shot();
        click(UI::BookEntry + directory.desertRoad);
        test(ui.pageState.id == directory.desertRoad && ui.bookOpen, "Road article");
        shot(L"article");
        state.play();
        click(UI::BookTravel, 1);
        test(!state.playing && state.year == -100, "Earlier action");
        Pose start = state.camera;
        click(UI::BookTravelLater, 1);
        test(state.year == 150 && state.camera.x == start.x && state.camera.y == start.y &&
                 state.camera.dist == start.dist,
             "Same view later");
        shot(L"action");
        ui.bookOpen = false;
        state.camera = {33.06, 25.954, 43000., 0, 0};
        state.changeYear(-100);
        shot(L"west-before");
        state.changeYear(150);
        shot(L"west-after");
        state.camera = start;
        ui.action(UI::Layer);
        shot();
        test(ui.visibleRoads.empty() && !roadDisplay, "Other maps keep saved choice");
        ui.bookArticle(directory.appia);
        shot();
        click(UI::BookTravelLater, 1);
        test(state.year == 334 && networkReference && singleDateRoads && roadDisplay, "Itinerary witness");
        ui.bookOpen = false;
        parts(-313, 13);
        parts(-312, 13);
        parts(334, 13, L"appia");
        settlementDisplay = true;
        shot(L"witness");
        settlementDisplay = false;
        exportPng(root / (zh ? L"export-appia-zh.png" : L"export-appia-en.png"));
        ui.open(UI::Names);
        shot();
        click(UI::OverlayTab);
        click(UI::SingleDate, -1);
        shot(L"shared-options");
        ui.open(UI::Closed);
        test(!singleDateRoads && networkReference, "Overlay switch demotes single limits");
        parts(334, 13, L"appia-reference");
        test(any_of(ui.buttons.begin(), ui.buttons.end(), [](auto& b) { return b.roadPart == 14090; }),
             "Faint single-limit road retains its source hit");
        click(UI::BookEntry + directory.appia);
        test(ui.bookOpen && ui.pageState.roadId > 0 && ui.pageState.roadPickYear == 334,
             "Faint road opens its own source record");
        ui.bookOpen = false;
        ui.action(UI::ReferenceGrid);
        parts(334, 0);
        test(none_of(ui.buttons.begin(), ui.buttons.end(), [](auto& b) { return b.roadPart >= 0; }),
             "No hidden example hits");
        ui.action(UI::SingleDate);
        parts(-313, 0);
        parts(-312, 4);
        parts(334, 4, L"dated");
        settlementDisplay = true;
        auto seen = [&](Str key) {
            int i = directory.find(key);
            return find(ui.shownSites.begin(), ui.shownSites.end(), i) != ui.shownSites.end();
        };
        shot(L"towns");
        test(seen(L"settlement-rome") && seen(L"settlement-tarracina") && seen(L"settlement-capua"),
             "City witnesses after 300 CE");
        state.changeYear(500);
        shot();
        test(seen(L"settlement-rome"), "Continued occupation");
        state.camera = start;
        state.changeYear(350);
        shot();
        test(seen(L"settlement-coptos") && ui.visibleRoads.empty(), "Town independent of itinerary window");
        settlementDisplay = false;
        ui.action(UI::RoadSwitch);
        ui.bookArticle(directory.voyage);
        shot();
        click(UI::BookTravel, 1);
        test(seaTravel && !roadDisplay && !settlementDisplay && state.year == 57, "Only the voyage activated");
        shot(L"calls");
        int readable = 0;
        for (auto& control : ui.buttons)
            if (control.action == UI::BookEntry + directory.voyage && control.w == 22 &&
                control.x + 22 < ui.bookX() - 110)
                ++readable;
        test(readable == 5, "Calls clear the open book");
        ui.bookOpen = false;
        shot(L"sea");
        test(ui.shownCalls == 5 && ui.visibleRoads.empty(), "Five calls");
        auto voyageView = state.camera;
        test(ui.courseEdges > 0, "Offshore course drawn");
        auto pick = [&](bool caption) {
            for (auto b : ui.buttons) {
                if (caption ? b.action != UI::VoyageFocus + ui.voyages.front().colour
                            : b.action != UI::BookEntry + directory.voyage || b.w != 10)
                    continue;
                int x = int((b.x + b.w * .5) * ui.scale), y = int((b.y + b.h * .5) * ui.scale);
                ui.mx = x / ui.scale;
                ui.my = y / ui.scale;
                if (ui.under() != b.action)
                    continue;
                ui.down(x, y, false);
                ui.up(x, y);
                shot();
                return ui.bookOpen && ui.pageState.id == directory.voyage;
            }
            return false;
        };
        test(pick(true), "Illustrative key opens itinerary");
        ui.bookOpen = false;
        shot();
        test(pick(false), "Line opens itinerary");
        ui.bookOpen = false;
        shot();
        for (int mode : {1, 2, 18, 0}) {
            ui.action(UI::Layer + mode);
            shot();
            test(ui.courseEdges > 0 && ui.shownCalls == 5 && state.year == 57, "Course survives map change");
        }
        ui.open(UI::Key);
        shot(L"sail-key");
        ui.open(UI::Closed);
        state.camera = {27.38, 36.785, 135000., 0, 0};
        shot(L"cape");
        state.camera = {32.86, 34.77, 400000., 0, 0};
        shot(L"passage");
        state.camera = voyageView;
        shot();
        auto numbered = std::find_if(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) {
            return b.action == UI::BookEntry + directory.voyage && b.w == 22;
        });
        ensure(numbered != ui.buttons.end(), "Call not clickable");
        int x = int((numbered->x + 11) * ui.scale), y = int((numbered->y + 11) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
        shot();
        test(ui.bookOpen && ui.pageState.id == directory.voyage, "Call opens source");
        const float at = ui.pageState.scroll;
        for (int y : {49, 50, 60, 61}) {
            state.changeYear(y);
            shot();
            test(bool(ui.courseEdges) == (y == 50 || y == 60) &&
                     ui.shownCalls == ((y == 50 || y == 60) ? 5 : 0) && ui.pageState.id == directory.voyage &&
                     ui.pageState.scroll == at,
                 "Window and static article");
        }
        ui.bookOpen = false;
        state.changeYear(57);
        shot();
        exportPng(root / (zh ? L"voyage-zh.png" : L"voyage-en.png"));
        if (!zh) {
            auto sample = [&](Pose camera, bool fixed) {
                state.camera = camera;
                shot();
                gfx.probeCoverage = true;
                gfx.draw(ui.shift());
                check(gfx.canvas->EndDraw(), "Water mask");
                auto colors = gfx.readback(false);
                gfx.probeCoverage = false;
                check(gfx.chain->Present(1, 0), "Water samples");
                int checked = 0, unexpected = 0, badPixel = 0, off = 0;
                for (auto& leg : UI::sailingLegs()) {
                    for (auto [x, y] : UI::courseSamples(leg, 30)) {
                        float u, v;
                        if (!gfx.camera.project(x, y, 0, u, v))
                            continue;
                        int wet;
                        gfx.heightAt(x, y, -1, &wet);
                        if (wet != 1) {
                            if (!unexpected)
                                log << "land near " << x << "," << y << endl;
                            ++unexpected;
                        }
                        if (fixed) {
                            auto surface = gfx.sectionSample(x, y);
                            if (!surface.water || surface.src != 2) {
                                if (!off)
                                    log << "section mismatch " << x << "," << y << ",src " << surface.src
                                        << endl;
                                ++off;
                            }
                        }
                        int pixel = colors[int(v) * gfx.width + int(u)];
                        if (((pixel >> 8) & 255) < 128) {
                            if (!badPixel)
                                log << "visible coast " << x << "," << y << endl;
                            ++badPixel;
                        }
                        ++checked;
                    }
                }
                log << "water probe " << camera.x << " " << camera.y << " " << camera.dist << " checked "
                    << checked << " non-marine " << unexpected << " non-marine section " << off
                    << " land pixels " << badPixel << endl;
                test(checked > 0 && !off && !unexpected, "Sampled marine course");
                if (camera.dist < 300000)
                    test(!badPixel, "Near view sea mask");
            };
            for (auto& call : Gazetteer::calls)
                sample({call.x, call.y, 132000., 0, 0}, false);
            sample({27.44, 36.79, 90000., 0, 0}, false);
            sample({32.64, 34.69, 270000., 0, 0}, false);
            sample({33.35, 36.35, 1550000., 0, 0}, true);
        }
        ui.action(UI::SeaTravelSwitch);
        shot();
        test(!ui.shownCalls && !ui.courseEdges && hit(UI::BookEntry + directory.voyage, 0).first < 0,
             "Hidden calls have no hit");
        ui.bookOpen = false;
        ui.open(UI::Closed);
        state.material = State::Roads;
        state.changeYear(150);
        state.camera = {19., 40., 3500000., 0, 0};
        roadDisplay = networkReference = networkHypotheses = singleDateRoads = false;
        shot(L"bounded");
        log << "Inventory " << directory.network.size() << " error " << directory.roadFileError << " bounded "
            << ui.roadTally[0] << endl;
        test(directory.network.size() == 14740 && !directory.roadFileError &&
                 !directory.network.contains(14768) && !directory.network.contains(14769),
             "Road source inventory");
        test(!ui.roadTally[1] && !ui.roadTally[2] && !ui.roadTally[3],
             "No undated or open comparison by default");
        click(UI::ReferenceGrid);
        shot(L"network-reference");
        const auto pale = ui.roadTally;
        test(!pale[1] && pale[2] > 500 && !pale[3], "Single limits share the reference layer");
        click(UI::SingleDate);
        shot(L"network");
        test(pale[0] == ui.roadTally[0] && pale[2] == ui.roadTally[1] + ui.roadTally[2],
             "Single-limit emphasis changes style without changing coverage");
        log << "Visible network " << ui.roadTally[0] << " two dates, " << ui.roadTally[1] << " open, "
            << ui.roadTally[2] << " comparison, " << ui.networkPicks.size() << " edges" << endl;
        test(ui.roadTally[1] > 0 && ui.roadTally[2] > 500 && !ui.roadTally[3],
             "Separate reference and single-bound comparisons");
        ui.open(UI::Names);
        shot();
        click(UI::OverlayTab);
        click(UI::SpeculativeGrid, -1);
        shot(L"options");
        test(ui.roadTally[3] > 0, "Separate hypothesis switch");
        readTransport(transportPreference);
        test(networkHypotheses && networkReference && singleDateRoads, "Saved network switches");
        ui.open(UI::Closed);
        state.camera = {12.1, 42.4, 950000., 0, 0};
        shot(L"italy");
        ui.open(UI::Key);
        shot(L"road-symbols");
        ui.open(UI::Closed);
        shot();
        bool selected = false;
        for (auto line : ui.networkPicks) {
            float x = (line.x + line.u) * .5f, y = (line.y + line.v) * .5f;
            if (x < ui.W * .24 || x > ui.W * .68 || y < ui.H * .32 || y > ui.H * .63)
                continue;
            ui.mx = x;
            ui.my = y;
            if (ui.under() > 0)
                continue;
            int mx = int(x * ui.scale), my = int(y * ui.scale);
            int segment = ui.networkAt(mx / ui.scale, my / ui.scale);
            if (segment < 0)
                continue;
            ui.down(mx, my, false);
            ui.up(mx, my);
            selected =
                ui.bookOpen && ui.pageState.id == directory.roadPage(segment) && ui.pageState.roadId == segment;
            if (selected)
                break;
        }
        test(selected, "Inspect displayed network segment");
        shot(L"segment");
        test(ui.pageState.roadPickYear == 150 && !ui.roadFocus.empty(), "Selected road and year");
        int previous = ui.pageState.roadId;
        state.changeYear(-500);
        shot();
        test(ui.pageState.roadId == previous && ui.pageState.roadPickYear == 150,
             "Segment stays readable across time");
        ui.bookOpen = false;
        state.changeYear(150);
        state.camera = {11.3488, 33.2559, 132000, 0, 0};
        shot(L"coast");
        test(ui.waterOverlap, "Water overlap shown with pale dots");
        test(any_of(ui.networkPicks.begin(), ui.networkPicks.end(), [](auto& line) { return line.id == 1702; }),
             "Conjecture near coastal lagoons");
        click(UI::DialUp);
        test(
            none_of(ui.networkPicks.begin(), ui.networkPicks.end(), [](auto& line) { return line.id == 1702; }),
            "Location filter hides conjecture");
        click(UI::DialDown);
        state.camera = {32.9, 31.12, 185000, 0, 0};
        shot(L"lagoons");
        state.camera = {14.7, 42.15, 1850000, 0, 0};
        exportPng(root / (zh ? L"export-network-zh.png" : L"export-network-en.png"));
        if (!zh) {
            for (int k = 0; k < 3; ++k) {
                networkReference = k > 0;
                settlementDisplay = k > 1;
                state.camera = {17., 40., 3500000., 0, 0};
                shot();
                shot();
                vector<double> ms;
                for (int i = 0; i < 24; ++i) {
                    state.camera.x = 17. + .1 * i;
                    double t = timeNow();
                    shot();
                    ms.push_back(1000 * (timeNow() - t));
                }
                sort(ms.begin(), ms.end());
                log << "Frame ms " << k << " median " << ms[12] << " p95 " << ms[22] << " peak " << ms.back()
                    << endl;
            }
        }
        state.material = 0;
        networkReference = networkHypotheses = singleDateRoads = settlementDisplay = false;
        shot();
        test(ui.networkPicks.empty(), "No stale road hits");
        state.material = State::Roads;
        shot();
        click(UI::ReferenceGrid);
        click(UI::MapReset);
        test(!networkReference && !singleDateRoads && !networkHypotheses, "Restore date defaults");
        ui.open(UI::Closed);
        ui.bookOpen = false;
        test(directory.hellenicGroups.at(directory.hellenicIndex).count == 58 &&
             count_if(directory.hellenicGroups.begin(), directory.hellenicGroups.end(),
                      [](auto& item){return !item.second.eastern;}) == 37, "Hellenistic inventory");
        if (showEastern) ui.action(UI::EasternLayer);
        ui.action(UI::ItinerLayer);
        readTransport(transportPreference);
        test(!showItiner && showHellenistic && !showEastern, "Independent road choices persist");
        for (const auto& [article, group] : directory.hellenicGroups) {
            if (group.eastern || article == directory.hellenicIndex) continue;
            networkReference = false;
            ui.bookArticle(article);
            shot();
            click(UI::BookTravel, 1);
            set<int> hits;
            for (const auto& e : ui.networkPicks)
                if (directory.roadPage(e.id) == article) hits.insert(e.id);
            log << "Hellenistic " << article << " " << state.year << " " << hits.size() << "/" << group.count << endl;
            test(state.year == group.first && int(hits.size()) == group.count, "Every mapped passage can be inspected");
            if (article == directory.hellenicIndex + 1) {
                shot(L"hellenistic-source");
                bool picked = false;
                for (auto edge : ui.networkPicks) {
                    if (!hits.count(edge.id)) continue;
                    const int mx = int((edge.x + edge.u) * .5f * ui.scale);
                    const int my = int((edge.y + edge.v) * .5f * ui.scale);
                    ui.move(mx, my);
                    if (ui.under() > 0 || ui.networkAt(mx / ui.scale, my / ui.scale) != edge.id) continue;
                    ui.down(mx, my, false);
                    ui.up(mx, my);
                    picked = ui.pageState.id == article && ui.pageState.roadId == edge.id;
                    break;
                }
                test(picked, "A Hellenistic segment opens the matching text");
                ui.move(0,0);
                state.changeYear(150);
                shot();
                test(ui.networkPicks.empty() && !ui.hellenicVisible, "No Hellenistic traces outside dates by default");
                click(UI::BookTravelLater, 1);
                shot(L"hellenistic-context");
                test(state.year == 150 && ui.hellenicVisible, "Reference preserves the current year");
                ui.action(UI::HellenicLayer);
                shot();
                test(!showHellenistic && !ui.hellenicVisible && ui.networkPicks.empty(), "Hide both collections");
            }
        }
        ui.bookArticle(directory.hellenicIndex);
        shot();
        click(UI::BookTravel, 1);
        shot(L"hellenistic-overview");
        ui.open(UI::Key);
        shot(L"hellenistic-key");
        ui.open(UI::Closed);
        shot();
        test(ui.hellenicVisible && networkReference, "Hellenistic overview");
        ui.action(UI::HellenicLayer);
        auto connected = [&](const Str& from, const Str& to) {
            int a = directory.find(from), b = directory.find(to);
            if (a < 0 || b < 0) return false;
            auto contains = [&](int u, int v) {
                const auto& links = directory.all[u].related;
                return find(links.begin(), links.end(), v) != links.end();
            };
            return contains(a,b) && contains(b,a);
        };
        test(connected(L"road-east-mes-arbela-plain",L"feature-journey-874478") &&
             connected(L"road-east-mes-arbela-plain",L"feature-journey-874341") &&
             connected(L"road-east-mes-arbela-babylon",L"feature-journey-893951") &&
             connected(L"feature-greater-zab",L"feature-journey-874341") &&
             connected(L"feature-greater-zab",L"place-xenophon-zapatas") &&
             connected(L"road-east-mes-larissa",L"place-xenophon-zapatas"),
             "Road, river and named stop links work in both directions");
        for (const auto& [from,to] : vector<pair<Str,Str>>{
            {L"road-east-mes-sippar",L"feature-sippar"}, {L"road-east-mes-sippar",L"hydro-175140"},
            {L"road-east-mes-arbela-babylon",L"hydro-175140"}, {L"road-east-ir-fars-joreh",L"hydro-15360"},
            {L"road-east-ir-fars-joreh",L"feature-joreh"}, {L"road-east-ir-fars-joreh",L"feature-bid-zard"},
            {L"road-east-ir-fars-joreh",L"feature-kazerun"}, {L"road-east-ir-hidali",L"feature-hidali"},
            {L"road-east-ir-hidali",L"feature-behbahan"}, {L"road-east-ir-hidali",L"feature-ramhormoz"},
            {L"road-east-ir-mamasani",L"feature-jenjan"}, {L"road-east-ir-mamasani",L"feature-fahlian"},
            {L"road-east-ir-kur",L"feature-mamasani"}, {L"road-east-ir-kur",L"feature-tal-malyan"},
            {L"road-east-ir-kur",L"feature-fars-kor"}, {L"feature-besechana",L"feature-ramadi"},
            {L"road-east-ca-upper-tigris",L"feature-tp-arsinia"},
            {L"road-east-ca-upper-tigris",L"feature-tp-coissa"},
            {L"road-east-ca-upper-tigris",L"feature-tp-corvilu"},
            {L"road-east-ca-upper-tigris",L"feature-tp-colchis"},
            {L"road-east-ca-tomisa",L"feature-tp-tomisa"},
            {L"road-east-ca-tomisa",L"feature-tp-habib"},
            {L"road-east-ca-upper-tigris",L"hydro-14682"},
            {L"road-east-lv-hermus",L"hydro-14677"}, {L"road-east-lv-ascania",L"hydro-1342"},
            {L"road-east-lv-hermus",L"feature-tp-granicus"}, {L"road-east-lv-hermus",L"feature-lydian-hermus"},
            {L"road-east-ca-edessa",L"feature-tp-edessa"}, {L"road-east-ca-dascusa",L"feature-tp-dascusa"},
            {L"road-east-ca-melitene",L"feature-tp-samosata"},
            {L"feature-besechana",L"feature-misiche"}}) {
            const int target = directory.find(to);
            ui.bookArticle(directory.find(from));
            shot();
            test(target >= 0 && connected(from,to), "Locality and source article are linked both ways");
            const int date = state.year;
            click(UI::BookEntry+target,1);
            test(ui.pageState.id == target && state.year == date, "Route stops open without changing map year");
            if (to == L"feature-hidali" || to == L"feature-tp-arsinia" || to == L"feature-tp-colchis" ||
                to == L"feature-tp-coissa" || to == L"feature-tp-corvilu" || to == L"feature-tp-tomisa") {
                shot(to == L"feature-hidali" ? L"hidali" : to);
                test(!directory.all[target].hasLocator() && hit(UI::BookLocate,1).first < 0,
                     "Disputed location has no unverified point");
            } else {
                click(UI::BookLocate,1);
                test(state.year == date, "Locate does not set a journey date");
                if (to.starts_with(L"feature-"))
                    test(ui.locatorDrawn && ui.locatedSite == target, "Independent locality can be located");
                if (int index=ui.waterInset(to); index>=0) {
                    shot(to);
                    test(gfx.lakeOccurrence && gfx.lakeRaster == index && ui.lakeHeight>100 &&
                         ui.lakeOffset+ui.lakeHeight <= ui.pageState.scroll+ui.bookView+1,
                         "Basin has the correct modern comparison");
                } else if (to == L"feature-jenjan" || to == L"feature-tal-malyan")
                    shot(to);
            }
        }
        for (const auto& [a,b] : vector<pair<Str,Str>>{
            {L"mes-babylon-crossing",L"mes-babylon-procession"},
            {L"mes-merkes-east",L"mes-merkes-temple"},
            {L"mes-edessa",L"mes-harran"},{L"mes-harran",L"mes-singara"},
            {L"mes-kalhu-quwair",L"mes-kalhu-gates"},
            {L"mes-nineveh-halahhi",L"mes-nineveh-billa"},
            {L"ir-fars-kavar",L"ir-fars-zanjiran"},
            {L"ir-tamukkan-mian",L"gt-arzan"},
            {L"ir-neka-sari",L"up-neka"},
            {L"ir-shamshir",L"ir-tagae"}}) {
            test(connected(L"road-east-"+a,L"road-east-"+b),"Regional branch back-links");
        }
        test(connected(L"road-east-mes-merkes-temple",L"feature-merkes") &&
             connected(L"road-east-mes-harran",L"feature-osr-carrhae"), "Branch locality links");
        int sections = 0, groups = 0, legs = 0, models = 0;
        for (const auto& [article, group] : directory.hellenicGroups) {
            if (!group.eastern) continue;
            networkReference = false;
            state.changeYear(-331);
            ui.bookArticle(article);
            shot();
            click(UI::BookTravel, 1);
            if (group.isItinerary()) {
                const set<int> members(group.passages.begin(),group.passages.end());
                const auto visible = [&]() {
                    set<int> seen;
                    for (const auto& edge : ui.networkPicks)
                        if (members.count(directory.roadPage(edge.id))) seen.insert(edge.id);
                    return int(seen.size());
                };
                test(group.first == 1 && group.last == 14 && members.size() == 23 &&
                     members.size() == group.passages.size() && group.count == 29 &&
                     state.year == 1 && visible() == group.count && !networkReference,
                     "One source, distinct sections, all strokes in the document window");
                for (int child : members) {
                    const auto& part = directory.hellenicGroups.at(child);
                    test(part.sourceItinerary == article && part.first == group.first && part.last == group.last &&
                         !part.sourceSection.empty() && connected(directory.all[article].key,directory.all[child].key),
                         "Bidirectional section link and matching date");
                }
                shot(L"stations");
                for (int year : {-1,1,14,15}) {
                    state.changeYear(year);
                    shot();
                    test(visible() == (year == 1 || year == 14 ? group.count : 0),
                         "All passages follow the same date boundaries without a year zero");
                }
                click(UI::BookTravelLater,1);
                test(state.year == 15 && networkReference && visible() == group.count, "Keep year and compare all sections");
                shot(L"stations-reference");
                click(UI::BookEntry + group.passages[10],1);
                test(ui.pageState.id == directory.find(L"road-east-ir-stations-media") && state.year == 15,
                     "Scroll to the Upper Media passage without retiming the map");
                click(UI::BookTravel,1);
                shot(L"stations-media");
                click(UI::BookEntry + article,1);
                test(ui.pageState.id == article && state.year == 1, "Read back from the passage to the source");
                ui.bookArticle(directory.easternIndex);
                shot();
                click(UI::BookEntry + article,1);
                test(ui.pageState.id == article, "Source collection is discoverable at the Eastern roads index");
                continue;
            }
            if (article == directory.modelIndex) {
                test(modelledRoads && !networkReference && state.year == -331 && ui.easternVisible,
                     "Model index preserves year and reference filter");
                test(models == group.count && models > 0, "Every model is listed once");
                shot(L"model-index");
                ui.action(UI::ModelLayer);
                continue;
            }
            if (group.kind.empty()) {
                test(showEastern && networkReference && state.year == -331 && ui.easternVisible, "All periods frame");
                shot(L"eastern-" + to_wstring(sections++));
                continue;
            }
            ++groups;
            const auto& key = directory.all[article].key;
            // Sample the active surface, including dated patches, at the study
            // entry year and camera. This is distinct from the unfiltered earth.u8.
            if (!zh) {
                for (int leg=0; leg<group.count; ++leg) {
                    const auto& path = directory.hellenicNetwork.at(group.firstId+leg);
                    int count=0,sea=0,lake=0,screened=0,run=0,longest=0,stretches=0;
                    double firstX=0,firstY=0,lastX=0,lastY=0;
                    auto sample = [&](double x, double y) {
                        int wet = 0;
                        gfx.heightAt(x,y,-1,&wet);
                        const auto flag = gfx.wet[globalBox.index(x,y,14400,7200)];
                        if (!wet && (flag == 3 || flag == 5)) ++screened;
                        if (wet) {
                            if (!run) ++stretches;
                            if (!sea && !lake) { firstX=x; firstY=y; }
                            lastX=x; lastY=y;
                            ++run;
                            longest=max(longest,run);
                        } else run=0;
                        ++count;
                        if (wet == 1) ++sea;
                        if (wet == 2) ++lake;
                    };
                    for (size_t j=1;j<path.points.size();++j) {
                        auto [x,y]=path.points[j-1];
                        auto [u,v]=path.points[j];
                        const int n=max(1,int(ceil(hypot(u-x,v-y)*560)));
                        for (int k=0;k<n;++k) sample(lerp(x,u,double(k)/n),lerp(y,v,double(k)/n));
                    }
                    sample(path.points.back().first,path.points.back().second);
                    string id;
                    for (wchar_t c : key) {
                        ensure(c <= 127, "ASCII study key");
                        id += static_cast<char>(c);
                    }
                    log << "Surface " << id << ' ' << leg << ' ' << state.year << ' ' << count << ' '
                        << sea << ' ' << lake << ' ' << screened << ' ' << longest << ' ' << stretches
                        << ' ' << firstX << ' ' << firstY << ' ' << lastX << ' ' << lastY << endl;
                    if (key == L"road-east-mes-narmalcha" && !leg)
                        test(screened > 0 && !lake && !sea, "Reservoir excluded on globe, still present on modern inset");
                }
            }
            if (key == L"road-east-ca-melitene" || key == L"road-east-ca-dascusa" ||
                key == L"road-east-ca-tomisa" || key == L"road-east-ca-euphrates-bank") {
                test(connected(key,L"settlement-pleiades-629040"), "Roman junction and road link both ways");
                shot(key);
            }
            if (key == L"road-east-mes-arbela-babylon") shot(L"alexander-babylon");
            if (key == L"road-east-gt-meyran") shot(L"persian-gates-north");
            if (key == L"road-east-gt-layleh") shot(L"persian-gates-south");
            if (key == L"road-east-cas-lowland") shot(L"darband");
            if (key == L"road-east-eg-sikait") shot(L"sikait");
            if (key == L"road-east-sinai-horus") shot(L"sinai");
            if (key == L"road-east-mes-hatra-ashur") shot(L"hatra");
            if (key == L"road-east-mes-nineveh-billa") shot(L"nineveh");
            if (key == L"road-east-mes-kalhu-gates") shot(L"kalhu");
            if (key == L"road-east-mes-ashur-isdere") shot(L"ashur");
            if (key == L"road-east-mes-babylon-procession") shot(L"babylon-way");
            if (key == L"road-east-mes-babylon-bridge") shot(L"babylon-bridge");
            if (key == L"road-east-mes-kalhu-quwair" || key == L"road-east-mes-balawat-kilizu") {
                test(ui.shownRiverContext==1u && group.count==2,"Zab crossing remains open");
            }
            if (key == L"road-east-mes-babylon-crossing") {
                const auto& way=directory.hellenicGroups.at(directory.find(L"road-east-mes-babylon-procession"));
                const auto& gap=directory.hellenicNetwork.at(group.firstId).points;
                test(way.count==2 && group.count==1 && group.kind==L"Reconstructed corridor" &&
                     directory.hellenicNetwork.at(way.firstId).points.back()==gap.front() &&
                     directory.hellenicNetwork.at(way.firstId+1).points.front()==gap.back(),
                     "Bridge hypothesis fits both ends of the lost surface");
            }
            for (const wchar_t* tail : {L"mes-babylon-crossing",L"mes-babylon-east",L"mes-merkes-temple",L"mes-merkes-east",
                    L"mes-nineveh-tarbisu",L"mes-kalhu-quwair",L"mes-balawat-kilizu",L"mes-arbela-trpa",L"mes-harran",
                    L"ir-susa-zal",L"ir-fars-zanjiran",L"ir-tamukkan-mian",L"ir-tamukkan-zenian",L"ir-shamshir",
                    L"ir-tagae",L"ir-sarakhs",L"ir-firuzkuh",L"ir-neka-sari",L"ir-kashaf-east",
                    L"mes-hatra-northwest-forks",L"mes-hatra-ashur-foietta",L"mes-hatra-saadya",L"ir-malamir",
                    L"ir-karun-uplands",L"ir-ardal-farsan",L"ir-chaharmahal",L"ir-borujen",L"ir-izadkhast",
                    L"ir-kabas",L"ir-ray-gachin",L"ir-gachin-qom",L"ir-dasht-avenues",L"ir-gorgan-lane",
                    L"ir-kharabeh-causeways"}) {
                if (key == Str(L"road-east-")+tail) shot(tail);
            }
            for (const wchar_t* branch : {
                    L"mes-karsi-gorge",L"mes-afar-abu-marya",L"mes-afar-foothills",L"mes-gaulat-singara",
                    L"mes-gaulat-afar",L"mes-abrat-forks",L"mes-sinu-vicat",L"mes-merkes-upper",
                    L"mes-merkes-flanks",L"mes-merkes-south",L"mes-merkes-east-block",L"ir-qom-kashan",
                    L"ir-qom-khorheh",L"ir-delijan",L"ir-median-north",L"ir-qazvin-ray",L"ir-abhar-zanjan",
                    L"ir-gamarga",L"ir-gabiene-desert",L"ir-gangush-south",L"ir-gangush-west",L"ir-gangush-east",
                    L"ir-gangush-northwest",L"ir-gangush-southwest",L"ir-taq-shahrud",L"ir-taq-west",
                    L"ir-choga-kal",L"ir-shami",L"ir-tisiyun",L"ir-iveh",L"ir-dalgan",L"ir-jaz-north"}) {
                if (key != Str(L"road-east-")+branch) continue;
                shot(branch);
                if (key.starts_with(L"road-east-mes-merkes-") || key.starts_with(L"road-east-ir-gangush-")) {
                    const float back = ui.pageState.scroll;
                    ui.pageState.scroll = clamp(ui.branchPlanOffset-4.f,0.f,ui.bookMax);
                    shot(Str(branch)+L"-plan");
                    test(ui.branchPlanOffset >= ui.pageState.scroll && ui.branchPlanOffset <
                         ui.pageState.scroll+ui.bookView-100, "Neighbourhood inset in view");
                    ui.pageState.scroll = back;
                    shot();
                }
            }
            if (key == L"road-east-mes-huwaish") shot(L"huwaish");
            if (key == L"road-east-ir-rumeshkan") shot(L"zaqeh");
            if (key == L"road-east-ir-fars-mashhad") shot(L"fars");
            if (key == L"road-east-ir-ganjnameh") shot(L"ganjnameh");
            if (key == L"road-east-ir-hidali") shot(L"hidali-way");
            if (key == L"road-east-ir-mamasani") shot(L"mamasani");
            if (key == L"road-east-ir-gorgan-axis") shot(L"gorgan");
            if (key == L"road-east-ir-gorgan-hollows") shot(L"gorgan-tracks");
            if (key == L"road-east-ir-gabiene") shot(L"gabiene");
            if (key == L"road-east-ir-stations-gates") shot(L"stations-gates");
            if (key == L"road-east-mes-diyala") shot(L"stations-diyala");
            set<int> hits;
            for (const auto& e : ui.networkPicks)
                if (directory.roadPage(e.id) == article) hits.insert(e.id);
            log << "Eastern " << article << " " << state.year << " " << hits.size() << "/" << group.count << endl;
            test(state.year == (group.first ? group.first : -331) && int(hits.size()) == group.count,
                 "All authored legs in view");
            // Check actual screen coordinates, not just presence in the pick list.
            set<int> accessible;
            for (const auto& edge : ui.networkPicks) {
                if (!hits.count(edge.id) || accessible.count(edge.id)) continue;
                for (float t : {.5f, .25f, .75f}) {
                    const int x = int(round((edge.x + (edge.u - edge.x) * t) * ui.scale));
                    const int y = int(round((edge.y + (edge.v - edge.y) * t) * ui.scale));
                    int id = ui.networkAt(x / ui.scale, y / ui.scale);
                    if (!hits.count(id)) continue;
                    ui.move(x,y);
                    if (ui.under() <= 0) {
                        accessible.insert(id);
                        break;
                    }
                }
            }
            log << "Reachable " << article << " " << accessible.size() << "/" << hits.size() << endl;
            ui.move(0,0);
            test(accessible == hits, "Every framed leg can select its own article");
            if (!group.detailLabel.empty()) {
                const double whole = state.camera.dist;
                const int selectedYear = group.last < 500 ? (group.last == -1 ? 1 : group.last + 1) : -331;
                state.changeYear(selectedYear);
                shot();
                click(UI::BookRouteDetail,1);
                const Str frame = key == L"road-east-mes-narmalcha" ? L"inlet" :
                                  key == L"road-east-mes-sippar" ? L"marsh-539" :
                                  key == L"road-east-mes-arbela-babylon" ? L"marsh-331" :
                                  key == L"road-east-ir-fars-joreh" ? L"parishan" :
                                  key == L"road-east-ca-upper-tigris" ? L"hazar" :
                                  key == L"road-east-lv-hermus" ? L"marmara" :
                                  key == L"road-east-lv-ascania" ? L"burdur" :
                                  key == L"road-east-ir-stations-gates" ? L"gates-pass" : L"media-pass";
                shot(frame);
                test(state.year == selectedYear && ui.pageState.id == article &&
                         state.camera.dist < whole && networkReference,
                     "Detail frame retains selected year and source article");
                test(any_of(ui.networkPicks.begin(),ui.networkPicks.end(),[&](auto e){return hits.count(e.id);}),
                     "Detail view includes accessible route geometry");
                state.changeYear(group.first);
                shot(frame + L"-period");
                state.changeYear(selectedYear);
                shot();
                if (auto inset = ui.waterInset(key); inset >= 0) {
                    test(gfx.lakeOccurrence && gfx.lakeRaster == inset && ui.lakeOffset+ui.lakeHeight <= ui.pageState.scroll+ui.bookView+1,
                         "Inset shows dated comparison and scale in view");
                    click(UI::BookTravelLater,1);
                    test(state.year == selectedYear && abs(state.camera.dist-whole)<1. && ui.pageState.id == article,
                         "Full view from the water comparison keeps the chosen year");
                }
                ui.bookKey(VK_HOME,true);
                shot();
                if (key == L"road-east-mes-narmalcha") {
                    for (auto place : {L"feature-habbaniyah",L"feature-besechana",L"feature-neapolis-euphrates",L"feature-royal-canal"}) {
                        const int ref = directory.find(place);
                        test(ref >= 0 && connected(key,place), "Uncertain stage notes cross-link with itinerary");
                        ui.bookArticle(article);
                        shot();
                        click(UI::BookEntry+ref,1);
                        test(ui.pageState.id == ref && state.year == selectedYear, "Named stage has a reading");
                        if (directory.all[ref].key == L"feature-habbaniyah") {
                            click(UI::BookLocate,1);
                            shot(L"habbaniyah");
                            test(gfx.lakeOccurrence && gfx.lakeRaster == 0 && ui.lakeHeight > 100 &&
                                 ui.lakeOffset+ui.lakeHeight <= ui.pageState.scroll+ui.bookView+1,
                                 "Lake article shows the modern surface without itinerary markup");
                            test(ui.locatorDrawn && ui.locatedSite == ref && state.year == selectedYear,
                                 "Lake can be located independently of the route date");
                        } else {
                            test(!directory.all[ref].hasLocator() && !ui.locatorDrawn,
                                 "Unresolved station or canal has no position");
                            if (directory.all[ref].key == L"feature-besechana") shot(L"besechana");
                        }
                    }
                }
                ui.bookArticle(article);
                shot();
                click(UI::BookTravel,1);
                test(state.year == group.first && abs(state.camera.dist-whole)<1.,
                     "Source-period view restores the full route");
            }
            if (!group.alternatives.empty()) {
                const auto frameBefore = state.camera;
                const int before = state.year;
                const auto traces = ui.networkPicks.size();
                const Str base = key == L"road-east-mes-arbela-plain" ? L"arbela" : key;
                test(ui.alternativeArticle == article && group.choiceFor(ui.pageState.roadId) == 0,
                     "On-screen alternatives are initially shown together");
                shot(base + L"-together");
                if (key == L"road-east-mes-arbela-plain") {
                    test(ui.shownRiverContext == 1u, "Greater Zab reference accompanies the active study");
                    ui.action(UI::RiverVisibility);
                    shot(base + L"-no-river");
                    test(!ui.shownRiverContext && ui.networkPicks.size() == traces, "R only hides the river guide");
                    ui.action(UI::RiverVisibility);
                    shot();
                    test(ui.shownRiverContext == 1u, "R restores the river guide");
                }
                for (int choice = 1; choice <= int(group.alternatives.size()); ++choice) {
                    click(UI::BookRouteChoice + choice, 1);
                    const int pick = ui.pageState.roadId;
                    bool paired = group.choiceFor(pick) == choice;
                    int matching = 0;
                    for (int id : hits) {
                        if (!group.highlights(pick,id)) continue;
                        ++matching;
                        paired &= group.choiceFor(id) == choice;
                    }
                    test(paired && matching == group.alternatives[choice-1].legs,
                         "Comparison emphasises all and only the strokes of one hypothesis");
                    test(state.year == before && state.camera.x == frameBefore.x && state.camera.y == frameBefore.y &&
                             state.camera.dist == frameBefore.dist && ui.networkPicks.size() == traces,
                         "Changing hypothesis preserves the year, view and selectable lines");
                    if (choice == 1 || choice == 3 || choice == int(group.alternatives.size()))
                        shot(base + L"-choice-" + to_wstring(choice));
                    if (key == L"road-east-ca-upper-tigris") {
                        click(UI::BookRouteDetail,1);
                        shot(L"hazar-model-" + to_wstring(choice));
                        test(state.year == before && group.choiceFor(ui.pageState.roadId) == choice &&
                             gfx.lakeRaster == ui.waterInset(key), "Lake detail retains the preferred approach");
                        click(UI::BookTravelLater,1);
                        ui.bookKey(VK_HOME,true);
                        shot();
                        test(state.year == before && group.choiceFor(ui.pageState.roadId) == choice &&
                             abs(state.camera.dist-frameBefore.dist)<1., "Full view keeps the selected alternative");
                    }
                }
                click(UI::BookRouteChoice, 1);
                test(ui.pageState.roadId < 0 && ui.alternativeArticle == article, "Return to all hypotheses");
                if (key == L"road-east-mes-arbela-plain") {
                    for (int i = 0; i < int(directory.guideRivers.size()); ++i) {
                        const auto& guide = directory.guideRivers[i];
                        ui.bookArticle(guide.article);
                        shot();
                        click(UI::BookLocate,1);
                        shot(i ? L"lesser-zab" : L"greater-zab");
                        test(ui.shownRiverContext == (1u << i) && state.year == before,
                             "Only this river appears as a modern guide");
                    }
                    ui.bookArticle(article);
                    shot();
                    click(UI::BookTravel,1);
                }
            }
            if (group.modelled()) {
                auto visible = [&]() {
                    return any_of(ui.networkPicks.begin(), ui.networkPicks.end(), [&](auto e){return hits.count(e.id);});
                };
                ++models;
                test(!group.first && !group.last && group.count == 1 && !networkReference && modelledRoads &&
                     connected(key, L"road-east-models"), "Explicit model with independent switch and no year");
                const auto pos = key.find(L"-four-he-");
                const bool hellenic = pos != Str::npos;
                if (hellenic) {
                    showHellenistic = false;
                    test(connected(key, L"road-hellenistic-" + key.substr(pos + 9)),
                         "Hellenistic model links to the original approaches");
                }
                if (models == 1) shot(L"model-only");
                click(UI::BookTravelLater,1);
                test(modelledRoads && networkReference && (hellenic ? showHellenistic : showEastern) && state.year == -331 && visible(),
                     "Show the approaches without changing the year");
                shot(key.substr(10));
                if (key.starts_with(L"road-east-geo-irn-gangush-") || key.starts_with(L"road-east-geo-mes-ashur-")) {
                    ui.pageState.scroll = max(0.f, ui.branchPlanOffset - 12.f);
                    shot(key.substr(10) + L"-plan");
                    ui.pageState.scroll = 0;
                }
                networkReference = false;
                if (models == 1) {
                    ui.action(UI::EasternLayer);
                    shot();
                    test(visible() && !showEastern, "Model independent of eastern references");
                    ui.action(UI::EasternLayer);
                    saveTransport();
                    modelledRoads = false;
                    readTransport(transportPreference);
                    test(modelledRoads && !networkReference, "Model switch survives reload");
                    state.mapValues[State::Roads][0] = 1;
                    shot();
                    test(!visible(), "Well located filter excludes estimates");
                    state.mapValues[State::Roads][0] = 0;
                    state.changeYear(150);
                    shot();
                    test(visible(), "Model remains undated across years");
                }
                ui.action(UI::ModelLayer);
                networkReference = true;
                shot();
                test(!visible(), "Cross-period reference cannot resurrect a hidden estimate");
                networkReference = false;
            } else if (!group.first) {
                test(networkReference, "Undated corridor preserves year and enables references");
                networkReference = false;
                shot();
                test(none_of(ui.networkPicks.begin(),ui.networkPicks.end(),[&](auto e){return hits.count(e.id);}),
                     "Undated corridor has no dates to highlight");
            }
            legs += group.count;
            if (groups == 1) {
                shot(L"east-first");
                bool picked = false;
                for (auto edge : ui.networkPicks) {
                    if (!hits.count(edge.id)) continue;
                    const int mx = int((edge.x + edge.u) * .5f * ui.scale);
                    const int my = int((edge.y + edge.v) * .5f * ui.scale);
                    ui.move(mx, my);
                    if (ui.under() > 0 || ui.networkAt(mx / ui.scale, my / ui.scale) != edge.id) continue;
                    ui.down(mx, my, false); ui.up(mx, my);
                    picked = ui.pageState.id == article && ui.pageState.roadId == edge.id;
                    break;
                }
                test(picked, "Eastern corridor opens matching text");
                ui.move(0,0);
                state.changeYear(group.first > -1000 ? -1000 : 500);
                shot();
                test(none_of(ui.networkPicks.begin(), ui.networkPicks.end(), [&](auto e){return hits.count(e.id);}),
                     "No out-of-period trace by default");
                click(UI::BookTravelLater, 1);
                test(any_of(ui.networkPicks.begin(), ui.networkPicks.end(), [&](auto e){return hits.count(e.id);}),
                     "Out-of-period route restored by reference");
                ui.action(UI::EasternLayer);
                shot();
                test(ui.networkPicks.empty() && !ui.easternVisible, "Hidden eastern collection has no hits");
            }
        }
        test(models > 0 && groups >= 100 && sections >= 4 && legs == directory.hellenicGroups.at(directory.easternIndex).count,
             "Region totals match inventory");
        int shared = 0, same = 0, different = 0, unknown = 0;
        using Dates = Gazetteer::HellenicGroup::Dates;
        for (const auto& [id, study] : directory.hellenicGroups) {
            for (const auto& [other, contacts] : study.sharedAnchors) {
                if (id >= other) continue;
                const auto& neighbour = directory.hellenicGroups.at(other);
                const auto& reverse = neighbour.sharedAnchors.at(id);
                test(!contacts.empty() && contacts.size() == reverse.size() &&
                     all_of(contacts.begin(), contacts.end(), [&](auto p) {
                         return reverse.contains({p.second,p.first}); }) &&
                     connected(directory.all[id].key,directory.all[other].key), "Mutual control-point links");
                ++shared;
                switch (study.compareDates(neighbour)) {
                    case Dates::Overlap: ++same; break;
                    case Dates::Separate: ++different; break;
                    case Dates::Incomplete: ++unknown; break;
                }
            }
        }
        log << "Contacts " << shared << " overlap " << same << " different " << different << " incomplete " << unknown << endl;
        test(shared >= 571 && same && different && unknown, "Spatial contacts by source period");
        const int gate = directory.find(L"road-east-mes-nineveh-halahhi");
        const int billa = directory.find(L"road-east-mes-nineveh-billa");
        const auto& approach = directory.hellenicGroups.at(gate);
        test(approach.sharesWith(billa,0) && !approach.sharesWith(billa,1) &&
             approach.sharesWith(billa,2), "Billa link belongs only to the southern gate placement");
        for (const auto& [from, to, dates] : vector<tuple<Str,Str,Dates>>{
                {L"mes-nineveh-halahhi",L"mes-nineveh-billa",Dates::Overlap},
                {L"mes-kalhu-gates",L"mes-kalhu-quwair",Dates::Incomplete},
                {L"ir-gorgan-axis",L"ir-gorgan-lane",Dates::Incomplete},
                {L"ir-malamir",L"ir-karun-uplands",Dates::Overlap},
                {L"ir-gachin-qom",L"ir-qom-khorheh",Dates::Incomplete},
                {L"ir-jaz-north",L"up-halil",Dates::Incomplete},
                {L"mes-merkes-upper",L"mes-merkes-east",Dates::Overlap},
                {L"ir-taq-shahrud",L"ir-shamshir",Dates::Overlap},
                {L"ir-kabas",L"ir-izadkhast",Dates::Separate},
                {L"mes-hatra-saadya",L"mes-hatra-ashur-foietta",Dates::Incomplete},
                {L"ir-shamshir",L"ir-tagae",Dates::Separate},
                {L"mes-merkes-east",L"mes-merkes-temple",Dates::Overlap}}) {
            const int a = directory.find(L"road-east-"+from), b = directory.find(L"road-east-"+to);
            const auto& route = directory.hellenicGroups.at(a);
            test(route.sharesWith(b,0) && route.compareDates(directory.hellenicGroups.at(b)) == dates,
                 "Check contact dates");
            state.changeYear(-600);
            ui.bookArticle(a);
            shot();
            if (a == gate) click(UI::BookRouteChoice+2,1);
            const auto camera = state.camera;
            click(UI::BookRouteLinks,1);
            shot(L"contacts-"+from);
            click(UI::BookEntry+b,1);
            test(ui.pageState.id == b && state.year == -600 && state.camera.x == camera.x &&
                 state.camera.y == camera.y && state.camera.dist == camera.dist, "Read adjoining study in place");
        }
        ui.bookArticle(directory.easternIndex);
        shot();
        click(UI::BookTravel, 1);
        ui.open(UI::Key);
        shot(L"east-key");
        ui.open(UI::Closed);
        ui.action(UI::HellenicLayer);
        ui.bookOpen = false;
        ui.action(UI::ItinerLayer);
        networkReference = false;
        saveTransport();
        state.material = 0;
    }
}
