//cpp
// decomp: module=unk_autoload_0 addr=0x02331ad8 name=FUN_02331ad8
#pragma thumb off
#include "include/nds/types.h"

extern "C" void FUN_02331aec(void);
extern "C" void FUN_02331b6c(void);

// Hand-written: r0 is saved across both calls with lr.
extern "C" asm void FUN_02331ad8(void)
{
    stmfd sp!, {r0, lr}
    bl FUN_02331aec
    bl FUN_02331b6c
    ldmfd sp!, {r0, lr}
    bx lr
}
