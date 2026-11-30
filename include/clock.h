#ifndef CLOCK_H
#define CLOCK_H

#include "include/game_common.h"
#include "include/rtc.h"

typedef struct {
    RTCTime time;
    RTCDate date;
} ClockCache;

extern ClockCache G_0238edc4;

#ifdef __cplusplus
extern "C" {
#endif
void FUN_02322ba8(void);
void Clock_GetTime(RTCTime *out);
void Clock_GetDate(RTCDate *out);
#ifdef __cplusplus
}
#endif

#endif
