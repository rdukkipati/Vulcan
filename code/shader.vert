#version 450

layout(location = 0) in vec2 VertexPosition;
layout(location = 1) in vec3 VertexColor;

layout(location = 0) out vec3 FragmentColor;

void main()
{
    gl_Position = vec4(VertexPosition, 0.0f, 1.0f);
    FragmentColor = VertexColor;
}