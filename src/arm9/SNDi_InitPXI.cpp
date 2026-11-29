//cpp
// decomp: module=unk_autoload_0 addr=0x02337d84 name=SNDi_InitPXI
// Hooks the sound PXI channel and waits for the ARM7 side to register its
// own callback.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

#define PXI_FIFO_TAG_SOUND 7
#define PXI_PROC_ARM7      1

typedef void (*PXIFifoCallback)(int tag, u32 data, BOOL err);

void FUN_023382ac(int tag, PXIFifoCallback callback);
BOOL FUN_023382f8(int tag, int proc);
void OS_SpinWaitSysCycles(u32 cycles);
void SNDi_PxiFifoCallback(int tag, u32 data, BOOL err);

void SNDi_InitPXI(void)
{
    FUN_023382ac(PXI_FIFO_TAG_SOUND, SNDi_PxiFifoCallback);

    if (SNDi_IsCommandAvailable() && !FUN_023382f8(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7)) {
        do {
            OS_SpinWaitSysCycles(50);
        } while (!FUN_023382f8(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7));
    }
}

}
