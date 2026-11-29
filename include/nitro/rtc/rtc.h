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

#ifdef __cplusplus
}
#endif

#endif // NITRO_RTC_RTC_H
