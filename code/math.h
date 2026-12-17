#include <math.h>

internal f32
Sqrt_f32(f32 Value)
{
    return sqrtf(Value);
}

//========================================================================
//========================================================================
//====================RANDOM NUMBER GENERATION============================
//========================================================================
//========================================================================
typedef struct rng
{
    u64 State;
    u64 SequenceConstant;
} rng;

internal u32
Random_u32(rng *RNG)
{
    u64 OldState = RNG->State;
    RNG->State     = OldState * 6364136223846793005ULL + RNG->SequenceConstant;
    u32 Xorshifted = (u32)(((OldState >> 18u) ^ OldState) >> 27u);
    u32 Rot        = OldState >> 59u;
    return (Xorshifted >> Rot) | (Xorshifted << ((-Rot) & 31));
}

// NOTE: Max is exclusive
internal u32
Random_u32_InRange(u32 Min, u32 Max, rng *RNG)
{
    Assert(Min < Max);
    
    u32 Range = Max - Min;
    u32 Threshold = -Range % Range;
    
    while(true)
    {
        u32 Random = Random_u32(RNG);
        if(Random >= Threshold)
        {
            return Min + (Random % Range);
        }
    }
}

internal void
InitializeRNG(rng *RNG, u64 InitialState, u64 StreamID)
{
    RNG->State            = 0U;
    RNG->SequenceConstant = (StreamID << 1u) | 1u;
    Random_u32(RNG);
    RNG->State += InitialState;
    Random_u32(RNG);
}

internal f32
Random_f32(rng *RNG)
{
    u32 Value  = Random_u32(RNG);
    u32 Bits   = (Value >> 9) | 0x3f800000;
    f32 Result = *(f32 *)&Bits;
    return Result - 1.0f;
}

// NOTE: Max is exclusive
internal f32
Random_f32_InRange(f32 Min, f32 Max, rng *RNG)
{
    return Min + (Max - Min) * Random_f32(RNG);
}


//========================================================================
//========================================================================
//=======================VECTORS & MATRICES===============================
//========================================================================
//========================================================================

//====================VEC2========================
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

//====================VEC3========================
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

internal vec3
Add_vec3(vec3 A, vec3 B)
{
    vec3 Result;
    
    Result.x = A.x + B.x;
    Result.y = A.y + B.y;
    Result.z = A.z + B.z;
    
    return Result;
}

internal vec3
Minus_vec3(vec3 A, vec3 B)
{
    vec3 Result;
    
    Result.x = A.x - B.x;
    Result.y = A.y - B.y;
    Result.z = A.z - B.z;
    
    return Result;
}

internal f32
Inner_vec3(vec3 A, vec3 B)
{
    f32 Result = A.x * B.x + A.y * B.y + A.z * B.z;
    
    return Result;
}


internal vec3
Cross_vec3(vec3 A, vec3 B)
{
    vec3 Result;
    
    Result.x = A.y * B.z - A.z * B.y;
    Result.y = A.z * B.x - A.x * B.z;
    Result.z = A.x * B.y - A.y * B.x;
    
    return Result;
}

internal vec3
Multiply_f32_vec3(f32 A, vec3 B)
{
    vec3 Result;
    Result.x = A * B.x;
    Result.y = A * B.y;
    Result.z = A * B.z;
    return Result;
}

internal f32
LengthSq_vec3(vec3 A)
{
    return Inner_vec3(A, A);
}

internal f32
Length_vec3(vec3 A)
{
    return Sqrt_f32(LengthSq_vec3(A));
}

internal vec3
Normalize_vec3(vec3 A)
{
    f32 LengthA = Length_vec3(A);
    Assert(LengthA != 0);
    return Multiply_f32_vec3(1.0f / LengthA, A);
    
}

//====================VEC4========================
typedef union vec4
{
    struct
    {
        f32 x, y, z, w;
    };
    f32 E[4];
} vec4;

internal vec4
_Vec4(f32 x, f32 y, f32 z, f32 w)
{
    vec4 Result = {{x, y, z, w}};
    return Result;
}

internal f32
Inner_vec4(vec4 Vector, vec4 Other)
{
    return Vector.x * Other.x + Vector.y * Other.y + Vector.z * Other.z +
        Vector.w * Other.w;
}

//====================MAT4========================
typedef struct mat4
{
    vec4 Column[4];
} mat4;

internal mat4
_Identity_mat4(void)
{
    return (mat4){_Vec4(1.0f, 0.0f, 0.0f, 0.0f), _Vec4(0.0f, 1.0f, 0.0f, 0.0f), _Vec4(0.0f, 0.0f, 1.0f, 0.0f), _Vec4(0.0f, 0.0f, 0.0f, 1.0f)};
}

internal vec4
Multiply_mat4_vec4(mat4 Matrix, vec4 Vector)
{
    vec4 Result;
    Result.x = Inner_vec4(Matrix.Column[0], Vector);
    Result.y = Inner_vec4(Matrix.Column[1], Vector);
    Result.z = Inner_vec4(Matrix.Column[2], Vector);
    Result.w = Inner_vec4(Matrix.Column[3], Vector);
    return Result;
}

internal void
Transpose_mat4(mat4 *Matrix)
{
    for(int i = 0; i < 4; ++i)
    {
        for(int j = 0; j < 4; ++j)
        {
            f32 Temp               = Matrix->Column[i].E[j];
            Matrix->Column[i].E[j] = Matrix->Column[j].E[i];
            Matrix->Column[j].E[i] = Temp;
        }
    }
}

internal mat4
Multiply_mat4_mat4(mat4 Matrix, mat4 Other)
{
    mat4 Result;
    Transpose_mat4(&Other);
    for(int i = 0; i < 4; ++i)
    {
        for(int j = 0; j < 4; ++j)
        {
            Result.Column[i].E[j] = Inner_vec4(Matrix.Column[i],
                                               Other.Column[j]);
        }
    }
    
    return Result;
}

//========================================================================
//========================================================================
//=============================QUATERNIONS================================
//========================================================================
//========================================================================
typedef struct quaternion
{
    f32 x, y, z, w;
} quaternion;

internal quaternion
_Identity_quaternion(void)
{
    quaternion Result = { 0, 0, 0, 1 };
    
    return Result;
}

internal quaternion
_Quaternion(f32 Radians, vec3 UnitAxis)
{
    quaternion Result;
    f32        HalfTheta    = Radians / 2.0f;
    f32        SinHalfTheta = sinf(HalfTheta);
    
    Result.w                = cosf(HalfTheta);
    Result.x                = UnitAxis.x * SinHalfTheta;
    Result.y                = UnitAxis.y * SinHalfTheta;
    Result.z                = UnitAxis.z * SinHalfTheta;
    
    return Result;
}


// NOTE: mathematically, normalized quaternions multiplied together produce normalized quaternions. However floating point error can mess with this, so we'll normalize our quaternion once per frame right before creating our rotation matrix
internal quaternion
Normalize_quaternion(quaternion q)
{
    f32 Magnitude = Sqrt_f32(q.x*q.x + q.y*q.y +
                             q.z*q.z + q.w*q.w);
    
    quaternion Result =
    {
        q.x / Magnitude,
        q.y / Magnitude,
        q.z / Magnitude,
        q.w / Magnitude
    };
    
    return Result;
}

// IMPORTANT: conjugate function assumes normalized quaternion
// NOTE: If axis of rotation that quaternion is constructed from 
//       is a unit vector, then the quaternion will be a unit quaternion
internal quaternion
Conjugate_quaternion(quaternion Quaternion)
{
    return (quaternion){-Quaternion.x, -Quaternion.y, -Quaternion.z,
        Quaternion.w};
}

internal quaternion
Multiply_quaternion_vec3(quaternion q, vec3 v)
{
    f32 w = -(q.x * v.x) - (q.y * v.y) - (q.z * v.z);
    f32 x = (q.w * v.x) + (q.y * v.z) - (q.z * v.y);
    f32 y = (q.w * v.y) + (q.z * v.x) - (q.x * v.z);
    f32 z = (q.w * v.z) + (q.x * v.y) - (q.y * v.x);
    
    return (quaternion){x, y, z, w};
}

internal quaternion
Multiply_quaternion_quaternion(quaternion q1, quaternion q2)
{
    f32 w = (q1.w * q2.w) - (q1.x * q2.x) - (q1.y * q2.y) - (q1.z * q2.z);
    f32 x = (q1.x * q2.w) + (q1.w * q2.x) + (q1.y * q2.z) - (q1.z * q2.y);
    f32 y = (q1.y * q2.w) + (q1.w * q2.y) + (q1.z * q2.x) - (q1.x * q2.z);
    f32 z = (q1.z * q2.w) + (q1.w * q2.z) + (q1.x * q2.y) - (q1.y * q2.x);
    
    return (quaternion){x, y, z, w};
}

internal vec3
Rotate(quaternion q, vec3 v)
{
    quaternion Result = Multiply_quaternion_quaternion(
                                                       Multiply_quaternion_vec3(q, v), Conjugate_quaternion(q));
    
    return _Vec3(Result.x, Result.y, Result.z);
}

//========================================================================
//========================================================================
//======================TRANSFORMATION MATRICES===========================
//========================================================================
//========================================================================
internal mat4
_Rotation(quaternion Quaternion)
{
    f32 x = Quaternion.x;
    f32 y = Quaternion.y;
    f32 z = Quaternion.z;
    f32 w = Quaternion.w;
    
    f32 xx = x*x;
    f32 yy = y*y;
    f32 zz = z*z;
    
    f32 xy = x*y;
    f32 xz = x*z;
    f32 yz = y*z;
    
    f32 wx = w*x;
    f32 wy = w*y;
    f32 wz = w*z;
    
    mat4 Result =
    {
        _Vec4(1.0f - 2.0f*(yy + zz),
              2.0f*(xy + wz),
              2.0f*(xz - wy), 
              0.0f),
        
        _Vec4(2.0f*(xy - wz),
              1.0f - 2.0f*(xx + zz),
              2.0f*(yz + wx), 
              0.0f),
        
        _Vec4(2.0f*(xz + wy),
              2.0f*(yz - wx),
              1.0f - 2.0f*(xx + yy), 
              0.0f),
        
        _Vec4(0.0f, 0.0f, 0.0f, 1.0f)
    };
    
    return Result;
    
    
    
}

internal mat4
_View(vec3 CameraPosition, vec3 TargetPosition)
{
    vec3 Forward = Normalize_vec3(Minus_vec3(TargetPosition, CameraPosition));
    vec3 WorldUp = _Vec3(0.0f, 1.0f, 0.0f);
    vec3 Right = Normalize_vec3(Cross_vec3(Forward, WorldUp));
    vec3 Up = Normalize_vec3(Cross_vec3(Forward, Right));
    
    mat4 Result = 
    {
        _Vec4(Right.x, Up.x, Forward.x, 0.0f),
        _Vec4(Right.y, Up.y, Forward.y, 0.0f),
        _Vec4(Right.z, Up.z, Forward.z, 0.0f),
        _Vec4(-Inner_vec3(Right, CameraPosition),
              -Inner_vec3(Up, CameraPosition),
              -Inner_vec3(Forward, CameraPosition), 1.0f)
    };
    
    return Result;
    
    
}

internal mat4
_Projection(void)
{
#define FAR 20.0f
#define NEAR 0.2f
    
    mat4 Result = 
    {
        _Vec4(1080.0f / 1920.0f, 0.0f, 0.0f, 0.0f),
        _Vec4(0.0f, -1.0f, 0.0f, 0.0f),
        _Vec4(0.0f, 0.0f, FAR / (FAR - NEAR), 1.0f),
        _Vec4(0.0f, 0.0f, -(FAR * NEAR) / (FAR - NEAR), 0.0f),
    };
    
    return Result;
    
#undef FAR
#undef NEAR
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

