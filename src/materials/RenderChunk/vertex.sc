$input a_color0, a_position, a_texcoord0, a_texcoord1
#ifdef INSTANCING
  $input i_data0, i_data1, i_data2, i_data3
#endif
$output v_color0, v_color1, v_fog, v_refl, v_texcoord0, v_lightmapUV, v_extra, v_dayFac, v_zenith, v_cPos, v_wPos, v_sunDir, v_moonDir, v_time, v_fogColorAndReldist

#include <bgfx_shader.sh>

uniform vec4 RenderChunkFogAlpha;
uniform vec4 FogAndDistanceControl;
uniform vec4 ViewPositionAndTime;
uniform vec4 FogColor;
uniform vec4 DimensionID;
uniform vec4 Day;
uniform vec4 CameraPosition;

#include <newb/main.sh>

SAMPLER2D_AUTOREG(s_MatTexture);
SAMPLER2D_AUTOREG(s_LightMapTexture);
SAMPLER2D_AUTOREG(s_SunraysTexture);
SAMPLER2D_AUTOREG(s_CloudTexture);

void main() {
  #ifdef INSTANCING
    mat4 model = mtxFromCols(i_data0, i_data1, i_data2, i_data3);
  #else
    mat4 model = u_model[0];
  #endif

  vec3 worldPos = mul(model, vec4(a_position, 1.0)).xyz;

  #if !(defined(DEPTH_ONLY_OPAQUE) || defined(DEPTH_ONLY) || defined(INSTANCING))

  #ifdef NL_CHUNK_LOAD_ANIM
    worldPos.y -= NL_CHUNK_LOAD_ANIM*RenderChunkFogAlpha.x*RenderChunkFogAlpha.x*RenderChunkFogAlpha.x;
  #endif
  
  #ifdef WORLD_CURVATURE
    worldPos.y -= length(worldPos.xz*WORLD_CURVATURE_RADIUS) * WORLD_CURVATURE;
  #endif

  #ifdef RENDER_AS_BILLBOARDS
    worldPos += vec3(0.5,0.5,0.5);

    vec3 modelCamPos = ViewPositionAndTime.xyz - worldPos;
    float camDis = length(modelCamPos);
    vec3 viewDir = modelCamPos / camDis;

    vec3 boardPlane = normalize(vec3(-viewDir.z, 0.0, viewDir.x));
    worldPos -= (((viewDir.zxy * boardPlane.yzx) - (viewDir.yzx * boardPlane.zxy)) *
                 (a_color0.z - 0.5)) +
                 (boardPlane * (a_color0.x - 0.5));
    vec4 color = vec4(1.0,1.0,1.0,1.0);
  #else
    vec3 modelCamPos = ViewPositionAndTime.xyz - worldPos;
    float camDis = length(modelCamPos);
    vec3 viewDir = modelCamPos / camDis;

    vec4 color = a_color0;
  #endif
  
  float relativeDist = camDis / FogAndDistanceControl.z;

  vec3 gPos = worldPos.xyz + CameraPosition.xyz;
  vec3 cPos = a_position.xyz;
  vec3 bPos = fract(cPos);
  vec3 tiledCpos = fract(cPos*0.0625);

  // bit 16 for dithering??
  // bit 15-1 for texture mapping
  // uvec2 a16 = uvec2(round(a_texcoord0 * 65535.0));
  // vec2 uv0 = vec2((a16 & uvec2(32767u)) << uvec2(1)) / 65535.0;
  // uv0 += (2.0*vec2((a16 & uvec2(32768u)) >> uvec2(15)) - 1.0) / 32768.0;
  vec2 uv0 = 2.0*a_texcoord0.xy;
  uv0 = fract(uv0) + ((floor(uv0)-0.5)/16384.0);

  // bit 16 for dithering / mask tint
  // bits 15-9 for ??
  // bits 8-5 for x, bits 4-1 for y
  // uvec2 a16 = uvec2(round(a_texcoord1 * 65535.0));
  // vec2 uv1 = vec2(uvec2(a16.y >> 4u, a16.y) & uvec2(15u)) * vec2(0.06666667);
  vec2 uv1 = fract(a_texcoord1.y*vec2(256.0, 4096.0));
  vec2 lit = uv1*uv1;

  bool isColored = color.r != color.g || color.r != color.b;
  float shade = isColored ? color.g*1.5 : color.g;

  // tree leaves detection
  #if defined(ALPHA_TEST) && !defined(RENDER_AS_BILLBOARDS)
    bool isTree = (isColored && (bPos.x+bPos.y+bPos.z < 0.001)) || color.a == 0.0;
  #else
    bool isTree = false;
  #endif

  nl_environment env = nlDetectEnvironment(DimensionID.x, TimeOfDay.x, Day.x, FogColor.rgb, FogAndDistanceControl.xyz);
  nl_skycolor skycol = nlSkyColors(env);

  // time
  highp float t = ViewPositionAndTime.w;

  // convert color space to linear-space
  #ifdef SEASONS
    isTree = true;

    // season tree leaves are colored in fragment
    color.w *= color.w;
    color = vec4(color.www, 1.0);
  #else
    if (isColored) {
      color.rgb *= color.rgb*1.2;
    }
  #endif

  vec3 torchColor; // modified by nl_lighting
  vec3 light = nlLighting(s_CloudTexture, s_LightMapTexture, skycol, env, worldPos, torchColor, a_color0.rgb, uv1, lit, isTree, shade, t, FogAndDistanceControl.z, TimeOfDay.x, CameraPosition.xyz);


  float isWave = 0.0;
  #if defined(ALPHA_TEST) && (defined(NL_PLANTS_WAVE) || defined(NL_LANTERN_WAVE)) && !defined(RENDER_AS_BILLBOARDS)
    nlWave(worldPos, light, env.rainFactor, uv1, lit, uv0, bPos, a_color0, cPos, tiledCpos, t, s_MatTexture, isColored, camDis, isTree, isWave, env);
  #endif

  // loading chunks
  relativeDist += RenderChunkFogAlpha.x;

  vec4 fogColor;
  fogColor.rgb = nlRenderSky(skycol, env, viewDir, t, false);
  fogColor.a = nlRenderFogFade(relativeDist, FogColor.rgb, FogAndDistanceControl.xy, env, dsn, viewDir);
  //fogColor.rgb = mix(skycol.horizon, fogColor.rgb, smoothstep(0.5, 1.0, fogColor.a));
  #ifdef NL_GODRAY 
    fogColor.a = mix(fogColor.a, 1.0, NL_GODRAY*(nlRenderGodRayIntensity(s_SunraysTexture, env.rainFactor, cPos, worldPos, t, uv1, relativeDist, FogColor.rgb, 0.6, 1.4, env) + nlRenderGodRayIntensity(s_SunraysTexture, env.rainFactor, cPos, worldPos, t, uv1, relativeDist, FogColor.rgb, 0.8, 1.6, env)*0.3));
  #endif
  
  #ifdef NXF_SUNBLOOM
  /*
    if (!env.end && !env.end && env.underwater){
      vec3 iyVD = vec3(viewDir.x, -viewDir.y, viewDir.z);
      float avy = abs(iyVD.y);
      float mask = 0.5 + (0.5*iyVD.y/(0.4 + avy));
      vec2 g = clamp(0.5 - 0.5*vec2(dot(env.moonDir, iyVD), dot(env.sunDir, iyVD)), 0.0, 1.0);
      vec2 g1 = 1.0-mix(sqrt(g), g, env.rainFactor);
      vec2 g2 = g1*g1;
      vec2 g4 = g2*g2;
      
      fogColor.a = clamp(fogColor.a + mix(0.0, (g4.x+g4.y)*mask*(1.0-0.9*env.rainFactor), 0.5)*relativeDist, 0.0, 1.0);
      }
     */
    /*
      float fctr = env.duskDt;
      fctr *= fctr;
      fogColor.a += (1.0-fogColor.a)*sunBloomS(viewDir, relativeDist, vec3(1.5, 0.65, 0.7))*(NXF_SUNBLOOM*0.32)*fctr*fctr*uv1.y;
    */
  #endif

  if (env.nether) {
    // blend fog with void color
    fogColor.rgb = colorCorrectionInv(FogColor.rgb);
  }

  #if defined(NL_CLOUDY_FOG) && defined(NL_FOG)
    float fg = smoothstep(0.0, 1.0-NL_CLOUDY_FOG, relativeDist);
    fg *= sin(5.0*viewDir.y + 2.0*viewDir.x - 0.1*t);
    fg *= sin(5.0*viewDir.y - 2.0*viewDir.x + viewDir.z + 0.1*t);
    fogColor.a += (1.0-fogColor.a)*fg*fg;
  #endif

  float water = 0.0;
  vec4 refl = vec4(0.0,0.0,0.0,0.0);
  #if defined(TRANSPARENT) && !(defined(RENDER_AS_BILLBOARDS) || defined(SEASONS))
    color.a = mix(color.a, 1.0, 0.5*clamp(relativeDist, 0.0, 1.0));
    if (a_color0.b > 0.3 && a_color0.a < 0.95) {
      water = 1.0;
      refl = nlWater(s_SunraysTexture, color, worldPos, skycol, env, a_color0, viewDir, cPos, tiledCpos, gPos, CameraPosition.xyz, light, torchColor, lit, bPos.y, camDis, t, FogColor.rgb, relativeDist);
    } else {
      refl = nlRefl(s_SunraysTexture, color, skycol, env, viewDir, worldPos, tiledCpos, CameraPosition.xyz, torchColor, lit, camDis, FogAndDistanceControl.z, t, FogColor.rgb);
    }
  #else
    refl = nlRefl(s_SunraysTexture, color, skycol, env, viewDir, worldPos, tiledCpos, CameraPosition.xyz, torchColor, lit, camDis, FogAndDistanceControl.z, t, FogColor.rgb);
  #endif

  vec4 pos = mul(u_viewProj, vec4(worldPos, 1.0));
  #if defined(NL_RAIN_MIST_OPACITY) && defined(NL_FOG)
    if (env.rainFactor > 0.0) {
      float humidAir = env.rainFactor*lit.y*lit.y*nlWindblow(pos.xyz, t);
      fogColor.a = mix(fogColor.a, 1.0, humidAir*NL_RAIN_MIST_OPACITY);
    }
  #endif

  if (env.underwater) {
    nlUnderwaterLighting(light, pos.xyz, lit, uv1, tiledCpos, cPos, t, skycol.horizon);
  }

  color.rgb *= light;

  #if defined(NL_GLOW_SHIMMER) && !(defined(RENDER_AS_BILLBOARDS) || defined(SEASONS))
    float shimmer = nlGlowShimmer(cPos, t);
  #else
    float shimmer = 1.0;
  #endif

  #ifdef NL_LAVA_NOISE
    bool isc = (a_color0.r+a_color0.g+a_color0.b) > 2.999;
    bool isb = bPos.y < 0.891 && bPos.y > 0.889;
    if (isc && isb && (uv1.x > 0.81 && uv1.x < 0.876) && uv0.y > 0.5) {
      vec4 lava = nlLavaNoise(gPos, t);
      #ifdef NL_LAVA_NOISE_BUMP
        worldPos.y += NL_LAVA_NOISE_BUMP*lava.a;
      #endif
      color.rgb *= lava.rgb;
    }
  #endif

  v_extra = vec4(shade, worldPos.y, water, shimmer);
  v_refl = refl;
  v_texcoord0 = uv0;
  v_lightmapUV = uv1;
  v_color0 = color;
  v_color1 = a_color0;
  v_fog = fogColor;
  v_dayFac = env.dayFactor;
  v_zenith = skycol.zenith;
  v_cPos = cPos;
  v_wPos = worldPos;
  v_sunDir = env.sunDir;
  v_moonDir = env.moonDir;
  v_time = t;
  v_fogColorAndReldist = vec4(FogColor.rgb, relativeDist);

  #else

  vec4 pos = mul(u_viewProj, vec4(worldPos, 1.0));

  #endif

  gl_Position = pos;
}
