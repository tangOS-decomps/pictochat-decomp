// decomp: module=unk_autoload_0 addr=0x023201fc name=Boot_ApplyScreenSettingsStep
#include "include/nds/types.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/spi/pm.h"

typedef struct {
    u16 language : 3;
    u16 gbaScreen : 1;
    u16 backlight : 2;
    u16 unk_6 : 10;
} UserConfig;

typedef struct {
    u32 unk_0 : 4;
    u32 unk_4 : 1;
    u32 unk_5 : 27;
} UnkStatus;

#define USER_CONFIG ((UserConfig *)0x02FFFCE4)

static inline u32 UserConfig_GetBacklight(void)
{
    return USER_CONFIG->backlight;
}

extern UnkStatus *System_GetState(void);
extern void Boot_RetryScreenSettingsStep(void *arg);

extern OSAlarm G_0236a1a8;
extern u32 G_0236a1a0[];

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
            if (System_GetState()->unk_4) {
                screen = (PMLCDTarget)USER_CONFIG->gbaScreen;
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
