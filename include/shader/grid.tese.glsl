R""(
#version 410 core

// Really just world to camera,
// then perspective
// but could be arbitrary.
// Appling here instead of vertex shader
// makes calculating line offsets easier
uniform mat4 transform;

uniform int divisions;

layout(isolines, equal_spacing) in;
void main() {
  vec4 p0 = gl_in[0].gl_Position;
  vec4 p1 = gl_in[1].gl_Position;
  float u = gl_TessCoord.x;
  float v = gl_TessCoord.y;

  vec4 position = mix(p0, p1, u);
  
  float div_f = float(divisions);
  float offset = v * (div_f) / (div_f - 1.0);

  if (p0.x > p1.x) {
    position.y -= offset;
  } else {
    position.x -= offset;
  }

  gl_Position = transform * position;
}
)""
