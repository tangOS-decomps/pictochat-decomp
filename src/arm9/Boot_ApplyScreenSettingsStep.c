// decomp: module=unk_autoload_0 addr=0x023201fc name=Boot_ApplyScreenSettingsStep
#include "include/nds/types.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/spi/pm.h"
#include "include/system_state.h"
#include "include/boot.h"
#include "include/owner_info.h"

static inline u32 UserConfig_GetBacklight(void)
{
    return USER_INFO_FLAGS->backlightLevel;
}

extern void Boot_RetryScreenSettingsStep(void *arg);

void Boot_ApplyScreenSettingsStep(u32 result, void *arg)
{
    int step = (int)arg;
    int retry = 0;

    if (result == 0) {
        switch (step) {
        case 0:
            if (PMi_WriteRegisterAsync(4, UserConfig_GetBacklight(), Boot_ApplyScreenSettingsStep, (void *)1)) {
                retry = 1;
            }
            break;
        case 1: {
            PMLCDTarget screen = PM_LCD_ALL;
            if (System_GetState()->flagBits.userScreenOnly) {
                screen = (PMLCDTarget)USER_INFO_FLAGS->gbaScreen;
            }
            if (PM_SetBackLightAsync(screen, PM_BACKLIGHT_ON, Boot_ApplyScreenSettingsStep, (void *)2)) {
                retry = 1;
            }
            break;
        }
        case 2:
            G_0236a1a0[0] = 1;
            OS_EndAlarm();
            break;
        }
    } else {
        retry = 1;
        step--;
    }

    if (retry) {
        OS_CancelAlarm(&G_0236a1a8);
        OS_SetAlarm(&G_0236a1a8, 0x20B, Boot_RetryScreenSettingsStep, (void *)step);
    }
}
