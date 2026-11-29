// decomp: module=unk_autoload_0 addr=0x02322940 name=Sleep_Init
#include "include/sleep.h"

#pragma optimize_for_size on

void Sleep_Init(void)
{
    SleepState *state = &G_0238eda0;

    state->flags = 0;
    state->onSleep = NULL;
    state->onWake = NULL;
    state->alarmStatus = 0;
    RTC_SetAlarmStatus(0, &G_0238eda0.alarmStatus);
    RTC_SetAlarmStatus(1, &G_0238eda0.alarmStatus);
}
