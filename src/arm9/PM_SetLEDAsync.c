// decomp: module=unk_autoload_0 addr=0x023392c0 name=PM_SetLEDAsync
// Switches the power LED (on, slow blink, fast blink).

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_SetLEDAsync(PMLEDStatus status, PMCallback callback, void *arg)
{
    u32 command;

    switch (status) {
    case PM_LED_ON:
        command = PM_UTIL_LED_ON;
        break;
    case PM_LED_BLINK_LOW:
        command = PM_UTIL_LED_BLINK_LOW_SPEED;
        break;
    case PM_LED_BLINK_HIGH:
        command = PM_UTIL_LED_BLINK_HIGH_SPEED;
        break;
    default:
        command = 0;
        break;
    }

    return command ? PM_SendUtilityCommandAsync(command, 0, NULL, callback, arg) : PM_INVALID_COMMAND;
}
