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

#include "math.h"

// IMPORTANT: This assert is assuming I'm using clang debugging
#if DEBUG
#define Assert(Expression) if(!(Expression)) { __builtin_trap(); }
#else
#define Assert(Expression)
#endif

#define Kilobytes(Value)  ((u64)(Value) * 1024)
#define Megabytes(Value)  (Kilobytes(Value) * 1024)
#define Gigabytes(Value)  (Megabytes(Value) * 1024)
#define Terabytes(Value)  (Gigabytes(Value) * 1024)

#define ArrayCount(Array) ((i32)(sizeof(Array) / sizeof((Array)[0])))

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
    f32                   dtForFrame;
    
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

typedef struct game_state
{
    b32 IsInitialized;
} game_state;




#define GAME_UPDATE_AND_RENDER(name) void name(arena *Eternal, memory *Memory, game_input *Input, game_state *GameState)
typedef GAME_UPDATE_AND_RENDER(game_update_and_render);

// TODO: replace with some sort of intrinsic?
#define Clamp(Value, Min, Max) ((Value) < (Min) ? (Min) : ((Value) > (Max) ? (Max) : (Value)))

