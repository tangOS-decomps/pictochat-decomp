//cpp
// decomp: module=unk_autoload_0 addr=0x0232d3fc name=Card_PollRemoved
#pragma thumb on
#include "include/sys_sync.h"

extern "C" int FUN_02330a68(u16 lockID);    // try to lock the card bus
extern "C" void FUN_02330a54(u16 lockID);   // unlock the card bus

extern "C" u16 Card_PollRemoved(void)
{
    if (!SysSync_IsCardCheckEnabled())
        return 0;
    switch (cardCheck.state) {
    case 0:
        if (FUN_02330a68(cardCheck.lockID) == 0) {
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
            FUN_02330a54(cardCheck.lockID);
            cardCheck.state = 0;
        }
        break;
    }
    return cardCheck.removed;
}
