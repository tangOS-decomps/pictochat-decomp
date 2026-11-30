// decomp: module=unk_autoload_0 addr=0x0232d3fc name=Card_PollRemoved
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/os/spinlock.h"

u16 Card_PollRemoved(void)
{
    if (!SysSync_IsCardCheckEnabled())
        return 0;
    switch (cardCheck.state) {
    case 0:
        if (OS_TryLockCard(cardCheck.lockID) == 0) {
            Card_SendChipIdCommand();
            cardCheck.state = 1;
        }
        break;
    case 1:
        if (REG_CARD_CTRL & 0x00800000) {
            if (REG_CARD_DATA != BOOT_CARD_ID) {
                if ((SYSSYNC_SHARED->flags & 2) ? 1 : 0)
                    cardCheck.removed = 1;
            }
            OS_UnlockCard(cardCheck.lockID);
            cardCheck.state = 0;
        }
        break;
    }
    return cardCheck.removed;
}
