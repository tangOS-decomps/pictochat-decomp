#ifndef SLEEP_H
#define SLEEP_H

#include "include/game_common.h"
#include "include/rtc.h"

typedef void (*SleepCallback)(void);

typedef struct {
    u32 flags;
    RTCAlarmStatus alarmStatus; /* handed to RTC_SetAlarmStatus: both alarms off */
    SleepCallback onSleep;
    SleepCallback onWake;
    SleepCallback unk_10;
} SleepState;

extern SleepState G_0238eda0;

#ifdef __cplusplus
extern "C" {
#endif
/* RTC alarm status write that waits for the answer. */
#ifdef __cplusplus
}
#endif

#endif
