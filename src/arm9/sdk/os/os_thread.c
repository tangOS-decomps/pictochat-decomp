// flags: -O4,p
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/system.h"
#include "include/os_arena.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/game_common.h"

s32 OSi_GetUnusedThreadId(void)
{
    return ++OSi_ThreadIdCount;
}

// Puts the thread into the queue behind every thread of equal or higher
// priority (lower number); does nothing if it is already there.
void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *next = queue->head;

    while (next != NULL && next->priority <= thread->priority) {
        if (next == thread)
            return;
        next = next->link.next;
    }

    if (next == NULL) {
        OSThread *prev = queue->tail;
        if (prev == NULL)
            queue->head = thread;
        else
            prev->link.next = thread;
        thread->link.prev = prev;
        thread->link.next = NULL;
        queue->tail = thread;
    } else {
        OSThread *prev = next->link.prev;
        if (prev == NULL)
            queue->head = thread;
        else
            prev->link.next = thread;
        thread->link.prev = prev;
        thread->link.next = next;
        next->link.prev = thread;
    }
}

// Pops the first thread off the queue; NULL if the queue is empty.
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue)
{
    OSThread *t = queue->head;

    if (t != NULL) {
        OSThread *next = t->link.next;
        queue->head = next;
        if (next != NULL) {
            next->link.prev = NULL;
        } else {
            queue->tail = NULL;
            t->queue = NULL;
        }
    }
    return t;
}

// Takes the given thread out of the queue; returns it, or NULL if it was
// not queued there.
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *t = queue->head;
    OSThread *next;
    OSThread *prev;

    while (t != NULL) {
        next = t->link.next;
        if (t == thread) {
            prev = t->link.prev;

            if (queue->head == t)
                queue->head = next;
            else
                prev->link.next = next;

            if (queue->tail == t)
                queue->tail = prev;
            else
                next->link.prev = prev;
            break;
        }
        t = next;
    }
    return t;
}

// Pops the first mutex off a thread's held-mutex queue; NULL if empty.
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *mutex = queue->head;

    if (mutex != NULL) {
        OSMutex *next = mutex->link.next;
        queue->head = next;
        if (next != NULL)
            next->link.prev = NULL;
        else
            queue->tail = NULL;
    }
    return mutex;
}

// Links the thread into the all-threads list, after every thread of
// equal or higher priority.
void OSi_InsertThreadToList(OSThread *thread)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;

    while (t != NULL && t->priority < thread->priority) {
        pre = t;
        t = t->next;
    }

    if (pre == NULL) {
        thread->next = OSi_ThreadInfo.list;
        OSi_ThreadInfo.list = thread;
    } else {
        thread->next = pre->next;
        pre->next = thread;
    }
}

void OSi_RemoveThreadFromList(OSThread *thread)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;

    while (t != NULL && t != thread) {
        pre = t;
        t = t->next;
    }

    if (pre == NULL)
        OSi_ThreadInfo.list = thread->next;
    else
        pre->next = thread->next;
}

// Switches to the highest-priority ready thread, or flags the switch for
// later when called from an interrupt.
void OSi_RescheduleThread(void)
{
    if (OSi_RescheduleCount == 0) {
        OSThreadInfo *info = &OSi_ThreadInfo;

        if (OSi_ThreadInfo.irqDepth != 0 || ARMProcessorMode() == OS_PROCMODE_IRQ) {
            info->isNeedRescheduling = TRUE;
        } else {
            OSThread *currentThread = *OSi_CurrentThreadPtr;
            OSThread *nextThread = OS_SelectThread();

            if (currentThread == nextThread || nextThread == NULL)
                return;

            if (currentThread->state != OS_THREAD_STATE_TERMINATED && OS_SaveContext(&currentThread->context))
                return;

            if (OSi_SystemCallbackInSwitchThread)
                OSi_SystemCallbackInSwitchThread(currentThread, nextThread);
            if (info->switchCallback)
                info->switchCallback(currentThread, nextThread);

            OSi_ThreadInfo.current = nextThread;
            OS_LoadContext(&nextThread->context);
        }
    }
}

// Linker-defined values (os_arena.h): the system stack size (0 here, meaning
// "the rest of DTCM"), the IRQ stack size and the start of the free DTCM arena.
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

void OS_ExitThread(void)
{
    (void)OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(OSi_ThreadInfo.current, NULL);
}

// Ends the thread. With a destructor stack set up, the thread is restarted
// on that stack inside OSi_ExitThread so its destructor can run there.
void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg)
{
    if (OSi_StackForDestructor) {
        OS_InitContext(&thread->context, OSi_ExitThread, OSi_StackForDestructor);
        thread->context.r[0] = (u32)arg;
        thread->context.cpsr |= HW_PSR_IRQ_DISABLE;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(&thread->context);
    } else {
        OSi_ExitThread(arg);
    }
}

void OSi_ExitThread(void *arg)
{
    OSThread *currentThread = *OSi_CurrentThreadPtr;
    void (*destructor)(void *) = currentThread->destructor;

    if (destructor) {
        currentThread->destructor = NULL;
        destructor(arg);
        (void)OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

void OSi_ExitThread_Destroy(void)
{
    OSThread *currentThread = *OSi_CurrentThreadPtr;

    (void)OS_DisableScheduler();
    OSi_UnlockAllMutex(currentThread);

    if (currentThread->queue)
        (void)OSi_RemoveSpecifiedLinkFromQueue(currentThread->queue, currentThread);
    OSi_RemoveThreadFromList(currentThread);

    currentThread->state = OS_THREAD_STATE_TERMINATED;
    OS_WakeupThread(&currentThread->joinQueue);

    (void)OS_EnableScheduler();
    OS_RescheduleThread();
    OSi_TerminateAfterExitHook();
}

void OS_SleepThread(OSThreadQueue *queue)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = *OSi_CurrentThreadPtr;

    if (queue) {
        currentThread->queue = queue;
        OSi_InsertLinkToQueue(queue, currentThread);
    }
    currentThread->state = OS_THREAD_STATE_WAITING;
    OSi_RescheduleThread();

    (void)OS_RestoreInterrupts(enabled);
}

void OS_WakeupThread(OSThreadQueue *queue)
{
    u32 enabled = OS_DisableInterrupts();

    if (queue->head) {
        while (queue->head) {
            OSThread *thread = OSi_RemoveLinkFromQueue(queue);
            thread->state = OS_THREAD_STATE_READY;
            thread->queue = NULL;
            thread->link.prev = thread->link.next = NULL;
        }
        queue->tail = NULL;
        queue->head = NULL;
        OSi_RescheduleThread();
    }

    (void)OS_RestoreInterrupts(enabled);
}

void OS_WakeupThreadDirect(OSThread *thread)
{
    u32 enabled = OS_DisableInterrupts();
    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    (void)OS_RestoreInterrupts(enabled);
}

// The highest-priority thread that is ready to run.
OSThread *OS_SelectThread(void)
{
    OSThread *t = OSi_ThreadInfo.list;

    while (t != NULL && t->state != OS_THREAD_STATE_READY)
        t = t->next;
    return t;
}

void OS_RescheduleThread(void)
{
    u32 enabled = OS_DisableInterrupts();
    OSi_RescheduleThread();
    (void)OS_RestoreInterrupts(enabled);
}

int OS_SetThreadPriority(OSThread *thread, u32 prio)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;
    u32 enabled = OS_DisableInterrupts();

    while (t != NULL && t != thread) {
        pre = t;
        t = t->next;
    }

    // Unknown threads and the idle thread keep their priority.
    if (t == NULL || t == &OSi_IdleThread) {
        (void)OS_RestoreInterrupts(enabled);
        return 0;
    }

    if (t->priority != prio) {
        if (pre == NULL)
            OSi_ThreadInfo.list = thread->next;
        else
            pre->next = thread->next;

        thread->priority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }

    (void)OS_RestoreInterrupts(enabled);
    return 1;
}

// Installs the hook called on every thread switch; returns the old one.
OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback)
{
    u32 enabled = OS_DisableInterrupts();
    OSSwitchThreadCallback prev = OSi_ThreadInfo.switchCallback;
    OSi_ThreadInfo.switchCallback = callback;
    (void)OS_RestoreInterrupts(enabled);
    return prev;
}

// Body of the idle thread: sleep until the next interrupt, forever.
void OSi_IdleThreadProc(void *arg)
{
    OS_EnableInterrupts();
    while (TRUE)
        OS_Halt();
}

// Holds off thread switches; nests. Returns the previous hold count.
u32 OS_DisableScheduler(void)
{
    u32 enabled = OS_DisableInterrupts();
    u32 count;

    if (OSi_RescheduleCount < (u32)(0 - 1)) {
        count = OSi_RescheduleCount++;
    }
    (void)OS_RestoreInterrupts(enabled);
    return count;
}

u32 OS_EnableScheduler(void)
{
    u32 enabled = OS_DisableInterrupts();
    u32 count = 0;

    if (OSi_RescheduleCount > 0) {
        count = OSi_RescheduleCount--;
    }
    (void)OS_RestoreInterrupts(enabled);
    return count;
}

void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *))
{
    thread->destructor = destructor;
}
