#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

s32 OSi_GetUnusedThreadId(void)
{
    return ++OSi_ThreadIdCount;
}
