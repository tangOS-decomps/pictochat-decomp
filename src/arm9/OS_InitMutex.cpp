//cpp
// decomp: module=unk_autoload_0 addr=0x02331368 name=OS_InitMutex
#include "include/os_thread.h"

extern "C" void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.head = mutex->queue.tail = NULL;
    mutex->thread = NULL;
    mutex->count = 0;
}
