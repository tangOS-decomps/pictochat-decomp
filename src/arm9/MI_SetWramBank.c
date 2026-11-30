// Sets WRAMCNT: how the shared WRAM is split between the ARM9 and the ARM7.
#include "include/nds/types.h"
#include "include/nitro/mi/wram.h"

void MI_SetWramBank(u8 mode)
{
    REG8(0x04000247) = mode;
}
