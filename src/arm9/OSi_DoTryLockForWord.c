// decomp: module=unk_autoload_0 addr=0x023309a4 name=OSi_DoTryLockForWord
#include "include/os_spinlock.h"
#include "include/nitro/mi/swap.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"

s32 OSi_DoTryLockForWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    s32 lastLockFlag;
    u32 enabled;

    if (disableFiq)
        enabled = OS_DisableInterrupts_IrqAndFiq();
    else
        enabled = OS_DisableInterrupts();

    lastLockFlag = (s32)MI_SwapWord(lockID, &lockp->lockFlag);
    if (lastLockFlag == OS_UNLOCK_ID) {
        if (ctrlFuncp)
            ctrlFuncp();
        lockp->ownerID = lockID;
    }

    if (disableFiq)
        (void)OS_RestoreInterrupts_IrqAndFiq(enabled);
    else
        (void)OS_RestoreInterrupts(enabled);

    return lastLockFlag;
}
