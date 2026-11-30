// flags: -O4,p
#include "include/nds/types.h"
#include "include/nitro/mi/wram.h"

// Sets WRAMCNT: how the shared WRAM is split between the ARM9 and the ARM7.

void MI_SetWramBank(u8 mode)
{
    REG8(0x04000247) = mode;
}
