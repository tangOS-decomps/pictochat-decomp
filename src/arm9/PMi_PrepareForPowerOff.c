// decomp: module=unk_autoload_0 addr=0x023398b0 name=PMi_PrepareForPowerOff
// Before forcing power-off, make sure the LCDs are powered (with the
// backlights dark) so the ARM7's shutdown sequence sees a known state.

#include "include/pm.h"
#include "include/nitro/os/system.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

#define PM_LCD_POWER_ON 1

void PMi_PrepareForPowerOff(void)
{
    OS_SpinWaitSysCycles(0x360000);

    if (PM_GetLCDPower() == TRUE) {
        return;
    }

    while (PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_RESULT_SUCCESS) {
    }
    // Powering up can be refused for a few frames after power-down.
    while (!PM_SetLCDPower(PM_LCD_POWER_ON)) {
        OS_SpinWaitSysCycles(5);
    }
}
