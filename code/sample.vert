#version 450

layout(location = 0) out vec2 UV;

vec2 Positions[6] = 
{
    vec2(-1.0, -1.0),
    vec2(1.0, -1.0),
    vec2(-1.0, 1.0),
    
    vec2(1.0, -1.0),
    vec2(1.0, 1.0),
    vec2(-1.0, 1.0),
};

vec2 UVs[6] = 
{
    vec2(0.0, 0.0),
    vec2(1.0, 0.0),
    vec2(0.0, 1.0),
    
    vec2(1.0, 0.0),
    vec2(1.0, 1.0),
    vec2(0.0, 1.0),
};

void main()
{
    gl_Position = vec4(Positions[gl_VertexIndex], 0.0, 1.0);
    UV = UVs[gl_VertexIndex];
}