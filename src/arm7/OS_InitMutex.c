// decomp: module=arm7 addr=0x022c584c name=OS_InitMutex
// flags: -O4,s -noThumb

#include "include/os_thread_arm7.h"
#include "include/nitro/os/mutex.h"

void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.head = mutex->queue.tail = 0;
    mutex->thread = 0;
    mutex->count = 0;
}
