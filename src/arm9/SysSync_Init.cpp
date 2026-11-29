//cpp
// decomp: module=unk_autoload_0 addr=0x0232d108 name=SysSync_Init
#pragma thumb on
#include "include/sys_sync.h"

#define REG_EXMEMCNT (*(vu16 *)0x04000204)

extern "C" void SysSync_Init(SysSyncCallbacks *callbacks)
{
    u32 zero;

    sysSyncLocal.unk_14 = (void *)0x027ff800;
    sysSyncLocal.shared = SYSSYNC_SHARED;
    sysSyncLocal.userInfo = (void *)0x02fffc80;
    REG_EXMEMCNT |= 0x8000;
    msl_stub_023371d8(3);
    zero = 0;  // fill source for the clear below
    SVC_FastCopy(&zero, SYSSYNC_SHARED, 0x01000000 | sizeof(SysSyncShared) / 4);
    sysSyncCallbacks = callbacks;
    SYSSYNC_SHARED->state = 2;
}
