// Local water and terrain belong to their footprint, not the current camera target.
// Each resident study has its own coast field and dated interpretation.
struct StudyPage {
    vector<short> z;
    vector<unsigned> flags;
    vector<signed char> edge;
    ComPtr<ID3D11ShaderResourceView> elevationView, flagsView, edgeView;
    int version = -1, edgeVersion = -1;
    double weight = 0;
};
array<StudyPage, 10> studies{};
int lightingGrid = -1;
bool studiesPending = false;
int studyAt(double x, double y, bool requireZ = false) const {
    for (int i = 0; i < int(patches.size()); ++i)
        if (studies[i].weight > 0 && (!requireZ || !studies[i].z.empty()) && patches[i].box.contains(x, y))
            return i;
    return -1;
}
int detailAt(double x, double y) const {
    return studyAt(x, y, true);
}
int maskIndex() const {
    return active < 0 ? 0 : studies[active].version;
}
double rangeTo(const Box& b) const {
    const auto& t = state.camera;
    double a = clamp(t.x, b.w, b.e), c = clamp(t.y, b.s, b.n);
    double d = sin(.5 * Rad * (a - t.x)), e = sin(.5 * Rad * (c - t.y));
    return 2 * Earth * asin(sqrt(clamp(e * e + d * d * cos(t.y * Rad) * cos(c * Rad), 0., 1.)));
}
bool visible(const Box& b, double guard = 0) const {
    const auto& t = state.camera;
    // Conservative bounding circle for a tilted view. Include off-centre framing.
    double aspect = max(width, height) / double(max(1, min(width, height)));
    double q = .405 * hypot(1., 1.55 * aspect);
    double horizon = Earth * acos(Earth / (Earth + t.dist + 12000)) + t.dist * sin(t.tilt * Rad);
    double extent = t.dist * q / max(.001, cos(t.tilt * Rad) - q * sin(t.tilt * Rad));
    return rangeTo(b) < guard + min(horizon, extent * 1.23 + 42000);
}
// Only a single additional study can be under construction. All input
// belongs to the job. It never touches the immediate context, active
// study slots, global camera state or mutable renderer fields.
struct StudyTask {
    int index = -1, version = -1;
    StudyPage page;
    ComPtr<ID3D11Device> gpu;
    vector<unsigned char> supported;
};
future<StudyPage> studyJob;
int studyJobIndex = -1;
bool studiesLoading = false, studyWorkerFailed = false;

StudyTask takeStudy(int i, int version) {
    StudyTask job;
    job.index = i;
    job.version = version;
    job.gpu = device;
    swap(job.page, studies[i]);
    const auto& p = patches[i];
    // For both Nile patches the underlying water support is the same
    // for all dates. Keep its coast field even when mask flags change.
    bool delta = p.file == L"nile" || p.file == L"canopic";
    if (!delta && job.page.edgeVersion != version)
        job.page.edge.clear();
    if (delta && job.page.edge.empty()) {
        // Snapshot just the overlapping coarse cells so background work
        // never borrows the renderer's large global arrays.
        int nw = globalBox.index(p.box.w, p.box.n, 14400, 7200);
        int se = globalBox.index(p.box.e, p.box.s, 14400, 7200);
        for (int row = nw / 14400; row <= se / 14400; ++row)
            for (int col = nw % 14400; col <= se % 14400; ++col) {
                int k = row * 14400 + col;
                job.supported.push_back(marine[k] || wet[k] == 2);
            }
    }
    return job;
}

static StudyPage prepareStudy(StudyTask job) {
    const auto& p = patches[job.index];
    auto& page = job.page;
    int version = job.version;
    auto upload = [&](DXGI_FORMAT format, unsigned bytes, const void* data,
                      ComPtr<ID3D11ShaderResourceView>& view) {
        view = staticTexture(job.gpu.Get(), p.w, p.h, format, bytes, data);
    };
    if (page.version < 0) {
        if (p.unit > 0) {
            page.z = binary<short>(p.file + L".i16", p.w * p.h);
            upload(DXGI_FORMAT_R16_SNORM, 2, page.z.data(), page.elevationView);
        }
        if (p.mask) {
            page.flags = binary<unsigned>(p.file + L".rgba", p.w * p.h);
            upload(DXGI_FORMAT_R8G8B8A8_UINT, 4, page.flags.data(), page.flagsView);
        }
    }
    if (page.edge.empty()) {
        vector<unsigned char> water(p.w * p.h);
        if (!p.mask) {
            for (int k = 0; k < p.w * p.h; k++)
                water[k] = page.z[k] == 0;
        } else if (!job.supported.empty()) {
            int nw = globalBox.index(p.box.w, p.box.n, 14400, 7200);
            int se = globalBox.index(p.box.e, p.box.s, 14400, 7200);
            int stride = se % 14400 - nw % 14400 + 1;
            vector<int> columns(p.w);
            for (int col = 0; col < p.w; ++col) {
                double x = lerp(p.box.w, p.box.e, (col + .5) / p.w);
                columns[col] = globalBox.index(x, globalBox.n, 14400, 7200) - nw % 14400;
            }
            for (int row = 0; row < p.h; ++row) {
                double y = lerp(p.box.n, p.box.s, (row + .5) / p.h);
                int base = (globalBox.index(globalBox.w, y, 14400, 7200) / 14400 - nw / 14400) * stride;
                for (int col = 0; col < p.w; ++col) {
                    int k = row * p.w + col;
                    water[k] = job.supported[base + columns[col]] ? page.flags[k] & 255 : 0;
                }
            }
        } else {
            for (int k = 0; k < p.w * p.h; k++) {
                unsigned v = page.flags[k], kind = version ? (v >> (8 * version)) & 255 : 0;
                water[k] = kind == 1 || kind == 3 ? 1 : kind == 2 || kind == 4 ? 0 : v & 255;
            }
        }
        page.edge = contour(move(water), p.w, p.h);
        page.edgeView.Reset();
    }
    if (!page.edgeView)
        upload(DXGI_FORMAT_R8_SNORM, 1, page.edge.data(), page.edgeView);
    page.edgeVersion = page.version = version;
    return move(job.page);
}

void bindStudy(int i, StudyPage page) {
    tex[38 + i] = page.elevationView;
    tex[48 + i] = page.flagsView;
    tex[58 + i] = page.edgeView;
    studies[i] = move(page);
}

void updateStudies() {
    ensure(patches.size() <= studies.size(), "Too many regional study grids");
    lightingGrid = -1;
    studiesPending = false;
    bool stream = allowStreaming && !warp && !studyWorkerFailed;
    // Exports and explicit synchronous reads always wait for the exact
    // field. Interactive draws only consume completed immutable textures.
    if (studyJob.valid() && ((!stream && !cameraInMotion) ||
                             studyJob.wait_for(chrono::seconds(0)) == future_status::ready)) {
        bindStudy(studyJobIndex, studyJob.get());
        studyJobIndex = -1;
    }
    double nearest = 1e10, best = 1e10;
    int request = -1, requestedVersion = -1;
    for (int i = 0; i < int(patches.size()); i++) {
        const auto& p = patches[i];
        auto& page = studies[i];
        double range = p.file == L"pharos" ? 50000. : p.file == L"canopic" ? 180000. : 1000000.;
        double f = clamp((1.20 - state.camera.dist / range) * 5., 0., 1.);
        page.weight = 0;
        if (!available[i] || f <= 0 || !visible(p.box)) {
            if (!cameraInMotion && page.version >= 0 && (f <= 0 || !visible(p.box, 120000))) {
                // Retain just one byte per cell for a return visit. Drop
                // all GPU views, heights and four-channel flags at rest.
                StudyPage cached;
                cached.edge = move(page.edge);
                cached.edgeVersion = page.edgeVersion;
                bindStudy(i, move(cached));
            }
            continue;
        }
        int version = state.direct || !p.mask || p.date != state.year ? 0
                      : p.file == L"tyre" && state.variant % 2        ? 2
                                                                      : 1;
        double distance = rangeTo(p.box);
        if (page.version != version) {
            if (stream || cameraInMotion) {
                studiesPending = true;
                if (stream && !studyJob.valid() && distance < best) {
                    best = distance;
                    request = i;
                    requestedVersion = version;
                }
                continue;
            }
            bindStudy(i, prepareStudy(takeStudy(i, version)));
        }
        page.weight = f * f * (3 - 2 * f);
        if (!page.z.empty() && distance < nearest) {
            lightingGrid = i;
            nearest = distance;
        }
    }
    if (request >= 0) {
        try {
            studyJob = async(launch::async, prepareStudy, takeStudy(request, requestedVersion));
            studyJobIndex = request;
        } catch (const system_error&) {
            // If the system cannot create a worker, resolve on the next
            // stationary draw instead of leaving a permanently empty grid.
            studyWorkerFailed = true;
        }
    }
    studiesLoading = studyJob.valid() || (studiesPending && stream);
    tex[6] = lightingGrid < 0 ? nullptr : tex[38 + lightingGrid].Get();
    active = studyAt(state.camera.x, state.camera.y);
}
