// Screen-space picks stay outside the ordinary button list. A press on
// a dense road map still permits a drag, and panel controls take priority.
static constexpr int ItinerLayer = 31780, HellenicLayer = 31781, EasternLayer = 31782, ModelLayer = 31783;
static constexpr unsigned HellenicColour = 0xbfa6ff, EasternColour = 0x73e1cf, ModelColour = 0x81d0ff, SpanColour = 0xff9bc3;
int hellenicVisible = 0, easternVisible = 0, alternativeArticle = -1;
static constexpr int RoadArchive = 1320000, ReferenceGrid = 170, SpeculativeGrid = 171, SingleDate = 172;
struct RoadEdge {
    float x, y, u, v;
    int id;
};
vector<RoadEdge> networkPicks;
array<int, 4> roadTally{};
bool waterOverlap = false;
int networkAt(float x, float y) const {
    if (hidden || mapOpen || !showRoads() || panel == Trace || (panel == Transect && cutArmed))
        return -1;
    int best = -1;
    float limit = 20;
    for (const auto& e : networkPicks) {
        if (x < min(e.x, e.u) - 5 || x > max(e.x, e.u) + 5 || y < min(e.y, e.v) - 5 || y > max(e.y, e.v) + 5)
            continue;
        float dx = e.u - e.x, dy = e.v - e.y;
        float t = clamp(((x - e.x) * dx + (y - e.y) * dy) / max(.0001f, dx * dx + dy * dy), 0.f, 1.f);
        float d = powf(x - e.x - t * dx, 2) + powf(y - e.y - t * dy, 2);
        // Date-supported linework is drawn after reference traces. For
        // coincident paths prefer that visible trace over an older pick.
        if (d < limit || (best >= 0 && d == limit)) {
            best = e.id;
            limit = d;
        }
    }
    return best;
}
// Hue encodes time support. Width and opacity control density only.
static constexpr unsigned RoadDated = 0xf5bc5c, RoadOpen = 0xe59c63, RoadUnknown = 0xebdabe,
                          RoadHypothesis = 0xe4a789, RoadConflict = 0xf1debe;
struct RoadPen {
    unsigned ink;
    float width, opacity, casing, cycle, duty;
};
static float roadDetail(double metres) {
    const float t = clamp(float(log2(10000. / max(10., metres)) / 5.6), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
static RoadPen roadPen(int grade, bool undated, bool oneDate, bool main, float detail, bool curated) {
    // A terrain link has no source date. Short dots distinguish it
    // from both dated dashes and undated reference geometry.
    if (grade == 3)
        return {ModelColour, 1.35f + .36f * detail, .93f, .55f, 5.7f + 1.8f * detail, .30f};
    const unsigned ink = grade == 2 ? RoadHypothesis : undated ? RoadUnknown : oneDate ? RoadOpen : RoadDated;
    float width = undated ? .91f + .85f * detail : 1.42f + .64f * detail;
    float opacity = undated ? .39f + .43f * detail : oneDate ? .78f + .15f * detail : .97f;
    if (!main) {
        width *= .80f;
        opacity *= undated ? .79f : .91f;
    }
    if (curated) {
        width = undated ? 1.18f + .47f * detail : 1.95f + .42f * detail;
        opacity = undated ? .55f + .17f * detail : 1.f;
    }
    const float casing = (undated && !curated ? .08f : .36f) + .32f * detail;
    const float period = grade == 2 ? 6.5f : grade ? 9.5f + detail * 4.5f : 0.f;
    return {ink, width, opacity, casing, period, grade == 2 ? .32f : .71f};
}
vector<Renderer::RoadStroke> roadFocus;
void roadEdge(float x, float y, float u, float v, RoadPen pen, float& phase, bool focus,
              bool wet = false, float length = -1) {
    if (wet)
        pen = {RoadConflict, 1.65f, .56f, 0, 9.f, .26f};
    else if (focus) {
        pen.width = max(2.45f, pen.width + .86f);
        pen.casing = .68f;
        pen.opacity = pen.ink == RoadUnknown ? .82f : 1.f;
    }
    auto& buffer = focus ? roadFocus : gfx.strokes;
    buffer.push_back({x * scale, y * scale, u * scale, v * scale, pen.width * scale, pen.casing * scale,
                      pen.cycle * scale, phase * scale, 2.f / gfx.width, -2.f / gfx.height, pen.duty,
                      focus && !wet ? 2.25f * scale : 0.f, ((pen.ink >> 16) & 255) / 255.f,
                      ((pen.ink >> 8) & 255) / 255.f, (pen.ink & 255) / 255.f, pen.opacity});
    phase = pen.cycle ? fmodf(phase + (length >= 0 ? length : hypotf(x - u, y - v)), pen.cycle) : 0;
}
// The same evidence and visibility rules apply to the original examples
// and the regional inventory. Source dates remain intact for inspection.
enum class RoadTime { Hidden, Reference, Single, Bounded };
static RoadTime roadTime(int start, int end, int year, bool emphasize, bool context) {
    if ((!start || year >= start) && (!end || year <= end)) {
        if (start && end)
            return RoadTime::Bounded;
        if ((start || end) && emphasize)
            return RoadTime::Single;
    }
    return context ? RoadTime::Reference : RoadTime::Hidden;
}
static const wchar_t* referenceCaption() {
    return singleDateRoads ? L"Undated or outside the period" : L"References incl. single limits";
}
static const wchar_t* roadStatus(int start, int end, int year) {
    if (!start && !end)
        return L"Undated alignment";
    if ((start && year < start) || (end && year > end))
        return L"Outside the recorded period";
    return start && end ? L"Within the recorded period" : L"Only one date limit is known";
}
// A view test on entire source features avoids projecting distant roads vertex
// by vertex. The enclosing sphere covers the whole lon/lat box, including all
// interpolated points. Survivors still go through the exact projection and picks.
struct RoadSphere {
    V3 centre;
    double radius;
    explicit RoadSphere(const Box& b) {
        double lon = .5 * Rad * (b.w + b.e), lat = .5 * Rad * (b.s + b.n);
        centre = V3{cos(lon) * cos(lat), sin(lon) * cos(lat), sin(lat)} * Earth;
        radius = .5 * Earth * Rad * (b.e - b.w + b.n - b.s) + 1.;
    }
};
struct RoadView {
    V3 observer, forward, horizontal, vertical;
    double originX, originY;
    array<V3, 4> inward;
    explicit RoadView(const Camera& c) {
        double lon = c.lon * Rad, lat = c.lat * Rad;
        V3 east{-sin(lon), cos(lon), 0}, north{-sin(lat) * cos(lon), -sin(lat) * sin(lon), cos(lat)};
        V3 up{cos(lat) * cos(lon), cos(lat) * sin(lon), sin(lat)};
        auto world = [&](V3 p) { return east * p.x + north * p.y + up * p.z; };
        observer = world(c.eye + V3{0, 0, Earth});
        originX = c.width * .5 * (1 + c.offset);
        originY = c.height * .5;
        forward = world(c.look);
        horizontal = world(c.right) * (c.width * .5 / (c.angle * c.aspect));
        vertical = world(c.up) * (-originY / c.angle);
        // Mirror Camera::project, including the horizontal panel offset.
        inward = {c.look * (c.angle * c.aspect * (1. + c.offset)) + c.right,
                  c.look * (c.angle * c.aspect * (1. - c.offset)) - c.right,
                  c.look * c.angle + c.up, c.look * c.angle - c.up};
        for (auto& plane : inward)
            plane = world(plane) * (1. / plane.length());
    }
    bool projectSeaLevel(V3 point, float& x, float& y, int width, int height) const {
        const V3 delta = point - observer;
        const double depth = delta.dot(forward);
        if (depth <= 0 || point.dot(delta) > 0)
            return false;
        const double inv = 1. / depth;
        x = float(originX + horizontal.dot(delta) * inv);
        y = float(originY + vertical.dot(delta) * inv);
        return x >= 0 && x < width && y >= 0 && y < height;
    }
    bool intersects(const RoadSphere& sphere, double relief = 0) const {
        auto delta = sphere.centre - observer;
        for (const auto& plane : inward)
            if (plane.dot(delta) < -sphere.radius - relief)
                return false;
        return true;
    }
};
// Source features are immutable after loading, in archive ID order.
// Keep the coarsest source-indexed vertices contiguous in Earth coordinates.
// They are used only during wide-view gestures, where vertices are already
// projected at sea level. Each feature retains its own endpoints and phase.
struct CachedRoad {
    RoadSphere sphere;
    const Gazetteer::NetworkRow* row;
    unsigned begin, end;
    int first, last;
};
// Cartographic references accompany only the open study or its river page.
// They obey the physical overlays and R. They create neither water nor road hits.
unsigned shownRiverContext = 0;
static constexpr unsigned contextBlue = 0x5ba4d7;
void paintRiverContext() {
    if (!bookOpen || !gfx.drainageVisible() || state.direct || state.camera.dist > 2700000.)
        return;
    const int id = pageState.id;
    auto context = directory.riverContext.find(id);
    if (context == directory.riverContext.end()) return;
    if (auto found = directory.hellenicGroups.find(id); found != directory.hellenicGroups.end()) {
        const auto& h = found->second;
        if (!showRoads() || !showEastern || (state.material == State::Roads && state.documentedRoadsOnly()) ||
            roadTime(h.first,h.last,state.year,singleDateRoads,networkReference) == RoadTime::Hidden)
            return;
    }
    for (int i = 0; i < int(directory.guideRivers.size()); ++i) {
        const auto& ref = directory.guideRivers[i];
        if (!(context->second & (1u << i)) || !gfx.visible(ref.bounds, 1000)) continue;
        RoadPen pen{contextBlue,1.8f,.96f,.75f,0.f,1.f};
        for (const auto& reach : ref.reaches) {
            bool previous = false;
            float px = 0, py = 0, phase = 0;
            auto sample = [&](double x, double y) {
                float u, v;
                if (!gfx.camera.project(x,y,0,u,v) ||
                    (state.camera.dist < 600000 && !gfx.camera.project(x,y,gfx.heightAt(x,y)*state.gain,u,v))) {
                    previous = false;
                    return;
                }
                u /= scale; v /= scale;
                if (previous && hypotf(u-px,v-py) > .01f) {
                    roadEdge(px,py,u,v,pen,phase,false);
                    shownRiverContext |= 1u << i;
                }
                px = u; py = v;
                previous = true;
            };
            for (size_t k = 0; k < reach.size(); ++k) {
                auto [x,y] = reach[k];
                if (k && state.camera.dist < 200000.) {
                    auto [a,b] = reach[k-1];
                    const int pieces = clamp(int(ceil(hypot(x-a,y-b)*111320/(state.camera.dist*.022))),1,80);
                    for (int j = 1; j < pieces; ++j)
                        sample(lerp(a,x,double(j)/pieces),lerp(b,y,double(j)/pieces));
                }
                sample(x,y);
            }
        }
    }
}
vector<CachedRoad> roadBounds;
vector<unsigned> roadDatedIndices, roadModelIndices;
vector<V3> roadOverview;
void paintReferenceRoads(float detail, const RoadView& view) {
    size_t total = directory.network.size() + directory.hellenicNetwork.size();
    if (roadBounds.size() != total) {
        roadBounds.clear();
        roadBounds.reserve(total);
        roadDatedIndices.clear();
        roadModelIndices.clear();
        roadOverview.clear();
        size_t count = 0;
        for (const auto& item : directory.network)
            count += item.second.keep[2].size();
        roadOverview.reserve(count);
        for (auto* source : {&directory.network, &directory.hellenicNetwork})
        for (const auto& item : *source) {
            const auto& row = item.second;
            unsigned first = unsigned(roadOverview.size());
            if (row.grade == 3)
                roadModelIndices.push_back(unsigned(roadBounds.size()));
            else if (!row.undated())
                roadDatedIndices.push_back(unsigned(roadBounds.size()));
            for (auto index : row.keep[2]) {
                auto [lon, lat] = row.points[index];
                double r = Earth * cos(lat * Rad);
                roadOverview.push_back({r * cos(lon * Rad), r * sin(lon * Rad), Earth * sin(lat * Rad)});
            }
            roadBounds.push_back({RoadSphere(row.bounds), &row, first, unsigned(roadOverview.size()),
                                  row.first, row.last});
        }
    }
    gfx.strokes.clear();
    paintRiverContext();
    const double metres = state.camera.dist * .808 / max(1.f, H);
    const int lod = metres > 4200 ? 2 : metres > 1100 ? 1 : metres > 180 ? 0 : -1;
    // Limit the coarser preview to roughly two logical pixels of source error.
    // Never use it where clipping subdivides segments or samples terrain/water.
    const bool preview = !printing && inMotion() && state.camera.dist >= 850000 && metres >= 1150;
    // A regional guide subtly reinforces its pale reference strokes without
    // promoting them into the selected year's evidence.
    const auto browse = bookOpen ? directory.hellenicGroups.find(pageState.id) : directory.hellenicGroups.end();
    const int section = browse != directory.hellenicGroups.end() && browse->second.eastern &&
                        browse->second.kind.empty() ? pageState.id : -1;
    const bool itinerary = browse != directory.hellenicGroups.end() && browse->second.isItinerary();
    const bool strict = state.material == State::Roads && state.documentedRoadsOnly();
    // Paint models under the other roads. Their opt-in pass never promotes
    // undated source traces or scans the whole archive on its own.
    for (int pass = -1; pass < 2; ++pass) {
        const bool model = pass < 0;
        if ((model && (!modelledRoads || strict)) || (!pass && !networkReference))
            continue;
        const auto& indices = model ? roadModelIndices : roadDatedIndices;
        const size_t count = pass ? indices.size() : roadBounds.size();
        for (size_t index = 0; index < count; ++index) {
            const auto& cached = roadBounds[pass ? indices[index] : index];
            if ((cached.row->grade == 3) != model) continue;
            const bool hellenic = cached.row->id >= Gazetteer::hellenicBase;
            const bool eastern = cached.row->id >= Gazetteer::easternBase;
            if (!model && !(eastern ? showEastern : hellenic ? showHellenistic : showItiner)) continue;
            auto period = model ? RoadTime::Reference :
                roadTime(cached.first, cached.last, state.year, singleDateRoads, networkReference);
            const bool reference = period == RoadTime::Reference;
            if (period == RoadTime::Hidden || reference != (pass <= 0) || !view.intersects(cached.sphere))
                continue;
            const auto& row = *cached.row;
            const int fid = row.id;
            if ((strict && row.grade) || (row.grade == 2 && !networkHypotheses) ||
                (!preview && !gfx.visible(row.bounds, 20000)))
                continue;
            RoadPen pen = roadPen(row.grade, reference, period == RoadTime::Single, row.mainRoad, detail, hellenic);
            if (model && directory.all[row.article].key.starts_with(L"road-east-geo-span-")) {
                pen.ink = SpanColour;
                pen.cycle *= 1.30f;
                pen.duty = .24f;
            }
            if (!model && section >= 0 && eastern && reference &&
                (section == directory.easternIndex || directory.hellenicGroups.at(row.article).parent == section)) {
                pen.width += .32f;
                pen.opacity += .13f;
            }
            if (hellenic && !reference) pen.ink = eastern ? EasternColour : HellenicColour;
            const bool competing = eastern && !directory.hellenicGroups.at(row.article).alternatives.empty();
            const bool comparing = competing && bookOpen && pageState.id == row.article;
            const bool focus = bookOpen &&
                ((hellenic && !eastern && pageState.id == directory.hellenicIndex) || directory.inNamedRoad(pageState.id, fid) ||
                 (itinerary && eastern && directory.hellenicGroups.at(row.article).sourceItinerary == pageState.id) ||
                 (pageState.id == directory.networkIndex && pageState.roadId == fid) ||
                 (row.article >= 0 && pageState.id == row.article &&
                  (competing ? browse->second.highlights(pageState.roadId, fid) :
                   (pageState.roadId < 0 || pageState.roadId == fid))));
            // A comparison is local to the article. No source, date or user filter changes.
            if (competing && !focus) {
                pen.width *= comparing ? .65f : .86f;
                pen.opacity *= comparing ? .48f : .80f;
                pen.casing *= .68f;
            }
            float px = 0, py = 0, phase = 0;
            bool last = false, any = false, water = false;
            auto projected = [&](float u, float v, int wet) {
                u /= scale;
                v /= scale;
                if (last) {
                    const float dx = u - px, dy = v - py;
                    float d = preview ? sqrtf(dx * dx + dy * dy) : hypotf(dx, dy);
                    if (d < .035f)
                        return;
                    if (!any) {
                        if (competing) alternativeArticle = row.article;
                        if (eastern) ++easternVisible;
                        else if (hellenic) ++hellenicVisible;
                        else ++roadTally[row.grade == 2 ? 3 : reference ? 2 : row.open() ? 1 : 0];
                        any = true;
                    }
                    if (!printing && !hidden)
                        networkPicks.push_back({px, py, u, v, fid});
                    // A source trace can cross the model water mask. Retain
                    // its actual position but never draw that part as a solid road.
                    bool conflict = water || wet > 0;
                    waterOverlap |= conflict;
                    roadEdge(px, py, u, v, pen, phase, focus, conflict, d);
                }
                water = wet > 0;
                px = u;
                py = v;
                last = true;
            };
            if (preview && reference && !focus) {
                for (unsigned k = cached.begin; k < cached.end; ++k) {
                    float u, v;
                    if (view.projectSeaLevel(roadOverview[k], u, v, gfx.camera.width, gfx.camera.height))
                        projected(u, v, 0);
                    else
                        last = false;
                }
                continue;
            }
            auto point = [&](double x, double y) {
                float u, v;
                if (!gfx.camera.project(x, y, 0, u, v)) {
                    last = false;
                    return;
                }
                int wet = 0;
                if (state.camera.dist < 600000 &&
                    !gfx.camera.project(x, y, gfx.heightAt(x, y, -1, &wet) * state.gain, u, v)) {
                    last = false;
                    return;
                }
                projected(u, v, wet);
            };
            size_t n = lod < 0 ? row.points.size() : row.keep[lod].size();
            double a = 0, b = 0;
            for (size_t k = 0; k < n; ++k) {
                auto [x, y] = row.points[lod < 0 ? k : row.keep[lod][k]];
                if (k && state.camera.dist < 850000) {
                    int pieces =
                        clamp(int(ceil(hypot(x - a, y - b) * 111320 / (state.camera.dist * .022))), 1, 500);
                    for (int j = 1; j < pieces; ++j)
                        point(lerp(a, x, double(j) / pieces), lerp(b, y, double(j) / pieces));
                }
                point(x, y);
                a = x;
                b = y;
            }
        }
    }
}
