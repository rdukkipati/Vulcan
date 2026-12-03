typedef union vec2
{
    struct
    {
        f32 x, y;
    };
    f32 E[2];
} vec2;

internal vec2
_Vec2(f32 x, f32 y)
{
    vec2 Result = {{x, y}};
    return Result;
}

typedef union vec3
{
    struct
    {
        f32 x, y, z;
    };
    f32 E[3];
} vec3;

internal vec3
_Vec3(f32 x, f32 y, f32 z)
{
    vec3 Result = {{x, y, z}};
    return Result;
}

typedef struct vertex
{
    vec2 Position;
    vec3 Color;
} vertex;

internal vertex
_Vertex(vec2 Position, vec3 Color)
{
    vertex Result = {Position, Color};
    return Result;
}

