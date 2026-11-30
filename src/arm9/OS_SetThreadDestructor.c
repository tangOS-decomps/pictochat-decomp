#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *))
{
    thread->destructor = destructor;
}
