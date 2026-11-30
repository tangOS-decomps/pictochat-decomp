// decomp: module=unk_autoload_0 addr=0x02339298 name=PM_SendUtilityCommand
// Synchronous PM_SendUtilityCommandAsync.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_SendUtilityCommand(u32 number, u16 parameter, u16 *retValue)
{
    u32 commandResult;
    u32 sendResult = PM_SendUtilityCommandAsync(number, parameter, retValue, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
