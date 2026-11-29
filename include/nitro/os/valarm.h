#ifndef NITRO_OS_VALARM_H
#define NITRO_OS_VALARM_H

// NitroSDK os/valarm: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_valarm.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_CancelVAlarm(OSVAlarm *alarm);
void OS_CancelVAlarms(u32 tag);
void OS_CreateVAlarm(OSVAlarm *alarm);
void OS_SetVAlarmTag(OSVAlarm *alarm, u32 tag);
void OS_SetVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg);
void OS_SetPeriodicVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg);
BOOL OS_IsVAlarmAvailable(void);
void OSi_DetachVAlarm(OSVAlarm *alarm);
void OSi_InsertVAlarm(OSVAlarm *alarm);
void OSi_SetVCountTimer(OSVAlarm *alarm);
void OSi_VAlarmHandler(void);
void OS_InitVAlarm(void);
void OSi_WaitVCount0(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_VALARM_H
