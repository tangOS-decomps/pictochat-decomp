// decomp: module=unk_autoload_0 addr=0x0233245c name=CARDi_TaskThread
#include "include/card_common.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
void OS_SleepThread(OSThreadQueue *queue);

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
