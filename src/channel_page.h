// A coarse index over consecutive blocks preserves the exact input order
// of candidates and keeps the source row numbers stable for hit testing.
struct ReachBlock {
    double w = 180, s = 90, e = -180, n = -90;
    unsigned first = 0, last = 0;
};
vector<ReachBlock> reachBlocks;
vector<unsigned> wideIndices, localIndices;
vector<unsigned char> maskedReach;
vector<int> indexedPhases;
// Keep the last few wide fields for a return pan or zoom. Never cache a
// field carrying dated bed elevations. All positions are exact page keys.
struct BroadView {
    double x = 0, y = 0, span = 0;
    unsigned long long used = 0;
    vector<int> phases;
    vector<unsigned> reaches;
    ComPtr<ID3D11ShaderResourceView> source, tentative;
    bool marked = false;
};
array<BroadView, 3> wideFields;
unsigned long long fieldClock = 0;
bool recallBroad(double x, double y, double span) {
    for (auto& page : wideFields) {
        if (!page.source || page.x != x || page.y != y || page.span != span ||
            (layers.highlight && !page.marked) || page.phases != currentPhases)
            continue;
        page.used = ++fieldClock;
        pageReaches = page.reaches;
        tex[34] = page.source;
        if (layers.highlight) tex[89] = page.tentative;
        return true;
    }
    return false;
}
void rememberBroad(double x, double y, double span) {
    auto& broad = *min_element(wideFields.begin(), wideFields.end(),
                              [](const auto& a, const auto& b) { return a.used < b.used; });
    ComPtr<ID3D11Resource> field;
    tex[34]->GetResource(&field);
    if (!broad.source) {
        ComPtr<ID3D11Texture2D> grid;
        if (FAILED(field.As(&grid)))
            return;
        D3D11_TEXTURE2D_DESC desc{};
        grid->GetDesc(&desc);
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.MiscFlags = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        ComPtr<ID3D11Texture2D> copy;
        if (FAILED(device->CreateTexture2D(&desc, nullptr, &copy)) ||
            FAILED(device->CreateShaderResourceView(copy.Get(), nullptr, &broad.source)))
            return;
    }
    ComPtr<ID3D11Resource> copy;
    broad.source->GetResource(&copy);
    ctx->CopyResource(copy.Get(), field.Get());
    broad.used = ++fieldClock;
    broad.span = span;
    broad.x = x;
    broad.y = y;
    broad.phases = currentPhases;
    broad.reaches = pageReaches;
    broad.marked = layers.highlight;
    broad.tentative = tex[89];
}
struct ChannelCompute {
    ComPtr<ID3D11ComputeShader> sections, pack;
    ComPtr<ID3D11Buffer> config, selection;
    ComPtr<ID3D11ShaderResourceView> rows, indices, packed;
    ComPtr<ID3D11UnorderedAccessView> scratch, result;
    bool failed = false;
} gpuPage;
static int units(double x) {
    return int(round(x * 4194304.));
}
void indexReaches() {
    for (unsigned i = 0; i < drainage.size();) {
        ReachBlock q;
        q.first = i;
        q.last = min(unsigned(drainage.size()), i + 48);
        for (; i < q.last; i++) {
            auto& a = drainage[i];
            q.w = min(q.w, min(a.x, a.a));
            q.e = max(q.e, max(a.x, a.a));
            q.s = min(q.s, min(a.y, a.b));
            q.n = max(q.n, max(a.y, a.b));
        }
        reachBlocks.push_back(q);
    }
}
bool setupChannels() {
    auto& g = gpuPage;
    if (g.failed || warp || drainage.empty() || drainage.size() > 65535u * 64u)
        return false;
    if (g.result)
        return true;
    struct Line {
        int x, y;
        float dx, dy, start, end, aspect, rank;
    };
    try {
        vector<Line> memory;
        memory.reserve(drainage.size());
        for (auto& s : drainage)
            memory.push_back({units(s.x), units(s.y), float(s.a - s.x), float(s.b - s.y), float(s.startWidth),
                              float(s.endWidth), float(max(.15, cos((s.y + s.b) * .5 * Rad))), float(s.rank)});
        check(device->CreateComputeShader(Sections, sizeof Sections, nullptr, &g.sections));
        check(device->CreateComputeShader(PackPage, sizeof PackPage, nullptr, &g.pack));
        D3D11_BUFFER_DESC b{};
        b.ByteWidth = 16;
        b.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(device->CreateBuffer(&b, nullptr, &g.config));
        b.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        b.Usage = D3D11_USAGE_DYNAMIC;
        b.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        b.ByteWidth = UINT(memory.size() * 4);
        check(device->CreateBuffer(&b, nullptr, &g.selection));
        D3D11_SHADER_RESOURCE_VIEW_DESC view{};
        view.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        view.Buffer.NumElements = UINT(memory.size());
        view.Format = DXGI_FORMAT_R32_UINT;
        check(device->CreateShaderResourceView(g.selection.Get(), &view, &g.indices));
        b.Usage = D3D11_USAGE_IMMUTABLE;
        b.CPUAccessFlags = 0;
        b.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        b.StructureByteStride = sizeof(Line);
        b.ByteWidth = UINT(memory.size() * sizeof(Line));
        D3D11_SUBRESOURCE_DATA init{memory.data(), 0, 0};
        ComPtr<ID3D11Buffer> lines;
        check(device->CreateBuffer(&b, &init, &lines));
        view.Format = DXGI_FORMAT_UNKNOWN;
        check(device->CreateShaderResourceView(lines.Get(), &view, &g.rows));
        D3D11_TEXTURE2D_DESC t{};
        t.Width = t.Height = 3072;
        t.Format = DXGI_FORMAT_R32_UINT;
        t.SampleDesc.Count = t.MipLevels = t.ArraySize = 1;
        t.BindFlags = D3D11_BIND_UNORDERED_ACCESS;
        ComPtr<ID3D11Texture2D> scratch, output;
        check(device->CreateTexture2D(&t, nullptr, &scratch));
        check(device->CreateUnorderedAccessView(scratch.Get(), nullptr, &g.scratch));
        t.Format = DXGI_FORMAT_R8_UNORM;
        t.MipLevels = 0;
        t.BindFlags |= D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        t.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        check(device->CreateTexture2D(&t, nullptr, &output));
        check(device->CreateShaderResourceView(output.Get(), nullptr, &g.packed));
        D3D11_UNORDERED_ACCESS_VIEW_DESC v{};
        v.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
        v.Format = t.Format;
        check(device->CreateUnorderedAccessView(output.Get(), &v, &g.result));
        return true;
    } catch (const runtime_error&) {
        gpuPage = {};
        gpuPage.failed = true;
        return false;
    }
}
void widePage(double x, double y, double span, bool extra) {
    auto& g = gpuPage;
    struct Config {
        int x, y;
        float span;
        unsigned count;
    } data{units(x), units(y), float(span), unsigned(wideIndices.size())};
    ctx->UpdateSubresource(g.config.Get(), 0, nullptr, &data, 0, 0);
    if (data.count) {
        D3D11_MAPPED_SUBRESOURCE map{};
        check(ctx->Map(g.selection.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map));
        memcpy(map.pData, wideIndices.data(), sizeof(unsigned) * data.count);
        ctx->Unmap(g.selection.Get(), 0);
    }
    ID3D11ShaderResourceView* clear[3]{};
    ctx->PSSetShaderResources(34, 1, clear);
    ctx->VSSetShaderResources(34, 1, clear);
    UINT zero[4]{};
    ctx->ClearUnorderedAccessViewUint(g.scratch.Get(), zero);
    ID3D11UnorderedAccessView* uavs[] = {g.scratch.Get(), g.result.Get()};
    ctx->CSSetUnorderedAccessViews(0, 2, uavs, nullptr);
    ctx->CSSetConstantBuffers(0, 1, g.config.GetAddressOf());
    ID3D11ShaderResourceView* srvs[] = {g.rows.Get(), g.indices.Get(), extra ? tex[34].Get() : nullptr};
    ctx->CSSetShaderResources(0, 3, srvs);
    if (data.count) {
        ctx->CSSetShader(g.sections.Get(), nullptr, 0);
        ctx->Dispatch((data.count + 63) / 64, 1, 1);
    }
    ctx->CSSetShader(g.pack.Get(), nullptr, 0);
    ctx->Dispatch(192, 192, 1);
    uavs[0] = uavs[1] = nullptr;
    ctx->CSSetUnorderedAccessViews(0, 2, uavs, nullptr);
    ctx->CSSetShaderResources(0, 3, clear);
    ctx->CSSetShader(nullptr, nullptr, 0);
    tex[34] = g.packed;
    ctx->GenerateMips(tex[34].Get());
}
void selectReaches(double x, const Box& b, double margin, bool gpu) {
    if (reachBlocks.empty())
        indexReaches();
    if (indexedPhases != currentPhases || maskedReach.empty()) {
        indexedPhases = currentPhases;
        maskedReach.assign(axisIds.size() + 1, 0);
        for (int index : currentPhases) {
            auto& p = phases[index];
            if (p.mask.empty())
                continue;
            for (size_t i = 0; i < axisIds.size(); ++i)
                if (find(p.affected.begin(), p.affected.end(), axisIds[i]) != p.affected.end())
                    maskedReach[i + 1] = 1;
        }
    }
    localIndices.clear();
    wideIndices.clear();
    for (auto& q : reachBlocks) {
        if (q.s > b.n + margin || q.n < b.s - margin)
            continue;
        double off = round((x - (q.w + q.e) * .5) / 360) * 360;
        if (q.e - q.w < 180 && (q.w + off > b.e + margin || q.e + off < b.w - margin))
            continue;
        for (unsigned i = q.first; i < q.last; i++) {
            auto& s = drainage[i];
            if (min(s.y, s.b) > b.n + margin || max(s.y, s.b) < b.s - margin)
                continue;
            double wrap = round((x - s.x) / 360) * 360;
            if (min(s.x, s.a) + wrap > b.e + margin || max(s.x, s.a) + wrap < b.w - margin)
                continue;
            if (s.reach)
                pageReaches.push_back(i);
            if (gpu && !s.tentative && s.reach && (s.reach >= maskedReach.size() || !maskedReach[s.reach]))
                wideIndices.push_back(i);
            else
                localIndices.push_back(i);
        }
    }
}
