#include <stdint.h>

#define internal static
#define local_persist static
#define global_variable static

#define true 1
#define false 0

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;
typedef i32      b32;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float    f32;
typedef double   f64;

#define PI32 3.14159265359f
#define PI64 3.141592653589793238462643383279502884

#include <string.h> // strcmp & memset
#include <stddef.h> // offsetof & size_t

// IMPORTANT: This assert is assuming I'm using clang debugging
#if DEBUG
#define Assert(Expression) if(!(Expression)) { __builtin_trap(); }
#else
#define Assert(Expression)
#endif

#include "math.h"



#define Kilobytes(Value)  ((u64)(Value) * 1024)
#define Megabytes(Value)  (Kilobytes(Value) * 1024)
#define Gigabytes(Value)  (Megabytes(Value) * 1024)
#define Terabytes(Value)  (Gigabytes(Value) * 1024)

#define ArrayCount(Array) ((i32)(sizeof(Array) / sizeof((Array)[0])))


typedef struct memory
{
    u64 PermanentStorageSize;
    void *PermanentStorage;
    
    u64 TransientStorageSize;
    void *TransientStorage;
} memory;

typedef struct game_controller_input
{
    b32 IsConnected;
    
    f32 L_StickAverageX;
    f32 L_StickAverageY;
    f32 R_StickAverageX;
    f32 R_StickAverageY;
    
    b32 ActionUp;
    b32 ActionDown;
    b32 ActionLeft;
    b32 ActionRight;
    
    b32 LeftShoulder;
    b32 RightShoulder;
    
    b32 Back;
    b32 Start;
    
    
} game_controller_input;

typedef struct game_input
{
    f32                   TargetSecondsPerFrame;
    
    game_controller_input Controllers[5];
} game_input;

internal game_controller_input *
GetController(game_input *Input, i32 ControllerIndex)
{
    Assert(ControllerIndex < ArrayCount(Input->Controllers));
    game_controller_input *Result = &Input->Controllers[ControllerIndex];
    return Result;
}

typedef struct arena
{
    u8 *BaseAddress;
    u64 RemainingSpace;
} arena;


internal void *
PushArena(arena *Arena, u64 Size)
{
    Assert(Arena->RemainingSpace >= Size);
    void *Result = Arena->BaseAddress;
    Arena->BaseAddress += Size;
    Arena->RemainingSpace -= Size;
    return Result;
}

#define PushStruct(ArenaPointer, Type) (Type *)PushArena(ArenaPointer, sizeof(Type))
#define PushArray(ArenaPointer, Type, Count) (Type *)PushArena(ArenaPointer, sizeof(Type) * (Count))

#define ZeroStruct(Struct) memset(&(Struct), 0, sizeof(Struct))
#define ZeroArray(Array, Count) memset((Array), 0, sizeof(*(Array)) * (Count))

typedef struct transforms
{
    mat4 Rotation;
    mat4 View;
    mat4 Projection;
} transforms;

typedef struct game_state
{
    b32 IsInitialized;
    quaternion Quaternion;
    transforms Transforms;
} game_state;




#define GAME_UPDATE_AND_RENDER(name) void name(arena *Eternal, memory *Memory, game_input *Input, game_state *GameState)
typedef GAME_UPDATE_AND_RENDER(game_update_and_render);

// TODO: replace with some sort of intrinsic?
#define Clamp(Value, Min, Max) ((Value) < (Min) ? (Min) : ((Value) > (Max) ? (Max) : (Value)))

