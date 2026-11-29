// decomp: module=unk_autoload_0 addr=0x023201a8 name=Boot_WaitAndApplyScreenSettings
#include "include/game_common.h"

extern void Boot_ApplyScreenSettingsStep(int result, int step);
extern void OS_CancelAlarm(void *alarm);
extern void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *), void *arg);
extern u8 G_0236a1a8[];

void Boot_WaitAndApplyScreenSettings(void *arg)
{
    vu32 *flags = (vu32 *)0x02FFF890;

    if ((*flags & 0x18000) == 0x18000) {
        if (*(u8 *)0x02FFF879 != 0) {
            Boot_ApplyScreenSettingsStep(0, 0);
        } else {
            Boot_ApplyScreenSettingsStep(0, 1);
        }
        return;
    }
    OS_CancelAlarm(G_0236a1a8);
    OS_SetAlarm(G_0236a1a8, 0x20B, Boot_WaitAndApplyScreenSettings, NULL);
}
