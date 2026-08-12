R""(
#version 410 core

uniform mat4 transform;

uniform int divisions;

layout(isolines, equal_spacing) in;
void main() {
  vec4 p0 = gl_in[0].gl_Position;
  vec4 p1 = gl_in[1].gl_Position;
  vec4 p2 = gl_in[2].gl_Position;
  vec4 p3 = gl_in[3].gl_Position;

  float t = gl_TessCoord.x;
  p0 *= (1.0 - t) * (1.0 - t) * (1.0 - t);
  p1 *= 3.0 * (1.0 - t) * (1.0 - t) * t;
  p2 *= 3.0 * (1.0 - t) * t * t;
  p3 *= t * t * t;

  gl_Position = transform * (p0 + p1 + p2 + p3);
}
)""
