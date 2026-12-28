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

// Values outside the selected interval keep a muted version of their
// original colour. Missing cells bypass this entirely. Open ends have no cut.
float3 atlasFocus(float3 colour, bool keep) {
    return keep ? colour : lerp(atlasRGB(0x303D4B),colour,.22);
}

float3 atlasRange(float3 colour, float value) {
    return atlasFocus(colour,(ThemeSettings.z==0 || value>=ThemeSettings.x) &&
                              (ThemeSettings.w==0 || value<=ThemeSettings.y));
}

uint atlasGroup(uint id) {
    if (id==0 || id>28) return 0u;
    if (id<=3) return 1u;
    if (id<=8) return 2u;
    if (id<=11) return 3u;
    if (id==13 || id==14) return 5u;
    if (id<=18) return 4u;
    if (id<=20) return 6u;
    if (id==21 || id==27) return 7u;
    return id==28 ? 9u : 8u;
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

// An empty BIOME4 cell can straddle a real coast. Check the finer shoreline
// at the centre and four corners of its 20 x 20 footprint. Inland gaps,
// lakes and the unmodelled area south of 60 S do not qualify.
bool atlasMarineCell(int2 cell) {
    if (cell.y >= 300) return false;
    int2 origin = cell * 20;
    bool seaFound = false;
    [unroll] for (int i = 0; i < 5; ++i) {
        int2 offset = i == 4 ? int2(10,10) : int2(i&1,i>>1)*15+2;
        int3 p = int3(origin + offset, 0);
        seaFound = seaFound || (coast.Load(p) < 0. && oceanSupport.Load(p) > .5);
    }
    return seaFound;
}

float3 atlasCover(float2 st, float3 missing, float land) {
    uint frameIndex = Options.w>=2500 ? 0u : Options.w>=1500 ? 1u : 2u;
    int2 current = coord(st,720,360);
    uint centre = themeBiome.Load(int3(current,0))[frameIndex];
    uint group = atlasGroup(centre);
    bool soften = ThemeSettings.y>.5 && ThemeSettings.x==0;
    // A colour transition cannot assign a class. Keep unsupported cells
    // grey in the source view and when filtering for a particular group.
    bool draw = group!=0u;
    [branch] if (!draw && soften && land>0.)
        draw = atlasMarineCell(current);
    if (!draw) return missing;
    float3 colour = atlasBiome(centre,missing);
    [branch] if (ThemeSettings.y>.5) {
        // Interpolate colours only. Keep the source cell for class filtering,
        // wrap longitude and clamp the two polar rows.
        float2 p = st*float2(720,360)-.5;
        int2 first = int2(floor(p));
        float2 f = frac(p);
        float3 sum = 0.;
        float total = 0.;
        float support = 0.;
        [unroll] for (int i=0;i<16;++i) {
            int2 offset = int2(i&3,i>>2)-1;
            int2 cell = first+offset;
            cell.x += cell.x<0 ? 720 : cell.x>=720 ? -720 : 0;
            cell.y = clamp(cell.y,0,359);
            uint id = themeBiome.Load(int3(cell,0))[frameIndex];
            // Cubic B-spline weights form a positive partition of unity.
            float2 d=abs(float2(offset)-f);
            float2 inner=(4.-6.*d*d+3.*d*d*d)/6.;
            float2 w=lerp(inner,(2.-d)*(2.-d)*(2.-d)/6.,step(1.,d));
            bool valid = id>0 && id<=28;
            float weight = valid ? w.x*w.y : 0.;
            // Only the four immediate samples affect coverage. A distant
            // class in the wider colour kernel cannot support an island.
            if (all(offset>=0) && all(offset<=1))
                support += valid ? (1.-d.x)*(1.-d.y) : 0.;
            sum += weight*atlasBiome(id,missing);
            total += weight;
        }
        colour = sum/max(total,.0001);
        // Fade through the missing-data colour on both sides of an edge.
        // Keep the actual water coverage in mapTheme, independent of BIOME4.
        if (soften) colour = lerp(missing,colour,smoothstep(0.,1.,support));
    }
    return atlasFocus(colour,ThemeSettings.x==0 || group==(uint)ThemeSettings.x);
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
    float3 colour = atlasRange(atlasScale(fraction, 0,.2,.4,.6,.8,1,
        0xEDDDA4,0xD2CF78,0x98BB69,0x5A9D68,0x267B61,0x104C49),fraction*100.);
    // On the supported side of a coastal gap, fade only the displayed
    // colour over the bilinear footprint. No tree fraction or study area
    // is extended. Preserve inland observations and range-filter colours.
    float support = min(t<1 ? a.y : 1.,t>0 ? b.y : 1.);
    [branch] if (support < 1. && ThemeSettings.z==0 && ThemeSettings.w==0) {
        // A coastal coverage edge can be several cells inland of the
        // reconstructed sea. Probe up to two forest cells in each direction.
        // Keep all unobserved cells grey and the centres of valid cells intact.
        float2 st = uv(ll);
        float nearSea = oceanSupport.SampleLevel(repeatX,st,0);
        [unroll] for (int n=0;n<9;++n) {
            float2 shift = float2(n%3-1,n/3-1);
            if (n!=4)
                nearSea = max(nearSea,oceanSupport.SampleLevel(repeatX,st+shift/float2(2160.,1080.),0));
        }
        float2 rel = pos*float2(648,510)-cell.xy;
        int2 dir = int2(rel.x>.5 ? 1 : -1,rel.y>.5 ? 1 : -1);
        float2 dist = min(rel,1.-rel);
        float edge = .5;
        [unroll] for (int k=1;k<=3;++k) {
            int2 axis = int2(k&1,k>>1);
            int3 other = int3(clamp(cell.xy+dir*axis,int2(0,0),int2(647,509)),0);
            if ((t<1 && forestA.Load(other).y<.5) || (t>0 && forestB.Load(other).y<.5))
                edge = min(edge,length(axis*dist));
        }
        colour = lerp(colour,missing,nearSea*(1.-smoothstep(0.,.5,edge)));
    }
    return colour;
}

// Gradients use symmetric samples in the source grid without mesh gain.
// Resolve the pair of opposing samples in the same source at tile margins.
float2 atlasGradient(float2 ll,float localDetail) {
    float2 stepDeg = float2(.025,.025);
    float2 tile = tileUV(ll,Relief);
    if (Options.x>0 && inside(tile))
        stepDeg = lerp(stepDeg,(Relief.zw-Relief.xy)/Options.x,boundary(tile));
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
    // Use the same footprint and study margin as the lit terrain.
    if (localDetail>0) {
        float2 p = here(ll,Region);
        uint width,height;
        localZ.GetDimensions(width,height);
        float2 d = 1./max(float2(1,1),float2(width,height));
        if (all(p>=d) && all(p<=1.-d)) {
            float2 du = float2(d.x,0), dv = float2(0,d.y);
            float2 diff = float2(
                localZ.SampleLevel(bounded,p+du,0)-localZ.SampleLevel(bounded,p-du,0),
                localZ.SampleLevel(bounded,p-dv,0)-localZ.SampleLevel(bounded,p+dv,0));
            grad = lerp(grad,diff*Local.y/(d*(Region.zw-Region.xy)),localDetail);
        }
    }
    return grad/(2.*R/deg*float2(max(.0001,cos(ll.y/deg)),1.));
}

float3 atlasBearing(float2 grad, float angle, float3 missing) {
    if (angle<1.) return missing;
    // Downhill azimuth clockwise from geographic north.
    float a = atan2(-grad.x,-grad.y)*deg;
    uint k = (uint)floor((a+382.5)/45.) & 7u;
    if (ThemeSettings.x>0 && k+1u!=(uint)ThemeSettings.x)
        return atlasRGB(0x354351);
    if (k==0) return atlasRGB(0x5178BD);
    if (k==1) return atlasRGB(0x4AB2BC);
    if (k==2) return atlasRGB(0x6FC784);
    if (k==3) return atlasRGB(0xCBC765);
    if (k==4) return atlasRGB(0xE29F4C);
    if (k==5) return atlasRGB(0xCC6057);
    if (k==6) return atlasRGB(0xA35A94);
    return atlasRGB(0x7760AD);
}

float atlasContour(float z, float dz, float pitch, float thickness) {
    float footprint = dz/pitch;
    float distanceToLine = abs(frac(z/pitch+.5)-.5)/max(footprint,1e-7);
    // Suppress exact plateaus and subpixel stripes. Feather the line edges
    // in screen pixels irrespective of angle, camera tilt or vertical gain.
    float fade = smoothstep(.0001,.002,dz)*(1.-smoothstep(.12,.32,footprint));
    return fade*(1.-smoothstep(thickness-.5,thickness+.5,distanceToLine));
}

float atlasLines(float z, float pitch) {
    float dz = max(length(float2(ddx(z),ddy(z))),.02*Grid.w/Window.y);
    float opacity = .34*atlasContour(z,dz,pitch,.52);
    // Draw every fifth line more strongly. At dense scales retain only
    // nested multiples of the chosen interval, never interpolated contours.
    float major = 5.*pitch;
    opacity = max(opacity,.65*atlasContour(z,dz,major,.88));
    [unroll] for (int i=0;i<4;++i) {
        float fadeIn = smoothstep(.09,.22,dz/major);
        major *= 5.;
        if (major<=10000.)
            opacity = max(opacity,.65*fadeIn*atlasContour(z,dz,major,.88));
    }
    return opacity;
}

float atlasLocalRange(float2 ll) {
    // Sample the selected geodesic circle, including across +/-180 degrees.
    float2 a = ll/deg;
    float3 east = float3(-sin(a.x),cos(a.x),0);
    float3 up = float3(cos(a.x)*cos(a.y),sin(a.x)*cos(a.y),sin(a.y));
    float3 north = cross(up,east);
    float arc = 1000.*ThemeSettings.x/R;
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
                float3 sun,float nearView,float land,float3 normal,float localDetail) {
    int mode = (int)Dates.w;
    float3 missing = atlasRGB(0x717A80);
    float3 dry = missing;
    float3 wet = lerp(atlasRGB(0x183C52),water,.19);
    [branch] if (mode==4) {
        float pitch = Grid.w<60000 ? 50 : Grid.w<250000 ? 100 :
                      Grid.w<1000000 ? 250 : Grid.w<4000000 ? 500 : 1000;
        if (Window.w>0.) pitch = Window.w;
        float strokes = atlasLines(s.z,pitch);
        dry = atlasScale(s.z,0,200,500,1500,3000,5000,
            0x497967,0x87A96C,0xC3C778,0xD8AD69,0xAF7758,0xF1E9DA);
        float reliefTint = clamp(dot(normal-dir,sun),-.6,.6);
        dry *= 1.+reliefTint*lerp(.14,.23,nearView);
        dry = lerp(dry,atlasRGB(0x302D28),strokes);
    } else if (mode>=5 && mode<=7) {
        if (abs(ll.y)<89.975) {
            float2 gradient = atlasGradient(ll,localDetail);
            float angle = atan(length(gradient))*deg;
            if (mode==5) {
                float az = ThemeSettings.x/deg, alt = ThemeSettings.y/deg;
                float3 lightDir = float3(sin(az)*cos(alt),cos(az)*cos(alt),sin(alt));
                float diffuse = dot(normalize(float3(-gradient,1)),lightDir);
                dry = lerp(atlasRGB(0x223145),atlasRGB(0xF4EDDA),saturate(diffuse));
            } else if (mode==6) {
                dry = atlasScale(angle,0,5,15,25,40,60,
                    0xF4EFCE,0xBDD796,0x65AF88,0xE1B858,0xD67243,0x873844);
                dry = atlasRange(dry,angle);
            } else dry = atlasBearing(gradient,angle,missing);
        }
    } else if (mode==8 || mode==10) {
        // Inland water, unverified marine margins and dry land carry no value.
        wet = missing;
        if (s.kind!=14 && s.marine>.5 && oceanSupport.SampleLevel(repeatX,st,0)>.5) {
            if (mode==8) {
                float depth = -metricHeight(ll,st);
                if (depth>=0.) wet = atlasScale(depth,0,50,200,1000,3000,6000,
                    0xB4E7DA,0x66C7C8,0x329BBF,0x2463A6,0x1B3872,0x101D42);
                if (depth>=0.) {
                    wet = lerp(wet,atlasRGB(0x080D21),saturate((depth-6000.)/5000.));
                    // Slope lighting of the actual bed. Do not displace the sea
                    // surface or substitute catalogue depths and place markers.
                    float2 pitch = float2(.025,.025);
                    float2 east = float2(pitch.x,0), north = float2(0,pitch.y);
                    float2 slopes = float2(
                        metricHeight(ll+east,uv(ll+east))-metricHeight(ll-east,uv(ll-east)),
                        metricHeight(ll+north,uv(ll+north))-metricHeight(ll-north,uv(ll-north)));
                    slopes /= 2.*R/deg*pitch*float2(max(.09,cos(ll.y/deg)),1.);
                    float lighting = dot(normalize(float3(-slopes*6.,1.)).xy,float2(-.707,.707));
                    wet = atlasRange(wet*(1.+.38*lighting),depth);
                }
            } else {
                float2 p = float2(st.x+.5/1800.,(st.y*900.+.5)/901.);
                float rel = sea.SampleLevel(repeatX,p,0)[(uint)Dates.y]*327.67;
                wet = atlasScale(rel,-10,-3,-1,0,1,3,
                    0x344991,0x4F88BF,0x91C9D6,0xEEEADB,0xEAC086,0xDB7956);
                wet = lerp(wet,atlasRGB(0x953F4D),saturate((rel-3.)/7.));
                wet = atlasRange(wet,rel*100.);
            }
        }
        // Keep the land visible for orientation, outside the data palette.
        dry = lerp(missing,atlasRGB(0xAAB0AD),saturate(dot(normal,sun))*.58);
    } else if (mode==9) {
        dry = atlasFocus(atlasRGB(0xE5DBBE),ThemeSettings.x<2);
        wet = s.marine>.5 ? atlasRGB(0x246590) : atlasRGB(0x40BBC1);
        wet = atlasFocus(wet,ThemeSettings.x==0 || ThemeSettings.x==(s.marine>.5 ? 2 : 3));
    } else if (mode==14) {
        dry = atlasCover(st,missing,land);
    } else if (mode==15) {
        dry = atlasForest(ll,missing);
    } else if (mode==17) {
        dry = atlasScale(atlasLocalRange(ll),0,100,300,750,1500,3000,
            0xF4EDC9,0xBAD08A,0x62AB8E,0x3D8793,0x505F91,0x573965);
    } else if (Environment.z>.5 && (mode==13 ? climateTerrain.Load(int3(coord(st,4320,2160),0)).y>.5 : coord(st,4320,2160).y>=72)) {
        // Climate themes show the model field directly. No fallback climate,
        // synthetic lapse correction, or seasonal snow modulation.
        if (mode==13) {
            float rain = timeSample(precip.SampleLevel(repeatX,st,0))*32767.;
            dry = atlasScale(rain,0,250,500,1000,2000,4000,
                0xD2A057,0xF4D99B,0xD3E3AE,0x6BC1AD,0x337DA5,0x393A82);
            dry = atlasRange(dry,rain);
        } else {
            float annual = timeSample(meanTemp.SampleLevel(repeatX,st,0))*3276.7;
            if (mode==11) dry = atlasRange(atlasTemp(annual),annual);
            else if (Environment.w>.5) {
                float quarter = timeSample(warmest.SampleLevel(repeatX,st,0))*3276.7;
                if (mode==12) dry = atlasRange(atlasTemp(quarter),quarter);
                if (mode==16) dry = atlasScale(quarter-annual,0,5,10,15,20,25,
                    0x294A77,0x3D8CAA,0x82CBB7,0xE5D773,0xE9904D,0xAD4256);
                if (mode==16) dry = atlasRange(dry,quarter-annual);
            }
        }
    }
    return lerp(wet,dry,land);
}
