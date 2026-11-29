// decomp: module=arm7 addr=0x022c49c8 name=OS_LockByWord
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Spins on OSi_DoTryLockByWord (FIQ left enabled) until the lock is free,
// waiting 0x400 BIOS loops between tries. Returns the last result.

extern void FUN_022c49bc(s32 count);  /* veneer to SVC_WaitByLoop */

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, FALSE)) > 0)
        FUN_022c49bc(0x400);
    return lastLockFlag;
}
