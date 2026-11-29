// decomp: module=unk_autoload_0 addr=0x02332c74 name=CTRDGi_TaskThread
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

typedef struct CTRDGiTaskStatics {
    u8 unk_00[6];
    u8 isBusy;                  // 0x06
} CTRDGiTaskStatics;

extern CTRDGiTaskStatics G_023c1508;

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
            G_023c1508.isBusy = 0;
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
