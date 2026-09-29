#ifndef CLOUDS_H
#define CLOUDS_H

#include "detection.h"
#include "noise.h"
#include "sky.h"

vec3 getCloudTint(float rainFactor, vec3 ftime) {
  vec3 col = mix(NXF_NOON_CLOUD_COL, NXF_NIGHT_CLOUD_COL, ftime.z);
    col = mix(col, NXF_DAWN_CLOUD_COL, ftime.y);
  vec3 rt = mix(NXF_RAIN_CLOUD_COL, col, ftime.z);
  col = mix(col*(1.0+0.5*rainFactor), rt, rainFactor);
  
return col;
}
float getCloudBrightness(float rainFactor, vec3 ftime) {
  float bright = mix(NXF_NOON_CLOUD_BRIGHTNESS, NXF_NIGHT_CLOUD_BRIGHTNESS, ftime.z);
    bright = mix(bright, NXF_DAWN_CLOUD_BRIGHTNESS, ftime.y);
  float cb = mix(NXF_RAIN_CLOUD_BRIGHTNESS, bright, ftime.z);
  bright = mix(bright*(1.0+0.5*rainFactor), cb, rainFactor);
  
return bright;
}

// simple clouds 2D noise

float cloudNoise2D(vec2 p, highp float t, float rain) {
  t *= NL_CLOUD1_SPEED;
  p += t;
  p.y += 3.0*sin(0.3*p.x + 0.1*t);

  vec2 p0 = floor(p);
  vec2 u = p-p0;
  u *= u*(3.0-2.0*u);
  vec2 v = 1.0-u;

  // rain transition
  float n = mix(
    mix(rand(abs(p0)),rand(abs(p0+vec2(1.0,0.0))), u.x),
    mix(rand(abs(p0+vec2(0.0,1.0))),rand(abs(p0+vec2(1.0,1.0))), u.x),
    u.y
  );
  n *= 0.5 + 0.5*sin(p.x*0.6 - 0.5*t)*sin(p.y*0.6 + 0.8*t);
  n = min(n*(1.1+rain), 1.0);
  return n*n;
}

// simple clouds
vec4 renderCloudsSimple(vec3 skycol, vec3 pos, highp float t, float rain, vec3 fog_color) {
  pos.xz *= NL_CLOUD1_SCALE;

  float d = cloudNoise2D(pos.xz, t, rain);
  
vec4 col = vec4(skycol*0.9, smoothstep(0.1,0.6,d));//*0.65
col.rgb = mix(col.rgb, (getCloudTint(rain, dsn) + skycol*0.7), smoothstep(0.65,0.1,d)*col.a);//*clamp(dot(normalize(n), normalize(sunDir)), 0.0, 1.0));
//  col.a *= clamp(smoothstep(0.5, 1.0, d.y+0.6), 0.0, 1.0);
  col.rgb *= getCloudBrightness(rain, dsn);
  
  // vec4 col = vec4(skycol + skycol, smoothstep(0.1,0.6,d));
  // col.rgb += 1.1*dot(col.rgb, getCloudTint(rain, dsn))*smoothstep(0.55,0.18,d)*col.a;
  // col.rgb *= 1.0 - 0.4*rain;
  return col;
}
/*
float cloudNoise2D(vec2 p, highp float t, float rain) {
  t *= NL_CLOUD1_SPEED;
  p += t;
  p.x += sin(p.y*0.4 + t);

  vec2 p0 = floor(p);
  vec2 u = p-p0;
  u *= u*(3.0-2.0*u);
  vec2 v = 1.0-u;

  // rain transition
  vec2 d = vec2(0.09+0.5*rain,0.089+0.5*rain*rain);

  return v.y*(randt(abs(p0),d)*v.x + randt(abs(p0+vec2(1.0,0.0)),d)*u.x) +
         u.y*(randt(abs(p0+vec2(0.0,1.0)),d)*v.x + randt(abs(p0+vec2(1.0,1.0)),d)*u.x);
}

// simple clouds
vec4 renderCloudsSimple(vec3 skycol, vec3 pos, highp float t, float rain, vec3 fog_color) {
  pos.xz *= NL_CLOUD1_SCALE;

  float cloudAlpha = cloudNoise2D(pos.xz, t, rain);
  float cloudShadow = cloudNoise2D(pos.xz*0.91, t, rain);
/*
  vec4 color = vec4(0.02,0.04,0.05,cloudAlpha);

  color.rgb += skycol.horizonEdge;
  color.rgb *= 1.0 - 0.5*cloudShadow*step(0.0, pos.y);

  color.rgb += skycol.zenith*0.7;
  color.rgb *= 1.0 - 0.4*rain;


  vec4 color = vec4(skycol*0.8, cloudAlpha);//*0.65
  color.rgb = mix(color.rgb, (getCloudTint(rain, dsn) + skycol), smoothstep(0.55,0.18, cloudShadow)*color.a);
  color.rgb *= getCloudBrightness(rain, dsn);


  return color;
}
*/
// rounded clouds

// rounded clouds 3D density map
/*
float cloudDf(sampler2D CloudTex, vec3 pos, float rain, float boxiness) {
  vec2 p0 = floor(pos.xz);
  vec2 u = smoothstep(0.999*boxiness, 1.0, pos.xz-p0);

  vec4 r = vec4(
    texture2DLod(CloudTex, abs(p0*0.01), 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(1.0,0.0))*0.01, 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(1.0,1.0))*0.01, 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(0.0,1.0))*0.01, 0).r);
  r = smoothstep(0.8-0.8*rain, 1.0-0.8*rain*rain, r); // rain transition

  float n = mix(mix(r.x,r.y,u.x), mix(r.w,r.z,u.x), u.y);

  // round y
  float b = 1.0 - 1.9*smoothstep(boxiness, 2.0 - boxiness, 1.8*abs(pos.y-0.5));
  return mix(-0.09, 1.0, n * b);
}


vec4 renderCloudsRounded(
  sampler2D cloudTex, vec3 vDir, vec3 vPos, float rain, float time, vec3 fogCol, vec3 skyCol, vec3 FOG_COLOR,
  const int steps, const float thickness, const float thickness_rain, const float speed,
  const float scale, const float density, const float boxiness, const float opacity
) {
  float height = 7.0*mix(thickness, thickness_rain, rain);
  float stepsf = float(steps);

  // scaled ray offset
  vec3 deltaP;
  deltaP.y = 1.0;
  deltaP.xz = height*scale*vDir.xz/(0.02+0.98*abs(vDir.y));
  deltaP.y = abs(deltaP.y);

  // local cloud pos
  vec3 pos;
  pos.y = 0.0;
  pos.xz = scale*(vPos.xz + vec2(1.0,0.5)*(time*speed));
  pos += deltaP;

  deltaP /= -stepsf;

  // alpha, gradient
  vec2 d = vec2(0.0,1.0);
  for (int i = 1; i<=steps; i++) {
    float m = cloudDf(cloudTex, pos, rain, boxiness);
    d.x += m;
    d.y = mix(d.y, pos.y, m);
    pos += deltaP;
  }
  
  float dsd = d.x/(stepsf/density + d.y);
  d.x = dsd*dsd*dsd*dsd*dsd;
  d.x = smoothstep(0.2, 0.4, d.x);
  
  if (vPos.y < 0.0) { // view from top
    d.y = 1.0 - d.y;
  }

  d.y = 1.06*d.y*d.x;

  vec4 col = vec4(skyCol*0.65, d.x*opacity);//*0.65
  col.rgb += (getCloudTint(rain, dsn, FOG_COLOR) + 1.5*fogCol)*d.y;
//  col.a *= clamp(smoothstep(0.5, 1.0, d.y+0.6), 0.0, 1.0);
  col.rgb *= getCloudBrightness(rain, dsn, FOG_COLOR);

  return col;
}


vec4 renderCloudsRounded(
  sampler2D cloudTex, vec3 vDir, vec3 vPos, float rain, float time, vec3 fogCol, vec3 skyCol, vec3 FOG_COLOR,
  const int steps, const float thickness, const float thickness_rain, const float speed,
  const float scale, const float density, const float boxiness, const float opacity
){
	float b = 0.0;
	float a = 0.0;
	
	vec3 deltaP;
  deltaP.y = 1.0;
  deltaP.xz = vPos.xz;
  deltaP.y = abs(deltaP.y);
	
	vec3 p = deltaP;

	for(int i = 0; i < steps; i++){
		p *= 1.011;
		a += smoothstep(texture2D(cloudTex, (p.xz*0.01)+time*0.0).r, 0.2, 0.0);
		b += a / float(i);
		}
		
  vec4 col = vec4(skyCol*0.65, clamp(a, 0.0, 1.0)*opacity);
  col.rgb += (getCloudTint(rain, dsn, FOG_COLOR) + 1.5*fogCol)*clamp(b / float(steps), 0.0, 1.0);
  col.rgb *= getCloudBrightness(rain, dsn, FOG_COLOR);

  return col;
}
*/

float cloudDf(sampler2D cloudTex, vec3 pos, float rain, vec2 boxiness) {
  /*
  boxiness *= 0.999;
  vec2 p0 = floor(pos.xz);
  vec2 u = max((pos.xz-p0-boxiness.x)/(1.0-boxiness.x), 0.0);
  u *= u*(3.0 - 2.0*u);

  vec4 r = vec4(
    texture2DLod(CloudTex, abs(p0*0.01), 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(1.0,0.0))*0.01, 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(1.0,1.0))*0.01, 0).r, 
    texture2DLod(CloudTex, abs(p0+vec2(0.0,1.0))*0.01, 0).r);
  r = smoothstep(0.8-0.8*rain, 1.0-0.8*rain*rain, r); // rain transition

  float n = mix(mix(r.x,r.y,u.x), mix(r.w,r.z,u.x), u.y);

  // round y
  n *= 1.0 - 1.5*smoothstep(boxiness.y, 2.0 - boxiness.y, 2.0*abs(pos.y-0.5));

  n = max(1.25*(n-0.2), 0.0); // smoothstep(0.2, 1.0, n)
  n *= n*(3.0 - 2.0*n);
  */
  return texture2DLod(cloudTex, pos.xz*0.01, 0).r;
}

vec4 renderCloudsRounded(
    sampler2D cloudTex, sampler2D cloudNormTex, vec3 sunDir, vec3 vDir, vec3 vPos, float rain, highp float time, vec3 fogCol, vec3 skyCol, vec3 FOG_COLOR,
    const int steps, const float thickness, const float thickness_rain, const float speed,
    const vec2 scale, const float density, const vec2 boxiness, const float opacity, vec3 hz
) {
  float height = 7.0*mix(thickness, thickness_rain, rain);
  float stepsf = float(steps);

  // scaled ray offset
  vec3 deltaP;
  deltaP.y = 1.0;
  deltaP.xz = height*scale*vDir.xz/(0.02+0.98*abs(vDir.y));

  // local cloud pos
  vec3 pos;
  pos.y = 0.0;
  pos.xz = scale*(vPos.xz + vec2(1.0,0.5)*(time*speed));
  pos += deltaP;

  deltaP /= -stepsf;

  vec3 n = vec3(0.0, 0.0, 0.0);
  // alpha, gradient
  vec2 d = vec2(0.0, 1.0);
  for (int i=1; i<=steps; i++) {
    n += texture2DLod(cloudNormTex, pos.xz*0.01, 0).rgb;
    float m = texture2DLod(cloudTex, pos.xz*0.01, 0).r;
    d.x += m;
    d.y = mix(d.y, pos.y, m);
    pos += deltaP;
  }
  d.x *= smoothstep(0.65, 1.0, d.x);
  d.x /= (stepsf/density) + d.x;

  if (vPos.y < 0.0) { // view from top
    d.y = 1.0 - d.y;
  }
  
vec4 col = vec4(skyCol*0.67, d.x*opacity);//*0.65
  col.rgb = mix(col.rgb, (getCloudTint(rain, dsn) + fogCol), d.y);//*clamp(dot(normalize(n), normalize(sunDir)), 0.0, 1.0));
//  col.a *= clamp(smoothstep(0.5, 1.0, d.y+0.6), 0.0, 1.0);
  col.rgb *= getCloudBrightness(rain, dsn);

  return col;
}

float cloudsNoiseVr(vec2 p, float t) {
  float n = fastVoronoi2(p + t, 1.8);
  n *= fastVoronoi2(3.0*p + t, 1.5);
  n *= fastVoronoi2(9.0*p + t, 0.4);
  //n *= fastVoronoi2(16.0*p + t, 0.2);
  //n *= fastVoronoi2(65.0*p + t, 0.02); // more quality
  return n*n;
}

vec4 renderClouds(vec2 p, float t, float rain, vec3 skyCol, const vec2 scale, const float velocity, const float shadow, vec3 FOG_COLOR) {
  p *= scale;
  t *= velocity;

  // layer 1
  float t1 = t*0.2;
//  float a = cloudsNoiseVr(p, t1);
  //float b = cloudsNoiseVr(p + NL_CLOUD3_SHADOW_OFFSET*scale, t1);

  // layer 2
  p = 1.9 * p.yx + vec2(7.8, 9.2);
  float t2 = t*0.4;
  float c = cloudsNoiseVr(p, t2);
  float d = cloudsNoiseVr(p + NL_CLOUD3_SHADOW_OFFSET*scale, t2);

  // higher = less clouds thickness
  // lower separation betwen x & y = sharper
  vec2 tr = vec2(0.46, 0.64) - 0.1*rain;
//  a = smoothstep(tr.x, tr.y, a);
  c = smoothstep(tr.x, tr.y, c);

  // shadow
  //b *= smoothstep(0.2, 0.8, b);
  d *= smoothstep(0.2, 0.8, d);
  
  vec4 col = vec4(skyCol, c*0.9);// + c*(1.0-a));
  col.rgb = mix(getCloudTint(rain, dsn)*0.8 + col.rgb, mix(skyCol*0.4, (skyCol*0.6), dsn.z), shadow*d);
  col.rgb *= getCloudBrightness(rain, dsn);
  return col;
}

// aurora is rendered on clouds layer
#ifdef NL_AURORA
vec4 renderAurora(vec3 p, float t, float rain, vec3 FOG_COLOR) {
  t *= NL_AURORA_VELOCITY;
  p.xz *= NL_AURORA_SCALE;
  p.xz += 0.05*sin(p.x*6.0 + t);

  float d0 = sin(p.x*0.1 + 0.1*t + sin(p.z*0.15));
  float d1 = sin(p.z*0.1 - 0.1*t + sin(p.x*0.17));
  float d3 = cos(p.z*0.2 - 0.1*t + sin(p.x*0.16));
  float d2 = cos(p.z*0.1 + 1.0*cos(d3 + d0 + d1*1.0) + d1*2.0 + d0*1.0 * d3*1.3);
  d0 *= d0; d1 *= d1; d2 *= d2; d3 *= d3;
  d2 = d0/(1.0 + d2/NL_AURORA_WIDTH);

  float mask = (1.0-1.0*rain)*smoothstep(0., 1.0, dsn.z);//max(1.0 - 4.0*max(FOG_COLOR.b, FOG_COLOR.g), 0.0);
  return clamp(vec4(NL_AURORA*mix(mix(NL_AURORA_COL1, NL_AURORA_COL2,d1), NXF_AURORA_COL3, d3), 1.0)*d2*mask, vec4(0.0, 0.0, 0.0, 0.0), vec4(1.0, 1.0, 1.0, 1.0));
}
#endif

vec4 nlCloudAuroraReflection(nl_skycolor skycol, nl_environment env, vec3 col, vec3 viewDir, vec3 wPos, vec3 CAMERA_POS, highp float t, vec3 FOG_COLOR, vec3 skc) {
  vec2 cloudPos = wPos.xz;
  cloudPos += (187.0-(wPos.y+CAMERA_POS.y))*viewDir.xz/viewDir.y;
  float fade = clamp(2.0 - 0.005*length(cloudPos), 0.0, 1.0);
  cloudPos += CAMERA_POS.xz;

  vec4 refl = vec4_splat(0.0);

  #ifdef NL_AURORA
    vec4 aurora = renderAurora(cloudPos.xyy, t, env.rainFactor, env.fogCol);
    //vec4 aurora = renderAurora(-(wPos.xzz+CAMERA_POS.xzz)*7.0, t, env.rainFactor, env.fogCol);
    aurora.a *= clamp(2.0 - 0.005*length(wPos.xz*0.3), 0.0, 1.0);
    refl = vec4(2.0*aurora.rgb*aurora.a, aurora.a);
    refl.rgb = mix(vec3(0.0, 0.0, 0.0), col+refl.rgb, refl.a);
  #endif

  #if NL_CLOUD_TYPE == 1
    vec4 clouds = renderCloudsSimple(skc, (wPos.xzz+CAMERA_POS.xzz)*5.0, t, env.rainFactor, FOG_COLOR);
    clouds.a *= fade;
    refl = vec4(mix(refl.rgb, clouds.rgb, clouds.a), min(refl.a + clouds.a, 1.0));
  #endif

  return refl;
}

#endif
