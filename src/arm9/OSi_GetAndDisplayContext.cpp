//cpp
// decomp: module=unk_autoload_0 addr=0x02331ad8 name=OSi_GetAndDisplayContext
#pragma thumb off
#include "include/nds/types.h"

extern "C" void OSi_SetExContext(void);
extern "C" void OSi_DisplayExContext(void);

// Hand-written: r0 is saved across both calls with lr.
extern "C" asm void OSi_GetAndDisplayContext(void)
{
    stmfd sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmfd sp!, {r0, lr}
    bx lr
}
