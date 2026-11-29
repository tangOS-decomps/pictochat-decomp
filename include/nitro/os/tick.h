#ifndef NITRO_OS_TICK_H
#define NITRO_OS_TICK_H

// NitroSDK os/tick: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_tick.h"
#include "include/os_alarm.h"

#ifdef __cplusplus
extern "C" {
#endif

OSTick OS_GetTick(void);
void OS_InitTick(void);
int OS_IsTickAvailable(void);
void OSi_ArrangeTimer(void);
void OSi_CountUpTick(void);
void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg);
void OSi_SetTimer(OSAlarm *alarm);
void OSi_SetTimerReserved(int timerNum);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_TICK_H
