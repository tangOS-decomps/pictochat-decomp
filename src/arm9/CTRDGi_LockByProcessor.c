// decomp: module=unk_autoload_0 addr=0x023328e0 name=CTRDGi_LockByProcessor
#include "include/ctrdg_common.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/ctrdg/ctrdg.h"

#define HW_CTRDG_LOCK_BUF ((void *)0x02ffffe8)
#define OS_MAINP_LOCKED_FLAG 0x40
#define OS_LOCK_SUCCESS 0

// Takes the slot-2 bus for the ARM9, spinning until the ARM7 lets go of it.
// Returns with interrupts disabled.
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    for (;;) {
        info->irq = OS_DisableInterrupts();
        info->locked = OS_ReadOwnerOfLockWord(HW_CTRDG_LOCK_BUF) & OS_MAINP_LOCKED_FLAG;
        if (info->locked)
            break;
        if (OS_TryLockCartridge(lockID) == OS_LOCK_SUCCESS)
            break;
        OS_RestoreInterrupts(info->irq);
        SVC_WaitByLoop(1);
    }
}
