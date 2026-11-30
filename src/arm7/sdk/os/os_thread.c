// flags: -O4,s -noThumb
#include "include/nitro/os/thread.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/system.h"
#include "include/os_arena.h"
#include "include/os_wram_arm7.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/alarm.h"

// Priority-ordered insert into a thread queue: walks from the head while the
// listed thread's priority is not greater than the new one's, bailing out if
// the thread is already linked, then splices before the stopping point (or
// onto the tail when the walk ran off the end).

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *p;
    OSThread *link;

    p = queue->head;
    while (p != NULL && p->priority <= thread->priority) {
        if (p == thread) {
            return;
        }
        p = p->link.next;
    }

    if (p == NULL) {
        link = queue->tail;
        if (link == NULL) {
            queue->head = thread;
        } else {
            link->link.next = thread;
        }
        thread->link.prev = link;
        thread->link.next = NULL;
        queue->tail = thread;
    } else {
        link = p->link.prev;
        if (link == NULL) {
            queue->head = thread;
        } else {
            link->link.next = thread;
        }
        thread->link.prev = link;
        thread->link.next = p;
        p->link.prev = thread;
    }
}

// Unlinks `thread` from a thread queue by walking the chain from the head.
// Returns the thread that was removed, or NULL when it was not on this queue.

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *node = queue->head;

    while (node != NULL) {
        OSThread *next = node->link.next;
        if (node == thread) {
            OSThread *prev = node->link.prev;
            if (queue->head == node) {
                queue->head = next;
            } else {
                prev->link.next = next;
            }
            if (queue->tail == node) {
                queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            break;
        }
        node = next;
    }
    return node;
}

// Pops the first mutex off a thread's held-mutex list.

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *mutex = queue->head;
    OSMutex *next;
    if (mutex != 0) {
        next = mutex->link.next;
        queue->head = next;
        if (next != 0)
            next->link.prev = 0;
        else
            queue->tail = 0;
    }
    return mutex;
}

// Inserts `thread` into the all-threads list (OSi_ThreadInfo.list), keeping
// it sorted by priority in ascending order (the new thread lands after every
// strictly smaller value).

void OSi_InsertThreadToList(OSThread *thread)
{
    OSThread *cur;
    OSThread *prev = NULL;
    OSThread *head = OSi_ThreadInfo.list;

    for (cur = head; cur != NULL && cur->priority < thread->priority; cur = cur->next) {
        prev = cur;
    }

    if (prev == NULL) {
        thread->next = head;
        OSi_ThreadInfo.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}

// Unlinks a thread from the global thread list (OSi_ThreadInfo.list).

void OSi_RemoveThreadFromList(OSThread *thread)
{
    OSThread *t = G_03804f68.threadInfo.list;
    OSThread *prev = 0;
    while (t != 0 && t != thread) {
        prev = t;
        t = t->next;
    }
    if (prev == 0)
        G_03804f68.threadInfo.list = thread->next;
    else
        prev->next = thread->next;
}

// Scheduler reschedule point. Bails out while OSi_RescheduleCount is held;
// inside an IRQ (irqDepth set, or OS_GetProcMode() == OS_PROCMODE_IRQ) it only
// latches isNeedRescheduling and leaves. Otherwise it picks the next runnable
// thread, and if that differs from the current one and the current one is
// either terminated or successfully saved by OS_SaveContext, runs the two
// switch hooks (system, then user), makes `next` current and resumes it via
// OS_LoadContext.
//
// OSi_ThreadInfo is reached twice: through the os_thread.c block for the
// irqDepth read and the final store, and through its own symbol (G_03804f84)
// for the flag and the user hook; that second pool word is in the ROM.
//
// NOTE: verify with --size 0xd4, not 0xcc - the stated bound excludes this
// function's own two trailing pool words.

void OSi_RescheduleThread(void)
{
    OSThreadInfo *info;
    OSThread *next;
    OSThread *cur;
    OSSwitchThreadCallback hook;

    if (OSi_RescheduleCount != 0) {
        return;
    }

    info = &G_03804f84;
    if (OSi_ThreadInfo.irqDepth != 0 || OS_GetProcMode() == OS_PROCMODE_IRQ) {
        info->isNeedRescheduling = TRUE;
        return;
    }

    cur = *OSi_CurrentThreadPtr;
    next = OSi_SelectThread();
    if (cur == next || next == NULL) {
        return;
    }

    if (cur->state != OS_THREAD_STATE_TERMINATED) {
        if (OS_SaveContext(&cur->context) != 0) {
            return;
        }
    }

    hook = OSi_SystemCallbackInSwitchThread;
    if (hook != NULL) {
        hook(cur, next);
    }
    hook = info->switchCallback;
    if (hook != NULL) {
        hook(cur, next);
    }

    OSi_ThreadInfo.current = next;
    OS_LoadContext(&next->context);
}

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

// Ends the calling thread with interrupts left disabled.

void OS_ExitThread(void)
{
    (void)OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(G_03804f68.threadInfo.current, 0);
}

// With a destructor stack set up, restarts the thread on that stack inside OSi_ExitThread
// (irqs masked in the saved cpsr). Without one it calls OSi_ExitThread directly.

void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg)
{
    if (OSi_StackForDestructor != 0) {
        OS_InitContext(&thread->context, FUN_037fcc54, OSi_StackForDestructor);
        thread->context.r[0] = (unsigned int)arg;
        thread->context.cpsr |= 0x80;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(&thread->context);
    } else {
        OSi_ExitThread(arg);
    }
}

// Runs the current thread's destructor once, then tears the thread down.

void OSi_ExitThread(void *arg)
{
    OSThread *thread = *G_03804f68.currentThreadPtr;
    void (*destructor)(void *) = thread->destructor;
    if (destructor != 0) {
        thread->destructor = 0;
        destructor(arg);
        (void)OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

// Unlinks the current thread from every list and wait queue, marks it terminated,
// wakes its joiners and switches away for good.

void OSi_ExitThread_Destroy(void)
{
    OSThread *thread = *G_03804f68.currentThreadPtr;
    int e;

    (void)OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    if (thread->queue != 0)
        (void)OSi_RemoveSpecifiedLinkFromQueue(thread->queue, thread);
    OSi_RemoveThreadFromList(thread);
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueue);
    (void)OS_EnableScheduler();
    e = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(e);
    OS_Terminate();
}

void OS_SleepThread(OSThreadQueue *queue)
{
    u32 state = OS_DisableInterrupts();
    OSThread *cur = *OSi_CurrentThreadPtr;
    if (queue != NULL) {
        cur->queue = queue;
        OSi_InsertLinkToQueue(queue, cur);
    }
    cur->state = OS_THREAD_STATE_WAITING;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}

void OS_WakeupThread(OSThreadQueue *queue)
{
    unsigned int enable = OS_DisableInterrupts();

    if (queue->head) {
        while (queue->head) {
            /* Unlink the head thread from the queue. */
            OSThread *thread = queue->head;
            if (thread) {
                OSThread *next = thread->link.next;
                queue->head = next;
                if (next) {
                    next->link.prev = 0;
                } else {
                    queue->tail = 0;
                    thread->queue = 0;
                }
            }
            thread->state = OS_THREAD_STATE_READY;
            thread->queue = 0;
            thread->link.next = 0;
            thread->link.prev = 0;
        }
        queue->tail = 0;
        queue->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enable);
}

void OS_WakeupThreadDirect(OSThread *thread)
{
    int state = OS_DisableInterrupts();
    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}

// The thread list is sorted by priority, so the first READY thread on it is
// the one to run next (NULL if none is ready).
OSThread *OSi_SelectThread(void)
{
    OSThread *t;

    for (t = OSi_ThreadInfo.list; t != NULL && t->state != OS_THREAD_STATE_READY; t = t->next) {
    }
    return t;
}

// Moves a thread to its new place in the priority-sorted thread list and reschedules.
// Fails for the idle thread and for threads not on the list.

int OS_SetThreadPriority(OSThread *thread, unsigned int prio)
{
    OSThread *t = G_03804f68.threadInfo.list;
    OSThread *prev = 0;
    int e = OS_DisableInterrupts();

    while (t != 0 && t != thread) {
        prev = t;
        t = t->next;
    }
    if (t == 0 || t == &G_03804f68.idleThread) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    if (t->priority != prio) {
        if (prev == 0)
            G_03804f68.threadInfo.list = thread->next;
        else
            prev->next = thread->next;
        thread->priority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(e);
    return 1;
}

// Sleeps the current thread for msec milliseconds on a one-shot alarm.

void OS_Sleep(u32 msec)
{
    OSAlarm alarm;
    OSThread *volatile thread;
    u32 e;

    OS_CreateAlarm(&alarm);
    thread = *OSi_CurrentThreadPtr;
    e = OS_DisableInterrupts();
    thread->alarmForSleep = &alarm;
    OS_SetAlarm(&alarm, ((OSTick)33514 * msec) / 64, FUN_037fcf74, (void *)&thread);
    while (thread != NULL)
        OS_SleepThread(NULL);
    OS_RestoreInterrupts(e);
}

// Alarm handler for OS_Sleep: clears the sleeper's pointer and wakes it.

void OSi_SleepAlarmCallback(void *arg)
{
    OSThread **pthread = (OSThread **)arg;
    OSThread *thread = *pthread;
    *pthread = 0;
    thread->alarmForSleep = 0;
    FUN_037fcde0(thread);
}

// Installs `callback` as OSi_ThreadInfo.switchCallback under the usual
// interrupt-off critical section and hands back whatever was there before.
// The interrupt state from OS_DisableInterrupts rides in r0 untouched all the way to
// OS_RestoreInterrupts, which keeps r0 out of the temp pool and pushes the argument
// and the saved old value into r5/r4.

OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback)
{
    u32 state = OS_DisableInterrupts();
    OSSwitchThreadCallback old = OSi_ThreadInfo.switchCallback;

    OSi_ThreadInfo.switchCallback = callback;
    OS_RestoreInterrupts(state);
    return old;
}
