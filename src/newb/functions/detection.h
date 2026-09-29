#ifndef DETECTION_H
#define DETECTION_H

#include "utils.h"

struct nl_environment {
  bool end;
  bool nether;
  bool underwater;
  float rainFactor;
  float dayFactor;
  vec3 sunDir;
  vec3 moonDir;
  vec3 fogCol;
  float duskDt;
  float nightDt;
};

uniform vec4 TimeOfDay;
#define dayTime TimeOfDay.w
#define day smoothstep(0.77,0.82,dayTime)+(smoothstep(0.23, 0.18, dayTime))
#define night smoothstep(0.22,0.27,dayTime) * (1.0 - smoothstep(0.73, 0.78, dayTime))
#define sunset smoothstep(0.695, 0.745, dayTime) * (1.0 - smoothstep(0.78, 0.83, dayTime))
#define sunrise smoothstep(0.16, 0.21, dayTime) * (1.0 - smoothstep(0.255, 0.305, dayTime))

//#define timefract (clamp((TimeOfDay.w - 0.78) / 0.22, 0.0, 1.0)) * 24000.0f
// #define timefract mod(TimeOfDay.w * 24000.0f + 6000.0f, 24000.0f)
// mat2 timw = mat2(vec2(
// 				((clamp(timefract, 23000.0f, 25000.0f) - 23000.0f) / 1000.0f) + (1.0f - (clamp(timefract, 0.0f, 2000.0f)/2000.0f)),
// 				((clamp(timefract, 0.0f, 2000.0f)) / 2000.0f) - ((clamp(timefract, 9000.0f, 12000.0f) - 9000.0f) / 3000.0f)),

// 				vec2(

// 				((clamp(timefract, 9000.0f, 12000.0f) - 9000.0f) / 3000.0f) - ((clamp(timefract, 12000.0f, 12750.0f) - 12000.0f) / 750.0f),
// 				((clamp(timefract, 12000.0f, 12750.0f) - 12000.0f) / 750.0f) - ((clamp(timefract, 23000.0f, 24000.0f) - 23000.0f) / 1000.0f))
// );	//time[0].xy = sunrise and noon. time[1].xy = sunset and mindight.

//#define dsn vec3(timw[0].y, timw[0].x + timw[1].x, timw[1].y)
#define dsn vec3(day, sunset + sunrise, night)
/*
bool detectEnd(float DIMENSION_ID) {
  return DIMENSION_ID == 2.0;
}
*/
bool detectEnd(vec3 FOG_COLOR) {
  return FOG_COLOR.r==FOG_COLOR.b && (FOG_COLOR.r-FOG_COLOR.g>0.24 || (FOG_COLOR.g==0.0 && FOG_COLOR.r>0.1));
}

bool detectNether(float DIMENSION_ID, vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  float expectedFogX = 0.029 + (0.09*FOG_CONTROL.y*FOG_CONTROL.y);

  // nether wastes, basalt delta, crimson forest, wrapped forest, soul sand valley
  bool netherFogCtrl = (FOG_CONTROL.x<0.14  && abs(FOG_CONTROL.x-expectedFogX) < 0.02);
  bool netherFogCol = (FOG_COLOR.r+FOG_COLOR.g)>0.0;

  // consider underlava as nether
  bool underLava = FOG_CONTROL.x == 0.0 && FOG_COLOR.b == 0.0 && FOG_COLOR.g < 0.18 && FOG_COLOR.r-FOG_COLOR.g > 0.1;
 // return (DIMENSION_ID == 1.0) || underLava;

  return (netherFogCtrl && netherFogCol) || underLava;
}

bool detectUnderwater(vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  return FOG_CONTROL.x==0.0 && FOG_CONTROL.y<0.8 && (FOG_COLOR.b>FOG_COLOR.r || FOG_COLOR.g>FOG_COLOR.r);
}

float detectRain(vec3 FOG_CONTROL) {
  // clear fogctrl.x varies with render distance (z)
  // reverse plotted as 0.5 + 1.25/k (k is renderdistance in chunks, fogctrl.z = k*16)
  vec2 clear = vec2(0.5 + 20.0/FOG_CONTROL.z, 1.0); // clear fogctrl value
  vec2 rain = vec2(0.23, 0.70); // rain fogctrl value
  vec2 factor = clamp((FOG_CONTROL.xy-clear)/(rain-clear), vec2(0.0,0.0), vec2(1.0,1.0));
  float val = factor.x*factor.y;
  return val*val*(3.0 - 2.0*val);
}

float detectDayFactor(vec3 FOG_COLOR) {
  return min(dot(FOG_COLOR, vec3(0.5,0.7,0.5)), 1.0);
}

nl_environment calculateSunParams(nl_environment env, float TIME_OF_DAY, float DAY) {
  float t = 2.0 * PI * TIME_OF_DAY;
  vec3 sunDir = vec3(sin(t), cos(t), 0.0); 
  vec3 moonDir = vec3(-sunDir.x, -sunDir.y, 0.0);
  env.dayFactor = sunDir.y;

  sunDir.yz = mul(rmat2(-degToRad(NL_SUN_PATH_TILT)), sunDir.yz);
  sunDir.xz = mul(rmat2(degToRad(NL_SUN_PATH_YAW)), sunDir.xz);

  moonDir.yz = mul(rmat2(-degToRad(NL_MOON_PATH_TILT)), moonDir.yz);
  moonDir.xz = mul(rmat2(degToRad(NL_MOON_PATH_YAW)), moonDir.xz);

  env.sunDir = sunDir;
  env.moonDir = moonDir;

  return env;
}

float nightD(vec3 FogColor){
  return smoothstep(0.65, 0.02, FogColor.r);
}

float duskD(vec3 FogColor){
  float nn = (1.0-nightD(FogColor));
  return smoothstep(1.0, 0.0, FogColor.b) * (nn*nn*nn*nn);
}

nl_environment nlDetectEnvironment(float DIMENSION_ID, float TIME_OF_DAY, float DAY, vec3 FOG_COLOR, vec3 FOG_CONTROL) {
  nl_environment env;
  env.end = detectEnd(FOG_COLOR);
  env.nether = detectNether(DIMENSION_ID, FOG_COLOR, FOG_CONTROL.xy);
  env.underwater = detectUnderwater(FOG_COLOR, FOG_CONTROL.xy);
  env.rainFactor = detectRain(FOG_CONTROL.xyz);
  env.fogCol = FOG_COLOR;
  env.duskDt = duskD(FOG_COLOR);
  env.nightDt = nightD(FOG_COLOR);
  env = calculateSunParams(env, TIME_OF_DAY, DAY);
  return env;
}

#endif
