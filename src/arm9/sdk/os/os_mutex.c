// flags: -O4,p
#include "include/os_thread.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.head = mutex->queue.tail = NULL;
    mutex->thread = NULL;
    mutex->count = 0;
}

// Takes the mutex, sleeping while another thread holds it; the owner may
// take it again (the count nests).
void OS_LockMutex(OSMutex *mutex)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = OS_GetCurrentThread();

    for (;;) {
        OSThread *ownerThread = mutex->thread;

        if (ownerThread == NULL) {
            mutex->thread = currentThread;
            mutex->count++;
            OSi_EnqueueTail(currentThread, mutex);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            OS_SleepThread(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }

    (void)OS_RestoreInterrupts(enabled);
}

void OS_UnlockMutex(OSMutex *mutex)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = OS_GetCurrentThread();

    if (mutex->thread == currentThread && --mutex->count == 0) {
        OSi_DequeueItem(currentThread, mutex);
        mutex->thread = NULL;
        OS_WakeupThread(&mutex->queue);
    }

    (void)OS_RestoreInterrupts(enabled);
}

// Releases every mutex the thread still holds (it is exiting).
void OSi_UnlockAllMutex(OSThread *thread)
{
    OSMutex *mutex;

    while (thread->mutexQueue.head) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = NULL;
        OS_WakeupThread(&mutex->queue);
    }
}

// Appends the mutex to the thread's held-mutex queue.
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex)
{
    OSMutex *prev = thread->mutexQueue.tail;

    if (prev == NULL)
        thread->mutexQueue.head = mutex;
    else
        prev->link.next = mutex;

    mutex->link.prev = prev;
    mutex->link.next = NULL;
    thread->mutexQueue.tail = mutex;
}

// Unlinks the mutex from the thread's held-mutex queue.
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next = mutex->link.next;
    OSMutex *prev = mutex->link.prev;

    if (next == NULL)
        thread->mutexQueue.tail = prev;
    else
        next->link.prev = prev;

    if (prev == NULL)
        thread->mutexQueue.head = next;
    else
        prev->link.next = next;
}
