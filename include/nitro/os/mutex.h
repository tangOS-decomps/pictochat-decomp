#ifndef NITRO_OS_MUTEX_H
#define NITRO_OS_MUTEX_H

// NitroSDK os/mutex: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitMutex(OSMutex *mutex);
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(OSMutex *mutex);
OSMutex * OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);
void OSi_UnlockAllMutex(OSThread *thread);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_MUTEX_H
