#ifndef INSTANCING
  $input a_color0, a_position
  $output v_worldPos, v_underwaterRainTimeDay, v_dayFac, v_sCol
#endif

#include <bgfx_shader.sh>

#ifndef INSTANCING
  //uniform vec4 SkyColor;
  uniform vec4 FogColor;
  uniform vec4 FogAndDistanceControl;
  uniform vec4 ViewPositionAndTime;
  uniform vec4 Day;
  
  #include <newb/main.sh>
#endif

void main() {
  #ifndef INSTANCING
    v_underwaterRainTimeDay.x = float(detectUnderwater(FogColor.rgb, FogAndDistanceControl.xy));
    v_underwaterRainTimeDay.y = detectRain(FogAndDistanceControl.xyz);
    v_underwaterRainTimeDay.z = ViewPositionAndTime.w;
    v_underwaterRainTimeDay.w = detectDayFactor(FogColor.rgb);

    nl_environment env;
    env = calculateSunParams(env, TimeOfDay.x, Day.x);

    // background quad
    vec4 pos = vec4(a_position.xzy, 1.0);
    pos.xy = 2.0*clamp(pos.xy, -0.5, 0.5);

    //v_fogColor = FogColor.rgb;
    v_worldPos = mul(u_invViewProj, pos).xyz;
    v_dayFac = env.dayFactor;
    
    vec3 viewDir = normalize(v_worldPos);
    vec3 sCol = vec3(0.5, 0.62, 0.6 + min(smoothstep(0.4, 1.0, texture2DLod(s_NoiseTexture, viewDir.xz*0.04, 0).b)*2.0, 1.1));
    sCol *= clamp(sin(6.0*v_worldPos.x+v_underwaterRainTimeDay.z + cos(v_worldPos.y+v_underwaterRainTimeDay.z))*cos(10.*v_worldPos.y+v_underwaterRainTimeDay.z*1.3), 0.0, 1.0);
    v_sCol = sCol;

    gl_Position = pos;
  #else
    gl_Position = vec4(0.0, 0.0, 0.0, 0.0);
  #endif
}
