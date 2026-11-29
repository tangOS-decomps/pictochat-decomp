// decomp: module=unk_autoload_0 addr=0x02332c04 name=CTRDGi_InitTaskThread
#include "include/ctrdg_common.h"
#include "include/os_thread.h"

#define CTRDG_TASK_STACK_SIZE 0x400
#define CTRDG_TASK_PRIORITY 20

typedef struct CTRDGiTaskWork {
    OSThread thread;        // 0x00
    void *task;             // 0xc0 task the thread is running, or NULL
    u8 busyQueue[0x24];     // 0xc4
} CTRDGiTaskWork;

extern CTRDGiTaskWork *G_023c14e8;
extern u8 G_023c14ec[0x24];                 // queue of threads waiting for a task slot
extern u8 G_023c1910[];                     // top of the task thread's stack

int InvokeSystemCallback(void *queue);      // clears a 0x24-byte wait queue
void FUN_02332c74(void *arg);               // the task thread

// Starts the Game Pak task thread on work, once.
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c14e8 == NULL) {
        G_023c14e8 = work;
        InvokeSystemCallback(work->busyQueue);
        InvokeSystemCallback(G_023c14ec);
        work->task = NULL;
        OS_CreateThread(&work->thread, FUN_02332c74, work, G_023c1910, CTRDG_TASK_STACK_SIZE, CTRDG_TASK_PRIORITY);
        OS_WakeupThreadDirect(&work->thread);
    }
    OS_RestoreInterrupts(enabled);
}
