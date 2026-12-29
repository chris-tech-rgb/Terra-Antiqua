// One screen-space quad per projected source segment. Dash phase is
// accumulated along each polyline on the CPU, independent of vertex density.
struct RoadVaryings {
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
    nointerpolation float4 stroke : TEXCOORD1;
    nointerpolation float4 ink : COLOR0;
    nointerpolation float3 dash : TEXCOORD2;
};

RoadVaryings RoadVS(uint vertex : SV_VertexID, float4 ends : POSITION,
                     float4 style : TEXCOORD0, float4 viewport : TEXCOORD1, float4 ink : COLOR0) {
    float2 delta = ends.zw - ends.xy;
    float d = max(.001, length(delta));
    float2 along = delta / d;
    float2 normal = float2(-along.y,along.x);
    float pad = style.x * .5 + style.y + viewport.w + 1;
    float2 uv = float2((vertex == 1 || vertex == 2 || vertex == 4) ? d + 1 : -1,
                       (vertex == 2 || vertex >= 4) ? pad : -pad);
    float2 xy = ends.xy + along * uv.x + normal * uv.y;
    RoadVaryings output;
    output.position = float4(xy * viewport.xy + float2(-1,1), 0, 1);
    output.uv = uv;
    output.stroke = float4(d, .5 * style.x, style.y, style.z);
    output.dash = float3(style.w, viewport.zw);
    output.ink = ink;
    return output;
}
float4 RoadPS(RoadVaryings p) : SV_Target {
    float across = abs(p.uv.y);
    float cap = saturate(min(p.uv.x, p.stroke.x - p.uv.x) + .67);
    // A negative duty marks pre-cut, flat-ended journey dashes. Split
    // subpixel sections share coverage rather than piling up round caps.
    if (p.dash.y < 0)
        cap = saturate(min(p.uv.x + .5, p.stroke.x) - max(p.uv.x - .5, 0));
    // Clip the casing as well as the fill. A dashed path must show bare
    // terrain between the dashes, even over a contrasting rock or desert.
    float coverage = cap * p.ink.a;
    if (p.stroke.w > 0) {
        float at = (p.uv.x + p.dash.x) / p.stroke.w;
        float edge = (p.dash.y * .5 - abs(frac(at - p.dash.y * .5 + .5) - .5)) * p.stroke.w;
        coverage *= saturate(edge + .5);
    }
    float core = saturate(p.stroke.y + .5 - across);
    float outer = p.stroke.y + p.stroke.z;
    float rim = saturate(outer + .5 - across) - core;
    float border = .60 * rim;
    float3 rgb = p.ink.rgb * core + float3(.166, .119, .080) * border;
    float alpha = core + border;
    // The focus fringe surrounds the original, date-coded ink.
    if (p.dash.z > 0) {
        float glow = saturate(1 - max(across - outer, 0) / p.dash.z);
        float halo = .84 * glow * glow * (1 - alpha);
        rgb += float3(1, .706, .207) * halo;
        alpha += halo;
    }
    return float4(rgb, alpha) * coverage;
}
