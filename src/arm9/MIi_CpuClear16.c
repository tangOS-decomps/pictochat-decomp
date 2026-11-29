// decomp: module=unk_autoload_0 addr=0x0233740c name=MIi_CpuClear16
// verify: python tools/match.py --c src/arm9/MIi_CpuClear16.cpp --func MIi_CpuClear16 --addr 0x0233740c --size 0x18 --module unk_autoload_0 --version 2.0/sp1
// flags: -noThumb
#include "include/nitro/mi/memory.h"

// Halfword fill across `nbytes` starting at `dst`.

void MIi_CpuClear16(u16 data, void *destp, u32 size)
{
    int i = 0;

loop:
    if (i < nbytes) {
        *(short *)(dst + i) = value;
        i += 2;
        goto loop;
    }
}
