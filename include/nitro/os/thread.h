#ifndef NITRO_OS_THREAD_H
#define NITRO_OS_THREAD_H

// NitroSDK os/thread: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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
OSThread * OSi_SelectThread(void);
OSThread * OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
void OSi_RemoveThreadFromList(OSThread *thread);
void OSi_RescheduleThread(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_THREAD_H
