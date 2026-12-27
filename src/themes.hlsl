// Thematic materials for EarthPS. All geometry and the subpixel shoreline
// coverage belong to sampleWorld and its caller, including on tilted views.
// RGB are unpadded source classifications at 3000, 2000 and 1000 BP.
Texture2D<uint4> themeBiome : register(t37);

float3 atlasRGB(uint c) {
    return float3((c >> 16) & 255u, (c >> 8) & 255u, c & 255u) / 255.;
}

// Piecewise linear in the display colour space. Each stop is inclusive.
float3 atlasScale(float x, float a, float b, float c, float d, float e, float f,
                  uint ca, uint cb, uint cc, uint cd, uint ce, uint cf) {
    float3 v = lerp(atlasRGB(ca), atlasRGB(cb), saturate((x-a)/(b-a)));
    v = lerp(v, atlasRGB(cc), saturate((x-b)/(c-b)));
    v = lerp(v, atlasRGB(cd), saturate((x-c)/(d-c)));
    v = lerp(v, atlasRGB(ce), saturate((x-d)/(e-d)));
    return lerp(v, atlasRGB(cf), saturate((x-e)/(f-e)));
}

float3 atlasTemp(float t) {
    float3 c = atlasScale(t, -30,-10,0,10,20,30,
        0x493F89,0x4E83BB,0x8FCDD1,0xDDE6B2,0xF8CC75,0xE67B4D);
    return lerp(c,atlasRGB(0xA6374C),saturate((t-30)/10));
}

float3 atlasBiome(uint id, float3 missing) {
    if (id==0 || id>28) return missing;
    if (id<=3) return atlasRGB(0x176A4B);
    if (id<=8) return atlasRGB(0x58904E);
    if (id<=11) return atlasRGB(0x326C69);
    if (id==13 || id==14) return atlasRGB(0xCB9958);
    if (id<=18) return atlasRGB(0x9FB665);
    if (id<=20) return atlasRGB(0xD5CE78);
    if (id==21 || id==27) return atlasRGB(0xE8BD84);
    return id==28 ? atlasRGB(0xE5F6FD) : atlasRGB(0xA096B7);
}

float3 atlasForest(float2 ll, float3 missing) {
    float2 pos = here(ll,float4(-11,29,43,71.5));
    if (!inside(pos)) return missing;
    int3 cell = int3(coord(pos,648,510),0);
    float t = Environment.y-min(5.,floor(Environment.y));
    // Require the original support of every contributing time window.
    if ((t<1 && forestA.Load(cell).y<.5) || (t>0 && forestB.Load(cell).y<.5)) return missing;
    float2 a = forestA.SampleLevel(bounded,pos,0);
    float2 b = forestB.SampleLevel(bounded,pos,0);
    float fraction = lerp(a.x/max(a.y,.001), b.x/max(b.y,.001), t)*255./254.;
    return atlasScale(fraction, 0,.2,.4,.6,.8,1,
        0xEDDDA4,0xD2CF78,0x98BB69,0x5A9D68,0x267B61,0x104C49);
}

// Gradients use symmetric samples in the source grid without mesh gain.
// Resolve the pair of opposing samples in the same source at tile margins.
float2 atlasGradient(float2 ll) {
    float2 stepDeg = float2(.025,.025);
    float2 tile = tileUV(ll,Relief);
    if (Options.x>0 && inside(tile))
        stepDeg = (Relief.zw-Relief.xy)/Options.x;
    float2 u = float2(stepDeg.x,0), v = float2(0,stepDeg.y);
    float2 delta = float2(
        metricHeight(ll+u,uv(ll+u))-metricHeight(ll-u,uv(ll-u)),
        metricHeight(ll+v,uv(ll+v))-metricHeight(ll-v,uv(ll-v)));
    float2 grad = delta/stepDeg;
    if (Options.y>0) {
        float2 b = here(ll,Basin);
        float2 d = 1./(1200.*(Basin.zw-Basin.xy));
        if (all(b>=d) && all(b<=1.-d)) {
            float2 du = float2(d.x,0), dv = float2(0,d.y);
            float4 z = float4(basinHeight.SampleLevel(bounded,b+du,0),
                              basinHeight.SampleLevel(bounded,b-du,0),
                              basinHeight.SampleLevel(bounded,b-dv,0),
                              basinHeight.SampleLevel(bounded,b+dv,0))*6553.4;
            if (all(z> -900)) {
                float w = boundary(b)*smoothstep(.1,1.,basinSupport.SampleLevel(bounded,b,0));
                grad = lerp(grad,(z.xz-z.yw)*1200.,w);
            }
        }
    }
    if (Local.x>.5 && Local.y>0) {
        float2 p = here(ll,Region);
        uint width,height;
        localZ.GetDimensions(width,height);
        float2 d = 1./max(float2(1,1),float2(width,height));
        if (all(p>=d) && all(p<=1.-d)) {
            float2 du = float2(d.x,0), dv = float2(0,d.y);
            float2 diff = float2(
                localZ.SampleLevel(bounded,p+du,0)-localZ.SampleLevel(bounded,p-du,0),
                localZ.SampleLevel(bounded,p-dv,0)-localZ.SampleLevel(bounded,p+dv,0));
            grad = lerp(grad,diff*Local.y/(d*(Region.zw-Region.xy)),boundary(p));
        }
    }
    return grad/(2.*R/deg*float2(max(.0001,cos(ll.y/deg)),1.));
}

float3 atlasBearing(float2 grad, float angle, float3 missing) {
    if (angle<1.) return missing;
    // Downhill azimuth clockwise from geographic north.
    float a = atan2(-grad.x,-grad.y)*deg;
    uint k = (uint)floor((a+382.5)/45.) & 7u;
    if (k==0) return atlasRGB(0x5178BD);
    if (k==1) return atlasRGB(0x4AB2BC);
    if (k==2) return atlasRGB(0x6FC784);
    if (k==3) return atlasRGB(0xCBC765);
    if (k==4) return atlasRGB(0xE29F4C);
    if (k==5) return atlasRGB(0xCC6057);
    if (k==6) return atlasRGB(0xA35A94);
    return atlasRGB(0x7760AD);
}

float atlasContour(float heightMetres, float pitch, float thickness) {
    float h = heightMetres/pitch;
    float footprint = fwidth(h);
    float distanceToLine = abs(frac(h+.5)-.5)/max(footprint,1e-6);
    float fade = smoothstep(1e-5,.0001,footprint)*(1.-smoothstep(.12,.34,footprint));
    return fade*(1.-smoothstep(thickness-.45,thickness+.45,distanceToLine));
}

float atlasLocalRange(float2 ll) {
    // Sample a 5 km geodesic circle, including across +/-180 degrees.
    float2 a = ll/deg;
    float3 east = float3(-sin(a.x),cos(a.x),0);
    float3 up = float3(cos(a.x)*cos(a.y),sin(a.x)*cos(a.y),sin(a.y));
    float3 north = cross(up,east);
    float arc = 5000./R;
    float low = metricHeight(ll,uv(ll)), high = low;
    [loop] for (int i=0;i<8;++i) {
        float bearing = i*(45./deg);
        float3 q = up*cos(arc)+(east*sin(bearing)+north*cos(bearing))*sin(arc);
        float2 p = float2(atan2(q.y,q.x),atan2(q.z,length(q.xy)))*deg;
        float h = metricHeight(p,uv(p));
        low = min(low,h);
        high = max(high,h);
    }
    return high-low;
}

float3 mapTheme(float2 ll,float2 st,Sample s,float3 dir,float3 water,float3 naturalLand,
                float3 sun,float nearView,float land,float3 normal) {
    int mode = (int)Dates.w;
    float3 missing = atlasRGB(0x717A80);
    float3 dry = missing;
    float3 wet = lerp(atlasRGB(0x183C52),water,.19);
    [branch] if (mode==4) {
        float pitch = Grid.w<60000 ? 50 : Grid.w<250000 ? 100 :
                      Grid.w<1000000 ? 250 : Grid.w<4000000 ? 500 : 1000;
        float fine = atlasContour(s.z,pitch,.51);
        float major = atlasContour(s.z,pitch*5.,.92);
        dry = atlasScale(s.z,0,200,500,1500,3000,5000,
            0x497967,0x87A96C,0xC3C778,0xD8AD69,0xAF7758,0xF1E9DA);
        float reliefTint = clamp(dot(normal-dir,sun),-.6,.6);
        dry *= 1.+reliefTint*lerp(.14,.23,nearView);
        dry = lerp(dry,atlasRGB(0x302D28),max(.31*fine,.64*major));
    } else if (mode>=5 && mode<=7) {
        if (abs(ll.y)<89.975) {
            float2 gradient = atlasGradient(ll);
            float angle = atan(length(gradient))*deg;
            if (mode==5) {
                float diffuse = dot(normalize(float3(-gradient,1)),float3(-.5,.5,.70710678));
                dry = lerp(atlasRGB(0x223145),atlasRGB(0xF4EDDA),saturate(diffuse));
            } else if (mode==6) {
                dry = atlasScale(angle,0,5,15,25,40,60,
                    0xF4EFCE,0xBDD796,0x65AF88,0xE1B858,0xD67243,0x873844);
            } else dry = atlasBearing(gradient,angle,missing);
        }
    } else if (mode==8 || mode==10) {
        // Inland water, unverified marine margins and dry land carry no value.
        wet = missing;
        if (s.marine>.5 && oceanSupport.SampleLevel(repeatX,st,0)>.5) {
            if (mode==8) {
                float depth = -metricHeight(ll,st);
                if (depth>=0.) wet = atlasScale(depth,0,50,200,1000,3000,6000,
                    0xB4E7DA,0x66C7C8,0x329BBF,0x2463A6,0x1B3872,0x101D42);
            } else {
                float2 p = float2(st.x+.5/1800.,(st.y*900.+.5)/901.);
                float rel = sea.SampleLevel(repeatX,p,0)[(uint)Dates.y]*327.67;
                wet = atlasScale(rel,-10,-3,-1,0,1,3,
                    0x344991,0x4F88BF,0x91C9D6,0xEEEADB,0xEAC086,0xDB7956);
                wet = lerp(wet,atlasRGB(0x953F4D),saturate((rel-3.)/7.));
            }
        }
        // Keep the land visible for orientation, outside the data palette.
        dry = lerp(missing,atlasRGB(0xAAB0AD),saturate(dot(normal,sun))*.58);
    } else if (mode==9) {
        dry = atlasRGB(0xE5DBBE);
        wet = s.marine>.5 ? atlasRGB(0x246590) : atlasRGB(0x40BBC1);
    } else if (mode==14) {
        uint frameIndex = Options.w>=2500 ? 0u : Options.w>=1500 ? 1u : 2u;
        uint4 classes = themeBiome.Load(int3(coord(st,720,360),0));
        dry = atlasBiome(classes[frameIndex],missing);
    } else if (mode==15) {
        dry = atlasForest(ll,missing);
    } else if (mode==17) {
        dry = atlasScale(atlasLocalRange(ll),0,100,300,750,1500,3000,
            0xF4EDC9,0xBAD08A,0x62AB8E,0x3D8793,0x505F91,0x573965);
    } else if (Environment.z>.5 && climateTerrain.Load(int3(coord(st,4320,2160),0)).y>.5) {
        // Climate themes show the model field directly. No fallback climate,
        // synthetic lapse correction, or seasonal snow modulation.
        if (mode==13) {
            float rain = timeSample(precip.SampleLevel(repeatX,st,0))*32767.;
            dry = atlasScale(rain,0,250,500,1000,2000,4000,
                0xD2A057,0xF4D99B,0xD3E3AE,0x6BC1AD,0x337DA5,0x393A82);
        } else {
            float annual = timeSample(meanTemp.SampleLevel(repeatX,st,0))*3276.7;
            if (mode==11) dry = atlasTemp(annual);
            else if (Environment.w>.5) {
                float quarter = timeSample(warmest.SampleLevel(repeatX,st,0))*3276.7;
                if (mode==12) dry = atlasTemp(quarter);
                if (mode==16) dry = atlasScale(quarter-annual,0,5,10,15,20,25,
                    0x294A77,0x3D8CAA,0x82CBB7,0xE5D773,0xE9904D,0xAD4256);
            }
        }
    }
    return lerp(wet,dry,land);
}
