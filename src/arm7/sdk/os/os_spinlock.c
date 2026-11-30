// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"
#include "include/os_wram_arm7.h"
#include "include/nitro/os/interrupt.h"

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

// Spins on OSi_DoTryLockByWord (FIQ left enabled) until the lock is free,
// waiting 0x400 BIOS loops between tries. Returns the last result.

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, FALSE)) > 0)
        FUN_022c49bc(0x400);
    return lastLockFlag;
}

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    u32 state;

    if (lockID != lockp->ownerID)
        return OS_UNLOCK_ERROR;

    if (disableFiq)
        state = OS_DisableInterrupts_IrqAndFiq();
    else
        state = OS_DisableInterrupts();

    lockp->ownerID = OS_UNLOCK_ID;
    if (ctrlFuncp)
        ctrlFuncp();
    lockp->lockFlag = OS_UNLOCK_ID;

    if (disableFiq)
        OS_RestoreInterrupts_IrqAndFiq(state);
    else
        OS_RestoreInterrupts(state);
    return OS_UNLOCK_SUCCESS;
}

s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return FUN_037fc4a0(lockID, lockp, ctrlFuncp, FALSE);
}
