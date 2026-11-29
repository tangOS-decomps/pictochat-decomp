//cpp
// decomp: module=unk_autoload_0 addr=0x02337358 name=MI_StopDma
#pragma thumb on
#include "include/nds/types.h"

extern "C" u32 OS_DisableInterrupts(void);
extern "C" u32 OS_RestoreInterrupts(u32 state);

extern "C" void MI_StopDma(u32 dmaNo)
{
    u32 enabled = OS_DisableInterrupts();
    vu32 *dmaCnt = (vu32 *)(0x040000B8 + dmaNo * 12);

    *dmaCnt &= ~0x3A000000;
    *dmaCnt &= ~0x80000000;
    {
        s32 dummy = *dmaCnt;
    }
    {
        s32 dummy = *dmaCnt;
    }
    if (dmaNo == 0) {
        vu32 *regs = (vu32 *)(0x040000B0 + dmaNo * 12);
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = 0x81400001;
    }
    OS_RestoreInterrupts(enabled);
}
