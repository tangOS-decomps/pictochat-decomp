#pragma thumb on
#include "include/sys_sync.h"

// Raises the flag that state 8 of SysSync_Update waits for, unless flag 8 is
// already up.
void SysSync_RequestFinish(void)
{
    if (!(SYSSYNC_SHARED->flags & 8))
        SysSync_SetFlags(0x08000000);
}
