// decomp: module=unk_autoload_0 addr=0x02337dc0 name=SNDi_RequestCommandProc
// An empty sound message asks the ARM7 to process its command queue now.

#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/snd_command.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

void SNDi_RequestCommandProc(void)
{
    int result;

    do {
        result = PXI_SendWordByFifo(PXI_FIFO_TAG_SOUND, 0, FALSE);
    } while (result < 0);
}

