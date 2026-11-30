// decomp: module=unk_autoload_0 addr=0x02330fd0 name=OS_SelectThread
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// The highest-priority thread that is ready to run.
OSThread *OS_SelectThread(void)
{
    OSThread *t = OSi_ThreadInfo.list;

    while (t != NULL && t->state != OS_THREAD_STATE_READY)
        t = t->next;
    return t;
}
