#ifndef OS_ALARM_H
#define OS_ALARM_H

// NitroSDK os_alarm.c: one-shot and periodic callbacks at a given tick,
// kept in a list sorted by fire time and driven by hardware timer 1.

#include "include/os_tick.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(void *arg);

struct OSAlarm {
    OSAlarmHandler handler;     // 0x00
    void *arg;                  // 0x04
    u32 tag;                    // 0x08
    OSTick fire;                // 0x0c
    OSAlarm *prev;              // 0x14
    OSAlarm *next;              // 0x18
    OSTick period;              // 0x1c: 0 for a one-shot alarm
    OSTick start;               // 0x24
};

typedef struct OSAlarmQueue {
    OSAlarm *head;
    OSAlarm *tail;
} OSAlarmQueue;

// File-local data of os_alarm.c, addressed from its start.
typedef struct OSAlarmStatics {
    u16 useAlarm;               // 0x00
    u16 unk_02;
    OSAlarmQueue alarmQueue;    // 0x04
} OSAlarmStatics;

extern OSAlarmStatics G_023c0af0;
#define OSi_UseAlarm G_023c0af0.useAlarm
#define OSi_AlarmQueue G_023c0af0.alarmQueue

#define reg_OS_TM1CNT_L (*(vu16 *)0x04000104)
#define reg_OS_TM1CNT_H (*(vu16 *)0x04000106)
#define OS_TIMER_1 1
#define OS_IE_TIMER1 (1 << 4)

void FUN_02331f44(void *arg);   // OSi_AlarmHandler (no symbols.txt row)

void OS_InitAlarm(void);
void OS_EndAlarm(void);
void OS_CreateAlarm(OSAlarm *alarm);
void OSi_SetTimer(OSAlarm *alarm);
void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire);
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg);
void OS_CancelAlarm(OSAlarm *alarm);
void OSi_ArrangeTimer(void);
void OS_SetAlarmTag(OSAlarm *alarm, u32 tag);
void OS_CancelAlarms(u32 tag);
void OSi_TerminateAfterExitHook(void);    // OS_Terminate

#ifdef __cplusplus
}
#endif

#endif // OS_ALARM_H
