#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#pragma comment(lib, "comdlg32.lib")
#include <d3d11.h>
#include <d2d1.h>
#include <dwrite.h>
#include <shellapi.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <charconv>
#include <set>
#include <vector>
#include <map>
#include <bit>
#include <array>
#include <tuple>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <chrono>
#include <stdexcept>
#include <functional>
#include <future>
#include <thread>
#include "model.h"
#include "emblem.h"
#include "window_icon.h"
double timeNow();
// Visibility is a gate over the individual saved choices. Hiding a group
// never rewrites evidence flags, reference filters or contour intervals.
enum DisplayGroup : unsigned { PhysicalGroup = 1, HumanGroup = 2, BothGroups = 3 };
struct OverlayVisibility {
    unsigned shown = BothGroups, previous = BothGroups;
    void toggleAll() {
        if (shown) {
            previous = shown;
            shown = 0;
        } else
            shown = previous;
    }
    void toggle(unsigned bit) {
        if (shown == bit)
            previous = bit;
        shown ^= bit;
    }
};
OverlayVisibility visibility;
bool physicalVisible() {
    return (visibility.shown & PhysicalGroup) != 0;
}
bool humanVisible() {
    return (visibility.shown & HumanGroup) != 0;
}
fs::path groupPreference;
#include "renderer.h"
// Independent from the language preference and research files. A missing or
// unrecognised value keeps the original marine ice display.
fs::path seaIcePreference;
void loadSeaIce() {
    string value;
    if (!seaIcePreference.empty())
        ifstream(seaIcePreference) >> value;
    gfx.showSeaIce = value != "off";
}
bool saveDisplaySetting(const fs::path& file, const string& value) {
    if (file.empty())
        return true;
    error_code error;
    fs::create_directories(file.parent_path(), error);
    if (error)
        return false;
    auto temp = file;
    temp += L"." + to_wstring(GetCurrentProcessId()) + L".tmp";
    ofstream out(temp);
    out << value << endl;
    out.close();
    if (out && MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    fs::remove(temp, error);
    return false;
}
bool saveSeaIce() {
    return saveDisplaySetting(seaIcePreference, gfx.showSeaIce ? "on" : "off");
}

// Separate opt-in. Legacy all-labels settings must never enable this layer.
// Optional transport is independent of settlement and label preferences.
fs::path transportPreference;
bool roadDisplay = false, seaTravel = false;
bool showItiner = true, showHellenistic = true, showEastern = true;
bool networkReference = false, networkHypotheses = false, singleDateRoads = false;
bool modelledRoads = false;
void readTransport(const fs::path& file) {
    ifstream in(file);
    string tag, extra;
    // The third flag used to apply to Via Appia alone. Discard it without
    // enabling the whole regional network or changing any other preference.
    bool land, sea, oldAppia;
    roadDisplay = seaTravel = false;
    networkReference = networkHypotheses = modelledRoads = false;
    showItiner = showHellenistic = showEastern = true;
    singleDateRoads = false;
    bool full = false, speculative = false, single = false;
    if (!(in >> tag >> land >> sea >> oldAppia))
        return;
    bool itiner = true, hellenic = true, eastern = true;
    bool models = false;
    const bool separateEast = tag == "v4" || tag == "v5";
    if (tag == "v2" || tag == "v3" || separateEast) {
        if (!(in >> full >> speculative >> single))
            return;
        if (tag != "v2" && !(in >> itiner >> hellenic))
            return;
        if (separateEast && !(in >> eastern))
            return;
        if (tag == "v5" && !(in >> models))
            return;
    } else if (tag != "v1")
        return;
    if (in >> extra)
        return;
    showItiner = itiner;
    showHellenistic = hellenic;
    showEastern = separateEast ? eastern : (itiner || hellenic);
    modelledRoads = models;
    roadDisplay = land;
    seaTravel = sea;
    networkReference = full;
    networkHypotheses = speculative;
    singleDateRoads = single;
}
bool saveTransport() {
    // The original Appian flag stays retired. v5 adds opt-in modelled links.
    return saveDisplaySetting(transportPreference,
                              "v5 " + to_string(roadDisplay) + " " + to_string(seaTravel) + " 0 " +
                                  to_string(networkReference) + " " + to_string(networkHypotheses) + " " +
                                  to_string(singleDateRoads) + " " + to_string(showItiner) + " " + to_string(showHellenistic) +
                                  " " + to_string(showEastern) + " " + to_string(modelledRoads));
}
fs::path settlementPreference;
unsigned settlementMask = 15;
bool settlementDisplay = false, settlementPlans = false;
void readSettlements(const fs::path& path) {
    string tag, extra;
    int enabled, mask, plans = 0;
    settlementMask = 15;
    settlementDisplay = settlementPlans = false;
    ifstream in(path);
    if ((in >> tag >> enabled >> mask) &&
        (tag == "v1" || (tag == "v2" && (in >> plans) && (plans == 0 || plans == 1))) &&
        (enabled == 0 || enabled == 1) && mask >= 0 && mask <= 15 && !(in >> extra)) {
        settlementDisplay = enabled != 0 && mask != 0;
        settlementMask = mask ? mask : 15;
        settlementPlans = plans != 0;
    }
}
bool saveSettlements() {
    return saveDisplaySetting(settlementPreference, string(settlementDisplay ? "v2 1 " : "v2 0 ") +
                                                        to_string(settlementMask) +
                                                        (settlementPlans ? " 1" : " 0"));
}
fs::path overlayPreference;
void loadOverlays() {
    gfx.layers = {};
    if (overlayPreference.empty())
        return;
    ifstream in(overlayPreference);
    string version, extra;
    DisplayLayers settings;
    if (!(in >> version >> settings.snow >> settings.vegetation >> settings.contours >> settings.isobaths >>
          settings.highlight >> settings.spacing) ||
        version != "v1" || in >> extra)
        return;
    const auto& steps = DisplayLayers::choices;
    if (find(begin(steps), end(steps), settings.spacing) != end(steps))
        gfx.layers = settings;
}
bool saveOverlays() {
    const auto& v = gfx.layers;
    ostringstream out;
    out << "v1 " << v.snow << ' ' << v.vegetation << ' ' << v.contours << ' ' << v.isobaths << ' '
        << v.highlight << ' ' << v.spacing;
    return saveDisplaySetting(overlayPreference, out.str());
}
#include "window.h"
#include "gazetteer.h"
#include "interface.h"

bool dirty = true, ready = false;
using Clock = chrono::steady_clock;
double timeNow() {
    return chrono::duration<double>(Clock::now().time_since_epoch()).count();
}
void frame(fs::path capture = {}, bool interactive = false) {
    if (!capture.empty())
        ui.endMotion();
    gfx.resize();
    gfx.allowStreaming = interactive && capture.empty();
    gfx.draw(ui.shift());
    gfx.allowStreaming = false;
    ui.paint();
    check(gfx.canvas->EndDraw(), "The desktop overlay could not be rendered");
    if (!capture.empty())
        gfx.capture(capture);
    check(gfx.chain->Present(1, 0), "Failed to present the terrain");
    dirty = false;
}
LRESULT CALLBACK windowProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(h, &ps);
        EndPaint(h, &ps);
        dirty = true;
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_SIZE:
        dirty = true;
        return 0;
    case WM_GETMINMAXINFO:
        if (!windowMode.full) {
            RECT work = WindowMode::info(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST)).rcWork;
            ((MINMAXINFO*)l)->ptMinTrackSize = {min(1000L, work.right - work.left),
                                                min(670L, work.bottom - work.top)};
        }
        return 0;
    case WM_DPICHANGED:
        applicationMark.apply(h, LOWORD(w));
        windowMode.fit(h, reinterpret_cast<const RECT*>(l));
        dirty = true;
        return 0;
    case WM_DISPLAYCHANGE:
        windowMode.fit(h);
        dirty = true;
        return 0;
    case WM_MOVE:
        if (ready && windowMode.full)
            windowMode.fit(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    if (!ready)
        return DefWindowProc(h, msg, w, l);
    int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
    switch (msg) {
    case WM_MOUSELEAVE:
        ui.mx = ui.my = -1;
        ui.hot = 0;
        ui.hint.clear();
        dirty = true;
        return 0;
    case WM_MOUSEMOVE:
        if (!ui.personMarks.empty()) {
            TRACKMOUSEEVENT watch{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
            TrackMouseEvent(&watch);
        }
        if (ui.move(x, y))
            dirty = true;
        return 0;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        SetCapture(h);
        ui.down(x, y, msg != WM_LBUTTONDOWN || GetKeyState(VK_SHIFT) < 0);
        dirty = true;
        return 0;
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
        ui.up(x, y);
        ReleaseCapture();
        dirty = true;
        return 0;
    case WM_MOUSEWHEEL: {
        POINT p{x, y};
        ScreenToClient(h, &p);
        ui.wheel(p.x, p.y, GET_WHEEL_DELTA_WPARAM(w) / 120., true);
        dirty = true;
        return 0;
    }
    case WM_IME_STARTCOMPOSITION:
        ui.composing = true;
        break;
    case WM_KILLFOCUS:
    case WM_IME_ENDCOMPOSITION:
        ui.composing = false;
        break;
    case WM_KEYDOWN:
        if (ui.edit && ui.composing && w != VK_F11)
            break;
        if (w == VK_F11) {
            if (!(l & (1LL << 30)))
                windowMode.toggle(h);
        } else
            ui.key((int)w, GetKeyState(VK_CONTROL) < 0);
        dirty = true;
        return 0;
    case WM_CHAR:
        ui.character((wchar_t)w);
        dirty = true;
        return 0;
    }
    return DefWindowProc(h, msg, w, l);
}
#include "verify.h"
#include "contour_test.h"
#include "directory_test.h"
#include "coverage_test.h"
#include "harbour_test.h"
#include "motion_test.h"
#include "export.h"
#include "export_test.h"
#include "flow_test.h"
#include "ocean_test.h"
#include "mouth_test.h"
#include "hints_test.h"
#include "label_menu_test.h"
#include "sea_visibility_test.h"
#include "overlay_test.h"
#include "chrome_test.h"
#include "catalogue_test.h"
#include "world_index_test.h"
#include "reading_test.h"
#include "settlement_test.h"
#include "transport_test.h"
#include "route_index_test.h"
#include "sea_test.h"
#include "footprint_test.h"
#include "map_time_test.h"
#include "baltic_test.h"
#include "edge_test.h"
#include "key_links_test.h"
#include "group_test.h"
#include "article_layout_test.h"
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR command, int) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    wchar_t filename[32768] = {};
    GetModuleFileNameW(nullptr, filename, 32768);
    fs::path base = fs::path(filename).parent_path();
    dataRoot = base / L"Data";
    bool test = Str(command).find(L"--verify") != Str::npos;
    if (test) {
        wchar_t path[32768] = {};
        auto count = GetEnvironmentVariableW(L"TERRA_TEST_DATA", path, 32768);
        if (count && count < 32768)
            dataRoot = fs::path(path);
    }
    reconstruction = dataRoot / L"engineering";
    if (test) {
        wchar_t path[32768] = {};
        auto count = GetEnvironmentVariableW(L"TERRA_TEST_EDITS", path, 32768);
        if (count && count < 32768)
            reconstruction = fs::path(path);
    }
    try {
        researchRoot = reconstruction;
        auto editions = dataRoot / L"editions";
        if (test) {
            wchar_t path[32768] = {};
            auto n = GetEnvironmentVariableW(L"TERRA_TEST_EDITIONS", path, 32768);
            if (n && n < 32768)
                editions = path;
            n = GetEnvironmentVariableW(L"TERRA_TEST_OUTPUT", path, 32768);
            if (n && n < 32768) {
                base = path;
                fs::create_directories(base);
            }
        }
        string selected;
        if (!test || reconstruction == dataRoot / L"engineering") {
            ifstream(editions / L"current.txt") >> selected;
            if (!selected.empty() &&
                selected.find_first_not_of(
                    "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-") == string::npos &&
                fs::exists(editions / selected / L"manifest.json"))
                researchRoot = editions / selected;
        }
        readEdits(L"scope", 14400 * 7200, [](unsigned i, unsigned v) {
            ensure(v >= 1 && v <= 4, "Unknown terrain edit");
            changedGround[i] = v;
        });
        wchar_t prefs[32768];
        GetEnvironmentVariableW(L"LOCALAPPDATA", prefs, 32768);
        preferences = fs::path(prefs) / L"TerraAntiqua" / L"language.txt";
        if (!test) {
            seaIcePreference = preferences.parent_path() / L"sea-ice.txt";
            loadSeaIce();
            settlementPreference = preferences.parent_path() / L"settlements.txt";
            readSettlements(settlementPreference);
            transportPreference = preferences.parent_path() / L"transport.txt";
            readTransport(transportPreference);
            overlayPreference = preferences.parent_path() / L"overlays.txt";
            loadOverlays();
        }
        if (fs::exists(dataRoot / L"language.tsv")) {
            rows(L"language.tsv", 2, [](auto& a) { localeText[a[0]] = a[1]; });
            string value;
            ifstream(preferences) >> value;
            chinese = !test && value == "zh";
        }
        if (!localeText.empty() && fs::exists(reconstruction / L"language.tsv"))
            rows((reconstruction / L"language.tsv").wstring(), 2, [](auto& a) { localeText[a[0]] = a[1]; });
        if (test) {
            wchar_t path[32768] = {};
            auto count = GetEnvironmentVariableW(L"TERRA_TEST_RESEARCH", path, 32768);
            if (count && count < 32768)
                researchRoot = fs::path(path);
        }
        if (!localeText.empty() && fs::exists(researchRoot / L"directory-language.tsv"))
            rows((researchRoot / L"directory-language.tsv").wstring(), 2,
                 [](auto& a) { localeText[a[0]] = a[1]; });
        fs::path interfaceLanguage = dataRoot / L"interface-language.tsv";
        if (test) {
            wchar_t path[32768] = {};
            auto count = GetEnvironmentVariableW(L"TERRA_TEST_LANGUAGE", path, 32768);
            if (count && count < 32768)
                interfaceLanguage = path;
        }
        if (!localeText.empty() && fs::exists(interfaceLanguage))
            rows(interfaceLanguage.wstring(), 2, [](auto& a) { localeText[a[0]] = a[1]; });
        // An interface-only test translation must not silently lose the catalogue's
        // name corrections or lake readings. Treat an incomplete override as an error.
        auto readingFolder = interfaceLanguage.parent_path();
        if (test && readingFolder != dataRoot) {
            bool edits = fs::exists(readingFolder / L"reading-edits.tsv");
            bool lakes = fs::exists(readingFolder / L"reading-lakes.tsv");
            if (!edits && !lakes)
                readingFolder = dataRoot;
            else
                ensure((edits || !fs::exists(dataRoot / L"reading-edits.tsv")) &&
                       (lakes || !fs::exists(dataRoot / L"reading-lakes.tsv")),
                       "Incomplete test reading override");
        }
        loadReadingEdits(readingFolder);
        loadCatalog();
        ui.load();
        if (!test) {
            groupPreference = preferences.parent_path() / L"overlay-groups.txt";
            ui.readGroupChoices(groupPreference);
        }
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = windowProc;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = L"TerraAntiquaNativeWindow";
        wc.hIcon = applicationMark.image(SM_CXICON, GetDpiForSystem());
        wc.hIconSm = applicationMark.image(SM_CXSMICON, GetDpiForSystem());
        ensure(RegisterClassExW(&wc) != 0, "Could not register the desktop window");
        RECT desktop = WindowMode::startup();
        HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Terra Antiqua", WindowMode::borderless, desktop.left,
                                    desktop.top, desktop.right - desktop.left, desktop.bottom - desktop.top,
                                    nullptr, nullptr, instance, nullptr);
        ensure(hwnd != nullptr, "Could not create a desktop window");
        windowMode.fit(hwnd);
        applicationMark.apply(hwnd, GetDpiForWindow(hwnd));
        gfx.init(hwnd);
        if (!test) {
            ShowWindow(hwnd, SW_SHOWNORMAL);
            windowMode.mark(hwnd);
            windowMode.fit(hwnd);
            UpdateWindow(hwnd);
            gfx.resize();
            ui.splash();
        }
        gfx.load();
        ui.loadTrace();
        ready = true;
        if (test) {
            if (Str(command).find(L"--verify-footprints") != Str::npos)
                verifyFootprints(base / L"Footprints");
            else if (Str(command).find(L"--verify-route-index") != Str::npos)
                verifyRouteIndex(base / L"Routes");
            else if (Str(command).find(L"--verify-sea-records") != Str::npos)
                verifySeaRecords(base / L"Voyages");
            else if (Str(command).find(L"--verify-edges") != Str::npos)
                verifyStudyEdges(base / L"Edges");
            else if (Str(command).find(L"--verify-baltic") != Str::npos)
                verifyBaltic(base / L"Baltic");
            else if (Str(command).find(L"--verify-map-time") != Str::npos)
                verifyMapTime(base / L"MapTime");
            else if (Str(command).find(L"--verify-groups") != Str::npos)
                verifyGroups(base / L"Groups");
            else if (Str(command).find(L"--verify-article-layout") != Str::npos)
                verifyArticleLayout(base / L"ArticleLayout");
            else if (Str(command).find(L"--verify-transport") != Str::npos)
                verifyTransport(base / L"Transport");
            else if (Str(command).find(L"--verify-settlements") != Str::npos)
                verifySettlements(base / L"Settlements");
            else if (Str(command).find(L"--verify-key-links") != Str::npos)
                verifyKeyLinks(base / L"KeyLinks");
            else if (Str(command).find(L"--verify-readings") != Str::npos)
                verifyReadings(base / L"Readings");
            else if (Str(command).find(L"--verify-world-index") != Str::npos)
                verifyWorldIndex(base / L"WorldIndex");
            else if (Str(command).find(L"--verify-catalogue") != Str::npos)
                verifyCatalogue(base / L"Catalogue");
            else if (Str(command).find(L"--verify-chrome") != Str::npos)
                verifyChrome(base / L"Chrome");
            else if (Str(command).find(L"--verify-overlays") != Str::npos)
                verifyOverlays(base / L"Overlays");
            else if (Str(command).find(L"--verify-sea-visibility") != Str::npos)
                verifySeaVisibility(base / L"SeaIce");
            else if (Str(command).find(L"--verify-label-menu") != Str::npos)
                verifyLabelMenu(base / L"Labels");
            else if (Str(command).find(L"--verify-hints") != Str::npos)
                verifyHints(base / L"Hints");
            else if (Str(command).find(L"--verify-names") != Str::npos)
                verifyNames(base / L"Names");
            else if (Str(command).find(L"--verify-mouths") != Str::npos)
                verifyMouths(base / L"Mouths");
            else if (Str(command).find(L"--verify-ocean") != Str::npos)
                verifyOcean(base / L"Ocean");
            else if (Str(command).find(L"--verify-flow") != Str::npos)
                verifyFlow(base / L"Flow");
            else if (Str(command).find(L"--verify-export") != Str::npos)
                verifyExport(base / L"Exports");
            else if (Str(command).find(L"--verify-gestures") != Str::npos)
                verifyGestures(base / L"Gestures");
            else if (Str(command).find(L"--verify-motion-comparison") != Str::npos)
                verifyMotion(base / L"Motion", true, Str(command).find(L"-fifteen") != Str::npos ? 15 : INT_MAX);
            else if (Str(command).find(L"--verify-motion-transport") != Str::npos)
                verifyMotion(base / L"Motion", true);
            else if (Str(command).find(L"--verify-motion-layers") != Str::npos) {
                gfx.layers.contours = gfx.layers.isobaths = gfx.layers.highlight = true;
                verifyMotion(base / L"Motion");
            } else if (Str(command).find(L"--verify-motion") != Str::npos)
                verifyMotion(base / L"Motion");
            else if (Str(command).find(L"--verify-harbours") != Str::npos)
                verifyHarbours(base / L"Harbours");
            else if (Str(command).find(L"--verify-coverage") != Str::npos)
                verifyCoverage(base / L"Coverage");
            else if (Str(command).find(L"--verify-directory") != Str::npos)
                verifyDirectory(base / L"Directory");
            else if (Str(command).find(L"--verify-history") != Str::npos)
                verifyHistory(base / L"History", false);
            else if (Str(command).find(L"--verify-edition") != Str::npos)
                verifyHistory(base / L"Edition", true);
            else if (Str(command).find(L"--verify-settings") != Str::npos)
                verifyContourSettings(base / L"Settings");
            else if (Str(command).find(L"--verify-rivers") != Str::npos)
                verifyRivers(base / L"Rivers");
            else if (Str(command).find(L"--verify-maps") != Str::npos)
                verifyMaps(base / L"Maps");
            else if (Str(command).find(L"--verify-lakes") != Str::npos)
                verifyLakes(base / L"Lakes");
            else if (Str(command).find(L"--verify-zoom") != Str::npos)
                verifyZoom(base / L"Zoom");
            else
                verify(base);
            DestroyWindow(hwnd);
            return 0;
        }
        double prev = timeNow(), nextRefinement = 0;
        while (true) {
            MSG message;
            const double dispatchStart = timeNow();
            while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_QUIT)
                    return (int)message.wParam;
                TranslateMessage(&message);
                DispatchMessage(&message);
                // Coalesce input without allowing a stream of messages to
                // starve rendering. Leave pending messages on the queue.
                if (dirty && ui.inMotion() && timeNow() - dispatchStart >= .002)
                    break;
            }
            if (ui.exportRequested) {
                ui.exportRequested = false;
                saveMapDialog(hwnd, base);
                prev = timeNow();
                dirty = true;
            }
            double now = timeNow(), dt = now - prev;
            prev = now;
            bool advanced = state.tick(dt);
            if (ui.advance(now, dt) || advanced)
                dirty = true;
            if (!IsIconic(hwnd) && (dirty || (gfx.studiesLoading && now >= nextRefinement))) {
                frame({}, true);
                nextRefinement = timeNow() + .05;
            }
            DWORD delay = (state.playing || ui.animating) ? 8 : 100;
            if (ui.zoomTo && !IsIconic(hwnd))
                delay = 0; // Present already paces the next interpolated frame.
            if (gfx.studiesLoading && !IsIconic(hwnd))
                delay = min(delay, DWORD(clamp(ceil((nextRefinement - timeNow()) * 1000.), 0., 50.)));
            if (ui.inMotion())
                delay = min(delay, DWORD(clamp(ceil((ui.settleAt - timeNow()) * 1000.), 0., 115.)));
            MsgWaitForMultipleObjectsEx(0, nullptr, delay, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        }
    } catch (const exception& e) {
        ofstream(base / L"error.log") << e.what() << endl;
        if (!test)
            MessageBoxW(nullptr, widen(e.what()).c_str(), L"Terra Antiqua", MB_ICONERROR);
        return 1;
    }
}
