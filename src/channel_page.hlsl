// Draw the wide river pages as a maximum over tapered sections.
// Local confluence fairing and dated bed levels remain in the CPU path.
struct Section {
    int2 origin;
    float2 delta;
    float2 widths;
    float aspect;
    float rank;
};
StructuredBuffer<Section> reaches : register(t0);
Buffer<uint> selected : register(t1);
Texture2D<float> local : register(t2);
RWTexture2D<uint> unionField : register(u0);
RWTexture2D<unorm float> page : register(u1);
cbuffer Projection : register(b0) {
    int2 centre;
    float span;
    uint count;
};
[numthreads(64,1,1)]
void Sections(uint idx : SV_DispatchThreadID) {
    if (idx >= count) return;
    Section s = reaches[selected[idx]];
    int2 diff = s.origin - centre;
    if (diff.x > (180<<22)) diff.x -= 360<<22;
    if (diff.x < -(180<<22)) diff.x += 360<<22;
    float sc = 3072/span;
    float2 p = 1535.5 + float2(diff.x,-diff.y)*(sc/4194304);
    float2 d = s.delta*float2(sc,-sc);
    float2 metric = float2(s.aspect,1);
    float2 m = d*metric;
    float denom = max(dot(m,m),1.e-9);
    float floorRadius = 1.32-.075*s.rank;
    float2 w = s.widths*(sc/(2*111195.));
    float2 r = sqrt(w*w+floorRadius*floorRadius);
    float extra = 2*max(r.x,r.y)/s.aspect + 2;
    bool vertical = abs(d.y)>abs(d.x);
    float2 start = vertical?p.yx:p;
    float2 move = vertical?d.yx:d;
    int left = max(0,(int)floor(start.x+min(0.,move.x)-extra));
    int right = min(3071,(int)ceil(start.x+max(0.,move.x)+extra));
    float outer = 2*max(r.x,r.y);
    float2 limits = outer/(vertical?metric.yx:metric);
    [loop] for(int i=left;i<=right;i++){
        if(i < start.x+min(0.,move.x)-limits.x-0.01 || i>start.x+max(0.,move.x)+limits.x+.01) continue;
        float along = abs(move.x)<1.e-9?0:saturate((i-start.x)/move.x);
        float middle = start.y+move.y*along;
        int top = max(0,(int)floor(max(start.y+min(0.,move.y)-limits.y-.01,middle-1.5*extra)));
        int bottom = min(3071,(int)ceil(min(start.y+max(0.,move.y)+limits.y+.01,middle+1.5*extra)));
        [loop] for(int j=top;j<=bottom;j++){
            int2 xy=vertical?int2(j,i):int2(i,j);
            float2 delta=(xy-p)*metric;
            float f=saturate(dot(delta,m)/denom);
            float2 normal=delta-m*f;
            float radius=lerp(r.x,r.y,f);
            float dist=dot(normal,normal)/(radius*radius);
            if(dist<4){
                uint score=(uint)((1-.5*sqrt(dist))*255+.5);
                InterlockedMax(unionField[xy],score);
            }
        }
    }
}
[numthreads(16,16,1)]
void PackPage(uint2 xy : SV_DispatchThreadID) {
    page[xy]=max(local.Load(int3(xy,0)),unionField[xy]/255.);
}
