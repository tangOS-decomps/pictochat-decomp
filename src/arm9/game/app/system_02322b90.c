// flags: -O4,p
#include "include/system_state.h"

#pragma push
#pragma optimize_for_size on

extern void FUN_02322968(void);
extern void Sound_Update(void);

void System_UpdateFrame(void)
{
    FUN_02322968();
    Sound_Update();
    System_GetState()->frameCount++;
}
#pragma pop
