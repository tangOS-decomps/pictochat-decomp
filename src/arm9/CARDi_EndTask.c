// decomp: module=unk_autoload_0 addr=0x02332494 name=CARDi_EndTask
#include "include/card_common.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/card/card.h"

// Marks the current request finished, wakes anyone waiting on the card,
// then runs the user's completion callback.
void CARDi_EndTask(CARDiCommon *cmn)
{
    CARDiCallback callback = cmn->callback;
    void *arg = cmn->callbackArg;
    u32 enabled = OS_DisableInterrupts();

    cmn->flag &= ~(CARD_STAT_BUSY | CARD_STAT_TASK | CARD_STAT_REQ);
    OS_WakeupThread(&cmn->busyQueue);
    OS_RestoreInterrupts(enabled);
    if (callback != NULL)
        callback(arg);
}
