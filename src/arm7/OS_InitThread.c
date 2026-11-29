// decomp: module=arm7 addr=0x022c4efc name=OS_InitThread
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"


extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];
extern void OS_SetSwitchThreadCallback(void *callback);
extern void FUN_022c5038(OSThread *thread, void (*func)(void *), void *arg, void *stack, unsigned int stackSize, unsigned int prio);
extern void FUN_037fcfc0(void *arg);

void OS_InitThread(void)
{
    unsigned int stackLo;

    if (G_03804f68.isThreadInitialized)
        return;
    G_03804f68.isThreadInitialized = 1;

    G_03804f68.currentThreadPtr = &G_03804f68.threadInfo.current;

    G_03804f68.launcherThread.priority = 0x10;
    G_03804f68.launcherThread.id = 0;
    G_03804f68.launcherThread.state = OS_THREAD_STATE_READY;
    G_03804f68.launcherThread.next = 0;
    G_03804f68.launcherThread.profiler = 0;

    G_03804f68.threadInfo.list = &G_03804f68.launcherThread;
    G_03804f68.threadInfo.current = &G_03804f68.launcherThread;

    if ((int)SDK_SYS_STACKSIZE <= 0)
        stackLo = 0x037f8000 - (unsigned int)SDK_SYS_STACKSIZE;
    else
        stackLo = (0x0380ff80 - (unsigned int)SDK_IRQ_STACKSIZE) - (unsigned int)SDK_SYS_STACKSIZE;

    G_03804f68.launcherThread.stackBottom = 0x0380ff80 - (unsigned int)SDK_IRQ_STACKSIZE;
    G_03804f68.launcherThread.stackTop = stackLo;
    G_03804f68.launcherThread.stackWarningOffset = 0;

    *(unsigned int *)(G_03804f68.launcherThread.stackBottom - 8) = OSi_STACK_CHECKNUM_BOTTOM;
    *(unsigned int *)G_03804f68.launcherThread.stackTop = OSi_STACK_CHECKNUM_TOP;

    G_03804f68.launcherThread.joinQueue.tail = 0;
    G_03804f68.launcherThread.joinQueue.head = 0;

    G_03804f68.threadInfo.isNeedRescheduling = 0;
    G_03804f68.threadInfo.irqDepth = 0;
    *(OSThreadInfo **)0x02ffffa4 = &G_03804f68.threadInfo;

    OS_SetSwitchThreadCallback(0);

    FUN_022c5038(&G_03804f68.idleThread, FUN_037fcfc0, 0,
                 G_03804f94 + sizeof(G_03804f94), sizeof(G_03804f94), 0x1f);
    G_03804f68.idleThread.priority = 0x20;
    G_03804f68.idleThread.state = OS_THREAD_STATE_READY;
}
