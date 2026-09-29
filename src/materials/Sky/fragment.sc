#ifndef INSTANCING
  $input v_worldPos, v_underwaterRainTimeDay, v_dayFac, v_sCol
#endif

#include <bgfx_shader.sh>

#ifndef INSTANCING
  #include <newb/main.sh>
  uniform vec4 Day;
  uniform vec4 FogColor;
  uniform vec4 FogAndDistanceControl;
#endif

float hash13(vec3 p3) {
	p3  = fract(p3 * 0.1031);
    p3 += dot(p3, p3.zyx + 31.32);

    return fract((p3.x + p3.y) * p3.z);
}

float rstr(vec3 pos) {
    float stars = 0.0;

    vec3 p = floor((pos + 16.0) * 265.0);

    stars = smoothstep(0.9975, 1.0, hash13(p));

    return stars;
}

void main() {
  #ifndef INSTANCING
    vec3 viewDir = normalize(v_worldPos);

    nl_environment env;
    env.end = false;
    env.nether = false;
    env.underwater = v_underwaterRainTimeDay.x > 0.5;
    env.rainFactor = v_underwaterRainTimeDay.y;
    env.dayFactor = v_underwaterRainTimeDay.w;
    env.fogCol = FogColor.rgb;
    env.duskDt = duskD(FogColor.rgb);
    env.nightDt = nightD(FogColor.rgb);
    env = calculateSunParams(env, TimeOfDay.x, Day.x);

    nl_skycolor skycol = nlOverworldSkyColors(env);
    
    vec3 skyColor = nlRenderSky(skycol, env, -viewDir, v_underwaterRainTimeDay.z, false);
    
    skyColor += mix(mix(vec3(0.0, 0.0, 0.0), v_sCol, rstr(viewDir)*smoothstep(-0.5, 1.0, viewDir.y)*dsn.z), vec3(0.0, 0.0, 0.0), v_underwaterRainTimeDay.y);
    
    #ifdef NL_SHOOTING_STAR
      skyColor += NL_SHOOTING_STAR*nlRenderShootingStar(viewDir, env.fogCol, v_underwaterRainTimeDay.z);
    #endif
    #ifdef NL_GALAXY_STARS
      skyColor += NL_GALAXY_STARS*nlRenderGalaxy(viewDir, env, v_underwaterRainTimeDay.z);
    #endif

/*
      #ifdef NL_AURORA
        skyColor.rgb += renderAurora(viewDir*128.0, v_underwaterRainTimeDay.z, v_underwaterRainTimeDay.y, FogColor.rgb).rgb*renderAurora(viewDir*128.0, v_underwaterRainTimeDay.z, v_underwaterRainTimeDay.y, FogColor.rgb).rga;
      #endif
*/
    skyColor = colorCorrection(skyColor, skycol.zenith, dsn);

    gl_FragColor = vec4(skyColor, 1.0);
  #else
    gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0);
  #endif
}
