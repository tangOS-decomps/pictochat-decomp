#ifndef NITRO_OS_THREAD_H
#define NITRO_OS_THREAD_H

// NitroSDK os_thread: threads, the scheduler and thread queues.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableScheduler(void);
u32 OS_EnableScheduler(void);
void OS_InitThread(void);
OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback);
void OS_Sleep(u32 msec);
void OS_SleepThread(OSThreadQueue *queue);
void OS_WakeupThread(OSThreadQueue *queue);
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
void OSi_ExitThread(void *arg);
void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg);
void OSi_ExitThread_Destroy(void);
void OSi_IdleThreadProc(void *arg);
void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread);
void OSi_InsertThreadToList(OSThread *thread);
OSThread *OSi_SelectThread(void);
s32 OSi_GetUnusedThreadId(void);
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
void OSi_RemoveThreadFromList(OSThread *thread);
void OSi_RescheduleThread(void);

OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);
void OS_ExitThread(void);
void OS_WakeupThreadDirect(OSThread *thread);
void OS_RescheduleThread(void);
void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *));
OSThread *OS_SelectThread(void);
int OS_SetThreadPriority(OSThread *thread, u32 prio);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_THREAD_H
