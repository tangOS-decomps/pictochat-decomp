// decomp: module=unk_autoload_0 addr=0x02330a68 name=OS_TryLockCard
#include "include/os_spinlock.h"

s32 OS_TryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
void OSi_AllocateCardBus(void);

s32 OS_TryLockCard(u16 lockID)
{
    return OS_TryLockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_AllocateCardBus);
}
