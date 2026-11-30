// decomp: module=unk_autoload_0 addr=0x02337d84 name=SNDi_InitPXI
// Hooks the sound PXI channel and waits for the ARM7 side to register its
// own callback.

#include "include/snd_command.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/system.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

void SNDi_InitPXI(void)
{
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_SOUND, SNDi_PxiFifoCallback);

    if (SNDi_IsCommandAvailable() && !PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7)) {
        do {
            OS_SpinWaitSysCycles(50);
        } while (!PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7));
    }
}

