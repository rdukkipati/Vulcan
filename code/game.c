#include "game.h"

extern GAME_UPDATE_AND_RENDER(GameUpdateAndRender)
{
    (void)Eternal;
    (void)Memory;
    
    if(!GameState->IsInitialized)
    {
        GameState->Quaternion = _Identity_quaternion();
        GameState->IsInitialized = true;
    }
    
#define RADIANS_PER_SECOND 0.5f
    GameState->Quaternion = Multiply_quaternion_quaternion(GameState->Quaternion, _Quaternion(RADIANS_PER_SECOND * Input->TargetSecondsPerFrame, _Vec3(0, 0, 1)));
#undef RADIANS_PER_SECOND
    
    GameState->Quaternion = Normalize_quaternion(GameState->Quaternion);
    
    GameState->Transforms.Rotation = _Rotation(GameState->Quaternion);
    
    GameState->Transforms.View = _View(_Vec3(2.0f, 2.0f, 2.0f), _Vec3(0.0f, 0.0f, 0.0f));
    
    GameState->Transforms.Projection = _Projection();
}