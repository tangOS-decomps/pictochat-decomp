// decomp: module=unk_autoload_0 addr=0x02339138 name=PMi_CommonCallback
// PXI receive callback for PM: decodes the ARM7's reply and finishes the
// request in flight.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_CommonCallback(int tag, u32 data, BOOL err)
{
    u16 command = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        // The FIFO was full: report busy for the commands the caller may retry.
        switch (command) {
        case PM_PXI_COMMAND_UTILITY:
        case PM_PXI_COMMAND_SLEEP_START:
            result = PM_RESULT_BUSY;
            break;
        default:
            result = PM_RESULT_ERROR;
            break;
        }
        PMi_CallCallbackAndUnlock(result);
        return;
    }

    switch (command) {
    case PM_PXI_COMMAND_UTILITY:
        if (G_023c3564.buffer != NULL) {
            *G_023c3564.buffer = result;
        }
        result = PM_RESULT_SUCCESS;
        break;
    case PM_PXI_COMMAND_SYNC:
        result = PM_RESULT_SUCCESS;
        break;
    case PM_PXI_COMMAND_SLEEP_START:
        break;
    case PM_PXI_COMMAND_SLEEP_END:
        G_023c3564.sleepEnd = TRUE;
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}
