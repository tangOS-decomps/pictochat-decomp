#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/pxi/fifo.h"

void SysSync_SendCommand(u32 command)
{
    PXI_SendWordByFifo(2, command, 0);
}
