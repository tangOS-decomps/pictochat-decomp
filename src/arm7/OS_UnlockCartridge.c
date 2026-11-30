// decomp: module=arm7 addr=0x022c4b60 name=OS_UnlockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"
#include "include/os_wram_arm7.h"

// Releases the cartridge lock word (0x02ffffe8) with FIQ disabled.

// WRAM copies of OSi_DoUnlockByWord and OSi_FreeCartridgeBus.

s32 OS_UnlockCartridge(u16 lockID)
{
    return FUN_037fc4a0(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc640, TRUE);
}
