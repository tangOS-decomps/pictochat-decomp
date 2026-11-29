//cpp
// decomp: module=unk_autoload_0 addr=0x0232d238 name=SysSync_RequestFinish
#pragma thumb on
#include "include/sys_sync.h"

// Raises the flag that state 8 of SysSync_Update waits for, unless flag 8 is
// already up.
extern "C" void SysSync_RequestFinish(void)
{
    if (!(SYSSYNC_SHARED->flags & 8))
        SysSync_SetFlags(0x08000000);
}
