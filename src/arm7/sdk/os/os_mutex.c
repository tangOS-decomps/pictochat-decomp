// flags: -O4,s -noThumb
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.head = mutex->queue.tail = 0;
    mutex->thread = 0;
    mutex->count = 0;
}

void OS_LockMutex(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    for (;;) {
        OSThread *owner = ((volatile OSMutex *)mutex)->thread;

        if (owner == 0) {
            mutex->thread = current;
            mutex->count++;
            OSi_EnqueueTail(current, mutex);
            break;
        } else if (owner == current) {
            mutex->count++;
            break;
        } else {
            current->mutex = mutex;
            OS_SleepThread(&mutex->queue);
            current->mutex = 0;
        }
    }
    OS_RestoreInterrupts(enabled);
}

void OS_UnlockMutex(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    if (mutex->thread == current) {
        if (--mutex->count == 0) {
            OSi_DequeueItem(current, mutex);
            mutex->thread = 0;
            OS_WakeupThread(&mutex->queue);
        }
    }
    OS_RestoreInterrupts(enabled);
}

// Releases every mutex the thread still holds and wakes their waiters.

void OSi_UnlockAllMutex(OSThread *thread)
{
    OSMutex *mutex;
    while (thread->mutexQueue.head != 0) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        OS_WakeupThread(&mutex->queue);
    }
}

// Appends `mutex` to the list of mutexes `thread` holds.
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex)
{
    OSMutex *tail = thread->mutexQueue.tail;

    if (tail == NULL) {
        thread->mutexQueue.head = mutex;
    } else {
        tail->link.next = mutex;
    }
    mutex->link.prev = tail;
    mutex->link.next = NULL;
    thread->mutexQueue.tail = mutex;
}

/* Unlinks a mutex from the list of mutexes its owner thread holds. */
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next = mutex->link.next;
    OSMutex *prev = mutex->link.prev;

    if (next == 0) {
        thread->mutexQueue.tail = prev;
    } else {
        next->link.prev = prev;
    }
    if (prev == 0) {
        thread->mutexQueue.head = next;
    } else {
        prev->link.next = next;
    }
}
