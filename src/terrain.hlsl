// A single view-dependent, stereographic mesh for every material and date.
// Coordinates in the camera frame are east, north and up in metres.
cbuffer Scene : register(b0) {
    float4 Eye;          // xyz, near distance
    float4 Right;        // xyz, aspect
    float4 Up;           // xyz, tan(vertical fov/2)
    float4 Look;         // xyz, horizontal framing
    float4 Center;       // longitude, latitude, sine, cosine
    float4 Grid;         // radial spacing, scale, vertical exaggeration, camera distance
    float4 Dates;        // atlas year, model index, sample filter, display material
    float4 Region;       // west, south, east, north
    float4 Local;        // is active, elevation multiplier, water atlas, historical mask
    float4 History;      // case 1 mobile, 2 Ravenna, selected surface, valid, raw heights
    float4 Ice;          // active, model index, multiplier, enabled
    float4 Environment; // climate and forest indices, climate and summer availability
    float4 Window;       // width, height, mesh count, terrain sampling level
    float4 Relief, Basin, Options, Hydro, Channels, LakeBox, LakeArgs;
    float4 StudyBox[10], StudyInfo[10], ThemeSettings, StageBox[8], StageInfo[8], EstuaryBox;
    float4 Overlays;   // marine ice, seasonal land snow, vegetation tint, inference emphasis
    float4 LineOptions; // interval in metres (land and sea), active tentative drainage page
};
static const float R=6371000;
static const float deg=57.2957795131;
Texture2D<float> ground : register(t0);
Texture2D<float> oceanSupport : register(t1);
Texture2D<float4> changes : register(t2);
Texture2D<float4> sea : register(t3);
Texture2D<float> coast : register(t4);
Texture2D<float> rivers : register(t5);
Texture2D<float> localZ : register(t6);
Texture2D<float> balticFraction : register(t7);
Texture2D<float> patchZ[10] : register(t38);
Texture2D<uint4> patchFlags[10] : register(t48);
Texture2D<float> patchEdge[10] : register(t58);
Texture2D<float2> historyHeights : register(t9);
Texture2D<float> historySupport : register(t10);
Texture2D<float> iceDiff : register(t11);
Texture2D<float4> meanTemp : register(t12);
Texture2D<float4> precip : register(t13);
Texture2D<float4> warmest : register(t14);
Texture2D<float4> biome30 : register(t15);
Texture2D<float4> biome20 : register(t16);
Texture2D<float4> biome10 : register(t17);
Texture2D<float2> forestA : register(t18);
Texture2D<float2> forestB : register(t19);
Texture2D<float> terrainTile : register(t25);
Texture2D<float> basinHeight : register(t26);
Texture2D<float> basinEdge : register(t27);
Texture2D<float2> archipelago : register(t28);
Texture2D<float4> bedDepth : register(t29);
Texture2D<float4> survey : register(t30);
Texture2D<float2> upland : register(t31);
Texture2D<float2> plateauTerrain : register(t32);
Texture2D<float> basinSupport : register(t35);
Texture2D<float> channelAxis : register(t34);
Texture2D<float2> climateTerrain : register(t33);
Texture2D<float> lakeMargin : register(t36);
// Samples carry four model ages. The selected month is bound by the renderer.
Texture2D<float4> seaIce : register(t77);
Texture2D<float4> landSnow : register(t78);
Texture2D<float4> snowLight : register(t79);
Texture2D<float> shelfSupport : register(t80);
Texture2D<float4> iceOrigin : register(t81);
Texture2D<float> lakeProximity : register(t82);
Texture2D<float> tidalEdge : register(t83);
Texture2D<float> possibleAxis : register(t84);
Texture2D<float2> datedWater : register(t76);
Texture2D<float4> stageTerrain[8] : register(t68);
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
struct Sample {
    float z,water,change,rsl,kind,delta,shore,bed,flow,caldera,damp,marine,zone,estimate;
};
float2 tileUV(float2 ll,float4 box){
    float d=ll.x-(box.x+box.z)*.5;
    ll.x+=d>180?-360:d< -180?360:0;
    return here(ll,box);
}
float metricHeight(float2 ll,float2 st){
    float z=ground.SampleLevel(repeatX,st,0)*32767;
    if(Options.x>0){
        float2 h=tileUV(ll,Relief);
        if(inside(h)){
            float m=terrainTile.SampleLevel(bounded,h,0)*16383.5;
            if(m> -12000) z=lerp(z,m,boundary(h));
        }
    }
    return z;
}
Sample sampleWorld(float2 ll){
    Sample o=(Sample)0;
    float2 st=uv(ll);
    float z=metricHeight(ll,st);
    o.bed=z;
    float shore=coast.SampleLevel(repeatX,st,0)*4;
    float marine=oceanSupport.SampleLevel(repeatX,st,0);
    uint period=(uint)Dates.y;
    float rsl=sea.SampleLevel(repeatX,float2(st.x+.5/1800.,(st.y*900.+.5)/901.),0)[period]*327.67;
    if(LakeArgs.x>0&&marine<.5&&abs(shore)<1.5){
        float2 p=tileUV(ll,LakeBox);
        if(inside(p)){
            float fine=lakeMargin.SampleLevel(bounded,p,0)*(127./96.);
            float w=LakeArgs.x*boundary(p)*(1-smoothstep(.65,1.5,abs(shore)))*(1-smoothstep(0,.5,marine));
            shore=lerp(shore,fine,w);
        }
    }
    // Preserve the continuous weight across real marine margins.
    float level=rsl;
    // Regional water models can replace the shoreline and its datum.
    // Their rectangular coverage must not reset the atlas tint on land.
    o.rsl=rsl;
    // The shelf grid gates a local elevation test. Never draw its raster cells.
    float2 cs=st*float2(10800./10797.,1);
    float ch=cs.x<1?changes.SampleLevel(bounded,cs,0)[period]:0;
    if(marine>0 && abs(shore)<4 && abs(ch)>.005){
        float signedHeight=clamp((z-rsl)/4.,-1.,1.);
        float crossing=ch>0?min(shore,signedHeight):max(shore,signedHeight);
        float w=marine*smoothstep(.045,.75,abs(ch))*(1-smoothstep(2.5,4,abs(shore)));
        shore=lerp(shore,crossing,w);
        o.change=ch*w;
    }
    if(Options.z>0)o.flow=1-rivers.SampleLevel(repeatX,st,0);
    if(Options.x>0&&marine>0&&abs(shore)<3.99&&abs(ll.y)>59){
        // In deeply incised polar inlets the finer relief constrains the sea edge.
        float mix=marine*(1-smoothstep(3.1,3.99,abs(shore)));
        shore=lerp(shore,clamp((z-rsl)/70.,-2.,2.),mix);
    }
    if(Options.y>0){
        float2 b=here(ll,Basin);
        if(inside(b)){
            float a=basinHeight.SampleLevel(bounded,b,0)*6553.4;
            if(a> -900){
                float w=boundary(b)*smoothstep(.1,1.,basinSupport.SampleLevel(bounded,b,0));
                float c=basinEdge.SampleLevel(bounded,b,0)*10.58;
                if(marine>0&&abs(shore)<3.99){
                    // Shore candidates must also be in the coastal corridor.
                    float detail=c>0?c-min(c*.7,max(0,rsl-a)/5):c;
                    shore=lerp(shore,detail,marine*w*(1-smoothstep(2.75,3.99,abs(shore))));
                }
                if(a>0||shore>0||marine==0)z=lerp(z,a,w);
            }
        }
    }
    // Inland water and dry shoreline share the local relief datum.
    level=lerp(z,rsl,marine);
    // Resolve every overlapping study in geographical order. The small,
    // more specific insets have priority over the surrounding delta.
    [unroll] for(int i=9;i>=0;--i){
        float4 cfg=StudyInfo[i];
        [branch] if(cfg.x>0 && all(ll>=StudyBox[i].xy) && all(ll<=StudyBox[i].zw)){
            float2 sub=here(ll,StudyBox[i]);
            float f=boundary(sub)*cfg.x;
            if(cfg.y>0)z=lerp(z,patchZ[i].SampleLevel(bounded,sub,0)*cfg.y,f);
            uint4 cls=0;
            if(cfg.z>0){
                uint w,h;patchFlags[i].GetDimensions(w,h);
                cls=patchFlags[i].Load(int3(coord(sub,max(1,w),max(1,h)),0));
            }
            uint kind=cfg.w>0 ? (cfg.w>1.5 ? cls.b : cls.g) : 0;
            if(cfg.z>1.5){
                if(kind>0 && f>.5)o.zone=kind;
                kind=0;
            }
            if(kind>0 || o.kind==0){
                shore=lerp(shore,patchEdge[i].SampleLevel(bounded,sub,0)*10.58,f);
                o.change*=1-f;
                if(f>.5 && kind>0)o.kind=kind;
                if(o.kind==0)o.damp=lerp(o.damp,cls.a/255.,f);
                if(o.kind!=0)marine=1;
                level=lerp(z,rsl,marine);
            }
        }
    }
    if(History.x>0){
        float4 area=History.x==1?float4(-88.2205,30.1595,-87.7795,30.4105):float4(11.54,44.11,12.54,44.65);
        float2 hist=here(ll,area);
        if(inside(hist)){
            // Respect the same missing cells as a point query. Normalise
            // over valid neighbours without extending the mapped footprint.
            uint w,h;historySupport.GetDimensions(w,h);
            if(historySupport.Load(int3(coord(hist,w,h),0))>.5){
                float support=historySupport.SampleLevel(bounded,hist,0);
                float2 pair=historyHeights.SampleLevel(bounded,hist,0)*(327.67/max(.001,support));
                float modeled=History.z>0?pair.x:pair.y;
                float f=boundary(hist);
                o.delta=(pair.x-pair.y)*f;
                z=lerp(z,modeled,f);
                o.kind=6;
                if(History.x==1){
                    shore=lerp(shore,modeled,f);
                    o.change*=1-f;
                    o.bed=lerp(o.bed,modeled,f);level=0;
                }else shore=2;
            }
        }
    }
    // Suppress younger lava and the corresponding bathymetric colour.
    // On Palea retain only a schematic high remnant after the eruption window.
    float2 site=here(ll,float4(25.366,36.387,25.417,36.421));
    if(inside(site)){
        float a=1-smoothstep(.419,.5,length(site-.5));
        bool remnant=Dates.x>47&&ll.x<25.3857&&ll.y<36.4025&&(Local.y>0||Options.y>0);
        float c=remnant?clamp((z-42)/14,-4,3):-4;
        shore=lerp(shore,c,a);
        z=lerp(z,remnant?z*smoothstep(42,76,z):0,a);
        o.caldera=a;o.change=0;level=rsl;marine=1;
    }
    if(Ice.x>.5){
        float2 g=here(ll,float4(-75,59,-10,84));
        if(inside(g)){
            float dh=iceDiff.SampleLevel(bounded,g,0)*Ice.z;
            if(abs(dh)>.05&&abs(dh)<Ice.z*.999&&shore>0){
                // The ice model cannot locate a calving front. Ease the
                // anomaly back to zero across low coastal terrain.
                float weight=smoothstep(0,435,z)*smoothstep(0,3.1,max(0,coast.SampleLevel(repeatX,st,0)*4));
                o.delta=dh*weight;z+=o.delta;o.kind=7;
            }
        }
    }
    if(Hydro.x>0){
        float2 b=here(ll,float4(14.5,58,19.5,60.5));
        if(inside(b)){
            float2 v=archipelago.SampleLevel(bounded,b,0);
            float f=boundary(b);
            shore=lerp(shore,v.x*10.58,f);
            level=v.y>.5?max(0,z):0;marine=v.y>.5?0:1;
            z=lerp(z,max(0,z),f);
            // SGU replaces the shoreline, not the relative sea-level field
            // used for the Water tint. Its display datum stays at zero.
            // Withdraw the coarse crossing highlight with the same weight
            // that replaces its coast, including the outer support pixels.
            o.kind=8;
            o.change*=1-f;
        }
    }
    if(Hydro.y>0){
        float2 b=here(ll,float4(-69.1,-16.65,-68.55,-16.15));
        if(inside(b)){
            float4 a=bedDepth.SampleLevel(bounded,b,0);
            if(a.z>.5&&ll.y< -16.217){shore=4;}
            // The near-shore land buffer keeps an unrelated coarse lake edge
            // from shining through between the sounding grid and the slopes.
            if(a.y>.5){
                float floorZ=3810+a.x*327.67/a.y;
                z=floorZ;level=Hydro.y;
                o.bed=floorZ-level;
                shore=clamp((floorZ-level)*1.7,-4,4);
                marine=0;o.kind=9;o.change*=1-a.y;
            }
        }
    }
    if(Hydro.z>0){
        float2 b=here(ll,float4(31.14,21.71,31.54,22.26));
        if(inside(b)){
            float4 a=survey.SampleLevel(bounded,b,0);
            z=lerp(z,a.x*3276.7,a.w);
            if(a.w>.5){
                marine=0;level=a.y*3276.7;
                shore=a.z*327.67;
                o.flow=1-smoothstep(0,20,shore);
                o.kind=10;o.change*=1-a.w;
            }
        }
    }
    if(Hydro.w>0){
        float2 p=here(ll,float4(80,34,81,35));
        if(Ice.w>0&&inside(p)){
            float2 surround=plateauTerrain.SampleLevel(bounded,p,0);
            z=lerp(z,5000+surround.x*3276.7,boundary(p));
            if(ll.x>80.16&&ll.x<80.63&&ll.y>34.46&&ll.y<34.692){
                shore=surround.y*10.58;
                marine=0;level=z;
            }
        }
        float2 b=here(ll,float4(80.30,34.54,80.60,34.70));
        if(inside(b)){
            float2 a=upland.SampleLevel(bounded,b,0);
            float f=boundary(b);
            float groundZ=5000+a.x*3276.7;
            z=lerp(z,groundZ,f);
            shore=lerp(shore,a.y*10.58,f);
            marine=0;level=Hydro.w;
            o.kind=11;o.change*=1-f;
        }
    }
    [unroll] for(int j=0;j<8;++j){
        [branch] if(StageInfo[j].x>.5 && all(ll>=StageBox[j].xy) && all(ll<=StageBox[j].zw)){
            float2 p=here(ll,StageBox[j]);
            float4 weighted=stageTerrain[j].SampleLevel(bounded,p,0);
            if(weighted.y>.001){
                float bed=weighted.x*3276.7/weighted.y;
                float dyn=StageInfo[j].w;
                float rim=smoothstep(0,1,weighted.w);
                float datum=StageInfo[j].y;
                float bank=weighted.z*4./weighted.y;
                if(dyn==3)bank=(.5-weighted.y)*1.6;
                if(StageInfo[j].z>.5)bank=4;
                if(dyn==2){
                    o.estimate=-rim;
                }else{
                    // Feather terrain through the outer dry support, never
                    // through a fitted water core or across the opposite bank.
                    float f=dyn==3?smoothstep(.12,.5,weighted.y):rim;
                    shore=lerp(shore,bank,f);
                    z=lerp(z,bed,f);level=lerp(level,datum,f);
                    o.change*=1-f;
                    if(f>.5){
                        marine=0;o.kind=12;
                        o.bed=StageInfo[j].z>.5?0:bed-datum;
                    }
                    if(dyn==1)o.estimate=rim*(1-smoothstep(-.55,.52,bank));
                    if(dyn==4)o.estimate=.46*rim*(1-smoothstep(-.6,1.2,bank));
                    if(dyn==5)o.estimate=.88*rim*smoothstep(-3.,-.1,bank)*(1-smoothstep(.2,1.52,bank));
                }
            }
        }
    }
    // A broad tidal reach before later delta growth, never a measured bed.
    // Preserve existing water and fade the interpretation into the open sea.
    [branch] if(EstuaryBox.z>EstuaryBox.x && inside(here(ll,EstuaryBox))){
        float d=tidalEdge.SampleLevel(bounded,here(ll,EstuaryBox),0)*4.;
        if(d<3.99 && o.kind==0){
            float overlap=lerp(1.,smoothstep(-3.5,0.,shore),marine);
            o.estimate=.86*overlap*(1.-smoothstep(-.8,.85,d));
            // Eliminate the old shore gradient under later delta deposits.
            // Otherwise both the old and the inferred water edge are lit.
            if(shore<=0 && d<0){
                shore=min(shore,d);
                if(marine<.5){o.kind=14;o.bed=0;}
                level=rsl;marine=1.;
            }
            if(shore>0 && d<shore){
                z=lerp(rsl,z,smoothstep(0.,1.,d));
                shore=d;
                if(d<=0){level=rsl;marine=1;o.kind=14;o.bed=0;}
            }
        }
    }
    if(Channels.z>Channels.x && shore>0 && o.kind==0){
        float2 p=tileUV(ll,Channels);
        if(inside(p)){
            float2 stream=datedWater.SampleLevel(bounded,p,0);
            if(stream.x>.01){
                float delta=stream.y*256/stream.x-z;
                float blend=(1-smoothstep(1.,3.,abs(delta)))*smoothstep(.5,.75,stream.x);
                z+=blend*delta;
                if(stream.x>.5){
                    // No measured channel depth. Keep the unknown bed out of bathymetry.
                    shore=.5-stream.x;level=z;marine=0;o.kind=13;o.bed=0;
                }
            }
        }
    }
    o.marine=marine;o.shore=shore;o.water=shore<0?1:0;
    if(marine>0&&o.kind!=6&&o.kind<9&&abs(shore)<1.5){
        float datum=o.kind==8?0:rsl;
        float coastal=lerp(datum,max(z,datum),smoothstep(-.06,1.5,shore));
        z=lerp(z,coastal,marine);
    }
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
float3 ramp(float h) {
    float3 base=lerp(float3(.22,.42,.30),float3(.65,.67,.38),saturate(h/650));
    base=lerp(base,float3(.75,.54,.31),saturate((h-650)/950));
    base=lerp(base,float3(.51,.40,.33),saturate((h-1600)/1500));
    return lerp(base,float3(.94,.92,.86),saturate((h-3100)/1600));
}
float hash21(float2 p) {
    float3 k=frac(float3(p.xyx)*float3(.1031,.103,.0973));
    k+=dot(k,k.yzx+33.33);
    return frac((k.x+k.y)*k.z);
}
float grain(float2 p){
    float2 i=floor(p),u=frac(p);u=u*u*(3-2*u);
    return lerp(lerp(hash21(i),hash21(i+float2(1,0)),u.x),
                lerp(hash21(i+float2(0,1)),hash21(i+1),u.x),u.y);
}
float rockNoise(float2 p){
    float result=0;
    float2x2 m=float2x2(1.66,-1.23,1.23,1.66);
    [unroll]for(int i=0;i<5;i++){result+=(grain(p)-.5)*exp2(-.78*i);p=mul(m,p)+13.5;}
    return result;
}
float grainDetail(float2 p,float fine){
    float a=rockNoise(p*.078)+.6*rockNoise(p*.008);
    if(fine>0)a+=fine*(.56*rockNoise(p*2.25)+.26*rockNoise(p*22.5));
    return a;
}
float timeSample(float4 v){
    uint k=min(2,(uint)Environment.x);
    return lerp(v[k],v[k+1],Environment.x-k);
}
#include "nile.hlsl"
float3 cover(float2 ll,float2 st,Sample s,float slope,float variation,float localDetail){
    // The coarse fields set colour and cover. Relief and shallow material
    // variation provide shading only and never move a shoreline.
    float4 older=biome30.SampleLevel(repeatX,st,0);
    float4 middle=biome20.SampleLevel(repeatX,st,0);
    float4 later=biome10.SampleLevel(repeatX,st,0);
    float4 biome=lerp(lerp(older,middle,saturate((3000-Options.w)/1000.)),later,saturate((2000-Options.w)/1000.));
    float3 col=biome.rgb;
    float temp=27-.0095*ll.y*ll.y-.0055*max(0,s.z);
    float rain=640,summer=temp+12,reliefLapse=0;
    if(Environment.z>0){
        float2 climateCell=climateTerrain.SampleLevel(repeatX,st,0);
        // BIO01 and BIO10 reach the South Pole. BIO12 has a shorter footprint
        // and three dateline columns bridged only for background appearance.
        float thermal=saturate((84.-ll.y)*12.+.5);
        float moistureSupport=thermal*saturate((ll.y+80.)*12.+.5);
        temp=lerp(temp,timeSample(meanTemp.SampleLevel(repeatX,st,0))*3276.7,thermal);
        rain=lerp(rain,timeSample(precip.SampleLevel(repeatX,st,0))*32767,moistureSupport);
        if(Environment.w>0){
            reliefLapse=clamp((s.z-climateCell.x*32767.)*.0055,-12.,12.);
            summer=lerp(summer,timeSample(warmest.SampleLevel(repeatX,st,0))*3276.7-reliefLapse,thermal);
        }else summer=temp+12;
    }
    float moisture=smoothstep(130,1250,rain-8*max(temp,0));
    float dryness=1-smoothstep(40,490,rain);
    float3 climate=lerp(float3(.795,.650,.440),float3(.145,.289,.153),moisture);
    col=lerp(climate,col,biome.a>0?.72:0);
    float2 f=here(ll,float4(-11,29,43,71.5));
    if(inside(f)){
        float2 trees=lerp(forestA.SampleLevel(bounded,f,0),forestB.SampleLevel(bounded,f,0),
            Environment.y-min(5,floor(Environment.y)));
        float coverFraction=saturate(trees.r*255/254/max(.001,trees.g));
        float3 steppe=lerp(float3(.71,.57,.356),float3(.46,.50,.265),moisture);
        float3 wooded=lerp(float3(.177,.30,.136),float3(.105,.217,.129),saturate((16-temp)/20));
        float3 local=lerp(steppe,wooded,saturate(coverFraction+variation*.12));
        col=lerp(col,local,.76*trees.g*boundary(f));
    }
    // Above the arid lowlands an exposed slope shows more rock. Climatic
    // snow is an appearance estimate, never a dated glacier outline.
    float stone=saturate(slope*2.2+smoothstep(1300,4200,s.z)*.72+variation*.18);
    float3 lithology=lerp(float3(.43,.398,.336),float3(.67,.511,.361),dryness);
    if(Local.y>6400)lithology=lerp(lithology,float3(.256,.235,.221),localDetail);
    col=lerp(col,lithology,stone);
    col=lerp(col,float3(.079,.237,.12),saturate((s.flow-.64)*lerp(.32,.72,smoothstep(24000,170000,Grid.w)))*(1-stone));
    // Coarse relief guides valley vegetation. Fine engineered elevations
    // must not stamp individual embankments onto potential vegetation.
    col=floodplain(ll,col,ground.SampleLevel(repeatX,st,0)*32767,min(slope,.012),s.flow,variation);
    if(s.zone==5 && Dates.w==0) col=lerp(col,float3(.065,.265,.30),.72);
    if(s.kind==4)col=lerp(col,float3(.20,.335,.16),.68);
    if(s.kind==5)col=float3(.085,.345,.45);
    col=lerp(col,float3(.23,.335,.20),s.damp*.38);
    if(Dates.w==0 && Overlays.z==0 && s.kind!=5 && s.zone!=5){
        // Keep aridity, exposed rock and lighting. This is a material
        // treatment and never a second set of land cover observations.
        float3 soil=lerp(float3(.795,.650,.44),float3(.40,.365,.31),moisture);
        col=lerp(soil,lithology,stone);
    }
    float snow=1-smoothstep(-4,4.2,summer+variation*3.1+6*slope);
    snow=max(snow,smoothstep(950,2550,s.z)*(1-smoothstep(.4,6.8,summer+variation*2.2+4*slope)));
    // Late-summer survival uses warmth and local relief. The snow-water
    // store is not a snow mask (it saturates in parts of eastern Siberia).
    if(LakeArgs.y!=0 && Dates.w==0 && abs(ll.y)>20){
        float swe=timeSample(landSnow.SampleLevel(repeatX,st,0));
        float pack=smoothstep(.002,.065,swe);
        float rough=variation*2.3+slope*6.;
        float upland=smoothstep(260.,1150.,s.z);
        float caps=pack*upland*(1-smoothstep(1.,7.,summer+rough));
        float winter=smoothstep(20.,52.,ll.y*LakeArgs.y);
        float cold=1-smoothstep(-7.,2.,2.*(temp-reliefLapse)-summer+rough);
        // A coarse model cell can average away a wet mountain summit.
        // This low-temperature upland indication is an appearance estimate.
        float highland=smoothstep(1100.,2550.,s.z)*smoothstep(180.,950.,rain);
        // Average a bounded response over individual monthly stores.
        // This keeps thin, repeated snow visible without treating one deep
        // snow year as continuous snow for the whole interval.
        if(LakeArgs.z>0)pack=timeSample(snowLight.SampleLevel(repeatX,st,0));
        pack=max(pack,highland);
        snow=max(snow,max(caps,Overlays.y>0 ? winter*cold*pack*.94 : 0.));
    }
    if(ll.y< -68&&s.z>350)snow=max(snow,.96);
    if(s.kind==7)snow=max(snow,.93*smoothstep(0,30,abs(s.delta)));
    col*=1+.235*variation;
    return lerp(col,float3(.886,.924,.956),snow);
}
#include "themes.hlsl"

// Evaluate the metric field before vertical exaggeration. Reject mixed
// coast / lake quads and the zero level. Dense minor strokes fade first.
float overlayStroke(float z,float pitch,float valid) {
    float dz=length(float2(ddx(z),ddy(z)));
    float insideField=valid;
    float clearOfZero=smoothstep(.6,1.9,abs(z)/max(.001,dz));
    return clearOfZero*insideField*max(.57*atlasContour(z,dz,pitch,.63),.86*atlasContour(z,dz,pitch*5.,.97));
}
float4 EarthPS(SurfaceVertex v):SV_TARGET{
    float3 dir=normalize(v.dir);
    float3 eyeDir=normalize(Eye.xyz-v.rel);
    float nd=dot(dir,eyeDir);
    if(nd<-.012)discard;
    float2 ll=lonLat(dir),st=uv(ll);
    Sample s=sampleWorld(ll);
    float nearView=1-smoothstep(200000,4500000,Grid.w);
    float3 sun=normalize(lerp(float3(-.46,.43,.94),float3(-.7,.63,.52),nearView));
    float3 normal=normalize(cross(ddy(v.rel),ddx(v.rel)));
    if(dot(normal,dir)<0)normal=-normal;
    float d=Relief.z>Relief.x?(Relief.z-Relief.x)/max(1,Options.x):.025;
    float dx=max(.025,min(.24,Grid.w/100000000.));
    float2 g=tileUV(ll,Relief);
    if(Options.x>0&&inside(g))dx=lerp(dx,max(d,.0009),boundary(g));
    float h=dx*.74;
    float2 unit=float2(h,0);
    float ex=metricHeight(ll+unit,uv(ll+unit))-metricHeight(ll-unit,uv(ll-unit));
    float ny=metricHeight(ll+unit.yx,uv(ll+unit.yx))-metricHeight(ll-unit.yx,uv(ll-unit.yx));
    if(Options.y>0&&inside(here(ll,Basin))){
        float2 b=here(ll,Basin),o=float2(.00085/4,0);
        float4 z=float4(basinHeight.SampleLevel(bounded,b+o,0),basinHeight.SampleLevel(bounded,b-o,0),
            basinHeight.SampleLevel(bounded,b-o.yx,0),basinHeight.SampleLevel(bounded,b+o.yx,0))*6553.4;
        // The sentinel at the edge of a partial mosaic is not a cliff.
        if(all(z> -900)) {
            float w=smoothstep(.1,1.,basinSupport.SampleLevel(bounded,b,0))*boundary(b);
            ex=lerp(ex,(z.x-z.y)*h/.00085,w);
            ny=lerp(ny,(z.z-z.w)*h/.00085,w);
        }
    }
    // Match gradient units before blending. A single source-cell slope
    // is no longer representative when one pixel spans many survey cells.
    float2 pixel=max(abs(ddx(ll)),abs(ddy(ll)));
    float localDetail=0;
    if(Local.y>0&&inside(here(ll,Region))){
        uint w,H;localZ.GetDimensions(w,H);
        float2 pitch=(Region.zw-Region.xy)/float2(w,H);
        float2 b=here(ll,Region),o=float2(.9/w,0);
        float east=localZ.SampleLevel(bounded,b+o,0)-localZ.SampleLevel(bounded,b-o,0);
        o.y=.9/H;o.x=0;
        float north=localZ.SampleLevel(bounded,b-o,0)-localZ.SampleLevel(bounded,b+o,0);
        float2 span=pixel/pitch;
        float margin=min(min(b.x,1-b.x),min(b.y,1-b.y));
        localDetail=Local.x*smoothstep(0.,.09,margin)*(1-smoothstep(1.5,9.,max(span.x,span.y)));
        ex=lerp(ex,east*Local.y*h/pitch.x,localDetail);
        ny=lerp(ny,north*Local.y*h/pitch.y,localDetail);
    }
    if(Ice.w>0&&inside(here(ll,float4(80,34,81,35)))){
        float2 b=here(ll,float4(80,34,81,35)),o=float2(1./3600,0);
        float east=plateauTerrain.SampleLevel(bounded,b+o,0).x-plateauTerrain.SampleLevel(bounded,b-o,0).x;
        float north=plateauTerrain.SampleLevel(bounded,b-o.yx,0).x-plateauTerrain.SampleLevel(bounded,b+o.yx,0).x;
        float weight=boundary(b)*(1-smoothstep(1.5,10.,max(pixel.x,pixel.y)*3600.));
        ex=lerp(ex,east*3276.7*h*3600.,weight);
        ny=lerp(ny,north*3276.7*h*3600.,weight);
    }
    if(s.kind==10){
        h=2./3600;float2 b=here(ll,float4(31.14,21.71,31.54,22.26)),o=float2(2./1440,0);
        ex=(survey.SampleLevel(bounded,b+o,0).x-survey.SampleLevel(bounded,b-o,0).x)*3276.7;
        o=float2(0,2./1980);
        ny=(survey.SampleLevel(bounded,b-o,0).x-survey.SampleLevel(bounded,b+o,0).x)*3276.7;
    }
    float2 gradient=float2(ex/max(.12,cos(ll.y/deg)),ny)/(2*h*111195.);
    float slope=min(.9,length(gradient));
    float3 smoothN=normalize(dir-float3(gradient,0)*min(4.,Grid.z));
    float3 n=normalize(lerp(smoothN,normal,s.kind==6?.76:s.kind>=9?.11:nearView*.20));
    float macroLight=.50+.56*saturate(dot(dir,sun));
    float light=lerp(macroLight,.53+.75*saturate(dot(n,sun)),nearView);
    light+=clamp(dot(smoothN-dir,sun)*1.26,-.24,.25)*(1-nearView);
    float2 p=float2(ll.x+180,90-ll.y)*110.9;
    float fine=1-smoothstep(80000,510000,Grid.w);
    float textureDetail=0;
    // Azimuthal material coordinates have one value at the pole and meet
    // continuously at the dateline. Blend only the decorative grain.
    float cap=smoothstep(53.,64.,abs(ll.y));
    if(cap<1)textureDetail=grainDetail(p,fine);
    if(cap>0){
        float2 polarP=float2(cos(ll.x/deg),sin(ll.x/deg))*((90.-abs(ll.y))*110.9);
        textureDetail=lerp(textureDetail,grainDetail(polarP,fine),cap);
    }
    float reflections=Dates.w==0?ThemeSettings.y*.01:1;
    if(Dates.w==0)textureDetail*=ThemeSettings.x*.01;
    float3 col=cover(ll,st,s,slope,textureDetail,localDetail);
    if(s.kind==9)col=lerp(col,float3(.61,.53,.36)*(1+.16*textureDetail),.33*smoothstep(0,4,3810-s.z));
    if(s.kind==10 && (Dates.w!=0 || Overlays.z>0))col=lerp(col,float3(.25,.335,.148)*(1+.18*textureDetail),s.flow*.74);
    float depth=max(0,-s.bed);
    float shelf=exp(-depth/58.);
    float3 deep=lerp(float3(.018,.063,.147),float3(.027,.148,.245),exp(-depth/1800.));
    float3 water=lerp(deep,float3(.081,.36,.42),shelf*.72);
    // All coastal water uses the same optical model, including interpreted inlets.
    water=lerp(float3(.065,.23,.291),water,s.marine);
    water+=float3(.035,.077,.062)*exp(-max(0.,-s.shore)*1.75)*nearView;
    float glint=saturate(dot(reflect(-sun,dir),eyeDir));
    float fresnel=.02+.98*pow(1-saturate(nd),5);
    water=lerp(water,float3(.40,.565,.74),saturate(.61*fresnel*reflections));
    water+=reflections*(float3(.175,.19,.216)*pow(glint,150)+float3(.055,.087,.105)*pow(glint,14));
    water+=textureDetail*(.012+fine*.018);
    // Pack ice alters the appearance of marine water only. Neither the
    // hydrological material nor the surface elevation sees a new coastline.
    if(Dates.w==0 && LakeArgs.y!=0 && abs(ll.y)>35 && s.marine>0){
        [branch] if(Overlays.x>0){
            float concentration=timeSample(seaIce.SampleLevel(repeatX,st,0));
            float fraction=saturate(concentration+textureDetail*.64*concentration*(1-concentration));
            float3 pack=lerp(float3(.55,.752,.812),float3(.84,.923,.952),fraction);
            // R is the supplemental simulation weight, G a neighbour estimate,
            // B unresolved water. Colour is categorical context, never a revised
            // concentration. Source masks are spatially continuous on the sphere.
            float4 origin=iceOrigin.SampleLevel(repeatX,st,0);
            float context=saturate(origin.r+origin.g);
            float contact=lakeProximity.SampleLevel(repeatX,st,0);
            float coastal=smoothstep(0.,.85,contact);
            float blend=lerp(fraction,concentration,context)*(1.-smoothstep(0.,.5,origin.b));
            float3 provisional=lerp(float3(.17,.39,.48),float3(.64,.807,.87),concentration*concentration);
            float3 shade=lerp(pack+textureDetail*.055,provisional,context);
            float seaOnly=smoothstep(.50,1.,s.marine);
            water=lerp(water,shade,seaOnly*blend*(1.-.9*coastal));
            water=lerp(water,float3(.146,.254,.308),origin.b*seaOnly*.72);
        }
        if(LakeArgs.z>0&&ll.y< -60.){
            // Broad shelf support is contextual. No grounding line or
            // dated front is implied. Preserve the marine surface.
            float shelf=shelfSupport.SampleLevel(repeatX,float2(st.x,(-60.-ll.y)/30.),0);
            float top=ground.SampleLevel(repeatX,st,0)*32767.;
            float store=timeSample(landSnow.SampleLevel(repeatX,st,0));
            float interior=smoothstep(0.,.72,shelf)*max(smoothstep(0.,42.,top),smoothstep(.05,.35,store));
            water=lerp(water,float3(.82,.88,.938)+textureDetail*.019,s.marine*interior);
        }
    }
    if(Dates.w==1){
        col=ramp(s.z*100/max(1,ThemeSettings.x));
        water=lerp(float3(.058,.185,.31),float3(.15,.51,.59),exp(-depth*100/(540.*max(1,ThemeSettings.y))));
    }
    if(Dates.w==2){
        float b=abs(s.delta)>.1?s.delta:s.rsl;
        float t=saturate(sqrt(abs(b)/max(1,ThemeSettings.x)));
        col=lerp(float3(.29,.36,.337),float3(.655,.622,.50),saturate(s.z/2700));
        col=lerp(col,b<0?float3(.20,.47,.69):float3(.89,.48,.27),t*.64);
        water=lerp(float3(.032,.15,.30),float3(.128,.60,.68),exp(-depth/235.));
        water=lerp(water,b<0?float3(.14,.49,.77):float3(.83,.40,.19),t*.50);
        water=lerp(water,float3(.24,.84,.82),saturate(s.change)*ThemeSettings.y*.01);
        col=lerp(col,float3(.94,.66,.235),saturate(-s.change)*ThemeSettings.y*.01);

        if(s.kind==5)col=float3(.15,.55,.68);
    }
    if(Dates.w==3){
        col=lerp(col,float3(.235,.293,.29),.43);
        water=lerp(water,float3(.065,.18,.226),.3);
        if(s.damp>.05) {
            float h=.5+.5*step(.6,frac((v.pos.x-v.pos.y)/11));
            col=lerp(col,float3(.70,.65,.36),s.damp*.62*h);
        }
        if(s.kind>0&&s.kind<6){
            float hatch=.85+.15*smoothstep(.4,.7,frac((v.pos.x+v.pos.y)/9));
            if(s.kind==1)water=float3(.09,.65,.75)*hatch;
            if(s.kind==2)col=float3(.85,.68,.43)*hatch;
            if(s.kind==3)water=float3(.26,.74,.59)*hatch;
            if(s.kind==4)col=float3(.43,.58,.21)*hatch;
            if(s.kind==5)col=float3(.08,.52,.75)*hatch;
        }
    }
    // Unknown ancient water depth. Do not reveal a later island as a shoal.
    float3 unspecified=Dates.w==2?float3(.086,.306,.467):Dates.w==1?float3(.103,.342,.449):float3(.024,.124,.206);
    water=lerp(water,unspecified+textureDetail*.012,s.caldera);
    if(s.kind==9)water=lerp(float3(.028,.159,.224),float3(.12,.382,.391),exp(-depth/5.))+textureDetail*.025;
    if(s.kind==10)water=float3(.058,.254,.274)+textureDetail*.027;
    if(s.kind==13)water=lerp(float3(.05,.24,.29),float3(.113,.32,.33),.4+textureDetail*.13);
    if(s.kind==12)water=lerp(float3(.045,.205,.265),float3(.165,.385,.40),exp(-depth/4.))+textureDetail*.022;
    if(s.kind==11)water=float3(.073,.292,.345)+textureDetail*.026;
    if(Dates.w==2&&s.kind>=9)water=lerp(water,float3(.085,.38,.59),.35);
    if(Dates.w==3&&s.kind>=8){
        // Sparse diagonal ticks indicate the interpretation on the actual
        // simulated water, without pretending the map window is a study limit.
        float tick=1-smoothstep(.65,1.55,abs(frac((v.pos.x+v.pos.y)/15)-.5)*15);
        water=lerp(water,float3(.28,.82,.78),.46*tick);
    }
    // Finite differences can cross two entirely dry classes. Never
    // infer a water fringe solely from a jump between positive values.
    float width=clamp(fwidth(s.shore)*.66,.002,s.kind==12?.17:1.2);
    if(s.estimate>0)width=max(width,.19);
    float land=smoothstep(-width,width,s.shore);
    float cells=max(pixel.x*720.,pixel.y*1440.);
    [branch] if(s.kind==8 && cells>1.25){
        float2 b=here(ll,float4(14.5,58,19.5,60.5));
        float wet=balticFraction.SampleLevel(bounded,b,clamp(log2(cells*.5),0.,5.));
        land=lerp(land,1-smoothstep(.04,.96,wet),smoothstep(1.25,3.,cells)*boundary(b));
    }
    float3 lit=lerp(water*macroLight,col*light,land);
    if(Dates.w>=4)lit=mapTheme(ll,st,s,dir,water,col,sun,nearView,land,normal,localDetail);
    if((Dates.w==3 || Dates.w==2) && s.zone>.5){
        // Study polygons support environments, not sharp bank or bed geometry.
        float hatch=1-smoothstep(1.,2.,abs(frac((v.pos.x+v.pos.y)/10)-.5)*10);
        float3 tint=s.zone==1?float3(.20,.71,.87):s.zone==2?float3(.95,.78,.48):
                    s.zone==3?float3(.13,.85,.60):s.zone==4?float3(.67,.78,.34):float3(.12,.68,.9);
        lit=lerp(lit,tint,s.zone==5?.84:(Dates.w==3?.54:.25)*hatch);
    }
    if(s.estimate>0){
        float3 tint=Dates.w==0?float3(.286,.44,.405)*macroLight+textureDetail*.018:float3(.29,.58,.56);
        lit=lerp(lit,tint,saturate(s.estimate)*.91);
    }
    if(s.estimate<0)lit=lerp(lit,float3(.498,.477,.389),-.46*s.estimate);
    [branch] if(LineOptions.x>0 || LineOptions.y>0){
        // At globe scale one pixel straddles many 90 arcsecond source
        // cells. Filter the relief footprint before extracting isolines.
        // Reject mixed / invalid support instead of averaging across it.
        float field=s.z;
        if(LineOptions.y>0 && land<.001) field=metricHeight(ll,st);
        float farMix=smoothstep(2900.,11600.,Grid.w/Window.y);
        float valid=0.;
        bool dry=land>.999;
        if(dry && LineOptions.x>0 && s.estimate==0 && abs(s.z)<10000.)valid=1.;
        // Marine reference only, with the same zero as the bathymetric
        // theme. Dry ancient bays and interpolated lake beds do not qualify.
        if(land<.001 && LineOptions.y>0 && s.marine>.5 && s.kind==0 && s.zone==0 &&
           s.caldera<.001 && s.estimate==0 && field<0 && field> -12000. &&
           oceanSupport.SampleLevel(repeatX,st,0)>.5)valid=1.;
        [branch] if(farMix>0 && s.kind==0){
            float2 stepUV=float2(1./14400.,1./7200.)*clamp(Grid.w/Window.y/9300.,1.,3.);
            float total=0.;
            [unroll] for(int iy=0;iy<4;iy++){
                [unroll] for(int ix=0;ix<4;ix++){
                    float2 q=st+float2(ix-1.5,iy-1.5)*stepUV;
                    float sampleZ=ground.SampleLevel(repeatX,q,0)*32767.;
                    float shore=coast.SampleLevel(repeatX,q,0);
                    float allowed=(dry ? shore : -shore);
                    if(sampleZ< -12000 || sampleZ>10000 || allowed<=0)valid*=1.-farMix;
                    total+=sampleZ;
                }
            }
            field=lerp(field,total/16.,farMix);
        }
        float pitch=max(1.,dry ? LineOptions.x : LineOptions.y);
        // Differentiating a common sign convention removes a seam at
        // mixed land/sea quads. Reject those quads even at equal pitch.
        float classified=valid*(1.-saturate(fwidth(land)+fwidth(valid)));
        float lineAlpha=overlayStroke(field,pitch,classified);
        float3 ink=dry ? float3(.182,.091,.042) : float3(.46,.926,1.);
        lit=lerp(lit,ink,lineAlpha*(1.-.48*farMix));
    }
    float channelCover=0;
    if(Channels.z>Channels.x && (s.kind==0 || s.kind==6 || s.kind==8 || s.kind==13 || s.kind==12 || s.kind==11 || s.kind==9) && land>.001){
        float2 riverUV=tileUV(ll,Channels);
        float lod=log2(max(.5,3072*max(length(ddx(riverUV)),length(ddy(riverUV)))));
        // Bank-scale variation is applied to the combined field in world
        // coordinates. All limbs move together and the centre stays wet.
        float detail=1-smoothstep(40000,200000,Grid.w);
        float a=channelAxis.SampleLevel(bounded,riverUV,max(0,lod-.65));
        float aa=clamp(fwidth(a)*.64,.018,.26);
        // Smooth concave banks where tapered arms meet. Work on the union
        // and keep isolated channel cores and nearby dry ground intact.
        if(a>.15&&a<.68&&aa<.12){
            float2 offset=float2(clamp(.11/max(aa,.01),1.,9.)/3072.,0);
            float average=(channelAxis.SampleLevel(bounded,riverUV+offset,0)
                +channelAxis.SampleLevel(bounded,riverUV-offset,0)
                +channelAxis.SampleLevel(bounded,riverUV+offset.yx,0)
                +channelAxis.SampleLevel(bounded,riverUV-offset.yx,0))*.25;
            a+=min(.082,max(0,average-a)*1.45)*(1-smoothstep(.045,.12,aa));
        }
        if(inside(riverUV)&&a>.005){
            float view=boundary(riverUV)*(1-smoothstep(2400000,5200000,Grid.w));

            // Low-amplitude edge texture only. Width estimates and tributary
            // geometry come from the same projected channel field in all views.
            float margin=clamp(.19*rockNoise(p*.70)+.096*rockNoise(p*2.7)+.045*rockNoise(p*11.),-.17,.17);
            float bank=a+detail*margin*smoothstep(.04,.29,a)*(1-smoothstep(.54,.8,a));
            float fill=smoothstep(.47-aa,.47+aa,bank);
            float narrow=smoothstep(.035,.40,a)*(1-smoothstep(.31,.62,a));
            fill=max(fill,narrow*smoothstep(.2,1.5,lod));
            // At less than one pixel per bank, preserve the sampled
            // channel core across subpixel phase changes as the view moves.
            fill=max(fill,smoothstep(.20,.47,a)*smoothstep(.04,.16,aa));
            float fringe=smoothstep(.14,.45,bank)*(1-fill);
            float3 edge=Dates.w==0 && Overlays.z==0 ? col*.68 : lerp(col*.65,float3(.12,.25,.105),.53);
            edge=lerp(edge,float3(.64,.53,.36),(.46+margin)*smoothstep(.28,.42,bank)*detail);
            float3 channel=lerp(float3(.23,.42,.376),float3(.047,.225,.287),smoothstep(.43,.86,bank));
            channel=lerp(channel,float3(.255,.315,.223),.46*saturate(.52+rockNoise(p*.104)));
            channel+=detail*(.024*rockNoise(p*9.7)+.009*rockNoise(p*27.));
            channel+=.018*textureDetail+.055*fresnel*reflections;
            channel=lerp(channel,water,1-smoothstep(0,.12,s.shore));
            if(Dates.w>=4)channel=float3(.115,.365,.55);
            if(Dates.w==9)channel=float3(.251,.733,.757);
            if(Dates.w==2)channel=lerp(float3(.18,.60,.74),float3(.06,.32,.52),a);
            if(Dates.w==1)channel=float3(.08,.30,.45);
            if(Dates.w==3){
                channel=float3(.19,.69,.86);
                view*=.35+.65*smoothstep(.27,.43,frac((v.pos.x+v.pos.y)/13));
            }
            lit=lerp(lit,edge*light,fringe*.66*land*view*detail);
            channelCover=fill*view*land;
            lit=lerp(lit,channel*macroLight,fill*view*land);
        }
    }
    [branch] if(Overlays.w>0){
        // This mask is positive support for an interpreted extent only.
        // In particular the negative unknown-state sentinel is never wet.
        float area=saturate(s.estimate);
        if(s.estimate>=0 && (s.zone==1 || s.zone==3 || s.zone==5 || s.kind==1 ||
                            s.kind==3 || s.kind==5)) area=max(area,1.-land);
        if(LineOptions.z>0 && Channels.z>Channels.x){
            float2 q=tileUV(ll,Channels);
            float maybe=smoothstep(.04,.54,possibleAxis.SampleLevel(bounded,q,0));
            if(inside(q))area=max(area,maybe*max(channelCover,s.kind==13 ? 1.-land : 0.));
        }
        float tick=1.-smoothstep(.65,1.65,abs(frac((v.pos.x+v.pos.y)/13)-.5)*13.);
        lit=lerp(lit,float3(1.,.72,.24),(.18+.67*tick)*area);
    }
    if(LakeArgs.w>0)return float4(channelCover,1-land,saturate(1-land+channelCover),1);
    if(Dates.w>=4)return float4(saturate(lit),1);
    float haze=pow(1-saturate(nd),3.3)*(1-nearView);
    lit=lerp(lit,float3(.18,.44,.76),haze*.58);
    lit+=float3(.13,.34,.57)*pow(1-saturate(nd),10)*(1-nearView);
    // Empty space above the atmospheric column must not add a white veil.
    float air=(1-exp(-length(Eye.xyz-v.rel)/320000.))*nearView;
    lit=lerp(lit,float3(.41,.57,.71),air*(.075+.25*pow(1-saturate(nd),2)));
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
