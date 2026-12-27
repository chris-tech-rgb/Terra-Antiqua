// A single view-dependent, stereographic mesh for every material and date.
// Coordinates in the camera frame are east, north and up in metres.
cbuffer Scene : register(b0) {
    float4 Eye;          // xyz, near distance
    float4 Right;        // xyz, aspect
    float4 Up;           // xyz, tan(vertical fov/2)
    float4 Look;         // xyz, horizontal framing
    float4 Center;       // longitude, latitude, sine, cosine
    float4 Grid;         // radial spacing, scale, vertical exaggeration, camera distance
    float4 Dates;        // atlas year, model index, modern reference, display material
    float4 Region;       // west, south, east, north
    float4 Local;        // is active, elevation multiplier, water atlas, historical mask
    float4 History;      // case 1 mobile, 2 Ravenna, selected surface, valid, raw heights
    float4 Ice;          // active, model index, multiplier, enabled
    float4 Image;        // base level, regional textures, detail texture, wireframe
    float4 Window;       // width, height, mesh count, terrain sampling level
};
static const float R=6371000;
static const float deg=57.2957795131;
Texture2D<float> ground : register(t0);
Texture2D<uint> mask : register(t1);
Texture2D<uint> changes : register(t2);
Texture2D<float4> sea : register(t3);
Texture2D<float4> globe : register(t4);
Texture2D<float4> med : register(t5);
Texture2D<float> localZ : register(t6);
Texture2D<uint4> localFlags : register(t7);
Texture2D<float4> regionalPhoto : register(t8);
Texture2D<float> surface : register(t9);
Texture2D<float> control : register(t10);
Texture2D<float> iceDiff : register(t11);
SamplerState repeatX : register(s0);
SamplerState bounded : register(s1);

float2 uv(float2 ll) { return float2(frac(ll.x/360+.5),.5-ll.y/180); }
float2 here(float2 ll,float4 box) {
    return float2((ll.x-box.x)/(box.z-box.x),(box.w-ll.y)/(box.w-box.y));
}
bool inside(float2 st) {return all(st>=0)&&all(st<1);}
float boundary(float2 st) {return saturate(min(min(st.x,1-st.x),min(st.y,1-st.y))*30);}
uint2 coord(float2 st,uint w,uint h){ return min(uint2(saturate(st)*float2(w,h)),uint2(w-1,h-1)); }
float2 lonLat(float3 q) {
    float z=q.z*Center.w-q.y*Center.z;
    float y=q.y*Center.w+q.z*Center.z;
    float h=length(float2(z,q.x));
    float dl=atan2(q.x,z);
    float db=atan2(y*Center.w-h*Center.z,h*Center.w+y*Center.z);
    float a=Center.x+dl*deg;
    return float2(a>180?a-360:a< -180?a+360:a,clamp(Center.y+db*deg,-90,90));
}
struct Sample {float z; float water; float change; float rsl; float kind; float delta;};
Sample sampleWorld(float2 ll) {
    Sample o=(Sample)0;
    float2 st=uv(ll);
    float z=ground.SampleLevel(repeatX,st,0)*32767;
    uint wet=mask.Load(int3(coord(st,14400,7200),0));
    uint period=(uint)Dates.y;
    float rsl=sea.SampleLevel(repeatX,float2(st.x+.5/1800.,(st.y*900.+.5)/901.),0)[period]*327.67;
    int2 block=int2(st*float2(10800,5400));
    uint ch=(changes.Load(int3(block,0))>>(period*2))&3;
    bool past=Dates.z<.5;
    o.water=wet>0?1:0;
    o.rsl=rsl;
    float level=wet==2?z:(past?rsl:0);
    if(past&&ch>0&&wet!=2) {
        o.water=ch==1?1:0;
        o.change=ch==1?1:-1;
    }
    // A local modern mask supersedes the coarse class transitions.
    float2 sub=here(ll,Region);
    if(Local.x>.5&&inside(sub)) {
        if(Local.y>0)z=lerp(z,localZ.SampleLevel(bounded,sub,0)*Local.y,boundary(sub));
        if(Local.z>.5){
            uint w,h;localFlags.GetDimensions(w,h);
            uint4 cls=localFlags.Load(int3(coord(sub,w,h),0));
            o.change=0;
            o.water=cls.r>0?1:0;
            level=abs(z)>40?z:(past?rsl:0);
            if(past&&Local.w>0){
                uint k=Local.w>1.5?cls.b:cls.g;
                o.kind=k;
                if(k==1||k==3){o.water=1;level=rsl;}
                if(k==2||k==4)o.water=0;
            }
        } else if(Local.y>0&&abs(z)>3)o.water=0;
    }
    if(History.x>0){
        float4 area=History.x==1?float4(-88.2205,30.1595,-87.7795,30.4105):float4(11.54,44.11,12.54,44.65);
        float2 hist=here(ll,area);
        if(inside(hist)){
            uint w,h;control.GetDimensions(w,h);
            int3 ip=int3(coord(hist,w,h),0);
            float now=control.Load(ip),old=surface.Load(ip);
            if(now>-.99999&&old>-.99999) {
                float v=(past&&History.z>0)?old:now;
                float modeled=v*327.67;
                o.delta=(old-now)*327.67;
                z=lerp(z,modeled,boundary(hist));
                o.kind=6;
                if(History.x==1) {
                    o.water=modeled<0?1:0;
                    level=0;
                } else {
                    // A buried alluvial surface is not a measured sea-level indicator.
                    o.water=0;
                }
            }
        }
    }
    if(Ice.x>.5) {
        float2 g=here(ll,float4(-75,59,-10,84));
        if(inside(g)){
            float dh=iceDiff.SampleLevel(bounded,g,0)*Ice.z;
            if(abs(dh)>.05&&abs(dh)<Ice.z*.999&&wet==0) {
                o.delta=dh;
                if(past)z+=dh;
                o.kind=7;
            }
        }
    }
    // The water surface is visible. No unknown historical seafloor is reconstructed.
    o.z=o.water>.5?level:z;
    return o;
}
struct SurfaceVertex {
    float4 pos:SV_POSITION;
    float3 rel:TEXCOORD0;
    float3 dir:TEXCOORD1;
};
SurfaceVertex EarthVS(uint id:SV_VertexID) {
    uint n=(uint)Window.z;
    float2 xy=float2(id%(n+1),id/(n+1))*2/n-1;
    float2 q=sign(xy)*(exp(abs(xy)*Grid.x)-1)*Grid.y;
    float d=dot(q,q),k=1/(1+d);
    float3 v=float3(2*q,1-d)*k;
    Sample s=sampleWorld(lonLat(v));
    float elevation=s.z*Grid.z;
    float3 rel=float3(v.xy*(R+elevation),-2*R*d*k+v.z*elevation);
    float3 a=rel-Eye.xyz;
    float depth=dot(a,Look.xyz);
    SurfaceVertex o;
    o.pos=float4(dot(a,Right.xyz)/(Up.w*Right.w)+Look.w*depth,dot(a,Up.xyz)/Up.w,Eye.w,depth);
    o.rel=rel;o.dir=v;
    return o;
}
float3 naturalColor(float2 ll) {
    float2 st=uv(ll);
    float3 col=globe.SampleLevel(repeatX,st,Image.x).rgb;
    float2 nearUV=here(ll,float4(10,20,44,48));
    if(Image.y>0&&inside(nearUV)) col=lerp(col,med.SampleLevel(bounded,nearUV,max(0,Image.x+2.4)).rgb,boundary(nearUV)*Image.y);
    float2 tile=here(ll,Region);
    if(Image.z>0&&inside(tile))col=lerp(col,regionalPhoto.SampleLevel(bounded,tile,0).rgb,smoothstep(0,1,boundary(tile*.2)*boundary((1-tile)*.2))*Image.z);
    return col;
}
float3 ramp(float h) {
    float3 base=lerp(float3(.22,.42,.30),float3(.65,.67,.38),saturate(h/650));
    base=lerp(base,float3(.75,.54,.31),saturate((h-650)/950));
    base=lerp(base,float3(.51,.40,.33),saturate((h-1600)/1500));
    return lerp(base,float3(.94,.92,.86),saturate((h-3100)/1600));
}
float4 EarthPS(SurfaceVertex v):SV_TARGET{
    float3 normal=normalize(cross(ddy(v.rel),ddx(v.rel)));
    float3 dir=normalize(v.dir);
    float3 eyeDir=normalize(Eye.xyz-v.rel);
    float nd=dot(dir,eyeDir);
    if(nd<-.012)discard;
    if(dot(normal,dir)<0)normal=-normal;
    float2 ll=lonLat(dir);
    Sample s=sampleWorld(ll);
    float3 tex=naturalColor(ll);
    float nearView=1-smoothstep(200000,4500000,Grid.w);
    float3 sun=normalize(lerp(float3(-.46,.43,.95),float3(-.65,.68,.49),nearView));
    float lambert=saturate(dot(normal,sun));
    // Soften faceting on the coarse global grid without moving the surface.
    if(nearView>0 && Local.y==0 && History.x==0){
        float dx=.025;
        float scale=max(.05,cos(ll.y/deg));
        float ex=ground.SampleLevel(repeatX,uv(ll+float2(dx,0)),0)-ground.SampleLevel(repeatX,uv(ll-float2(dx,0)),0);
        float ny=ground.SampleLevel(repeatX,uv(ll+float2(0,dx)),0)-ground.SampleLevel(repeatX,uv(ll-float2(0,dx)),0);
        float3 smoothed=normalize(dir-float3(ex/scale,ny,0)*32767*Grid.z/(2*dx*111195));
        lambert=lerp(lambert,saturate(dot(smoothed,sun)),.55);
    }
    float macroLight=.56+.49*max(dot(dir,sun),0.);
    float light=lerp(macroLight,.52+.76*lambert,nearView);
    float3 blue=float3(.017,.092,.202)+float3(.03,.067,.10)*max(0,dot(dir,sun));
    float3 rgb=tex*float3(1.08,1.075,1.05)+.016;
    if(s.kind==7)rgb=lerp(rgb,float3(.8,.865,.91),.45*nearView);
    if(s.water>.5){
        // NASA's very dark ocean is lifted slightly, without using bathymetry.
        float3 shallow=clamp(tex*float3(.66,.97,1.08),0,float3(.24,.55,.66));
        rgb=lerp(blue,max(blue,shallow),.72);
        if(s.kind==1||s.kind==3||s.change>0)rgb=float3(.045,.23,.31);
        float alignment=saturate(dot(reflect(-sun,dir),eyeDir));
        float fresnel=.02+.98*pow(1-saturate(nd),5);
        rgb=lerp(rgb,float3(.26,.47,.72),.58*fresnel);
        rgb+=float3(.12,.15,.17)*pow(alignment,145)+float3(.035,.057,.072)*pow(alignment,15);
        light=macroLight;
    }else{
        if(s.kind==2||s.change<0)rgb=float3(.48,.42,.28);
        if(s.kind==4)rgb=lerp(rgb,float3(.21,.35,.18),.75);
        if(s.kind==6&&History.x==1)rgb=float3(.56,.50,.32);
    }
    if(Dates.w==1) {
        rgb=s.water>.5?float3(.09,.33,.47):ramp(s.z);
        light=.53+.76*lambert;
    }
    if(Dates.w==2){
        rgb=s.water>.5?float3(.07,.25,.36):lerp(float3(.27,.32,.34),float3(.60,.60,.53),saturate(s.z/2500));
        float a=s.change;
        if(Dates.z<.5){
            float b=abs(s.delta)>.001?s.delta:s.rsl;
            float t=saturate(sqrt(abs(b)/12.));
            rgb=lerp(rgb,b<0?float3(.20,.61,.91):float3(.94,.44,.19),t*.82);
            if(a!=0)rgb=a>0?float3(.21,.88,.92):float3(1,.66,.21);
        }
    }
    if(Dates.w==3){
        rgb=lerp(rgb,float3(.28,.32,.31),.35);
        if(s.kind>0&&s.kind<6){
            if(s.kind==1)rgb=float3(.09,.65,.75);
            if(s.kind==2)rgb=float3(.85,.68,.43);
            if(s.kind==3)rgb=float3(.26,.74,.59);
            if(s.kind==4)rgb=float3(.43,.58,.21);
            if(s.kind==5)rgb=float3(.08,.52,.75);
            rgb*=.89+.11*smoothstep(.6,.7,frac((v.pos.x+v.pos.y)/8));
        }
    }
    float3 lit=rgb*light;
    float haze=pow(1-saturate(nd),3.3)*(1-nearView);
    lit=lerp(lit,float3(.18,.44,.76),haze*.58);
    lit+=float3(.13,.34,.57)*pow(1-saturate(nd),10)*(1-nearView);
    float air=(1-exp(-length(Eye.xyz-v.rel)/500000.))*nearView;
    lit=lerp(lit,float3(.57,.69,.79),air*.58);
    return float4(saturate(lit),1);
}
struct SkyVertex {float4 pos:SV_POSITION;float2 xy:TEXCOORD;};
SkyVertex SkyVS(uint id:SV_VertexID){
    SkyVertex o;o.xy=float2((id<<1)&2,id&2)*2-1;o.pos=float4(o.xy,0,1);return o;
}
float4 SkyPS(SkyVertex v):SV_TARGET{
    float3 ray=normalize(Look.xyz+Up.w*(Up.xyz*v.xy.y+Right.xyz*(v.xy.x-Look.w)*Right.w));
    float3 center=Eye.xyz+float3(0,0,R);
    float impact=length(cross(center,ray));
    float h=max(0,impact-R);
    float far=smoothstep(200000,4000000,Grid.w);
    float3 space=float3(.012,.024,.044);
    float3 sky=lerp(float3(.55,.72,.88),float3(.12,.31,.57),saturate(dot(ray,normalize(center))*1.85));
    float3 edge=(float3(.12,.34,.65)*exp(-h/41000)+float3(.06,.13,.27)*exp(-h/155000))*saturate(-dot(normalize(center),ray)*2);
    return float4(lerp(sky,space+edge,far),1);
}
