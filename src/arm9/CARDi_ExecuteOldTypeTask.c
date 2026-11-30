// decomp: module=unk_autoload_0 addr=0x02332408 name=CARDi_ExecuteOldTypeTask
#include "include/card_common.h"
#include "include/nitro/card/card.h"
#include "include/nitro/os/thread.h"

// Runs a card task, either on the worker thread (async) or right here.
BOOL CARDi_ExecuteOldTypeTask(CARDiTaskFunc task, BOOL async)
{
    CARDiCommon *cmn = CARDi_COMMON;

    if (async) {
        OS_SetThreadPriority(&cmn->thread, cmn->priority);
        cmn->task = task;
        cmn->flag |= CARD_STAT_TASK;
        OS_WakeupThreadDirect(&cmn->thread);
    } else {
        task(cmn);
        CARDi_EndTask(cmn);
    }
    return async ? TRUE : cmn->cmd->result == 0;
}
