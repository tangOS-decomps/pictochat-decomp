// decomp: module=unk_autoload_0 addr=0x02330868 name=OSi_CommonCallback
#include "include/game_common.h"
#include "include/nitro/os/system.h"

#define OS_PXI_COMMAND_MASK 0x7f00
#define OS_PXI_COMMAND_SHIFT 8
#define OS_PXI_COMMAND_RESET 0x10

extern vu16 G_023c07bc;
#define OSi_IsResetOccurred G_023c07bc

// PXI callback for OS commands from the ARM7.
void OSi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u16 command = (u16)((data & OS_PXI_COMMAND_MASK) >> OS_PXI_COMMAND_SHIFT);

    if (command == OS_PXI_COMMAND_RESET) {
        OSi_IsResetOccurred = TRUE;
        return;
    }
    OSi_TerminateAfterExitHook();
}
