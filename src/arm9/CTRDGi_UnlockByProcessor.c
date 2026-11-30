// decomp: module=unk_autoload_0 addr=0x0233291c name=CTRDGi_UnlockByProcessor
#include "include/ctrdg_common.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/ctrdg/ctrdg.h"

// Releases the slot-2 lock unless the ARM9 already held it before
// CTRDGi_LockByProcessor, then restores interrupts.
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    if (!info->locked)
        OS_UnLockCartridge(lockID);
    OS_RestoreInterrupts(info->irq);
}
