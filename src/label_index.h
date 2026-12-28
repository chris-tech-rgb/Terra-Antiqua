// The directory is immutable after load. Keep fixed editorial decisions
// separate from visibility, projection, year and water checks.
struct LabelRow {
    double latitude;
    int id, category;
};
vector<LabelRow> fixedRows, namedRows;
vector<int> allAlternates, namedAlternates, labelRanks;
vector<unsigned char> unnamedLake;

// Each run covers consecutive edges of one part. Adjacent runs share a
// vertex. The last run includes the edge back to the start when required.
// A horizontal ray can ignore whole runs outside its latitude band or
// wholly to its left, including the one-metre picker's tolerance.
struct LabelRun {
    unsigned first, last, close;
    int south, north, east;
};
vector<LabelRun> labelRuns;
vector<size_t> labelOffsets;
void indexLabels() {
    auto& items = directory.all;
    priorities.assign(items.size(), 5);
    vector<unsigned char> hasRoute(items.size());
    for (auto& p : labels)
        if (p.feature >= 0)
            priorities[p.feature] = min(priorities[p.feature], p.rank);
    for (auto i : directory.river)
        if (i >= 0)
            hasRoute[i] = 1;
    fixedRows.clear();
    namedRows.clear();
    allAlternates.clear();
    namedAlternates.clear();
    labelRanks.resize(items.size());
    unnamedLake.resize(items.size());
    for (int i = 0; i < int(items.size()); ++i) {
        auto& e = items[i];
        double km = e.shapes ? 111.2 * max((e.east - e.west) * cos(e.y * Rad), e.north - e.south) : 0;
        int rank = km > 900 ? 0 : km > 390 ? 1 : km > 105 ? 2 : km > 30 ? 3 : 4;
        if (e.category == 2 && km > 300)
            rank = 1;
        labelRanks[i] = min(priorities[i], rank);
        unnamedLake[i] = e.category == 2 && e.en.starts_with(L"Unnamed ");
        if (i >= directory.physical && e.category == 2 &&
            (e.key.starts_with(L"basin-") || e.key == L"water-fucino"))
            continue;
        if (e.directoryOnly() || e.category == Gazetteer::Settlement)
            continue; // A reading category, never a label at any scale.
        if (e.key.starts_with(L"strait-") && e.category == 1)
            labelRanks[i] = min(labelRanks[i], 2);
        if (e.category >= 17) {
            bool prominent = e.category == 17 || e.category == 18 || e.category == 19 || e.category == 28;
            labelRanks[i] = e.category == 17 || e.category == 28 ? 0 : prominent ? 2 : 4;
            if (prominent)
                priorities[i] = 1;
            continue;
        }
        if (e.category == 3 && hasRoute[i])
            continue;
        fixedRows.push_back({e.y, i, e.category});
        if (!unnamedLake[i])
            namedRows.push_back(fixedRows.back());
    }
    for (int n = 0; n < int(directory.alternatives.size()); ++n) {
        allAlternates.push_back(n);
        if (!unnamedLake[directory.alternatives[n].first])
            namedAlternates.push_back(n);
    }
    labelRuns.clear();
    labelOffsets.clear();
    labelOffsets.reserve(directory.parts.size() + 1);
    auto& pts = directory.points;
    for (auto& part : directory.parts) {
        labelOffsets.push_back(labelRuns.size());
        if (items[part.row].category == 3)
            continue; // Channel labels always follow the current geometry.
        unsigned end = part.first + part.count;
        for (unsigned i = part.first; i < end;) {
            if (pts[i].x == INT_MIN) {
                ++i;
                continue;
            }
            unsigned start = i;
            while (i < end && pts[i].x != INT_MIN)
                ++i;
            for (unsigned j = start;;) {
                unsigned last = j + min(32u, i - 1 - j);
                bool close = last == i - 1 && (i < end || part.kind == 2);
                auto a = pts[close ? start : j];
                LabelRun run{j, last, close ? start : ~0u, a.y, a.y, a.x};
                for (unsigned k = j; k <= last; ++k) {
                    run.south = min(run.south, pts[k].y);
                    run.north = max(run.north, pts[k].y);
                    run.east = max(run.east, pts[k].x);
                }
                labelRuns.push_back(run);
                if (last == i - 1)
                    break;
                j = last;
            }
        }
    }
    labelOffsets.push_back(labelRuns.size());
}

// Same one-metre query, ring parity, nearest-edge score and tie order as
// Gazetteer::nearby. Filter by the current label controls before walking
// edges. The interactive point picker continues using its own tolerance.
template <class Accept, class Emit>
void viewportLabels(double lon, double lat, Accept accept, Emit emit) const {
    if (directory.offsets.empty())
        return;
    constexpr double dy = .00025, limit = dy * 1e6;
    double aspect = max(.02, cos(lat * Rad)), dx = dy / aspect;
    map<int, double> scores;
    auto& pts = directory.points;
    for (int y = max(0, int(90 - lat - dy)); y <= min(179, int(90 - lat + dy)); ++y)
        for (int x = int(floor(180 + lon - dx)); x <= int(180 + lon + dx); ++x) {
            int cell = y * 360 + (x + 360) % 360;
            double px = (lon + (x < 0 ? 360 : x >= 360 ? -360 : 0)) * 1e6, py = lat * 1e6;
            for (unsigned a = directory.offsets[cell]; a < directory.offsets[cell + 1]; ++a) {
                unsigned part = directory.refs[a];
                auto& p = directory.parts[part];
                if (px < p.w - dx * 1e6 || px > p.e + dx * 1e6 || py < p.s - limit || py > p.n + limit ||
                    !accept(int(p.row)))
                    continue;
                double d = 1.e30;
                bool inside = false;
                for (size_t j = labelOffsets[part]; j < labelOffsets[part + 1]; ++j) {
                    auto& run = labelRuns[j];
                    // One additional microdegree keeps roundoff away from
                    // the exact distance threshold used in the final test.
                    if (run.north < py - limit - 1 || run.south > py + limit + 1 ||
                        run.east < px - dx * 1e6 - 1)
                        continue;
                    double ux = (pts[run.first].x - px) * aspect, uy = pts[run.first].y - py;
                    if (run.first == p.first || pts[run.first - 1].x == INT_MIN)
                        d = min(d, hypot(ux, uy));
                    auto step = [&](unsigned k) {
                        double vx = (pts[k].x - px) * aspect, vy = pts[k].y - py;
                        double u = vx - ux, v = vy - uy;
                        if ((vy > 0) != (uy > 0) && ux - u * uy / v > 0)
                            inside = !inside;
                        if (min(ux, vx) <= limit + 1 && max(ux, vx) >= -limit - 1 && min(uy, vy) <= limit + 1 &&
                            max(uy, vy) >= -limit - 1) {
                            double t = clamp(-(ux * u + uy * v) / max(1.e-12, u * u + v * v), 0., 1.);
                            d = min(d, hypot(ux + t * u, uy + t * v));
                        }
                        ux = vx;
                        uy = vy;
                    };
                    for (unsigned k = run.first + 1; k <= run.last; ++k)
                        step(k);
                    if (run.close != ~0u)
                        step(run.close);
                }
                double score;
                if (p.kind == 2 && inside)
                    score = (directory.all[p.row].category == 2 ? 1.1 : 2.) +
                            log1p((p.e * 1. - p.w) * (p.n * 1. - p.s) * 1.e-12) * .1;
                else if (d <= limit)
                    score = (p.kind == 2 ? 3. : 0.) + d / limit;
                else
                    continue;
                auto it = scores.find(p.row);
                if (it == scores.end() || score < it->second)
                    scores[p.row] = score;
            }
        }
    vector<pair<double, int>> order;
    for (auto [row, score] : scores)
        order.push_back({score, row});
    sort(order.begin(), order.end());
    for (auto& pair : order)
        emit(pair.second);
}

// At regional scales every candidate first has to pass Camera::project
// at zero height. Enclose all straight interpolants in a sphere about
// the centre of their lon/lat box. A degree of longitude is never longer
// than a degree of latitude. A wide dateline box merely rejects less.
static bool labelBlockVisible(double w, double s, double e, double n) {
    const auto& camera = gfx.camera;
    double dx = ((w + e) * .5 - camera.lon) * Rad, a = camera.lat * Rad, b = (s + n) * .5 * Rad;
    V3 q{sin(dx) * cos(b), cos(a) * sin(b) - sin(a) * cos(dx) * cos(b),
         sin(a) * sin(b) + cos(a) * cos(b) * cos(dx)};
    V3 origin = camera.eye + V3{0, 0, Earth};
    V3 p = q * Earth - origin;
    // Inflate the sphere before testing the horizon, eye and four side
    // planes. Each plane bound uses an upper bound on its normal length.
    double radius = Earth * (e - w + n - s) * (.5 * Rad) + 10.;
    double d = p.dot(camera.look);
    if (d < -radius || q.dot(p) > radius * origin.length() / Earth)
        return false;
    double vertical = camera.angle;
    if (abs(p.dot(camera.up)) > d * vertical + radius * (1 + vertical))
        return false;
    double u = p.dot(camera.right);
    double leftPlane = (1 + camera.offset) * vertical * camera.aspect;
    double rightPlane = (1 - camera.offset) * vertical * camera.aspect;
    return u >= -d * leftPlane - radius * (1 + abs(leftPlane)) &&
           u <= d * rightPlane + radius * (1 + abs(rightPlane));
}

struct LabelPoint {
    int id, rank;
    float u, v;
    double distance;
};
static constexpr unsigned labelBatchSize = 256;
struct LabelBatch {
    // Two offers per segment. Avoid allocation in the worker callbacks.
    array<LabelPoint, 2 * labelBatchSize> points;
    unsigned count;
    LabelBatch() noexcept : count(0) {}
};
vector<LabelBatch> labelBatches;

// The UI thread helps process batches, then replays the results in source
// order. Workers only read the current frame and write to their own batch.
// Neither D2D nor any mutable label placement state crosses the thread boundary.
template <class Job> struct LabelJobs {
    Job& prepare;
    LONG count;
    volatile LONG next;
    void run() {
        for (;;) {
            LONG i = InterlockedIncrement(&next) - 1;
            if (i >= count)
                return;
            prepare(unsigned(i));
        }
    }
    static void CALLBACK work(PTP_CALLBACK_INSTANCE, void* context, PTP_WORK) {
        static_cast<LabelJobs*>(context)->run();
    }
};
template <class Job> static void prepareLabels(unsigned count, Job& prepare) {
    LabelJobs<Job> jobs{prepare, LONG(count), 0};
    SYSTEM_INFO system{};
    GetSystemInfo(&system);
    unsigned workers = min({count, unsigned(system.dwNumberOfProcessors), 12u});
    PTP_WORK work =
        workers > 1 && count >= 8 ? CreateThreadpoolWork(&LabelJobs<Job>::work, &jobs, nullptr) : nullptr;
    if (work)
        for (unsigned i = 1; i < workers; ++i)
            SubmitThreadpoolWork(work);
    jobs.run();
    if (work) {
        // Every batch has now been claimed. Cancel unused queued work.
        WaitForThreadpoolWorkCallbacks(work, TRUE);
        CloseThreadpoolWork(work);
    }
}
