// decomp: module=unk_autoload_0 addr=0x02322b90 name=System_UpdateFrame
#include "include/system_state.h"

#pragma optimize_for_size on

extern void FUN_02322968(void);
extern void Sound_Update(void);

void System_UpdateFrame(void)
{
    FUN_02322968();
    Sound_Update();
    System_GetState()->frameCount++;
}
