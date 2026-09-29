$input v_texcoord0, v_pos

#include <bgfx_shader.sh>

#ifndef INSTANCING
  #include <newb/config.h>
  #include <newb/main.sh>

  uniform vec4 SunMoonColor;
  uniform vec4 ViewPositionAndTime;

  SAMPLER2D_AUTOREG(s_SunMoonTexture);
#endif

void main() {
  #ifndef INSTANCING
    vec4 color = texture2D(s_SunMoonTexture, v_texcoord0);
    color.rgb *= SunMoonColor.rgb;
    color.rgb *= 3.0*color.rgb;
    float tr = 1.0 - SunMoonColor.a;
    color.a *= 1.0 - tr*tr;
    color.a *= clamp(smoothstep(0.0, 1.0, length(v_pos.y)), 0.0, 1.0);
    //if(textureSize(s_SunMoonTexture, 0).x > textureSize(s_SunMoonTexture, 0).y)color.rgb = colorCorrection(color.rgb, vec3(0.0, 0.0, 0.0), vec3(0.0, 0.0, 0.0));
    
    gl_FragColor = color;
  #else
    gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0);
  #endif
}
