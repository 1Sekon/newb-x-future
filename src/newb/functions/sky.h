#ifndef SKY_H
#define SKY_H

#include "detection.h"
#include "noise.h"

struct nl_skycolor {
  vec3 zenith;
  vec3 horizon;
  vec3 horizonEdge;
};

// rainbow spectrum
vec3 spectrum(float x) {
  vec3 s = vec3(x-0.5, x, x+0.5);
  s = smoothstep(1.0,0.0,abs(s));
  return s*s;
}

vec3 getUnderwaterCol(vec3 FOG_COLOR) {
  return 2.0*NL_UNDERWATER_TINT*FOG_COLOR*FOG_COLOR;
}

vec3 getEndZenithCol() {
  return NL_END_ZENITH_COL;
}

vec3 getEndHorizonCol() {
  return NL_END_HORIZON_COL;
}

nl_skycolor nlEndSkyColors(nl_environment env) {
  nl_skycolor s;
  s.zenith = NL_END_ZENITH_COL;
  s.horizon = NL_END_HORIZON_COL;
  s.horizonEdge = s.horizon;
  return s;
}

nl_skycolor nlOverworldSkyColors(nl_environment env) {
  nl_skycolor s;
  float f = 1.0 + 2.0*(1.0-max(-env.dayFactor, 0.0));
  float nightFactor = step(env.dayFactor, 0.0);
  s.zenith = mix(NL_DAY_ZENITH_COL, NL_NIGHT_ZENITH_COL*f, dsn.z);
  s.horizon = mix(NL_DAY_HORIZON_COL, NL_NIGHT_HORIZON_COL*f, dsn.z);
  s.horizonEdge = mix(NL_DAY_EDGE_COL, NL_NIGHT_EDGE_COL*f, dsn.z);

  // float dawnFactor = 1.0-env.dayFactor*env.dayFactor;
  // dawnFactor *= dawnFactor*dawnFactor;
  // dawnFactor *= mix(1.0, dawnFactor*dawnFactor, nightFactor);
  s.zenith = mix(s.zenith, NL_DAWN_ZENITH_COL, dsn.y);
  s.horizon = mix(s.horizon, NL_DAWN_HORIZON_COL, dsn.y);
  s.horizonEdge = mix(s.horizonEdge, NL_DAWN_EDGE_COL, dsn.y);

  float zh = dot(s.zenith, vec3_splat(0.33));
  float hh = dot(s.horizon, vec3_splat(0.33));
  float rainMix = env.rainFactor*NL_SKY_RAIN_MIX_FACTOR*(1.0-dsn.z*0.4);
  s.zenith = mix(s.zenith, NL_RAIN_ZENITH_COL, rainMix);
  s.horizon = mix(s.horizon, NL_RAIN_HORIZON_COL, rainMix);
  s.horizonEdge = mix(s.horizonEdge, s.horizon, env.rainFactor);

  if (env.underwater) {
    vec3 underwaterFog = env.fogCol*NL_UNDERWATER_TINT;
    s.zenith = mix(1.*underwaterFog, underwaterFog, 0.);
    s.horizon = mix(1.*underwaterFog, underwaterFog, 0.);
    s.horizonEdge = s.horizon;
  }

  return s;
}

nl_skycolor nlSkyColors(nl_environment env) {
  if (env.end) {
    return nlEndSkyColors(env);
  }
  return nlOverworldSkyColors(env);
}

vec4 renderBlackhole(vec3 vdir, float t, inout float ps) {
  t *= -NL_BH_SPEED;
    
  float r = 2.2;
  //r += 0.1*t;
  vec3 vr = vdir;
  //vr.xy = mat2(cos(r), -sin(r), sin(r), cos(r)) * vr.xy;
  //r *= 2.0;
  vr.yz = mul(rmat2(r), vr.yz);
  
  vec3 vd = vr-vec3(0.0, -1.0, 0.0);
  float nl = sin(15.0*vd.x + t)*sin(15.0*vd.y - t)*sin(15.0*vd.z + t);
  float a = atan2(vd.x, vd.z);
    
  float d = NL_BH_DIST*length(vd + 0.003*nl);
  //d *= 1.2 + 0.8*sin(0.2*t);
  float d0 = (0.6-d)/0.6;
  float dm0 = 1.0-max(d0, 0.0);
    
  float gl = 1.0-clamp(-0.3*d0, 0.0, 1.0);
  float gla = pow(1.0-min(abs(d0), 1.0), 8.0);
  float gl8 = pow(gl, 8.0);
    
  float hole = 0.8*pow(dm0, 32.0) + 0.2*pow(dm0, 3.0);
  float bh = (gla + 0.8*gl8 + 0.2*gl8*gl8) * hole;
    
  float df = sin(3.0*a - 4.0*d + 14.0*pow(1.4-d, 4.0) + t);
  df *= 0.9 + 0.1*sin(5.0*a + d - 2.0*t - 12.0*df);
  bh *= 1.0 + pow(df, 4.0)*hole*max(1.0-bh, 0.0);
    
  vec3 col = bh*4.0*mix(NL_BH_COL_LOW, NL_BH_COL_HIGH , min(bh, 1.0));
  ps = bh;
return vec4(col, hole);
}

// sunrise/sunset bloom
float sunBloomS(vec3 viewDir, float relDist, vec3 scale){
  vec3 pos = viewDir;
  pos.yz *= scale.xy*scale.z;

  float shape = smoothstep(0.0, 1.0, (1.0-abs(pos.z)-abs(pos.y)));
  shape = 0.5*shape + shape*shape*shape*1.5;
  shape *= relDist;
  
  return shape;
}

vec3 getSunBloom(vec3 viewDir, nl_environment env) {
  float factor = dsn.y;
  factor *= factor;

  float sunBloom = sunBloomS(viewDir, 1.0, vec3(1.5, 0.55, 0.7));

  vec3 r = mix(mix(vec3(0.0, 0.0, 0.0), vec3(1.5,0.67,0.05), sunBloom), vec3(2.2,0.84,0.11), smoothstep(0.9, 2.0, sunBloom));

  return (r*factor*factor);
}

vec3 renderOverworldSky(nl_skycolor skyCol, nl_environment env, vec3 viewDir, bool isSkyPlane) {
  float avy = abs(viewDir.y);
  float mask = 0.5 + (0.5*viewDir.y/(0.4 + avy));

  vec2 g = clamp(0.5 - 0.5*vec2(dot(env.sunDir, viewDir), dot(env.moonDir, viewDir)), 0.0, 1.0);
  vec2 g1 = 1.0-mix(sqrt(g), g, env.rainFactor);
  vec2 g2 = g1*g1;
  vec2 g4 = g2*g2;
  vec2 g8 = g4*g4;
  
  //if(isSkyPlane){
  float mg8 = (g4.x+g4.y)*mask*(1.0-0.9*env.rainFactor);
  //}
  
  float vh = 1.0 - viewDir.y*viewDir.y;
  float vh2 = vh*vh;
  vh2 = mix(vh2, mix(1.0, vh2*vh2, NL_SKY_VOID_FACTOR), step(viewDir.y, 0.0));
  vh2 = mix(vh2, 1.0, mg8);
  float vh4 = vh2*vh2;

  float gradient1 = vh4*vh4;
  float gradient2 = 0.8*gradient1 + 0.2*vh2;
  gradient1 *= gradient1;
  gradient1 = mix(gradient1*gradient1, 1.0, mg8);
  gradient2 = mix(gradient2, 1.0, mg8);

  float dawnFactor = 1.0-env.dayFactor*env.dayFactor;
  float df = mix(1.0, g1.x, dawnFactor);
  
  vec3 sky = mix(skyCol.horizon, skyCol.horizonEdge, gradient1);
  sky = mix(skyCol.zenith, sky, gradient2*df);

  sky *= 0.5+0.3*gradient2;
  sky *= (1.0 + mg8*mask)*mix(1.0, mask, NL_SKY_VOID_DARKNESS);
  /*
  if (!isSkyPlane) {
    float source = max(0.0, (mg8-0.22)/0.78);
    source *= source;
    source *= source;
    sky *= 1.0 + 15.0*source*(1.0-env.rainFactor);
  }
  */

  #ifdef NL_RAINBOW
    if(!env.underwater) {
      float rainbowFade = 0.5 + 0.5*viewDir.y;
      rainbowFade *= rainbowFade;
      rainbowFade *= mix(NL_RAINBOW_CLEAR, NL_RAINBOW_RAIN, env.rainFactor);
      rainbowFade *= 0.5+0.5*env.dayFactor;
      sky += spectrum(24.2*(0.85-g.x))*rainbowFade*skyCol.horizon;
    }
  #endif

  return sky;
}

float enr(float a, float t, vec3 v, float ra, float tm){
  float s = sin(a*6.0 + t*tm);
  s = s*s;
  s *= 0.5 + 0.7*cos(a*ra - 1.1*t);
  return smoothstep(0.59-s, -0.7, v.y);
}

vec3 renderEndSky(vec3 horizonCol, vec3 zenithCol, vec3 viewDir, float t) {
  t *= 0.1;
  float a = atan2(viewDir.x, viewDir.z);
  vec3 v = viewDir;
  viewDir.y -= 0.1;
  v.y = smoothstep(0.0, 2.5,abs(v.y));

  float g = enr(a, t, v, 9.0, 1.3);
  float g2 = enr(a, t, v, 2.0, -0.8);
  g *= 1.0-enr(a, t, v, 14.0, 1.4)*0.4;
  g2 *= 1.0-enr(a, t, v, 10.0, 1.9)*0.5;

  float n1 = 0.5 + 0.5*sin(3.0*a + t + 10.0*viewDir.x*viewDir.y);
  float n2 = 0.5 + 0.5*sin(5.0*a + 0.5*t + 5.0*n1 + 0.1*sin(40.0*a -4.0*t));

  float waves = 0.7*n2*n1 + 0.3*n1;

  float grad = 0.5 + 0.5*length(viewDir.y);
  float streaks = waves*(1.0 - grad*grad*grad);
  streaks += (1.0-streaks)*smoothstep(1.0-waves, -1.0, length(viewDir.y));

  float f = 0.7 * streaks + 2.0*smoothstep(0.6, -0.5, length(viewDir.y));

  vec3 horizCol = mix(NXF_END_GLOW_COL, horizonCol, mix(clamp(length(viewDir.xy*vec2(0.9, 0.0)), 0.0, 1.0), 1.0, clamp(viewDir.z, 0.0, 1.0)));
  vec3 sky = mix(zenithCol, horizCol, f*f);
  vec3 rg = (g*g*g*g*22.0)*horizCol;
  vec3 rg2 = (g2*g2*g2*g2*18.0)*horizCol*vec3(1.3, 1.1, 1.5);
  sky += (rg + rg2)*smoothstep(0.7, 0.0, length(viewDir.y));
  return sky;
}

vec3 nlRenderSky(nl_skycolor skycol, nl_environment env, vec3 viewDir, float t, bool isSkyPlane) {
  vec3 sky;
  viewDir.y = -viewDir.y;

  if (env.end) {
    sky = renderEndSky(skycol.horizon, skycol.zenith, viewDir, t);
  } else {
    sky = renderOverworldSky(skycol, env, viewDir, isSkyPlane);
    #ifdef NL_UNDERWATER_STREAKS
       if (env.underwater) {
         float b = clamp(0.5 - 0.5*dot(env.moonDir, normalize(viewDir)), 0.0, 1.0);
         
         float streaks = 0.0;
         #ifdef NXF_UNDERWATER_GODRAYS
        float a = atan2(viewDir.x, viewDir.z);
        float grad = 0.5 + 0.5*viewDir.y;
        grad *= grad;
        float spread = (0.5 + 0.5*sin(3.0*a + 0.2*t + 2.0*sin(5.0*a - 0.4*t)));
        spread *= (0.5 + 0.5*sin(3.0*a - sin(0.5*t)))*grad;
        spread += (1.0-spread)*grad;
        streaks = spread*spread;
        streaks *= streaks;
        streaks = (spread + 3.0*grad*grad + 4.0*streaks*streaks);
        streaks *= NXF_UNDERWATER_GODRAYS;
        #endif
         sky += 2.0*(max(b*b*b*b*env.dayFactor, 0.0) + streaks)*skycol.horizon;
       }
    #endif
    
    if (!env.nether){
      #ifdef NXF_SUNBLOOM
      //sky += getSunBloom(viewDir, env)*NXF_SUNBLOOM;
      #endif
    }
    
  }

  return sky;
}

// shooting star
vec3 nlRenderShootingStar(vec3 viewDir, vec3 FOG_COLOR, float t) {
  // transition vars
  float h = t / (NL_SHOOTING_STAR_DELAY + NL_SHOOTING_STAR_PERIOD);
  float h0 = floor(h);
  t = (NL_SHOOTING_STAR_DELAY + NL_SHOOTING_STAR_PERIOD) * (h-h0);
  t = min(t/NL_SHOOTING_STAR_PERIOD, 1.0);
  float t0 = t*t;
  float t1 = 1.0-t0;
  t1 *= t1; t1 *= t1; t1 *= t1;

  // randomize size, rotation, add motion, add skew
  float r = fract(sin(h0) * 43758.545313);
  float a = 6.2831*r;
  float cosa = cos(a);
  float sina = sin(a);
  vec2 uv = viewDir.xz * (6.0 + 4.0*r);
  uv = vec2(cosa*uv.x + sina*uv.y, -sina*uv.x + cosa*uv.y);
  uv.x += t1 - t;
  uv.x -= 2.0*r + 3.5;
  uv.y += viewDir.y * 3.0;

  // draw star
  float g = 1.0-min(abs((uv.x-0.95))*20.0, 1.0); // source glow
  float s = 1.0-min(abs(8.0*uv.y), 1.0); // line
  s *= s*s*smoothstep(-1.0+1.96*t1, 0.98-t, uv.x); // decay tail
  s *= s*s*smoothstep(1.0, 0.98-t0, uv.x); // decay source
  s *= 1.0-t1; // fade in
  s *= 1.0-t0; // fade out
  s *= 0.7 + 16.0*g*g;
  s *= max(1.0-FOG_COLOR.r-FOG_COLOR.g-FOG_COLOR.b, 0.0); // fade out during day
  return s*vec3(0.8, 0.9, 1.0);
}

// Galaxy stars - needs further optimization
vec3 nlRenderGalaxy(vec3 vdir, nl_environment env, float t) {
  if (env.underwater) {
    return vec3(0.0, 0.0, 0.0);
  }
  vec3 vd = vdir;
  t = 27.0 + env.moonDir.x*3.0;
  t *= NL_GALAXY_SPEED;

  // rotate space
  float cosb = sin(0.2*t);
  float sinb = cos(0.2*t);
  vdir.xy = mul(mat2(cosb, sinb, -sinb, cosb), vdir.xy);

  // noise
  vdir *= NXF_GALAXY_SCALE;
  float n0 = 0.5 + 0.5*sin(5.0*vdir.x)*sin(5.0*vdir.y - 0.5*t)*sin(5.0*vdir.z + 0.5*t);
  float n1 = noise3D(15.0*vdir + sin(0.85*t + 1.3));
  float n2 = noise3D(50.0*vdir + 1.0*n1 + sin(0.7*t + 1.0));
  float n3 = noise3D(200.0*vdir - 10.0*sin(0.4*t + 0.500));

  // stars
  float gfmask = abs(vdir.x)-0.1*n1+0.08*n2+0.25*n0;
  float gf = 1.0 - (clamp(vdir.x*vdir.x*3., 0.0, 1.0) + 0.07*n1 + 0.2*n0);
  n3 = smoothstep(0.04,0.3,n3+0.02*n2);
  float gd = vdir.x*1.5 + 0.*vdir.y + 0.1*sin(5.0*vdir.z + 0.2*t);
  float st = n1*n2*n3*n3*(1.0+100.0*gd*gd);
  st = (1.0-st)/(400.0*st);
  vec3 stars = (0.5 + 0.2*sin(vec3(1.0,0.0,0.0)*(2.0*n1+4.8*n2) + vec3(1.0,0.0,0.0)))*st*gf;

  // glow
  gf *= gf*gf*gf*gf*gf;
  gf *= 1.0-0.3*smoothstep(0.1, 0.3, gfmask);
  gf *= 1.0-0.4*smoothstep(0.2, 0.4, gfmask);
  gf *= 1.0-0.6*smoothstep(0.21, 0.1, gfmask);
  vec3 gfcol = max(vec3(vec2_splat(sin(5.*vdir.z*n0))*vec2(0.5, 0.2), n0*0.0), 0.0);
  stars += gf*(vec3(0.7, 0.83, 1.2)+gfcol)*NL_GALAXY_VIBRANCE;

  stars *= dsn.z;//mix(1.0, NL_GALAXY_DAY_VISIBILITY, env.dayFactor);

  return clamp(stars*smoothstep(-1.0, 1.5, vd.y)*(1.0-env.rainFactor), 0.0, 1.0);
}


#endif
