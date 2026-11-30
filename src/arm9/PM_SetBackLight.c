// Synchronous PM_SetBackLightAsync.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch sw)
{
    u32 commandResult;
    u32 sendResult = PM_SetBackLightAsync(target, sw, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
