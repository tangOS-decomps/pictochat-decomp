#ifndef NITRO_RTC_RTC_H
#define NITRO_RTC_RTC_H

// NitroSDK rtc: the real-time clock, read through the ARM7.

#include "include/nds/types.h"
#include "include/rtc.h"

#ifdef __cplusplus
extern "C" {
#endif

void RTC_Init(void);
RTCResult RTCi_SetRegAdjust(const RTCRawAdjust *adjust);

BOOL RTCi_ReadRawDateTimeAsync(void);
BOOL RTCi_ReadRawStatus2Async(void);
BOOL RTCi_WriteRawStatus2Async(void);
BOOL RTCi_WriteRawAdjustAsync(void);
RTCResult RTC_GetDateTimeAsync(RTCDate *date, RTCTime *time, RTCCallback callback, void *arg);
RTCResult RTC_GetDateTime(RTCDate *date, RTCTime *time);
RTCResult RTCi_SetRegAdjustAsync(const RTCRawAdjust *adjust, RTCCallback callback, void *arg);
RTCResult RTC_SetAlarmStatusAsync(RTCAlarmChan chan, const RTCAlarmStatus *status, RTCCallback callback, void *arg);
RTCResult RTC_SetAlarmStatus(RTCAlarmChan chan, const RTCAlarmStatus *status);

#ifdef __cplusplus
}
#endif

#endif // NITRO_RTC_RTC_H
