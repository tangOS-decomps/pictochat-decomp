// decomp: module=unk_autoload_0 addr=0x02330a1c name=OS_TryLockCartridge
#include "include/os_spinlock.h"

void OSi_AllocateCartridgeBus(void);

s32 OS_TryLockCartridge(u16 lockID)
{
    return OSi_DoTryLockForWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, 1);
}
