// decomp: module=unk_autoload_0 addr=0x02330a54 name=OS_UnlockCard
#include "include/os_spinlock.h"

s32 OS_UnlockCard(u16 lockID)
{
    return OS_UnlockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, FUN_02330a90);
}
