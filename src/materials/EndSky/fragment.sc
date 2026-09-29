#ifndef INSTANCING
$input v_texcoord0, v_posTime
#endif

#include <bgfx_shader.sh>

uniform vec4 ViewPositionAndTime;

#ifndef INSTANCING
  #include <newb/main.sh>

  SAMPLER2D_AUTOREG(s_SkyTexture);
  SAMPLER2D_AUTOREG(s_MoonTexture);
#endif

void main() {
  #ifndef INSTANCING
    vec3 vDir = normalize(v_posTime.xyz);
    float bhp = 0.0;
    vec4 bh = renderBlackhole(vDir, ViewPositionAndTime.w, bhp);
    vDir += bhp*0.2;
  
    vec4 diffuse = texture2D(s_SkyTexture, v_texcoord0+bhp);
    diffuse += texture2D(s_SkyTexture, -1.0-v_texcoord0+bhp)*0.3;

    vec3 color = renderEndSky(getEndHorizonCol(), getEndZenithCol(), vDir, ViewPositionAndTime.w);
    
    // stars
    float bs = 0.0;
    if(all(greaterThan(diffuse.rgb, vec3(0.0, 0.0, 0.0))))bs = clamp(sin(20.0*vDir.x+ViewPositionAndTime.w + cos(3.*vDir.z))*cos(24.0*vDir.z+ViewPositionAndTime.w*1.2), 0.0, 1.0);
    color += (bs*1.4*diffuse.rgb)*smoothstep(-0.5, 1.0, vDir.y);

    #ifdef NL_SHOOTING_STAR
      color += NL_SHOOTING_STAR*nlRenderShootingStar(vDir, vec3(0.0, 0.0, 0.0), ViewPositionAndTime.w)*smoothstep(-0.5, 1.0, vDir.y);
    #endif
    
    // balck hole
    color *= bh.a;  // absorb light in center
    color += bh.rgb;  // add ring light
/*
    vec3 mp = vDir;
    mp.yz = mul( rmat2(-0.84), vDir.yz );
    
    if(abs(mp.x) < 0.125 && abs(mp.y) < 0.125 && mp.z < 0.0){
      color += texture2D(s_MoonTexture,  ((mp.yx/mp.z) + vec2(0.125, 0.25)) * vec2(1.0, 1.5)).rgb;
      color.rgb += 0.05;
    }
*/

    color = colorCorrection(color, NL_END_ZENITH_COL, vec3(0.0, 0.0, 0.0));

    gl_FragColor = vec4(color, 1.0);
  #else
    gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0);
  #endif
}
