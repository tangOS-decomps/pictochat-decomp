// flags: -O4,p -noThumb
#include "include/nitro/mi/swap.h"

asm u32 MI_SwapWord(u32 setData, vu32 *destp)
{
    swp r0, r0, [r1]
    bx lr
}
