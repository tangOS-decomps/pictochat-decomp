// flags: -O4,p
#include "include/sleep.h"
#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma push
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
#pragma pop

#pragma push
#pragma optimize_for_size on

void Sleep_SetSleepCallback(SleepCallback callback)
{
    G_0238eda0.onSleep = callback;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Sleep_SetWakeCallback(SleepCallback callback)
{
    G_0238eda0.onWake = callback;
}
#pragma pop
