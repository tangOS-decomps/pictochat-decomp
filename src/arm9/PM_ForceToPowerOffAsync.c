// decomp: module=unk_autoload_0 addr=0x02339394 name=PM_ForceToPowerOffAsync
// Asks the ARM7 to cut power. The LCDs are brought up first so the
// shutdown sequence starts from a known state.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg)
{
    PMi_PrepareForPowerOff();
    return PM_SendUtilityCommandAsync(PM_UTIL_FORCE_POWER_OFF, 0, NULL, callback, arg);
}
