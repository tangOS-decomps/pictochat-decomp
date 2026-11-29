#ifndef SLEEP_H
#define SLEEP_H

#include "include/game_common.h"

typedef void (*SleepCallback)(void);

typedef struct {
    u32 flags;
    u32 alarmStatus;
    SleepCallback onSleep;
    SleepCallback onWake;
    SleepCallback unk_10;
} SleepState;

extern SleepState G_0238eda0;

#ifdef __cplusplus
extern "C" {
#endif
/* RTC alarm status write that waits for the answer. */
int RTC_SetAlarmStatus(int channel, u32 *status);
#ifdef __cplusplus
}
#endif

#endif
