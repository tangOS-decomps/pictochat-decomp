// decomp: module=arm7 addr=0x022c4b10 name=OS_LockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Spins on the cartridge lock word (FIQ disabled while trying) until it is
// taken, waiting 0x400 BIOS loops between tries. Returns the last result.

extern void FUN_022c49bc(s32 count);   // veneer to SVC_WaitByLoop
extern void FUN_037fc63c(void);        // OSi_AllocateCartridgeBus (WRAM copy)

s32 OS_LockCartridge(u16 lockID)
{
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc63c, TRUE)) > 0) {
        FUN_022c49bc(0x400);
    }
    return lastLockFlag;
}
