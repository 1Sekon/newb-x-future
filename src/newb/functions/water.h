#ifndef WATER_H
#define WATER_H

#include "utils.h"
#include "detection.h"
#include "sky.h"
#include "clouds.h"
#include "noise.h"

// fresnel - Schlick's approximation
float calculateFresnel(float cosR, float r0) {
  float a = 1.0-cosR;
  float a2 = a*a;
  return r0 + (1.0-r0)*a2*a2*a;
}

vec4 nlWater(
  sampler2D sntx, inout vec4 color, inout vec3 wPos, nl_skycolor skycol, nl_environment env, vec4 COLOR, vec3 viewDir,
  vec3 cPos, vec3 tiledCpos, vec3 gPos, vec3 CAMERA_POS, vec3 light, vec3 torchColor, vec2 lit,
  float fractCposY, float camDist, highp float t, vec3 FOG_COLOR, float relDist
) {

  //vec2 bump = vec2_splat(movingNoise2D(gPos.xz, NL_WATER_WAVE_SPEED*t, 0.6));
  vec2 bump = vec2(disp(tiledCpos, NL_WATER_WAVE_SPEED*t), disp(tiledCpos, NL_WATER_WAVE_SPEED*(t+1.8))) - 0.5;

  vec3 nrm;
  if (fractCposY > 0.0) { // top plane
    nrm.xz = bump*NL_WATER_BUMP;
    nrm.y = -1.0;
    /*if (fractCposY>0.8 || fractCposY<0.9) { // flat plane
    } else { // slanted plane and highly slanted plane
    }*/
  } else { // reflection for side plane
    bump *= 0.5 + 0.5*sin(3.0*t*NL_WATER_WAVE_SPEED + cPos.y*PI_HALF);
    nrm.xz = normalize(viewDir.xz) + bump.y*(1.0-viewDir.xz*viewDir.xz)*NL_WATER_BUMP;
    nrm.y = bump.x*NL_WATER_BUMP;
  }
  nrm = normalize(nrm);

  float cosR = dot(nrm, viewDir);
  //viewDir = viewDir - 2.0*cosR*nrm; // reflect(viewDir, nrm)

  vec3 waterRefl = nlRenderSky(skycol, env, vec3(viewDir.x, -viewDir.y, viewDir.z), t, true);
  
  waterRefl *= 1.0+bump.x*0.6;
 /* 
    if (!(env.underwater || env.nether)) {
    float specular = smoothstep(0.7, 0.0, abs(viewDir.z));
    specular *= specular*viewDir.x;
    specular *= specular;
    specular += specular*specular*specular;
    specular *= dsn.y;
    waterRefl += 0.9 * vec3(1.4,0.69,0.22) * specular * specular;
    }
  */
  vec3 skc = waterRefl;
  
  #if defined(NL_CLOUD_AURORA_REFLECTION)
    //if (viewDir.y < 0.0) {
      vec4 cloudRefl = nlCloudAuroraReflection(skycol, env, waterRefl, viewDir, wPos, CAMERA_POS, t, FOG_COLOR, skc);
      waterRefl += mix(vec3(0.0, 0.0, 0.0), cloudRefl.rgb, cloudRefl.a);
      
    //vec4 aurora = renderAurora(wPos.xzz*3.0+CAMERA_POS.xzz, t, env.rainFactor, env.fogCol);
    //}
  #endif
  
  
      /*
      vec2 cloudPos = wPos.xz*7.0;//(120.0-wPos.y)*viewDir.xz/viewDir.y;
      cloudPos += CAMERA_POS.xz;
      float fade = clamp(2.0 - 0.005*length(cloudPos), 0.0, 1.0);

      #ifdef NL_AURORA
        vec4 aurora = renderAurora((wPos.xzz+CAMERA_POS.xzz)*6., t, env.rainFactor, FOG_COLOR);
        waterRefl += aurora.rgb*aurora.a;
      #endif
      */
  
  // torch light reflection
  //float tc = 0.5+0.5*sin(16.0*viewDir.x)*sin(16.0*viewDir.z);
  #ifndef PERFORMANCED
    float tc = 0.4+0.6*texture2DLod(sntx, viewDir.xz*0.5+0.5, 0).g;
    waterRefl += torchColor*NL_TORCHLIGHT_INTENSITY*lit.x*tc*tc;
  #endif

  // mask sky reflection under shade
  if (!env.end) {
    waterRefl *= 0.05 + lit.y*1.14;
  }

  #ifdef NL_WATER_REFL_MASK
    float mask = 0.05+0.05*sin(viewDir.x*12.0)*sin(viewDir.z*6.0);
    waterRefl *= smoothstep(mask-0.2,mask+0.13,viewDir.y*viewDir.y);
  #endif

  vec3 invDir = vec3(viewDir.x, -viewDir.y, viewDir.z);
  float avy = abs(invDir.y);
  float mask = 0.5 + (0.5*invDir.y/(0.4 + avy));

  vec2 g = clamp(0.5 - 0.5*vec2(dot(env.sunDir, invDir), dot(env.moonDir, invDir)), 0.0, 1.0);
  vec2 g1 = 1.0-mix(sqrt(g), g, env.rainFactor);
  vec2 g2 = g1*g1;
  vec2 g4 = g2*g2;
  
  float mg8 = (g4.x+g4.y)*mask*(1.0-0.9*env.rainFactor);


  cosR = abs(cosR);
  float tr = (mix(1.0, 2.0, relDist) + 1.3*mg8)*NL_WATER_TRANSPARENCY*1.0+0.24*dsn.z;
  float fresnel = calculateFresnel(cosR, 0.07);
  float opacity = 1.0-cosR;

  color.rgb = 0.2*NL_WATER_TINT;
  color.a = mix(COLOR.a*tr, 1.0, opacity*opacity);

  #ifdef NL_WATER_WAVE
    if (camDist < 14.0) {
      wPos.y -= 0.5*(bump.x+0.5)*NL_WATER_BUMP;
    }
  #endif

  return vec4(waterRefl, fresnel);
}

#ifdef NXF_WATER_FOAM
  void foamWater(inout vec4 diffuse, sampler2D MatTexture, vec2 texcoord0, vec2 lightmapUV, float nightDt){
      vec4 waterLine = vec4(1.0, 1.0, 1.0, 1.0);//texture2D(MatTexture, texcoord0);
      float getTexIntens = smoothstep(0.58, 1.3, texture2D(MatTexture, texcoord0).b);
  //    waterLine = mix(vec4(0.0, 0.0, 0.0, 0.0), mix(mix(vec4(1.05, 1.05, 1.05, 1.53), vec4(diffuse.rgb+0.25, 0.2), nightDt), vec4(1.05, 1.05, 1.05, 0.025), (1.0-lightmapUV.y)), getTexIntens);
       waterLine = mix(vec4(0.0, 0.0, 0.0, 0.0), mix(mix(vec4(1.33, 1.3, 1.3, 1.56), vec4(diffuse.rgb+0.18, mix(0.03, 0.8, lightmapUV.x)), dsn.z), vec4(diffuse.rgb+0.2, mix(0.03, 0.7, lightmapUV.x)), (1.0-lightmapUV.y)), getTexIntens);
  
      diffuse += waterLine * NXF_WATER_FOAM;
  }
#endif

#endif
