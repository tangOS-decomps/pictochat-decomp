// decomp: module=unk_autoload_0 addr=0x02322b90 name=FUN_02322b90
#include "include/system_state.h"

#pragma optimize_for_size on

extern void FUN_02322968(void);
extern void Sound_Update(void);

void FUN_02322b90(void)
{
    FUN_02322968();
    Sound_Update();
    FUN_0232254c()->frameCount++;
}
