// decomp: module=unk_autoload_0 addr=0x02339780 name=PM_SetLCDPower
// Public LCD power switch: anything but ON means OFF; leaves the LED alone.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

#define PM_LCD_POWER_OFF 0
#define PM_LCD_POWER_ON  1

BOOL PM_SetLCDPower(u32 sw)
{
    if (sw != PM_LCD_POWER_ON) {
        sw = PM_LCD_POWER_OFF;
    }
    return PMi_SetLCDPower(sw, PM_LED_NONE, FALSE, TRUE);
}
