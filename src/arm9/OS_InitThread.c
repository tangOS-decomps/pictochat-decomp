// decomp: module=unk_autoload_0 addr=0x02330cc0 name=OS_InitThread
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Linker-defined values with no symbols.txt rows; they go by their linked
// values: the system stack size (0 here, meaning "the rest of DTCM"), the
// IRQ stack size and the start of the free DTCM arena.
extern char G_00000000[];
extern char G_00001000[];
extern char G_03000080[];
#define OSi_SYS_STACKSIZE ((s32)G_00000000)
#define OSi_IRQ_STACKSIZE ((s32)G_00001000)
#define SDK_SECTION_ARENA_DTCM_START ((u32)G_03000080)

#define HW_DTCM_IRQ_STACK_END_OFFSET 0x3f80
#define OSi_IRQ_STACK_TOP (HW_DTCM + HW_DTCM_IRQ_STACK_END_OFFSET - OSi_IRQ_STACKSIZE)

#define HW_THREADINFO_MAIN (*(OSThreadInfo **)0x02ffffa0)

#define OS_THREAD_LAUNCHER_PRIORITY 0x10
#define OS_THREAD_PRIORITY_MAX 0x1f

// Turns the code already running into the launcher thread and creates the
// idle thread under it.
void OS_InitThread(void)
{
    void *stackLo;

    if (OSi_IsThreadInitialized)
        return;
    OSi_IsThreadInitialized = TRUE;

    OSi_CurrentThreadPtr = &OSi_ThreadInfo.current;

    OSi_LauncherThread.priority = OS_THREAD_LAUNCHER_PRIORITY;
    OSi_LauncherThread.id = 0;
    OSi_LauncherThread.state = OS_THREAD_STATE_READY;
    OSi_LauncherThread.next = NULL;
    OSi_LauncherThread.profiler = NULL;

    OSi_ThreadInfo.list = &OSi_LauncherThread;
    OSi_ThreadInfo.current = &OSi_LauncherThread;

    stackLo = (OSi_SYS_STACKSIZE <= 0)
        ? (void *)(SDK_SECTION_ARENA_DTCM_START - OSi_SYS_STACKSIZE)
        : (void *)(OSi_IRQ_STACK_TOP - OSi_SYS_STACKSIZE);

    OSi_LauncherThread.stackBottom = (void *)OSi_IRQ_STACK_TOP;
    OSi_LauncherThread.stackTop = stackLo;
    OSi_LauncherThread.stackWarningOffset = 0;
    *(u32 *)((u32)OSi_LauncherThread.stackBottom - sizeof(u32) * 2) = OSi_STACK_CHECKNUM_BOTTOM;
    *(u32 *)OSi_LauncherThread.stackTop = OSi_STACK_CHECKNUM_TOP;

    OSi_LauncherThread.joinQueue.head = OSi_LauncherThread.joinQueue.tail = NULL;

    OSi_ThreadInfo.isNeedRescheduling = FALSE;
    OSi_ThreadInfo.irqDepth = 0;
    HW_THREADINFO_MAIN = &OSi_ThreadInfo;

    (void)OS_SetSwitchThreadCallback(NULL);

    OS_CreateThread(&OSi_IdleThread, OSi_IdleThreadProc, NULL,
                    OSi_IdleThreadStack + sizeof(OSi_IdleThreadStack) / sizeof(u32),
                    sizeof(OSi_IdleThreadStack), OS_THREAD_PRIORITY_MAX);
    OSi_IdleThread.priority = OS_THREAD_PRIORITY_MAX + 1;
    OSi_IdleThread.state = OS_THREAD_STATE_READY;
}
