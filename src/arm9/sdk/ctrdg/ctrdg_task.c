// flags: -O4,p
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/mi/memory.h"

#define CTRDG_TASK_PRIORITY 20

// Starts the Game Pak task thread on work, once.
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c14e8 == NULL) {
        G_023c14e8 = work;
        CTRDGi_InitTaskInfo(&work->endTask);
        CTRDGi_InitTaskInfo(&G_023c14ec);
        work->task = NULL;
        OS_CreateThread(&work->thread, CTRDGi_TaskThread, work, G_023c1510 + CTRDG_TASK_STACK_SIZE / sizeof(u64),
                        CTRDG_TASK_STACK_SIZE, CTRDG_TASK_PRIORITY);
        OS_WakeupThreadDirect(&work->thread);
    }
    OS_RestoreInterrupts(enabled);
}

// Clears one Game Pak task request (sizeof(CTRDGTaskInfo) = 0x24); the SDK's
// MI_CpuClear8 is MI_CpuFill8 with 0. Ghidra's size (8) leaves out the pool word.
void CTRDGi_InitTaskInfo(CTRDGTaskInfo *pt)
{
    MI_CpuFill8(pt, 0, sizeof(CTRDGTaskInfo));
}

// Body of the Game Pak task thread: sleeps until a task is queued, runs it
// and its callback, and exits once the task work area is released.
void CTRDGi_TaskThread(void *arg)
{
    CTRDGiTaskWork *work = (CTRDGiTaskWork *)arg;

    for (;;) {
        CTRDGTaskInfo info;
        u32 enabled;

        MI_CpuFill8(&info, 0, sizeof(info));
        enabled = OS_DisableInterrupts();
        while (work->task == NULL)
            OS_SleepThread(NULL);
        info = *work->task;
        OS_RestoreInterrupts(enabled);

        if (info.task != NULL)
            info.result = info.task(&info);

        enabled = OS_DisableInterrupts();
        {
            CTRDGTaskFunc callback = info.callback;
            G_023c1508.busy = FALSE;
            if (callback != NULL)
                callback(&info);
        }
        if (G_023c14e8 == NULL)
            break;
        work->task = NULL;
        OS_RestoreInterrupts(enabled);
    }
    OS_ExitThread();
}
