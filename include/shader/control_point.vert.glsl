R""(
#version 410 core

layout (location = 0) in vec3 position;
layout (location = 1) in int id;

uniform mat4 transform;
uniform vec3 default_color;
uniform vec3 hover_color;
uniform vec3 select_color;

out vec3 color;

void main()
{
    gl_Position = transform * vec4(position, 1.0); 
    if (id == 1) {
      color = vec3(hover_color);
    } else if (id == 2) {
      color = vec3(select_color);
    } else {
      color = vec3(default_color);
    }
}
)""
