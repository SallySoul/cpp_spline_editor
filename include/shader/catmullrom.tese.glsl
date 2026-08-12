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

// pi-2 = p0
// pi-1 = p1
// pi = p2
// pi+1 = p3
  float r = 0.5;
  vec4 c0 = p1;
  vec4 c1 = r * (p2 - p0); 
  vec4 c2 = 3.0 * (p2 - p1) - r * (p3 - p1) - 2.0 * r * (p2 - p0);
  vec4 c3 = -2 * (p2 - p1) + r * (p3 - p1) + r * (p2 - p0);

  gl_Position = transform * (c0 + c1 * t + c2 * t * t + c3 * t * t * t);
}
)""
