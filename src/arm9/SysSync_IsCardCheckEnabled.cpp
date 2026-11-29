//cpp
// decomp: module=unk_autoload_0 addr=0x0232d4b4 name=SysSync_IsCardCheckEnabled
#pragma thumb on
#include "include/sys_sync.h"

extern "C" int SysSync_IsCardCheckEnabled(void)
{
    return (SYSSYNC_SHARED->flags & 0x200) != 0;
}
