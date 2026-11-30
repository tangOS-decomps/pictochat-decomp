#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

s32 OS_TryLockCard(u16 lockID)
{
    return OS_TryLockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_AllocateCardBus);
}
