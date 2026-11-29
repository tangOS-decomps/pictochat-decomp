// decomp: module=unk_autoload_0 addr=0x02330a14 name=OS_UnLockCartridge
// File name carries the address: OS_UnlockCartridge.c differs only in case.
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

// Old spelling kept by the SDK as a jump to OS_UnlockCartridge.
asm s32 OS_UnLockCartridge(u16 lockID)
{
    ldr r1, =OS_UnlockCartridge
    bx r1
}
