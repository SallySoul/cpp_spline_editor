R""(
#version 410 core

in vec3 color;
out vec4 color_output;

void main()
{
    color_output = vec4(color, 1.0f);
}
)""
