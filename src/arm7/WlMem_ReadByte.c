// decomp: module=arm7 addr=0x022d8d6c name=WlMem_ReadByte
// flags: -noThumb
#include "include/wl_work_arm7.h"

// Reads one byte from WL MAC memory, which only takes halfword reads: an odd
// address reads the halfword below it and keeps the high byte.
u32 WlMem_ReadByte(const void *addr)
{
    u8 value;
    if ((u32)addr & 1) {
        value = *(const u16 *)((u32)addr - 1) >> 8;
    } else {
        value = *(const u16 *)addr;
    }
    return value & 0xff;
}
