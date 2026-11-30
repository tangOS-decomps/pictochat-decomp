// decomp: module=unk_autoload_0 addr=0x02330944 name=OSi_DoUnlockByWord
#include "include/os_spinlock.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    u32 enabled;

    if (lockID != lockp->ownerID)
        return OS_UNLOCK_ERROR;

    if (disableFiq)
        enabled = OS_DisableInterrupts_IrqAndFiq();
    else
        enabled = OS_DisableInterrupts();

    lockp->ownerID = OS_UNLOCK_ID;
    if (ctrlFuncp)
        ctrlFuncp();
    lockp->lockFlag = OS_UNLOCK_ID;

    if (disableFiq)
        (void)OS_RestoreInterrupts_IrqAndFiq(enabled);
    else
        (void)OS_RestoreInterrupts(enabled);

    return OS_UNLOCK_SUCCESS;
}
