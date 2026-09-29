#ifndef FOG_H
#define FOG_H

float nxfMistDensity(nl_environment env, vec3 tod, vec3 vDir)
{
  return mix(mix(NXF_MIST_DENS_NOON, NXF_MIST_DENS_DAWN, dsn.y)+env.rainFactor*1.5, NXF_MIST_DENS_NIGHT, dsn.z);
}

float nlRenderFogFade(float relativeDist, vec3 FOG_COLOR, vec2 FOG_CONTROL, nl_environment env, vec3 tod, vec3 vDir) {
  #ifdef NL_FOG
    float fade = mix(mix(smoothstep(FOG_CONTROL.x, FOG_CONTROL.y, relativeDist), relativeDist*1.3, dsn.z*float(!env.underwater)), relativeDist, float(env.end));
    
    // misty effect
    float density = nxfMistDensity(env, tod, vDir);//*(19.0 - 18.0*FOG_COLOR.g);
    fade += (1.0-fade)*(0.3-0.3*exp(-relativeDist*relativeDist*(density+2.4*float(env.underwater))));

    return clamp(NL_FOG * fade, 0.0, 1.0);
  #else
    return 0.0;
  #endif
}

#ifdef NL_GODRAY
float nlRenderGodRayIntensity(sampler2D sTex, float rain, vec3 cPos, vec3 worldPos, float t, vec2 uv1, float relativeDist, vec3 FOG_COLOR, float mt, float rm, nl_environment env) {
  /*
  // offset wPos (only works upto 16 blocks)
  vec3 offset = cPos - 16.0*fract(worldPos*0.0625);
  offset = abs(2.0*fract(offset*0.0625)-1.0);
  offset = offset*offset*(3.0-2.0*offset);
  // offset = 0.5 + 0.5*cos(offset*0.392699082);
*/
  //vec3 ofPos = wPos+offset;
  vec3 nrmof = normalize(worldPos);
  vec2 msk = clamp(0.5 - 0.5*vec2(dot(env.sunDir, normalize(worldPos)), dot(env.moonDir, normalize(worldPos))), 0.0, 1.0);

//  float u = nrmof.z/length(nrmof.zy);
//  float diff = dot(offset,vec3(0.1,0.2,1.0)) + 0.07*t*mt;
//  float mask = nrmof.x*nrmof.x;
  float mask = nrmof.z*nrmof.z*8.0;

//  float vol = sin(rm*7.0*u + 1.5*diff);//*cos(3.0*u + diff);
//  vol *= vol*mask*uv1.y*(1.0-mask*mask);

  vec3 vd = nrmof;
  t = (t*0.05 + env.sunDir.x*2.0)*mt;
  
  // float vol = texture2DLod(sTex, mul(rmat2(t*1.3), vd.yz)*0.5+0.5, 0).r;
  // vol += texture2DLod(sTex, mul(rmat2(t*1.1), vd.yz)*0.5+0.5, 0).g;
  // vol += texture2DLod(sTex, mul(rmat2(t*0.8), vd.yz)*0.5+0.5, 0).b;
  
  // vol *= 1.0-texture2DLod(sTex, mul(rmat2(t*1.5), vd.yz)*0.5+0.5, 0).g*0.5;
  float vol = texture2DLod(sTex, vd.yz*0.5+0.5, 0).r;
  vol += texture2DLod(sTex, vd.yz*0.5+0.5, 0).g*0.8;
  vol += texture2DLod(sTex, vd.yz*0.5+0.5, 0).b*0.6;
  
  vol *= 1.0-texture2DLod(sTex, vd.yz*0.5+0.5, 0).g*0.3;
  vol *= vol*clamp(mask, 0.0, 1.0)*uv1.y;
  vol *= msk.x*msk.x*msk.x;
  vol *= relativeDist;//*relativeDist;

  // dawn/dusk mask
  vol *= (1.0-1.0*rain)*dsn.y;

  vol = smoothstep(0.0, 0.5, vol);
  return clamp(vol, 0.0, 1.0);
}
#endif

#endif
