// flags: -O4,s -noThumb

#include "include/nitro/os/mutex.h"

void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.head = mutex->queue.tail = 0;
    mutex->thread = 0;
    mutex->count = 0;
}
