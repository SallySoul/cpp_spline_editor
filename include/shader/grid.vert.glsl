R""(
#version 410 core

// The "a" prefix stands for "attribute".
layout (location = 0) in vec3 position;

void main()
{
    gl_Position = vec4(position, 1.0); 
}
)""
