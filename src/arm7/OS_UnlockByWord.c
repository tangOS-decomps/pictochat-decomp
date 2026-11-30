// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"
#include "include/os_wram_arm7.h"

s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return FUN_037fc4a0(lockID, lockp, ctrlFuncp, FALSE);
}
