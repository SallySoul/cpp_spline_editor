R""(
#version 410 core

layout (location = 0) in vec3 position;

// Really just world to camera,
// then perspective
// but could be arbitrary.
uniform mat4 transform;

in int v_id;

void main()
{
    gl_Position = transform * vec4(position, 1.0); 
}
)""
