// decomp: module=arm7 addr=0x022c4b8c name=OS_TryLockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Tries once to take the cartridge lock word (0x02ffffe8) with FIQ disabled.

// WRAM copies of OSi_DoTryLockByWord and OSi_AllocateCartridgeBus.
extern s32 FUN_037fc52c(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
extern void FUN_037fc63c(void);

s32 OS_TryLockCartridge(u16 lockID)
{
    return FUN_037fc52c(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc63c, TRUE);
}
