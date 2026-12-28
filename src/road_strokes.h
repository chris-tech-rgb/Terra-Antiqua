// Stream transient projected edges once. The same stroke pass serves
// normal navigation, the unobstructed view and the frozen image export.
struct RoadStroke {
    float x, y, u, v, width, outline, cycle, phase, sx, sy, duty, unused, r, g, b, a;
};
vector<RoadStroke> strokes;
ComPtr<ID3D11Buffer> strokeBuffer;
ComPtr<ID3D11VertexShader> roadVs;
ComPtr<ID3D11PixelShader> roadPs;
ComPtr<ID3D11InputLayout> strokeLayout;
ComPtr<ID3D11BlendState> strokeBlend;
unsigned strokeCapacity = 0;
void drawStrokes() {
    if (strokes.empty())
        return;
    if (!strokeBlend) {
        D3D11_INPUT_ELEMENT_DESC attributes[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
            {"TEXCOORD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1}};
        check(device->CreateInputLayout(attributes, 4, RoadVS, sizeof RoadVS, &strokeLayout));
        check(device->CreateVertexShader(RoadVS, sizeof RoadVS, nullptr, &roadVs));
        check(device->CreatePixelShader(RoadPS, sizeof RoadPS, nullptr, &roadPs));
        D3D11_BLEND_DESC blend{};
        auto& rt = blend.RenderTarget[0];
        rt.BlendEnable = TRUE;
        rt.BlendOp = rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        rt.SrcBlend = rt.SrcBlendAlpha = D3D11_BLEND_ONE;
        rt.DestBlend = rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        check(device->CreateBlendState(&blend, &strokeBlend));
    }
    UINT stride = sizeof(RoadStroke), offset = 0;
    if (strokes.size() > strokeCapacity) {
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth = (UINT(strokes.size()) + 8191) / 8192 * 8192 * stride;
        desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        check(device->CreateBuffer(&desc, nullptr, strokeBuffer.ReleaseAndGetAddressOf()));
        strokeCapacity = desc.ByteWidth / stride;
    }
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(ctx->Map(strokeBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped));
    memcpy(mapped.pData, strokes.data(), strokes.size() * stride);
    ctx->Unmap(strokeBuffer.Get(), 0);
    // Finish queued terrain annotations before switching back to the same
    // DXGI surface. Resume Direct2D before drawing any captions or chrome.
    auto hr = canvas->EndDraw();
    if (FAILED(hr)) {
        canvas->BeginDraw();
        check(hr);
    }
    ctx->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
    ctx->OMSetBlendState(strokeBlend.Get(), nullptr, 0xffffffff);
    D3D11_VIEWPORT v{0, 0, float(width), float(height), 0, 1};
    ctx->RSSetViewports(1, &v);
    ctx->RSSetState(raster.Get());
    ctx->IASetVertexBuffers(0, 1, strokeBuffer.GetAddressOf(), &stride, &offset);
    ctx->IASetInputLayout(strokeLayout.Get());
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(roadVs.Get(), nullptr, 0);
    ctx->PSSetShader(roadPs.Get(), nullptr, 0);
    ctx->DrawInstanced(6, UINT(strokes.size()), 0, 0);
    ctx->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    ctx->OMSetRenderTargets(0, nullptr, nullptr);
    canvas->BeginDraw();
}
