// decomp: module=unk_autoload_0 addr=0x023201a8 name=Boot_WaitAndApplyScreenSettings
#include "include/game_common.h"
#include "include/nitro/os/alarm.h"

extern void Boot_ApplyScreenSettingsStep(u32 result, void *arg);
extern OSAlarm G_0236a1a8;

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
