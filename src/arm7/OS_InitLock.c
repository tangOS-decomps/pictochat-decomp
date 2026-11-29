// decomp: module=arm7 addr=0x022c4948 name=OS_InitLock
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

extern void FUN_022c49bc(u32 count);   // veneer to SVC_WaitByLoop

// Waits for the ARM9 to finish its half of the lock setup, then hands out the
// ARM7's lock IDs and marks its own half done.
void OS_InitLock(void)
{
    static BOOL isInitialized;
    OSLockWord *lockp = (OSLockWord *)HW_INIT_LOCK_BUF;

    if (isInitialized)
        return;
    isInitialized = TRUE;

    lockp->extension = 0;
    while (lockp->ownerID != OS_MAINP_LOCK_ID) {
        FUN_022c49bc(0x400);
    }

    ((u32 *)HW_LOCK_ID_FLAG_SUB)[0] = 0xffffffff;
    ((u32 *)HW_LOCK_ID_FLAG_SUB)[1] = 0xffff0000;
    lockp->extension = OS_SUBP_LOCK_ID;
}
