// decomp: module=unk_autoload_0 addr=0x0233237c name=CARDi_ResetLockOwner
#include "include/card_common.h"
#include "include/nitro/card/card.h"

// Marks the card bus as owned by nobody.
void CARDi_ResetLockOwner(void)
{
    CARDiCommon *cmn = CARDi_COMMON;

    cmn->lockOwner = OS_LOCK_ID_ERROR;
    cmn->lockRef = 0;
    cmn->unk_24 = 0;
    cmn->unk_20 = 0;
    cmn->unk_1c = 0;
}
