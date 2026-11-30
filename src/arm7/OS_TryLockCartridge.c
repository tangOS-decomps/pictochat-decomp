// decomp: module=arm7 addr=0x022c4b8c name=OS_TryLockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"
#include "include/os_wram_arm7.h"

// Tries once to take the cartridge lock word (0x02ffffe8) with FIQ disabled.

// WRAM copies of OSi_DoTryLockByWord and OSi_AllocateCartridgeBus.

s32 OS_TryLockCartridge(u16 lockID)
{
    return FUN_037fc52c(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc63c, TRUE);
}
