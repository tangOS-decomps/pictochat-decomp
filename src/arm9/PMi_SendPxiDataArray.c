// decomp: module=unk_autoload_0 addr=0x023391a0 name=PMi_SendPxiDataArray
// Sends a multi-word PM message and waits for the ARM7's answer, starting
// over until it reports success.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_SendPxiDataArray(u32 *data, int num)
{
    volatile u32 result;
    int i;

    do {
        // As shipped this spins while PMi_Lock succeeds, so it only takes
        // the lock and never waits for a holder.
        while (PMi_Lock()) {
        }
        result = PM_RESULT_NONE;
        G_023c3564.callback = PMi_DummyCallback;
        G_023c3564.callbackArg = (void *)&result;

        for (i = 0; i < num; i++) {
            PMi_SendPxiData(data[i]);
        }
        while (result == PM_RESULT_NONE) {
        }
    } while (result != PM_RESULT_SUCCESS);
}
