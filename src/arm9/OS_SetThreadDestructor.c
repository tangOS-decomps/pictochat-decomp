// decomp: module=unk_autoload_0 addr=0x023310d4 name=OS_SetThreadDestructor
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *))
{
    thread->destructor = destructor;
}
