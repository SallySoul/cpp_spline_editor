R""(
#version 410 core

out vec4 color_output;

uniform vec3 color;

void main()
{
    color_output = vec4(color, 1.0f);
}
)""
