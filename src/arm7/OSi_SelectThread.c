// decomp: module=arm7 addr=0x022c537c name=OSi_SelectThread
// flags: -noThumb
#include "include/nitro/os/thread.h"

// The thread list is sorted by priority, so the first READY thread on it is
// the one to run next (NULL if none is ready).
OSThread *OSi_SelectThread(void)
{
    OSThread *t;

    for (t = OSi_ThreadInfo.list; t != NULL && t->state != OS_THREAD_STATE_READY; t = t->next) {
    }
    return t;
}
