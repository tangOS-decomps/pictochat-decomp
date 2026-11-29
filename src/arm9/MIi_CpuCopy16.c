// decomp: module=unk_autoload_0 addr=0x02337424 name=MIi_CpuCopy16
// verify: python tools/match.py --c src/arm9/MIi_CpuCopy16.cpp --func MIi_CpuCopy16 --addr 0x02337424 --size 0x1c --module unk_autoload_0 --version 2.0/sp1
// flags: -noThumb
#include "include/nitro/mi/memory.h"

// Halfword copy of `nbytes` from `src` to `dst`.

void MIi_CpuCopy16(const void *srcp, void *destp, u32 size)
{
    int i = 0;

loop:
    if (i < nbytes) {
        *(unsigned short *)(dst + i) = *(unsigned short *)(src + i);
        i += 2;
        goto loop;
    }
}
