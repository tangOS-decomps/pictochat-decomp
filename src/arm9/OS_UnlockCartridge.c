// decomp: module=unk_autoload_0 addr=0x023309fc name=OS_UnlockCartridge
#include "include/os_spinlock.h"

void OSi_FreeCartridgeBus(void);

s32 OS_UnlockCartridge(u16 lockID)
{
    return OSi_DoUnlockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_FreeCartridgeBus, 1);
}
