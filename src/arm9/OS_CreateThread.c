// decomp: module=unk_autoload_0 addr=0x02330da0 name=OS_CreateThread
#include "include/os_thread.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// stack is the high end; the thread starts in func(arg) and falls into
// OS_ExitThread when func returns.
void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio)
{
    u32 enabled = OS_DisableInterrupts();
    s32 id = OSi_GetUnusedThreadId();

    thread->priority = prio;
    thread->id = (u32)id;
    thread->state = OS_THREAD_STATE_WAITING;
    thread->profiler = NULL;
    OSi_InsertThreadToList(thread);

    thread->stackBottom = stack;
    thread->stackTop = (void *)((u32)stack - stackSize);
    thread->stackWarningOffset = 0;
    *(u32 *)((u32)thread->stackBottom - sizeof(u32) * 2) = OSi_STACK_CHECKNUM_BOTTOM;
    *(u32 *)thread->stackTop = OSi_STACK_CHECKNUM_TOP;

    thread->joinQueue.head = thread->joinQueue.tail = NULL;

    OS_InitContext(&thread->context, func, (void *)((u32)stack - sizeof(u32) * 2));
    thread->context.r[0] = (u32)arg;
    thread->context.lr = (u32)OS_ExitThread;
    MIi_CpuClear32(0, (void *)((u32)stack - stackSize + sizeof(u32)), stackSize - sizeof(u32) * 3);

    thread->mutex = NULL;
    thread->mutexQueue.head = NULL;
    thread->mutexQueue.tail = NULL;
    OS_SetThreadDestructor(thread, NULL);

    thread->queue = NULL;
    thread->link.prev = thread->link.next = NULL;
    MIi_CpuClear32(0, thread->specific, sizeof(thread->specific));
    thread->alarmForSleep = NULL;

    (void)OS_RestoreInterrupts(enabled);
}
