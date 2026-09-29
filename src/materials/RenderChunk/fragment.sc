$input v_color0, v_color1, v_fog, v_refl, v_texcoord0, v_lightmapUV, v_extra, v_dayFac, v_zenith, v_cPos, v_wPos, v_sunDir, v_moonDir, v_time, v_fogColorAndReldist

#include <bgfx_shader.sh>
#include <newb/main.sh>

SAMPLER2D_AUTOREG(s_MatTexture);
SAMPLER2D_AUTOREG(s_SeasonsTexture);
SAMPLER2D_AUTOREG(s_SunraysTexture);
//SAMPLER2D_AUTOREG(s_CloudNormalTexture);
//SAMPLER2D_AUTOREG(s_LightMapTexture);

//SAMPLER2D_AUTOREG(s_PlayerShadow);
//SAMPLER2D_AUTOREG(s_SunTexture);
//SAMPLER2D_AUTOREG(s_MoonTexture);

/*
uniform vec3 sunDir;       // arah matahari, normalize
uniform vec3 moonDir;      // arah bulan, normalize  
uniform sampler2D sunTex;  // 64x64
uniform sampler2D moonTex; // 32x32

varying vec3 vPos;

float drawCelestial(vec3 viewDir, vec3 bodyDir, sampler2D tex, float angularSize){
    // 1. Seberapa dekat pixel ini ke body
    float dotBody = dot(viewDir, bodyDir);
    float angle = acos(clamp(dotBody, -1.0, 1.0));
    
    // 2. Kalau di luar ukuran, return 0
    if(angle > angularSize) return 0.0;
    
    // 3. Bikin basis UV di bidang yang tegak lurus bodyDir
    vec3 up = abs(bodyDir.y) < 0.999 ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0);
    vec3 right = normalize(cross(up, bodyDir));
    vec3 newUp = cross(bodyDir, right);
    
    vec2 offset = vec2(dot(viewDir, right), dot(viewDir, newUp));
    vec2 uv = offset / angularSize * 0.5 + 0.5;
    
    // 4. Ambil warna dari texture
    return texture2D(tex, uv).rgb;
}


vec3 renderSunMoonReflection(vec3 wPos, vec3 sunDir){
  vec3 col = vec3(0.0, 0.0, 0.0);
  vec3 vDir = normalize(wPos);
  
  //if(dot(sunDir.xy, vd.xy) > 0.0){
    col += texture2D(s_SunTexture, uv).rgb;
    /*
  } else {
    col += texture2D(s_MoonTexture, uv + vec2(0.5 / 4.0, 0.0) + 
    vec2(
      float(int(MoonPhase.x) < 4 ? int(MoonPhase.x) : 4 - int(MoonPhase.x)), 
      float(int(MoonPhase.x) < 4 ? 0 : 1)
      ) / vec2(4.0, 1.0)
    ).rgb;
  //}
  /
  
  return col;
}
*/
void main() {
  #if defined(DEPTH_ONLY_OPAQUE) || defined(DEPTH_ONLY) || defined(INSTANCING)
    gl_FragColor = vec4(1.0,1.0,1.0,1.0);
    return;
  #endif

  vec4 diffuse = texture2D(s_MatTexture, v_texcoord0);
  vec4 color = v_color0;

  #ifdef ALPHA_TEST
    if (diffuse.a < 0.6) {
      discard;
    }
  #endif

  #if defined(SEASONS) && (defined(OPAQUE) || defined(ALPHA_TEST))
    diffuse.rgb *= mix(vec3(1.0,1.0,1.0), texture2D(s_SeasonsTexture, v_color1.xy).rgb * 2.0, v_color1.z);
  #endif

  vec3 glow = nlGlow(s_MatTexture, v_texcoord0, v_extra.a);

  diffuse.rgb *= diffuse.rgb;

  #if defined(TRANSPARENT) && !(defined(SEASONS) || defined(RENDER_AS_BILLBOARDS))
    if (v_extra.b > 0.9) {
      diffuse.rgb = vec3_splat(1.0 - NL_WATER_TEX_OPACITY*(1.0 - diffuse.b*1.8));
      diffuse.a = color.a;
    }
  #else
    diffuse.a = 1.0;
  #endif

  diffuse.rgb *= color.rgb;
  diffuse.rgb += glow;
  
  // highp vec3 df = normalize(cross(dFdx(v_wPos), dFdy(v_wPos)));
  // df.x = abs(df.x);
  // diffuse.rgb *= 1.0-0.4*df.x;

  if (v_extra.b > 0.9) {
    diffuse.rgb = mix(v_refl.rgb, diffuse.rgb+(v_refl.rgb*v_refl.a), dsn.z);
    
    #ifdef NXF_WATER_FOAM
      foamWater(diffuse, s_MatTexture, v_texcoord0, v_lightmapUV, dsn.z);
    #endif
  } else if (v_refl.a > 0.0) {
    // reflective effect - only on xz plane
    float dy = abs(dFdy(v_extra.g));
    if (dy < 0.0002) {
      float mask = v_refl.a*(clamp(v_extra.r*10.0,8.2,8.8)-7.8);
      diffuse.rgb = diffuse.rgb*(1.0 - 0.3*mask) + v_refl.rgb*mask;
    }
  }
  
  /*
  vec2 velocity = (v_camPos - v_lastCamPos).xz;
	velocity = velocity/(1.0+length(velocity))*0.015;
	diffuse.rgb += length(v_camPos.xz - v_lastCamPos.xz)*0.4;
		
  diffuse.rgb *= mix(1.0, 1.0-NL_SHADOW_INTENSITY*0.7, playerShadow(s_PlayerShadow, v_wPos, v_camPos, v_lastCamPos, v_frameTime, v_sunDir, v_moonDir, v_time));
  */
  
  
/*
vec2 lightmapOut = v_lightmapUV;

vec3 dFdViewposX = dFdx(v_camPos);
vec3 dFdViewposY = dFdy(v_camPos);
vec2 dFdTorch = vec2(dFdx(v_lightmapUV.x), dFdy(v_lightmapUV.x));
vec2 dFdSky = vec2(dFdx(v_lightmapUV.y), dFdy(v_lightmapUV.y));


vec3 torchLightDir = dFdViewposX * dFdTorch.x + dFdViewposY * dFdTorch.y;
if(length(dFdTorch) > 1e-6) {
    lightmapOut.r *= clamp(dot(normalize(torchLightDir), viewNormal) + 0.8, 0.0, 1.0) * 0.8 + 0.2;
}
else {
    lightmapOut.r *= clamp(dot(tbn * vec3(0.0, 0.0, 1.0), normalVal), 0.0, 1.0);
}

vec3 skyLightDir = dFdViewposX * dFdSky.x + dFdViewposY * dFdSky.y;
if(length(dFdSky) > 1e-6) {
    lightmapOut.y *= clamp(dot(normalize(skyLightDir), normalize(cross(dFdx(v_camPos), dFdy(v_camPos)))) + 0.8, 0.0, 1.0) * 0.8 + 0.2;
}
else {
    lightmapOut.y *= clamp(dot(vec3(0.0, 1.0, 0.0), normalize(cross(dFdx(v_wPos), dFdy(v_wPos)))) + 0.8, 0.0, 1.0) * 0.4 + 0.6;
}

lightmapOut = clamp(lightmapOut, 1.0/32.0, 31.0/32.0);
  diffuse.rgb += lightmapOut.y;
  */
/*
vec3 nrm = texture2D(s_CloudNormalTexture, v_wPos.xz*0.1).rgb;
nrm = nrm * 2.0 - 1.0;
  diffuse.rgb + clamp(dot(normalize(nrm), normalize(v_sunDir)), 0.0, 1.0);
  */
  //diffuse.rgb *= mix(1.0, 1.5, float(gl_FrontFacing));
  /*
  #ifdef NL_GODRAY
  nl_environment env;
  env.sunDir = v_sunDir;
  env.moonDir = v_moonDir;
    diffuse.rgb += mix(0.0, 0.7, NL_GODRAY*(nlRenderGodRayIntensity(s_SunraysTexture, 0.0, v_cPos, v_wPos, v_time, v_lightmapUV, v_fogColorAndReldist.a, v_fogColorAndReldist.rgb, 0.6, 1.4, env) + nlRenderGodRayIntensity(s_SunraysTexture, 0.0, v_cPos, v_wPos, v_time, v_lightmapUV, v_fogColorAndReldist.a, v_fogColorAndReldist.rgb, 0.8, 1.6, env)*0.3));
  #endif
  */
  diffuse.rgb = mix(diffuse.rgb, v_fog.rgb, v_fog.a);
  
  //diffuse.rgb += renderSunMoonReflection(v_sunDir, v_wPos);
  diffuse.rgb = colorCorrection(diffuse.rgb, v_zenith, dsn);
  
  gl_FragColor = diffuse;
}
