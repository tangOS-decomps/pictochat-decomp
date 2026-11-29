// decomp: module=unk_autoload_0 addr=0x02330a54 name=OS_UnlockCard
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

s32 OS_UnlockCard(u16 lockID)
{
    return OS_UnlockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_FreeCardBus);
}
