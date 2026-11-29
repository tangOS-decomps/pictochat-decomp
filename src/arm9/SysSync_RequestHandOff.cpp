//cpp
// decomp: module=unk_autoload_0 addr=0x0232d250 name=SysSync_RequestHandOff
#pragma thumb on
#include "include/sys_sync.h"

// Bit 0x80 makes SysSync_Update run the onHandOff callback when it finishes.
extern "C" void SysSync_RequestHandOff(void)
{
    SysSync_SetFlags(0x80000080);
}
