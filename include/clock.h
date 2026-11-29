#ifndef CLOCK_H
#define CLOCK_H

#include "include/game_common.h"

/* Same layout as the SDK's RTCTime and RTCDate. */
typedef struct {
    u32 hour;
    u32 minute;
    u32 second;
} ClockTime;

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} ClockDate;

typedef struct {
    ClockTime time;
    ClockDate date;
} ClockCache;

typedef struct {
    u32 unk_0;
    u32 alarm;
    u32 unk_8;
    u32 unk_c;
} ClockAlarmState;

extern ClockCache G_0238edc4;
extern ClockAlarmState G_0238eda0;

#ifdef __cplusplus
extern "C" {
#endif
/* RTC calls that start the request and wait for the answer (0 means success). */
int FUN_0233999c(ClockDate *date, ClockTime *time);
int FUN_02339ac0(int channel, u32 *alarm);

void Clock_ResetAlarms(void);
void FUN_02322ba8(void);
void Clock_GetTime(ClockTime *out);
void Clock_GetDate(ClockDate *out);
#ifdef __cplusplus
}
#endif

#endif
