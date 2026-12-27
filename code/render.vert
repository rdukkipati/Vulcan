#version 450

//===============DESCRIPTORS======================
layout(binding = 0) uniform transforms
{
    mat4 Model;
    mat4 View;
    mat4 Projection;
};

//============VERTEX ATTRIBUTES===================
layout(location = 0) in vec2 VertexPosition;
layout(location = 1) in vec3 VertexColor;



//===============VARYINGS=========================
layout(location = 0) out vec3 FragmentColor;

void main()
{
    gl_Position = Projection * View * Model * vec4(VertexPosition, 0.0f, 1.0f);
    FragmentColor = VertexColor;
}