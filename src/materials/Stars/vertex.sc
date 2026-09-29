$input a_color0, a_position
$output v_color0

#include <bgfx_shader.sh>

uniform vec4 StarsColor;
uniform vec4 ViewPositionAndTime;
SAMPLER2D_AUTOREG(s_NoiseTexture);

void main() {
#ifndef INSTANCING
  vec3 pos = a_position;
  vec3 worldPos = mul(u_model[0], vec4(pos, 1.0)).xyz;
  vec3 vdir = normalize(worldPos);

  vec4 color = vec4(0.5, 0.62, 0.6 + min(smoothstep(0.4, 1.0, texture2DLod(s_NoiseTexture, vdir.xz*0.04, 0).b)*2.0, 1.1), a_color0.a);
  color.rgb *= clamp(sin(worldPos.x+ViewPositionAndTime.w + cos(worldPos.y))*cos(3.*worldPos.y+ViewPositionAndTime.w*1.3), 0.0, 1.0);
  color.rgb *= 1.8*smoothstep(-0.5, 1.0, vdir.y);

  v_color0 = vec4(color.rgb, color.a);
  gl_Position = mul(u_viewProj, vec4(worldPos, 1.0));
#else
  gl_Position = vec4(0.0,0.0,0.0,0.0);
#endif
}
