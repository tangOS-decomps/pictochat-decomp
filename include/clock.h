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

extern ClockCache G_0238edc4;

#ifdef __cplusplus
extern "C" {
#endif
/* RTC date and time read that waits for the answer (0 means success). */
int RTC_GetDateTime(ClockDate *date, ClockTime *time);

void FUN_02322ba8(void);
void Clock_GetTime(ClockTime *out);
void Clock_GetDate(ClockDate *out);
#ifdef __cplusplus
}
#endif

#endif
