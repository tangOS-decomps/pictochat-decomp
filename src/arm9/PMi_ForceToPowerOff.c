// decomp: module=unk_autoload_0 addr=0x023393b0 name=PMi_ForceToPowerOff
// One synchronous power-off attempt. The wait has to pump the PXI FIFO
// even with interrupts masked, so swap in that wait method for the call.

#include "include/pm.h"

#pragma thumb on

u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg);

u32 PMi_ForceToPowerOff(void)
{
    u32 commandResult;
    u32 sendResult = PM_ForceToPowerOffAsync(PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180 = PMi_ForceWaitBusy;
        G_0236a180();
        G_0236a180 = PMi_WaitBusy;
        return commandResult;
    }
    return sendResult;
}
