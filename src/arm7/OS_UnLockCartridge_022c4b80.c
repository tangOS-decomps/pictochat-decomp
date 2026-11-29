// decomp: module=arm7 addr=0x022c4b80 name=OS_UnLockCartridge
// flags: -noThumb
#include "include/nitro/os/spinlock.h"

// HAND-ASM PRIMITIVE: old spelling of OS_UnlockCartridge, a tail jump
// through r1 to its WRAM run address. (File name carries the address
// because OS_UnlockCartridge.c differs only in case.)

extern void FUN_037fc5f0(void);
asm void OS_UnLockCartridge(void)
{
        ldr     r1, =FUN_037fc5f0
        bx      r1
}
