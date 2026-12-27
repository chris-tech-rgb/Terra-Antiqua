// Potentially watered lowlands. This modifies colour only, never the water mask.
float3 floodplain(float2 ll,float3 col,float z,float slope,float flow,float variation) {
    if(ll.y<=24.0 || ll.y>=31.8 || ll.x<=29.1 || ll.x>=33.7) return col;

    float axis=smoothstep(.035,.79,saturate(flow));
    float flats=1-smoothstep(.006,.044,slope);
    float textureBias=clamp(variation,-1.,1.);

    // A broad elevation trend follows the valley floor towards the apex.
    // Distance to an axis is useful in the confined valley south of the fan.
    float floorZ=18.+12.6*(30.-ll.y);
    float low=1-smoothstep(9.,37.,abs(z-floorZ));
    float valley=smoothstep(24.,24.52,ll.y)*(1-smoothstep(30.,30.55,ll.y));
    // Fade east of the valley before reaching the Suez isthmus.
    float east=lerp(33.15,31.48,smoothstep(26.2,27.4,ll.y));
    valley*=smoothstep(29.8,30.4,ll.x)*(1-smoothstep(east,east+.55,ll.x));
    valley*=axis*low*lerp(.32,1.,flats);

    // The distributary plain can receive water far from a surviving river.
    float north=smoothstep(29.92,31.31,ll.y);
    float width=lerp(.33,1.85,north);
    float fan=1-smoothstep(.62,1.,abs(ll.x-31.13)/width);
    fan*=smoothstep(29.95,30.43,ll.y)*(1-smoothstep(31.39,31.8,ll.y));
    float excess=z-max(1.,17.-13.*(ll.y-30.12));
    fan*=flats*(1-smoothstep(3.,20.,excess))*smoothstep(-9.,-1.,z);
    float wet=saturate(.27+.53*axis+.14*north+.13*textureBias);
    float3 silt=lerp(float3(.36,.395,.178),float3(.105,.283,.128),wet);
    return lerp(col,silt,max(.91*valley,fan*(.76+.14*axis)));
}
