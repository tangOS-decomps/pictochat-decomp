#ifndef NITRO_OS_TICK_H
#define NITRO_OS_TICK_H

// NitroSDK os_tick / os_timer: the 64-bit tick counter on hardware timer 0
// and the record of reserved timers.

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

void OSi_UnsetTimerReserved(int timerNum);
u16 OS_GetTickLo(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_TICK_H
