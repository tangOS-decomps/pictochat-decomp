#ifndef NITRO_OS_ALARM_H
#define NITRO_OS_ALARM_H

// NitroSDK os_alarm: one-shot and periodic alarms driven by hardware timer 1
// (ARM9) or timer 3 (ARM7).

#include "include/nds/types.h"
#include "include/os_alarm.h"
#include "include/os_tick.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_CancelAlarm(OSAlarm *alarm);
void OS_CancelAlarms(u32 tag);
void OS_CreateAlarm(OSAlarm *alarm);
void OS_EndAlarm(void);
void OS_InitAlarm(void);
BOOL OS_IsAlarmAvailable(void);
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg);
void OS_SetAlarmTag(OSAlarm *alarm, u32 tag);
void OS_SetPeriodicAlarm(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler, void *arg);
void OSi_AlarmHandler(void *arg);
void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_ALARM_H
