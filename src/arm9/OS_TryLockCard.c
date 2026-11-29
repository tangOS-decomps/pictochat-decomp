// decomp: module=unk_autoload_0 addr=0x02330a68 name=OS_TryLockCard
#include "include/os_spinlock.h"

s32 OS_TryLockCard(u16 lockID)
{
    return FUN_023309f0(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, FUN_02330a7c);
}
