// decomp: module=unk_autoload_0 addr=0x023309fc name=OS_UnlockCartridge
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

s32 OS_UnlockCartridge(u16 lockID)
{
    return OSi_DoUnlockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_FreeCartridgeBus, 1);
}
