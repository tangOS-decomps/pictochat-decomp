// flags: -O4,p
#include "include/os_irq.h"
#include "include/game_common.h"
#include "include/nitro/os/alarm.h"
#include "include/boot.h"
#include "include/nds/types.h"
#include "include/nitro/spi/pm.h"
#include "include/system_state.h"
#include "include/owner_info.h"

/* Tells OS_WaitIrq the V-blank interrupt happened. */
void Boot_VBlankIntr(void)
{
    OS_IRQ_CHECK_FLAG |= 1;
}

void Boot_WaitAndApplyScreenSettings(void *arg)
{
    vu32 *flags = (vu32 *)0x02FFF890;

    if ((*flags & 0x18000) == 0x18000) {
        if (*(u8 *)0x02FFF879 != 0) {
            Boot_ApplyScreenSettingsStep(0, (void *)0);
        } else {
            Boot_ApplyScreenSettingsStep(0, (void *)1);
        }
        return;
    }
    OS_CancelAlarm(&G_0236a1a8);
    OS_SetAlarm(&G_0236a1a8, 0x20B, Boot_WaitAndApplyScreenSettings, NULL);
}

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

void Boot_RetryScreenSettingsStep(void *arg)
{
    Boot_ApplyScreenSettingsStep(0, arg);
}
