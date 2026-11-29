// decomp: module=unk_autoload_0 addr=0x02332c04 name=CTRDGi_InitTaskThread
#include "include/ctrdg_common.h"

#define CTRDG_TASK_STACK_SIZE 0x400
#define CTRDG_TASK_PRIORITY 20

extern CTRDGTaskInfo G_023c14ec;       // request slot shared by the CTRDG task API
extern u8 G_023c1910[];                 // top of the task thread's stack

void CTRDGi_InitTaskInfo(CTRDGTaskInfo *info);
void CTRDGi_TaskThread(void *arg);

// Starts the Game Pak task thread on work, once.
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c14e8 == NULL) {
        G_023c14e8 = work;
        CTRDGi_InitTaskInfo(&work->endTask);
        CTRDGi_InitTaskInfo(&G_023c14ec);
        work->task = NULL;
        OS_CreateThread(&work->thread, CTRDGi_TaskThread, work, G_023c1910, CTRDG_TASK_STACK_SIZE, CTRDG_TASK_PRIORITY);
        OS_WakeupThreadDirect(&work->thread);
    }
    OS_RestoreInterrupts(enabled);
}
