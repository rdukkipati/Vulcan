#version 450

layout(binding = 0) uniform sampler2D FixedResolutionImage;

layout(location = 0) in vec2 UV;
layout(location = 0) out vec4 Color;

void main()
{
    Color = texture(FixedResolutionImage, UV);
}