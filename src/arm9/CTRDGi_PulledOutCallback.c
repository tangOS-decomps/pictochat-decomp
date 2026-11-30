// decomp: module=unk_autoload_0 addr=0x02332bb0 name=CTRDGi_PulledOutCallback
#include "include/ctrdg_pxi.h"
#include "include/nitro/os/system.h"
#include "include/nitro/ctrdg/ctrdg.h"

// PXI handler for Game Pak pull-out reports.
void CTRDGi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_PULLED_OUT) {
        if (!CTRDGi_Statics.isPulledOut) {
            BOOL terminate = FALSE;

            if (CTRDGi_Statics.callback != NULL)
                terminate = CTRDGi_Statics.callback();
            if (terminate)
                CTRDG_TerminateForPulledOut();
            CTRDGi_Statics.isPulledOut = TRUE;
        }
    } else {
        OSi_TerminateAfterExitHook();
    }
}
