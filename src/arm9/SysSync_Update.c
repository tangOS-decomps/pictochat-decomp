// decomp: module=unk_autoload_0 addr=0x0232d168 name=SysSync_Update
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/gx/gx.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

// Steps the start-up handshake. Returns 0 while it is still running, 2 once
// the ARM7 has signalled completion, or 3 when the hand-off callback ran.
int SysSync_Update(void)
{
    SysSyncShared *shared = SYSSYNC_SHARED;
    int result;

    SysSync_ReadShared();
    switch (shared->state) {
    case 2:
        SysSync_ApplyTouchCalibration();
        FUN_0232d36c();
        SysSync_SetFlags(0x20000000);
        shared->state = 3;
        break;
    case 3:
        shared->state = 8;
        break;
    case 6:
        if (shared->flags & 0x1000) {
            SysSync_SetFlags(0x400);
            MIi_CpuClearFast(0, (void *)0x02000000, 0x300000);
            DC_StoreAll();
            SysSync_SendCommand(8);
            shared->state = 8;
        }
        break;
    case 8: {
        vu32 *flags = &SYSSYNC_SHARED->flags;
        if (*flags & 0x08000000) {
            result = 2;
            if (*flags & 0x80) {
                sysSyncCallbacks->onHandOff();
                result = 3;
            } else {
                GX_VBlankIntr(0);
            }
            SysSync_SendCommand(9);
            SYSSYNC_SHARED->state = 3;
            Card_WaitCheckIdle();
            SysSync_ClearFlags(0xc80017c0);
            return result;
        }
        break;
    }
    }
    return 0;
}
