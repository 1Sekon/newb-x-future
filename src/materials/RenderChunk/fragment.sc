$input v_color0, v_color1, v_fog, v_refl, v_texcoord0, v_lightmapUV, v_extra, v_dayFac, v_zenith, v_cPos, v_wPos, v_sunDir, v_moonDir, v_time, v_fogColorAndReldist

#include <bgfx_shader.sh>
#include <newb/main.sh>

SAMPLER2D_AUTOREG(s_MatTexture);
SAMPLER2D_AUTOREG(s_SeasonsTexture);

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
  
  diffuse.rgb = mix(diffuse.rgb, v_fog.rgb, v_fog.a);
  
  diffuse.rgb = colorCorrection(diffuse.rgb, v_zenith, dsn);
  
  gl_FragColor = diffuse;
}
