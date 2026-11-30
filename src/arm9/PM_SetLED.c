// decomp: module=unk_autoload_0 addr=0x023392f8 name=PM_SetLED
// Synchronous PM_SetLEDAsync.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_SetLED(PMLEDStatus status)
{
    u32 commandResult;
    u32 sendResult = PM_SetLEDAsync(status, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
