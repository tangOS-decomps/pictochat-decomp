// flags: -O4,p
#include "include/card_common.h"
#include "include/nitro/card/card.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/card_request.h"
#include "include/nitro/pxi/fifo.h"

// Worker thread: sleep until a task is queued, then run it.
void CARDi_TaskThread(void *arg)
{
    CARDiCommon *cmn = CARDi_COMMON;

    for (;;) {
        u32 enabled = OS_DisableInterrupts();
        for (;;) {
            if (cmn->flag & CARD_STAT_TASK)
                break;
            OS_SleepThread(NULL);
        }
        OS_RestoreInterrupts(enabled);
        CARDi_ExecuteOldTypeTask(cmn->task, FALSE);
    }
}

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

// PXI handler for the card command channel: the ARM7 answered, so wake the
// thread that sent the command.
void CARDi_OnFifoRecv(PXIFifoTag tag, u32 data, BOOL err)
{
    if (tag == PXI_FIFO_TAG_FS && err) {
        CARDiCommonRequest *cmn = CARDi_REQUEST;

        cmn->common.flag &= ~CARD_STAT_WAITFOR7ACK;
        OS_WakeupThreadDirect(cmn->curThread);
    }
}
