// One screen-space quad per projected source segment. Dash phase is
// accumulated along each polyline on the CPU, independent of vertex density.
struct RoadVaryings {
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
    nointerpolation float4 stroke : TEXCOORD1;
    nointerpolation float4 ink : COLOR0;
    nointerpolation float2 dash : TEXCOORD2;
};

RoadVaryings RoadVS(uint vertex : SV_VertexID, float4 ends : POSITION,
                     float4 style : TEXCOORD0, float4 viewport : TEXCOORD1, float4 ink : COLOR0) {
    float2 delta = ends.zw - ends.xy;
    float d = max(.001, length(delta));
    float2 along = delta / d;
    float2 normal = float2(-along.y,along.x);
    float pad = style.x * .5 + style.y + 1;
    float2 uv = float2((vertex == 1 || vertex == 2 || vertex == 4) ? d + 1 : -1,
                       (vertex == 2 || vertex >= 4) ? pad : -pad);
    float2 xy = ends.xy + along * uv.x + normal * uv.y;
    RoadVaryings output;
    output.position = float4(xy * viewport.xy + float2(-1,1), 0, 1);
    output.uv = uv;
    output.stroke = float4(d, .5 * style.x, style.y, style.z);
    output.dash = float2(style.w,viewport.z);
    output.ink = ink;
    return output;
}
float4 RoadPS(RoadVaryings p) : SV_Target {
    float across = abs(p.uv.y);
    float cap = saturate(min(p.uv.x, p.stroke.x - p.uv.x) + .67);
    float body = saturate(p.stroke.y + .5 - across);
    if (p.stroke.w > 0) {
        float at = (p.uv.x + p.dash.x) / p.stroke.w;
        float edge = (p.dash.y * .5 - abs(frac(at - p.dash.y * .5 + .5) - .5)) * p.stroke.w;
        body *= saturate(edge + .5);
    }
    float a = body * p.ink.a;
    float b = p.stroke.z > 0 ? saturate(p.stroke.y + p.stroke.z + .5 - across) * .76 * (1-a) : 0;
    return float4((p.ink.rgb*a + float3(.224,.122,.078)*b)*cap, (a+b)*cap);
}
