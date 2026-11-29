// decomp: module=arm7 addr=0x022c4a9c name=OSi_DoTryLockByWord
// flags: -O4,s -noThumb
#include "include/nitro/mi/swap.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq)
{
    u32 state;
    s32 lastLockFlag;

    if (disableFiq)
        state = OS_DisableInterrupts_IrqAndFiq();
    else
        state = OS_DisableInterrupts();

    lastLockFlag = (s32)MI_SwapWord(lockID, &lockp->lockFlag);
    if (!lastLockFlag) {
        if (ctrlFuncp)
            ctrlFuncp();
        lockp->ownerID = lockID;
    }

    if (disableFiq)
        OS_RestoreInterrupts_IrqAndFiq(state);
    else
        OS_RestoreInterrupts(state);
    return lastLockFlag;
}
