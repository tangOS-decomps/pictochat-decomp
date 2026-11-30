// decomp: module=arm7 addr=0x022c4a10 name=OSi_DoUnlockByWord
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"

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
