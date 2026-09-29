#ifndef NL_CONFIG_H
#define NL_CONFIG_H
//#define PERFORMANCED
/*
  NEWB SHADER MAIN CONFIG
  This part contains base configuration options for the shader.

  TOGGLES
  - If [toggle] is mentioned, then
    options can be commented to disable (by adding '//')
  - eg: #define PLANTS_WAVE    -> this is ON
        //#define PLANTS_WAVE  -> this is OFF

  COLOR VALUES
  - Color format: vec3(red,green,blue)
  - 1.0 means 100%, 0.0 means 0%
  - eg: vec3(1.0,1.0,0.0) = yellow

  VALUES
  - Values must be decimal
  - eg. 32 is wrong, 32.0 is correct

  TYPES
  - Should be integer. options to choose will be mentioned there
  - eg: #define NL_CLOUD_TYPE 2

  Remember to rebuild the shader after making changes.
*/

//#define WORLD_CURVATURE 0.3
#define WORLD_CURVATURE_RADIUS 0.6

/* Color correction */
#define NL_TONEMAP_TYPE 4            // 1:Exponential, 2:Reinhard, 3:Extended Reinhard, 4:ACES
#define NL_GAMMA 1.20336943442                // 0.3 low ~ 2.0 high
#define NL_EXPOSURE 1.975            // [toggle] 0.5 dark ~ 3.0 bright
#define NL_SATURATION 0.95          // [toggle] 0.0 grayscale ~ 4.0 super saturated 1.15
//#define NL_TINT                      // [toggle] enable light/dark tone tinting
#define NL_TINT_LOW  vec3(1.01, 1.01, 1.05) // color tint for dark tone
#define NL_TINT_HIGH vec3(1.2, 1.07, 1.04) // color tint for light tone

#define NXF_Z 1.0
#define NXF_Z_DAY 0.04
#define NXF_Z_SS 0.09
#define NXF_Z_NIGHT 0.1

/* Lighting */
#define NL_SUNLIGHT_INTENSITY   3.5  // 1.0 weak ~ 5.0 bright
#define NXF_DAWN_INTENSITY 0.74 //0.12
#define NXF_NIGHT_INTENSITY 0.16
#define NL_TORCHLIGHT_INTENSITY 0.4  // 0.5 weak ~ 3.0 bright
#define NL_SHADOW_INTENSITY     0.35  // 0.0 no shadow ~ 1.0 strong shadow
#define NL_MIN_LIGHTING_BOOST   1.8  // 1.0 minimal lighting boost for dark areas ~ 3.0 brighter dark areas
//#define NL_BLINKING_TORCH  // [toggle] flickering light
#define NL_CLOUD_SHADOW      // [toggle] cloud shadow (simple and rounded clouds only)

/* Ambient light for nether/end */
#define NL_NETHER_AMBIENT vec3(3.0,2.16,1.89)*0.4
#define NL_END_AMBIENT    vec3(0.145, 0.09, 0.258)*0.33

/* Sun/moon light color */
#define NL_DAWN_SUNLIGHT_COL   vec3(1.0, 0.43, 0.15)
#define NL_NOON_SUNLIGHT_COL   vec3(1.15, 0.86, 0.82)//vec3(1.1, 0.88, 0.82) vec3(1.167, 0.77, 0.6)
#define NL_NIGHT_MOONLIGHT_COL vec3(0.3, 0.45, 1.0)

/* Torch colors */
#define NL_OVERWORLD_TORCH_COL  vec3(1.1, 0.67, 0.53)
#define NL_UNDERWATER_TORCH_COL vec3(0.45, 1.0, 0.75)*3.0
#define NL_NETHER_TORCH_COL     vec3(1.1, 0.67, 0.53)
#define NL_END_TORCH_COL        vec3(0.5, 0.4, 0.2)

/* Fog */
#define NL_FOG 1.0                // [toggle] 0.1 subtle ~ 1.0 blend with sky completely
// 0.0 no mist ~ 1.0 misty
#define NL_MIST_DENSITY 1.0
#define NXF_MIST_DENS_NOON 1.1
#define NXF_MIST_DENS_DAWN 3.0 //0,29
#define NXF_MIST_DENS_NIGHT 1.6
//#define NL_RAIN_MIST_OPACITY 0.4 // [toggle] 0.04 very subtle ~ 0.5 thick rain mist blow
//#define NL_CLOUDY_FOG 0.1         // [toggle] 0.0 subtle - 0.8 dense fog clouds

/* Sky */
#define NL_SKY_VOID_FACTOR     0.05
#define NL_SKY_VOID_DARKNESS   1.0
#define NL_SKY_RAIN_MIX_FACTOR 1.0

/* Sky colors - zenith=top, horizon=bottom */
// #define NL_DAWN_ZENITH_COL vec3(0.2, 0.19, 0.35)
// #define NL_DAWN_HORIZON_COL vec3(2.4, 1.2, 0.6)
// #define NL_DAWN_EDGE_COL vec3(1.0,0.45,0.23)*1.4

#define NL_DAWN_ZENITH_COL vec3(0.31, 0.26, 0.5)
#define NL_DAWN_HORIZON_COL vec3(2.4, 1.2, 0.6)
#define NL_DAWN_EDGE_COL vec3(1.0,0.45,0.23)

#define NL_DAY_ZENITH_COL  vec3(0.2, 0.4, 1.2)
#define NL_DAY_HORIZON_COL vec3(0.35, 0.7, 1.5)*2.//vec3(0.98, 1.13, 1.33)
#define NL_DAY_EDGE_COL    vec3(0.6, 0.7, 1.62)*5.

#define NL_NIGHT_ZENITH_COL vec3(0.04, 0.05, 0.07)
#define NL_NIGHT_HORIZON_COL vec3(0.25, 0.28, 0.45)*1.6
#define NL_NIGHT_EDGE_COL    vec3(0.17, 0.18, 0.23)//NL_NIGHT_HORIZON_COL

#define NL_RAIN_ZENITH_COL vec3(0.4, 0.5, 0.8)
#define NL_RAIN_HORIZON_COL vec3(0.45, 0.6, 1.0)

#define NL_END_ZENITH_COL vec3(0.045, 0.03, 0.06)
#define NL_END_HORIZON_COL vec3(0.14, 0.1, 0.25)
#define NXF_END_GLOW_COL vec3(0.4,0.24,0.19)



/* Rainbow */
//#define NL_RAINBOW           // [toggle] enable rainbow in sky
#define NL_RAINBOW_CLEAR 0.0 // 0.3 subtle ~ 1.0 bright during clear weather
#define NL_RAINBOW_RAIN  0.4 // 0.3 subtle ~ 1.0 bright during rain weather

/* Ore glow intensity */
#define NL_GLOW_TEX 1.6           // 0.4 weak ~ 8.0 bright
//#define NL_GLOW_SHIMMER 0.8       // [toggle] 0.1 subtle ~ 1.0 100% shimmer
//#define NL_GLOW_SHIMMER_SPEED 0.9 // 0.5 slow - 2.0 fast
//#define NL_GLOW_LEAK 0.6        // [toggle] 0.08 subtle ~ 1.0 100% brightness of NL_GLOW_TEX

/* Waving */
#define NL_PLANTS_WAVE 0.11    // [toggle] 0.02 gentle ~ 0.4 violent
#define NL_LANTERN_WAVE 0.15   // [toggle] 0.05 subtle ~ 0.4 large swing
#define NL_WAVE_SPEED 1.5      // 0.5 slow wave ~ 5.0 very fast wave
//#define NL_EXTRA_PLANTS_WAVE // [toggle] !dont use! wave using texture coords (1.21.0 vanilla 2048x1024)
#define NL_WAVE_RANGE 24.0     // 6.0 upto 6 blocks ~ 32.0 upto 32 blocks away (slower)

/* Water */
#define NL_WATER_TRANSPARENCY 0.85 // 0.0 transparent ~ 1.0 normal
#define NL_WATER_BUMP 0.16        // 0.001 plain ~ 0.2 bumpy water
#define NL_WATER_WAVE_SPEED  0.73  // 0.2 calm ~ 2.0 turbulent
#define NL_WATER_TEX_OPACITY 0.053  // 0.0 plain water ~ 1.0 vanilla water texture
#define NL_WATER_WAVE             // [toggle] wave effect
//#define NL_WATER_REFL_MASK      // [toggle] fake water reflection mask
#define NXF_WATER_FOAM 0.73
#define NL_WATER_TINT vec3(0.5,0.7,0.6)//vec3(1.02,1.01,1.1)

/* Underwater */
#define NL_UNDERWATER_BRIGHTNESS 0.21 // 0.0 dark ~ 3.0 bright
#define NL_CAUSTIC_INTENSITY 2.6     // 0.5 weak ~ 5.0 bright
#define NL_UNDERWATER_WAVE 0.1       // [toggle] 0.02 subtle ~ 0.6 trippy
#define NL_UNDERWATER_STREAKS 2.3            // [toggle] 0.8 subtle - 2.0 bright streaks from top
//#define NXF_UNDERWATER_GODRAYS 1.5
#define NL_UNDERWATER_TINT vec3(0.5, 0.6, 1.0) // fog tint color when underwater

/* Cloud type */
#define NL_CLOUD_TYPE 2 // 0:vanilla, 1:soft, 2:rounded, 3:realistic

/* Vanilla cloud settings - make sure to remove clouds.png when using this */
#define NL_CLOUD0_THICKNESS 1.9      // 0.5 slim ~ 8.0 fat
#define NL_CLOUD0_RAIN_THICKNESS 1.9 // 0.5 slim ~ 8.0 fat
#define NL_CLOUD0_OPACITY 0.85        // 0.0 invisible ~ 1.0 opaque
#define NL_CLOUD0_MULTILAYER         // [toggle] extra cloud layer

/* Soft cloud settings */
#define NL_CLOUD1_SCALE vec2(0.02, 0.025) // 0.003 large ~ 0.2 tiny
#define NL_CLOUD1_DEPTH 2.5                // 0.0 no bump ~ 10.0 large bumps
#define NL_CLOUD1_SPEED 0.08               // 0.0 static ~ 0.4 fast moving
#define NL_CLOUD1_DENSITY 0.22             // 0.1 less clouds ~ 0.8 more clouds
#define NL_CLOUD1_OPACITY 0.85              // 0.0 invisible ~ 1.0 opaque

/* Rounded cloud settings */
#define NL_CLOUD2_THICKNESS 0.98            // 0.5 slim ~ 5.0 fat
#define NL_CLOUD2_RAIN_THICKNESS 1.0       // 0.5 slim ~ 5.0 fat
#define NL_CLOUD2_STEPS 7                   // 3 low quality ~ 16 high quality
#define NL_CLOUD2_SCALE vec2(0.032, 0.032) // 0.003 large ~ 0.3 tiny
#define NL_CLOUD2_SHAPE vec2(0.55, 0.4)    // 0.0 round ~ 1.0 box vec2(horizontal shape, vertical shape)
#define NL_CLOUD2_DENSITY 70.0       // 1.0 blurry ~ 100.0 sharp
#define NL_CLOUD2_VELOCITY 1.7       // 0.0 static ~ 4.0 very fast
#define NXF_CLOUD2_OPACITY 0.98
//#define NL_CLOUD2_LAYER2                      // [toggle] extra cloud layer
#define NL_CLOUD2_LAYER2_OFFSET 90.0           // 30.0 near ~ 300.0 very high
#define NL_CLOUD2_LAYER2_THICKNESS 1.59          // 0.7 slim ~ 5.0 fat
#define NL_CLOUD2_LAYER2_RAIN_THICKNESS 1.6     // 0.7 slim ~ 5.0 fat
#define NL_CLOUD2_LAYER2_STEPS 7                // 3 low quality ~ 16 high quality
#define NL_CLOUD2_LAYER2_SCALE vec2(0.02, 0.02) // 0.003 large ~ 0.3 tiny
#define NL_CLOUD2_LAYER2_SHAPE vec2(0.55, 0.4)   // 0.0 round ~ 1.0 box vec2(horizontal shape, vertical shape)
#define NL_CLOUD2_LAYER2_DENSITY 70.0           // 1.0 blurry ~ 100.0 sharp
#define NL_CLOUD2_LAYER2_VELOCITY 1.1           // 0.0 static ~ 4.0 very fast
#define NXF_CLOUD2_LAYER2_OPACITY 0.9
/*
#define NXF_NOON_CLOUD_COL vec3(1.0, 0.5, 0.4)
#define NXF_DAWN_CLOUD_COL vec3(1.0, 0.3, 0.)
#define NXF_NIGHT_CLOUD_COL vec3(0.03, 0.03, 0.03)
#define NXF_RAIN_CLOUD_COL vec3(0.05, 0.0, 0.0)

// 0.0 Dark, 1.0 Normal, 5.0 Bright
#define NXF_NOON_CLOUD_BRIGHTNESS 1.4
#define NXF_DAWN_CLOUD_BRIGHTNESS 0.6
#define NXF_NIGHT_CLOUD_BRIGHTNESS 1.0
#define NXF_RAIN_CLOUD_BRIGHTNESS 1.1
*/

#define NXF_NOON_CLOUD_COL vec3(1.6, 1.5, 1.5)
#define NXF_DAWN_CLOUD_COL vec3(1., 0.4, 0.3)
#define NXF_NIGHT_CLOUD_COL vec3(0.1, 0.1, 0.12)
#define NXF_RAIN_CLOUD_COL vec3(0.62, 0.6, 0.6)

// 0.0 Dark, 1.0 Normal, 5.0 Bright
#define NXF_NOON_CLOUD_BRIGHTNESS 1.2
#define NXF_DAWN_CLOUD_BRIGHTNESS 0.6
#define NXF_NIGHT_CLOUD_BRIGHTNESS 1.3
#define NXF_RAIN_CLOUD_BRIGHTNESS 0.50

/* Realistic cloud settings */
#define NL_CLOUD3_SCALE vec2(0.045, 0.045) // 0.003 large ~ 1.0 tiny
#define NL_CLOUD3_SPEED 0.03            // 0.0 static ~ 4.0 fast moving
#define NL_CLOUD3_SHADOW 1.0             // 0.1 subtle ~ 1.0 dark
#define NL_CLOUD3_SHADOW_OFFSET 0.3      // 0.05 minimal ~ 1.0 large

/* Aurora settings */
#define NL_AURORA 1.0           // [toggle] 0.4 dim ~ 4.0 very bright
#define NL_AURORA_VELOCITY 0.3 // 0.0 static ~ 0.3 very fast
#define NL_AURORA_SCALE 0.08    // 0.002 large ~ 0.4 tiny
#define NL_AURORA_WIDTH 0.13    // 0.04 thin line ~ 0.4 thick lines
#define NL_AURORA_COL1  vec3(0.15, 0.1, 0.47)
#define NL_AURORA_COL2  vec3(0.12, 0.45, 0.34)
#define NXF_AURORA_COL3 vec3(0.1, 0.25, 0.45)

//#define NL_CLOUD_AURORA_REFLECTION // [toggle] simple clouds/aurora reflection

/* Shooting star */
#define NL_SHOOTING_STAR 1.0        // [toggle] 0.2 dim ~ 1.0 bright
#define NL_SHOOTING_STAR_PERIOD 1.0 // 0.4 fast ~ 12.0 slow (12 secs)
#define NL_SHOOTING_STAR_DELAY 3.0 // 0.0 no delay ~ 100.0 long time (100 secs)

/* Galaxy */
//#define NL_GALAXY_STARS 1.04           // [toggle] 0.1 dim - 4.0 bright
#define NL_GALAXY_VIBRANCE 0.25          // 0.0 white - 1.0 colorful
#define NL_GALAXY_SPEED 0.7            // 0.01 slow motion - 0.2 fast motion
#define NL_GALAXY_DAY_VISIBILITY 0.0    // 0.0 invisible - 1.0 visible
#define NXF_GALAXY_SCALE 0.9

/* Chunk loading slide in animation */
//#define NL_CHUNK_LOAD_ANIM 100.0 // [toggle] -600.0 fall from top ~ 600.0 rise from bottom

/* Sun/Moon */
#define NL_SUN_SIZE  2.2           // 0.3 tiny ~ 4.0 massive
#define NL_MOON_SIZE 1.4           // 0.3 tiny ~ 4.0 massive
#define NL_SUN_PATH_YAW    0.0 // sun rotation in y axis
#define NL_MOON_PATH_YAW   0.0 // moon rotation in y axis
#define NL_SUN_PATH_TILT   0.0 //
#define NL_MOON_PATH_TILT  0.0 //
#define NL_SUN_TILT        0.0 // 0.0 no tilt ~ 90.0 tilt of 90 degrees
#define NL_MOON_TILT       0.0 // 0.0 no tilt ~ 90.0 tilt of 90 degrees

//#define NXF_SUNBLOOM 0.33

/* Fake godrays during sunrise/sunset */
#define NL_GODRAY 0.7 // [toggle] 0.1 subtle ~ 0.8 strong

/* Sky reflection */
//#define NL_GROUND_REFL 0.4       // [toggle] 0.2 slightly reflective ~ 1.0 fully reflect sky
#define NL_GROUND_RAIN_WETNESS 0.7 // 0.0 no wetness ~ 1.0 fully wet blocks when raining
#define NL_GROUND_RAIN_PUDDLES 0.6 // 0.0 no puddles ~ 1.0 puddles

/* Entity (Actor, ItemInHand) */
#define NL_ENTITY_BRIGHTNESS     0.5 // 0.1 dark ~ 1.6 bright
#define NL_ENTITY_EDGE_HIGHLIGHT 0.25 // [toggle] 0.0 no highlight ~ 1.6 bright highlight

/* Weather particles */
#define NL_WEATHER_SPECK 0.2         // [toggle] 0.0 vanilla texture ~ 1.0 soft speck
#define NL_WEATHER_RAIN_SLANT 2.0    // 1.0 minimal ~ 8.0 violent
#define NL_WEATHER_PARTICLE_SIZE 0.5 // 0.5 tiny ~ 4.0 large
#define NXF_WEATHER_PARTICLE_ALPHA 0.5

/* Black Hole */
#define NL_BH_COL_LOW vec3(0.15, 0.13, 0.3)
#define NL_BH_COL_HIGH vec3(0.2, 0.11, 0.18)
#define NL_BH_DIST 2.4
#define NL_BH_SPEED 0.3

/* Lava effects */
//#define NL_LAVA_NOISE            // [toggle] darken lava in certain regions
//#define NL_LAVA_NOISE_BUMP 0.2 // [toggle] 0.1 subtle ~ 0.8 massive waves
#define NL_LAVA_NOISE_SPEED 0.2  // 0.0 still ~ 0.8 fast

//#define NXF_END_MOON
//#define NXF_NORMALMAP 1.1 // [toggle] 0.0 dissapear ~ 1.0 normal

/*
  NEWB SHADER SUBPACK CONFIG
  This part contains custom configuration options for each subpack.

  If a value is already defined,
  then you must undefine it before modifying:
  eg: #undef OPTION_NAME

  Subpack names and flags are inside `pack_config.toml`.
  Build tool will enable corresponding flags when compiling.
*/

#ifdef REALISTIC_CLOUDS
  #undef NL_CLOUD_TYPE
  #undef NXF_NOON_CLOUD_COL
  #undef NXF_DAWN_CLOUD_COL
  #undef NXF_NIGHT_CLOUD_BRIGHTNESS
  #undef NXF_RAIN_CLOUD_BRIGHTNESS

  #define NL_CLOUD_TYPE 3
  #define NXF_NOON_CLOUD_COL vec3(1.9,1.4,1.4)
  #define NXF_DAWN_CLOUD_COL vec3(0.8,0.4,0.2)
  #define NXF_NIGHT_CLOUD_BRIGHTNESS 0.7
  #define NXF_RAIN_CLOUD_BRIGHTNESS 0.8
#endif

#ifdef L_S_SC
  #define LOW_SATURATION
  #define SIMPLE_CLOUDS
#endif

#ifdef SC_NFSTRS
  #undef NL_SHOOTING_STAR
  #define SIMPLE_CLOUDS
#endif

#ifdef SIMPLE_CLOUDS
  #undef NL_CLOUD_TYPE
  #undef NXF_NOON_CLOUD_BRIGHTNESS
  #undef NXF_DAWN_CLOUD_BRIGHTNESS
  #undef NXF_NIGHT_CLOUD_BRIGHTNESS
  #undef NXF_RAIN_CLOUD_BRIGHTNESS
  
  #define NL_CLOUD_TYPE 1
  #define NXF_NOON_CLOUD_BRIGHTNESS 1.6
  #define NXF_DAWN_CLOUD_BRIGHTNESS 0.6
  #define NXF_NIGHT_CLOUD_BRIGHTNESS 1.3
  #define NXF_RAIN_CLOUD_BRIGHTNESS 0.50
#endif

#ifdef MULTILAYER
  #undef NXF_CLOUD2_OPACITY
  #define NL_CLOUD2_LAYER2
  #define NXF_CLOUD2_OPACITY 0.98
#endif

#ifdef GLOSSY_EFFECTS
  #define NL_GROUND_REFL 0.9
  #define NL_GROUND_AURORA_REFL
#endif

#ifdef NO_WPWAVE
 #undef NL_PLANTS_WAVE
 #undef NL_WATER_WAVE
#endif

#ifdef LOW_SATURATION
  #undef NL_GAMMA
  #undef NL_EXPOSURE
  #undef NL_SATURATION
  #undef NL_SUN_INTENSITY

  #define NL_GAMMA 1.20481927711
  #define NL_EXPOSURE 1.656
  #define NL_SATURATION 1.063
  #define NL_SUN_INTENSITY 2.85
#endif

#ifdef NFDM
  #undef NXF_NORMALMAP
#endif

#ifdef PERFORMANCED
  #undef NXF_NORMALMAP
  #undef NL_GODRAY
  #undef NL_UNDERWATER_STREAKS
  #undef NL_WATER_CLOUD_REFLECTION
  #undef NL_CLOUD_TYPE
  #undef NXF_NOON_CLOUD_COL
  #undef NXF_DAWN_CLOUD_COL
  #undef NXF_NIGHT_CLOUD_COL
  #undef NXF_RAIN_CLOUD_COL
  #undef NXF_RAIN_REFLECTION
  #undef NL_AURORA
  #undef NL_SHOOTING_STAR
//  #undef NXF_WATER_FOAM
  #undef NL_GROUND_RAIN_WETNESS
//   #undef NL_GROUND_RAIN_PUDDLES
  
  #define NL_CLOUD_TYPE 0
  #define NXF_NOON_CLOUD_COL vec3(1.63, 1.5, 1.5)
  #define NXF_DAWN_CLOUD_COL vec3(1., 0.4, 0.3)
  #define NXF_NIGHT_CLOUD_COL vec3(0.1, 0.12, 0.17)-0.02
  #define NXF_RAIN_CLOUD_COL vec3(0.62, 0.6, 0.6)
  #define NL_GROUND_RAIN_WETNESS 0.0
//   #define NL_GROUND_RAIN_PUDDLES 0.0
#endif

#endif
