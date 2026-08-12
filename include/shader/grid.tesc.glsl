R""(
#version 410 core

uniform int divisions;

layout(vertices = 2) out; // Since we have two line elements
void main() {
  if(gl_InvocationID == 0) {
    gl_TessLevelOuter[0] = float(divisions); // Set the number of "clones"
    gl_TessLevelOuter[1] = float(1);
  }
  gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;
}
)""
