#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/os/systemCall.h"

void SysSync_WaitAndLoadUserInfo(void)
{
    if (!(SYSSYNC_SHARED->flags & 0x4000)) {
        do {
            SVC_WaitByLoop(0x1000);
        } while (!(SYSSYNC_SHARED->flags & 0x4000));
    }
    SysSync_LoadUserInfo();
    SysSync_SetFlags(0x8000);
}
