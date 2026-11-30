// decomp: module=unk_autoload_0 addr=0x02322940 name=Sleep_Init
#include "include/sleep.h"
#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma optimize_for_size on

void Sleep_Init(void)
{
    SleepState *state = &G_0238eda0;

    state->flags = 0;
    state->onSleep = NULL;
    state->onWake = NULL;
    state->alarmStatus = RTC_ALARM_STATUS_OFF;
    RTC_SetAlarmStatus(RTC_ALARM_CHAN_1, &G_0238eda0.alarmStatus);
    RTC_SetAlarmStatus(RTC_ALARM_CHAN_2, &G_0238eda0.alarmStatus);
}
