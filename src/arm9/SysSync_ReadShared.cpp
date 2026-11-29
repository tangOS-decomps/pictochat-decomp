//cpp
// decomp: module=unk_autoload_0 addr=0x0232d398 name=SysSync_ReadShared
#pragma thumb on
#include "include/sys_sync.h"

extern "C" void SysSync_ReadShared(void)
{
    // The ARM7 may be writing these; each is read twice and the second read kept.
    (void)SYSSYNC_SHARED->state;
    sysSyncLocal.state = SYSSYNC_SHARED->state;
    (void)SYSSYNC_SHARED->unk_24;
    sysSyncLocal.unk_0c = SYSSYNC_SHARED->unk_24;
    if (SYSSYNC_SHARED->flags != sysSyncLocal.flags) {
        (void)SYSSYNC_SHARED->flags;
        sysSyncLocal.flags = SYSSYNC_SHARED->flags;
    }
}
