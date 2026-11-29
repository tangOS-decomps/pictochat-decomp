// decomp: module=unk_autoload_0 addr=0x0233291c name=CTRDGi_UnlockByProcessor
#include "include/ctrdg_common.h"

void FUN_02330a14(u16 lockID);      // OS_UnlockCartridge (no symbol row yet)
u32 OS_RestoreInterrupts(u32 state);

// Releases the slot-2 lock unless the ARM9 already held it before
// CTRDGi_LockByProcessor, then restores interrupts.
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    if (!info->locked)
        FUN_02330a14(lockID);
    OS_RestoreInterrupts(info->irq);
}
