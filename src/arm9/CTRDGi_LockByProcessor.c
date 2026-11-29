// decomp: module=unk_autoload_0 addr=0x023328e0 name=CTRDGi_LockByProcessor
#include "include/ctrdg_common.h"

#define HW_CTRDG_LOCK_BUF ((void *)0x02ffffe8)
#define OS_MAINP_LOCKED_FLAG 0x40
#define OS_LOCK_SUCCESS 0

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
u16 OS_ReadOwnerOfLockWord(void *lockp);
s32 OS_TryLockCartridge(u16 lockID);
void SVC_WaitByLoop(s32 count);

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
