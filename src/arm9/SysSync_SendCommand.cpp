//cpp
// decomp: module=unk_autoload_0 addr=0x0232d388 name=SysSync_SendCommand
#pragma thumb on
#include "include/sys_sync.h"

extern "C" void FUN_0233831c(int tag, u32 data, int err);   // send a word over the PXI FIFO

extern "C" void SysSync_SendCommand(u32 command)
{
    FUN_0233831c(2, command, 0);
}
