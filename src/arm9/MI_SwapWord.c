// decomp: module=unk_autoload_0 addr=0x023376b4 name=MI_SwapWord
// flags: -noThumb
#include "include/nitro/mi/swap.h"

asm u32 MI_SwapWord(u32 setData, vu32 *destp)
{
    swp r0, r0, [r1]
    bx lr
}
