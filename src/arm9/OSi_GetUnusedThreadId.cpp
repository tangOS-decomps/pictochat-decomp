//cpp
// decomp: module=unk_autoload_0 addr=0x02330afc name=OSi_GetUnusedThreadId
#include "include/os_thread.h"

extern "C" s32 OSi_GetUnusedThreadId(void)
{
    return ++OSi_ThreadIdCount;
}
