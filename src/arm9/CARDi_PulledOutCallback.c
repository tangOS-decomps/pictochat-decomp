// decomp: module=unk_autoload_0 addr=0x02332698 name=CARDi_PulledOutCallback
#include "include/card_pullout.h"
#include "include/nitro/os/system.h"
#include "include/nitro/card/card.h"

// PXI handler for the pull-out channel.
void CARDi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u32 command = data & CARD_PXI_COMMAND_MASK;

    if (command == CARD_PXI_COMMAND_PULLED_OUT) {
        if (!CARDi_PullOut.isPulledOut) {
            int terminate = TRUE;

            CARDi_PullOut.isPulledOut = TRUE;
            CARDi_NotifyEvent(CARD_EVENT_PULLEDOUT, NULL);
            if (CARDi_PullOut.callback != NULL)
                terminate = CARDi_PullOut.callback();
            if (terminate)
                CARD_TerminateForPulledOut();
        }
    } else if (command == CARD_PXI_COMMAND_RESET_SLOT) {
        CARDi_PullOut.slotResetCount++;
        CARDi_PullOut.isPulledOut = FALSE;
        CARDi_NotifyEvent(CARD_EVENT_SLOTRESET, NULL);
    } else {
        OSi_TerminateAfterExitHook();
    }
}
