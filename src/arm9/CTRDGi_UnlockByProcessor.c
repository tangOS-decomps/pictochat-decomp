// decomp: module=unk_autoload_0 addr=0x0233291c name=CTRDGi_UnlockByProcessor
#include "include/ctrdg_common.h"

s32 OS_UnLockCartridge(u16 lockID);
u32 OS_RestoreInterrupts(u32 state);

// Releases the slot-2 lock unless the ARM9 already held it before
// CTRDGi_LockByProcessor, then restores interrupts.
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    if (!info->locked)
        OS_UnLockCartridge(lockID);
    OS_RestoreInterrupts(info->irq);
}
