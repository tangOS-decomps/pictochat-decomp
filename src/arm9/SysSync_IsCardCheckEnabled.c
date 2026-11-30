#pragma thumb on
#include "include/sys_sync.h"

int SysSync_IsCardCheckEnabled(void)
{
    return (SYSSYNC_SHARED->flags & 0x200) != 0;
}
