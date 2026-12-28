#pragma once
using namespace std;
using Microsoft::WRL::ComPtr;
namespace fs = std::filesystem;
using Str = wstring;
constexpr double PI = 3.141592653589793, Rad = PI / 180., Earth = 6371000.;
fs::path dataRoot, preferences, reconstruction, researchRoot;
void ensure(bool, const char*);
map<unsigned, unsigned> changedGround;
// Sparse edits in source-grid coordinates are applied before any contours,
// gradients, terrain samples or GPU textures are derived from a field.
template <class F> void readEdits(const Str& name, size_t count, F accept) {
    auto file = reconstruction / (name + L".edit");
    if (!fs::exists(file))
        return;
    ifstream in(file, ios::binary);
    auto bytes = fs::file_size(file);
    ensure(in && bytes % 8 == 0 && bytes / 8 <= count, "Invalid terrain correction length");
    vector<array<unsigned, 2>> changes(bytes / 8);
    in.read(reinterpret_cast<char*>(changes.data()), streamsize(bytes));
    ensure(bool(in), "Incomplete terrain corrections");
    unsigned last = 0;
    bool first = true;
    for (auto [index, value] : changes) {
        ensure(index < count && (first || index > last), "Invalid correction index");
        first = false;
        last = index;
        accept(index, value);
    }
}
void ensure(bool b, const char* why) {
    if (!b)
        throw runtime_error(why);
}
void check(HRESULT hr, const char* why = "Graphics initialization failed") {
    if (FAILED(hr)) {
        char s[256];
        sprintf_s(s, "%s (%08X)", why, (unsigned)hr);
        throw runtime_error(s);
    }
}
Str widen(const string& s) {
    if (s.empty())
        return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    Str out(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), out.data(), n);
    return out;
}
Str decimal(double d, int n = 1) {
    wchar_t buf[80];
    swprintf_s(buf, L"%.*f", n, d);
    return buf;
}
Str lower(Str s) {
    for (auto& ch : s)
        ch = (wchar_t)towlower(ch);
    return s;
}
Str coordinate(double x, double y) {
    return decimal(abs(y), 3) + (y < 0 ? L"°S   " : L"°N   ") + decimal(abs(x), 3) + (x < 0 ? L"°W" : L"°E");
}
template <class T> vector<T> binary(Str name, size_t count) {
    ifstream f(dataRoot / name, ios::binary);
    if (!f)
        throw runtime_error("A required terrain file is missing: " + fs::path(name).string());
    vector<T> pixels(count);
    f.read((char*)pixels.data(), count * sizeof(T));
    ensure(f.good() && f.peek() == EOF, "A terrain file has an invalid size");
    readEdits(name, count, [&](unsigned i, unsigned v) { pixels[i] = T(v); });
    return pixels;
}
// Apply only reviewed prose and name fields whose original value has not changed.
// Never redirect an edit after a data update or rewrite the underlying evidence.
fs::path readingRoot;
struct ReadingEdit {
    size_t column;
    Str original, replacement;
    int matches = 0;
};
map<Str, map<Str, vector<ReadingEdit>>> readingEdits;
template <class Func> void rows(const Str& name, int count, Func fn) {
    ifstream f(dataRoot / name);
    string line;
    if (!f)
        throw runtime_error("Missing catalog: " + fs::path(name).string());
    auto edits = readingEdits.find(fs::path(name).filename().wstring());
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty())
            continue;
        vector<Str> cols;
        size_t pos = 0;
        for (;;) {
            size_t b = line.find('\t', pos);
            cols.push_back(widen(line.substr(pos, b - pos)));
            if (b == string::npos)
                break;
            pos = b + 1;
        }
        if ((int)cols.size() != count)
            throw runtime_error("Unexpected catalog columns: " + fs::path(name).string());
        if (edits != readingEdits.end()) {
            auto at = edits->second.find(cols[0]);
            if (at != edits->second.end())
                for (auto& change : at->second)
                    if (change.column < cols.size() && cols[change.column] == change.original) {
                        cols[change.column] = change.replacement;
                        ++change.matches;
                    }
        }
        fn(cols);
    }
}
void loadReadingEdits(const fs::path& folder) {
    readingRoot = folder;
    auto path = folder / L"reading-edits.tsv";
    if (!fs::exists(path))
        return;
    // No coordinates, dates, external links, primary observations or transcriptions.
    const map<Str, vector<int>> allowed = {
        {L"records.tsv", {11}},       {L"records.zh.tsv", {11}},         {L"ports.tsv", {12, 13}},
        {L"hydraulic.tsv", {5, 6}},   {L"changes.tsv", {9, 10, 11, 12}}, {L"ice-notes.tsv", {1, 2}},
        {L"hydro-notes.tsv", {6, 8}}, {L"objects.tsv", {5, 7}}};
    decltype(readingEdits) pending;
    try {
        rows(path.wstring(), 5, [&](auto& a) {
            int col = stoi(a[2]);
            auto& fields = allowed.at(a[0]);
            ensure(find(fields.begin(), fields.end(), col) != fields.end() && !a[1].empty() && !a[4].empty() &&
                       (!a[3].empty() || (a[0] == L"objects.tsv" && col == 7)),
                   "Invalid editorial field");
            pending[a[0]][a[1]].push_back({size_t(col), a[3], a[4]});
        });
        readingEdits = move(pending);
    } catch (const exception&) {
        OutputDebugStringW(L"Reading revisions unavailable. Keeping original prose.");
    }
}
bool chinese = false;
map<Str, Str> localeText;
Str tr(const Str& key) {
    if (chinese) {
        auto i = localeText.find(key);
        if (i != localeText.end())
            return i->second;
    }
    return key;
}
int fromIndex(int i) {
    i = clamp(i, 0, 1499);
    return i < 1000 ? i - 1000 : i - 999;
}
int yearIndex(int y) {
    return y < 0 ? y + 1000 : y + 999;
}
Str labelYear(int y) {
    Str year = to_wstring(abs(y)), era = tr(y < 0 ? L"BCE" : L"CE");
    return chinese ? era + year + tr(L"year") : year + L" " + era;
}
struct Detail {
    int a, b;
    Str text;
};
struct Record {
    Str id, region, title, period, kind, text, location, source, url;
    double x = 0, y = 0, span = 0;
    int a = 0, b = 0;
    bool direct = false;
    vector<Detail> dates;
    int closest(int year) const {
        if (dates.empty())
            return -1;
        int score = INT_MAX, k = 0;
        for (int i = 0; i < (int)dates.size(); i++) {
            int d = max({0, dates[i].a - year, year - dates[i].b});
            if (d < score) {
                score = d;
                k = i;
                if (!d)
                    break;
            }
        }
        return k;
    }
    bool covers(int year) const {
        if (!dates.empty()) {
            int n = closest(year);
            return year >= dates[n].a && year <= dates[n].b;
        }
        return (a == 0 && b == 0) || (year >= a && year <= b);
    }
    int jump(int year) const {
        if (covers(year))
            return year;
        int n = closest(year);
        int lo = n < 0 ? a : dates[n].a, hi = n < 0 ? b : dates[n].b;
        int y = clamp(year, lo, hi);
        return y ? clamp(y, -1000, 500) : year;
    }
};
vector<Record> records;
map<Str, int> byId;
map<Str, Str> fieldNotes;
#include "tiber_cores.h"
#include "sarno_cores.h"
void loadCatalog() {
    records.clear();
    byId.clear();
    fieldNotes.clear();
    Str notes = chinese ? L"field.zh.tsv" : L"field.tsv";
    if (fs::exists(dataRoot / notes))
        rows(notes, 2, [](auto& a) { fieldNotes[a[0]] = a[1]; });
    if (!fs::exists(dataRoot / L"records.tsv"))
        return;
    rows(chinese ? L"records.zh.tsv" : L"records.tsv", 15, [](auto& a) {
        Record r;
        r.id = a[0];
        r.x = stod(a[1]);
        r.y = stod(a[2]);
        r.span = stod(a[3]);
        r.a = stoi(a[4]);
        r.b = stoi(a[5]);
        r.direct = a[6] == L"1";
        r.region = a[7];
        r.title = a[8];
        r.period = a[9];
        r.kind = a[10];
        r.text = a[11];
        r.location = a[12];
        r.source = a[13];
        r.url = a[14];
        byId[r.id] = (int)records.size();
        records.push_back(move(r));
    });
    appendDeltaCores();
    appendSarnoSoils();
    if (!fs::exists(dataRoot / L"details.tsv"))
        return;
    rows(chinese ? L"details.zh.tsv" : L"details.tsv", 4,
         [](auto& a) { records.at(byId.at(a[0])).dates.push_back({stoi(a[1]), stoi(a[2]), a[3]}); });
}
struct Box {
    double w, s, e, n;
    bool contains(double x, double y) const { return x >= w && x < e && y > s && y <= n; }
    int index(double x, double y, int width, int height) const {
        return clamp(int((n - y) * height / (n - s)), 0, height - 1) * width +
               clamp(int((x - w) * width / (e - w)), 0, width - 1);
    }
};
struct Patch {
    Str file;
    Box box;
    int w, h;
    float unit;
    bool mask;
    int date;
};
const vector<Patch> patches = {{L"etna2", {14.25, 37.2, 15.45, 38.4}, 4320, 4320, .2f, true, 0},
                               {L"aegean", {26.7, 37.2, 27.9, 38.25}, 4320, 3780, .1f, true, -300},
                               {L"tyre", {35.14, 33.21, 35.26, 33.33}, 1440, 1440, .1f, true, -332},
                               {L"pharos", {29.76, 31.12, 29.98, 31.30}, 1320, 1080, .1f, true, -331},
                               {L"pearl", {112.9, 21.90, 113.75, 22.65}, 3060, 2700, .1f, true, -550},
                               {L"mobile", {-88.7, 30.03, -87.3, 30.9}, 2800, 1740, 0, true, 0},
                               {L"canopic", {29.9, 30.95, 30.55, 31.54}, 1950, 1770, 0, true, -500},
                               {L"nile", {29.2, 30, 33, 31.95}, 3800, 1950, 0, true, -100},
                               {L"olympus", {22, 40, 23, 41}, 3600, 3600, .1f, false, 0},
                               {L"santorini", {25, 36, 26, 37}, 3600, 3600, .1f, false, 0}};
const Box mobileBox = {-88.2205, 30.1595, -87.7795, 30.4105}, ravennaBox = {11.54, 44.11, 12.54, 44.65},
          iceBox = {-75, 59, -10, 84}, globalBox = {-180, -90, 180, 90};
vector<bool> available;
bool hasIce = false, hasBay = false, hasPlain = false;
void checkData() {
    for (auto& p : patches)
        available.push_back((!p.unit || fs::exists(dataRoot / (p.file + L".i16"))) &&
                            (!p.mask || fs::exists(dataRoot / (p.file + L".rgba"))));
    hasIce = true;
    for (int k = 1500; k <= 3000; k += 50)
        hasIce = hasIce && fs::exists(dataRoot / (L"ice/" + to_wstring(k) + L".i16"));
    auto has = [](Str stem) { return fs::exists(dataRoot / (L"history/" + stem + L".i16")); };
    hasBay = has(L"mobile-rs") && has(L"mobile-mp") && has(L"mobile-ph") && has(L"mobile-mp_ph");
    hasPlain = has(L"ravenna-modern") && has(L"ravenna-bronze") && has(L"ravenna-roman");
}
constexpr double NearDistance = 8500., FarDistance = 22000000.;
struct Pose {
    double x = 29.4, y = 35.2, dist = 15300000, tilt = 0, heading = 0;
    void bound() {
        x = fmod(fmod(x + 180, 360.) + 360., 360.) - 180;
        y = clamp(y, -89.9999, 89.9999);
        dist = clamp(dist, NearDistance, FarDistance);
        tilt = clamp(tilt, 0., 80.);
        heading = fmod(heading + 360, 360.);
    }
};
// A work envelope inside the caldera, never an interpreted coastline.
const Box kameniBox = {25.366, 36.387, 25.417, 36.421};
const Box calderaBox = {25.309, 36.323, 25.495, 36.495};
const Box longmuBox = {80.30, 34.54, 80.60, 34.70};
struct Ridge {
    const wchar_t* id;
    int age, span, z;
};
constexpr Ridge ridges[] = {{L"LMC7", 2546, 1070, 5033}, {L"LMC8", 2216, 1059, 5037},
                            {L"LMC6", 2199, 413, 5031},  {L"LMC2", 2091, 347, 5024},
                            {L"LMC4", 1834, 241, 5027},  {L"LMC5", 1660, 517, 5028}};
const Box titicacaBox = {-69.1, -16.65, -68.55, -16.15};
const Box nubiaBox = {31.14, 21.71, 31.54, 22.26};
const Box balticBox = {14.5, 58, 19.5, 60.5};
struct DisplayLayers {
    bool snow = true, vegetation = true, contours = false, isobaths = false, highlight = false;
    int spacing = 0;
    bool operator==(const DisplayLayers&) const = default;
    static constexpr int choices[] = {0, 5, 10, 20, 25, 50, 100, 200, 250, 500, 1000, 2000, 5000};
};
struct State {
    static constexpr int Roads = 18;
    static constexpr int MapCount = Roads + 1;
    Pose camera;
    int year = -300, material = 0, selected = -1, speed = 2, variant = 0;
    bool playing = false, direct = false, march = false;
    int bookmark = -1000, ridgeChoice = -1;
    // Display controls are independent of time, camera pose and terrain geometry.
    int contourMetres = 0; // zero selects automatic spacing
    struct Dial {
        const wchar_t* title = nullptr;
        int low = 0, high = 0, step = 1, initial = 0;
    };
    static Dial dial(int mode, int field) {
        bool second = field == 1;
        switch (mode) {
        case 0:
            return {second ? L"Reflections (%)" : L"Texture (%)", 0, 200, 10, 100};
        case 1:
            return {second ? L"Depth scale (%)" : L"Height scale (%)", 10, 400, 10, 100};
        case 2:
            return second ? Dial{L"Local change (%)", 0, 100, 10, 100}
                          : Dial{L"Sea colour limit (m)", 1, 50, 1, 12};
        case 4:
            return {L"Interval", 1, 5000, 1, 0};
        case 5:
            return second ? Dial{L"Light elevation", 1, 90, 5, 45} : Dial{L"Light azimuth", 0, 359, 15, 315};
        case 7:
            return {L"Aspect sector", 0, 8};
        case 9:
            return {L"Surface class", 0, 3};
        case 14:
            return {L"Biome group", 0, 9};
        case 17:
            return {L"Radius (km)", 1, 100, 1, 5};
        case Roads:
            return second ? Dial{} : Dial{L"Road evidence", 0, 1};
        }
        auto range = [&](const wchar_t* a, const wchar_t* b, int lo, int hi, int step) {
            return Dial{second ? b : a, lo, hi, step, second ? hi : lo};
        };
        switch (mode) {
        case 6:
            return range(L"Min slope (deg)", L"Max slope (deg)", 0, 90, 5);
        case 8:
            return range(L"Min depth (m)", L"Max depth (m)", 0, 12000, 100);
        case 10:
            return range(L"Min change (cm)", L"Max change (cm)", -10000, 10000, 10);
        case 11:
        case 12:
            return range(L"Min temp. (°C)", L"Max temp. (°C)", -100, 60, 1);
        case 13:
            return range(L"Min precip. (mm/yr)", L"Max precip. (mm/yr)", 0, 30000, 100);
        case 15:
            return range(L"Min forest (%)", L"Max forest (%)", 0, 100, 5);
        case 16:
            return range(L"Min gap (°C)", L"Max gap (°C)", 0, 100, 1);
        }
        return {};
    }
    static bool hasRange(int mode) {
        return mode == 6 || mode == 8 || (mode >= 10 && mode <= 16 && mode != 14);
    }
    static bool hasClass(int mode) { return mode == 7 || mode == 9 || mode == 14; }
    static array<int, 2> defaults(int mode) {
        return {dial(mode, 0).initial, mode == 14 ? 1 : dial(mode, 1).initial};
    }
    array<array<int, 2>, MapCount> mapValues = [] {
        array<array<int, 2>, MapCount> values{};
        for (int i = 0; i < int(values.size()); ++i)
            values[i] = defaults(i);
        return values;
    }();
    bool documentedRoadsOnly() const { return mapValues[Roads][0] == 1; }
    int contourInterval(int spacing = -1) const {
        if (spacing < 0)
            spacing = contourMetres;
        if (spacing)
            return spacing;
        auto d = camera.dist;
        return d < 60000 ? 50 : d < 250000 ? 100 : d < 1000000 ? 250 : d < 4000000 ? 500 : 1000;
    }
    array<double, 4> themeSettings() const {
        // The evidence filter controls the road strokes, never the relief scale.
        auto d = defaults(material == Roads ? 1 : material);
        auto v = material == Roads ? d : mapValues[material];
        return {double(v[0]), double(v[1]), double(v[0] != d[0]), double(v[1] != d[1])};
    }
    int bp() const { return 1950 - year - (year < 0); }
    double climateFrame() const { return clamp((3000. - bp()) / 500., 0., 3.); }
    double forestFrame() const { return clamp((3000. - bp()) / 250., 0., 6.); }
    float gain = 1;
    double fractions = 0;
    int epoch() const { return clamp(int(round((1950 - year - (year < 0 ? 1 : 0)) / 500.)), 3, 6); }
    int frame() const { return 6 - epoch(); }
    int patch() const {
        if (camera.dist > 1000000)
            return -1;
        for (int i = 0; i < (int)patches.size(); i++) {
            if (!available[i])
                continue;
            auto& p = patches[i];
            if (p.file == L"pharos" && camera.dist > 50000)
                continue;
            if (p.file == L"canopic" && camera.dist > 180000)
                continue;
            if (p.box.contains(camera.x, camera.y))
                return i;
        }
        return -1;
    }
    int history() const {
        if (camera.dist > 450000)
            return 0;
        if (hasBay && mobileBox.contains(camera.x, camera.y))
            return 1;
        if (hasPlain && ravennaBox.contains(camera.x, camera.y))
            return 2;
        return 0;
    }
    int historyIndex(int loaded = -1) const {
        if (loaded < 0)
            loaded = history();
        if (loaded == 1)
            return year <= -350 ? variant % 3 + 1 : 0;
        if (loaded == 2)
            return year <= -451 ? 1 : 2;
        return 0;
    }
    int rate() const {
        static constexpr int rates[] = {1, 10, 50, 100, 250};
        return rates[speed];
    }
    void changeYear(int v) {
        if (year != v)
            ridgeChoice = -1;
        if (v != 0)
            year = clamp(v, -1000, 500);
        fractions = 0;
        if (year >= 500)
            playing = false;
    }
    void play() {
        if (!playing && year == 500)
            changeYear(-1000);
        playing = !playing;
    }
    bool tick(double dt) {
        if (!playing)
            return false;
        fractions += max(dt, 0.) * rate();
        int steps = (int)fractions;
        if (steps == 0)
            return false;
        fractions -= steps;
        ridgeChoice = -1;
        year = fromIndex(yearIndex(year) + steps);
        if (year == 500) {
            playing = false;
            fractions = 0;
        }
        return true;
    }
};
State state;
struct V3 {
    double x = 0, y = 0, z = 0;
    V3 operator*(double d) const { return {x * d, y * d, z * d}; }
    V3 operator+(V3 v) const { return {x + v.x, y + v.y, z + v.z}; }
    V3 operator-(V3 v) const { return {x - v.x, y - v.y, z - v.z}; }
    double dot(V3 v) const { return x * v.x + y * v.y + z * v.z; }
    double length() const { return sqrt(dot(*this)); }
};
struct V4 {
    float x, y, z, w;
    V4(double a = 0, double b = 0, double c = 0, double d = 0)
        : x(float(a)), y(float(b)), z(float(c)), w(float(d)) {}
    V4(V3 v, double d) : V4(v.x, v.y, v.z, d) {}
};
struct Scene {
    V4 eye, right, up, look, center, grid, dates, region, local, history, ice, environment, window, relief,
        basin, options, water, channels, lakeBox, lakeArgs;
    V4 studyBox[10], studyInfo[10], themeSettings, stageBox[8], stageInfo[8], estuaryBox, overlays,
        overlayLines;
};
struct Camera {
    V3 eye, right, up, look;
    double aspect = 1, angle = tan(22 * Rad), offset = 0, lat = 0, lon = 0;
    int width = 0, height = 0;
    void setup(Pose t, double h, int w, int H, double shift) {
        width = w;
        height = H;
        aspect = double(w) / H;
        angle = tan(22 * Rad) / min(1., aspect);
        offset = shift;
        double a = t.heading * Rad, b = t.tilt * Rad;
        lon = t.x;
        lat = t.y;
        right = {cos(a), -sin(a), 0};
        V3 front{sin(a), cos(a), 0}, out{0, 0, 1};
        look = front * sin(b) - out * cos(b);
        up = front * cos(b) + out * sin(b);
        eye = V3{0, 0, h} - look * t.dist;
    }
    bool project(double x, double y, double h, float& u, float& v) const {
        double dx = (x - lon) * Rad, a = lat * Rad, b = y * Rad;
        V3 q = {sin(dx) * cos(b), cos(a) * sin(b) - sin(a) * cos(dx) * cos(b),
                sin(a) * sin(b) + cos(a) * cos(b) * cos(dx)};
        V3 p = q * (Earth + h) - V3{0, 0, Earth} - eye;
        double d = p.dot(look);
        if (d <= 0 || q.dot(p) > 0)
            return false;
        u = float(width * .5 * (1 + offset + p.dot(right) / (d * angle * aspect)));
        v = float(height * .5 * (1 - p.dot(up) / (d * angle)));
        return u >= 0 && u < width && v >= 0 && v < height;
    }
    bool unproject(double x, double y, double h, double& outX, double& outY) const {
        V3 origin = eye + V3{0, 0, Earth};
        V3 ray = look + right * ((2 * x / width - 1 - offset) * aspect * angle) +
                 up * ((1 - 2 * y / height) * angle);
        double b = origin.dot(ray), c = origin.dot(origin) - (Earth + h) * (Earth + h),
               d = b * b - ray.dot(ray) * c;
        if (d < 0 || b >= 0)
            return false;
        V3 pos = origin + ray * ((-b - sqrt(d)) / ray.dot(ray));
        double l = lat * Rad;
        outY = asin(clamp((pos.y * cos(l) + pos.z * sin(l)) / pos.length(), -1., 1.)) / Rad;
        outX = fmod(lon + atan2(pos.x, pos.z * cos(l) - pos.y * sin(l)) / Rad + 540, 360) - 180;
        return true;
    }
};
