// decomp: module=unk_autoload_0 addr=0x0232d294 name=SysSync_ClearFlags
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/os/spinlock.h"

void SysSync_ClearFlags(u32 mask)
{
    SysSyncFlags *sync = SYSSYNC_FLAGS;
    u16 ime = REG_IME;
    REG_IME = 0;
    OS_LockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    sync->flags &= ~mask;
    OS_UnLockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    (void)REG_IME;
    REG_IME = ime;
}
