// decomp: module=unk_autoload_0 addr=0x0232d388 name=SysSync_SendCommand
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/pxi/fifo.h"

void SysSync_SendCommand(u32 command)
{
    PXI_SendWordByFifo(2, command, 0);
}
