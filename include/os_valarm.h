#ifndef OS_VALARM_H
#define OS_VALARM_H

// NitroSDK os_valarm.c: alarms keyed to a display line (V-count) instead of
// a tick.

#include "include/os_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_IE_V_COUNT (1 << 2)

typedef struct OSVAlarm OSVAlarm;

typedef struct OSVAlarmQueue {
    OSVAlarm *head;
    OSVAlarm *tail;
} OSVAlarmQueue;

// File-local data of os_valarm.c, addressed from its start.
typedef struct OSVAlarmStatics {
    u16 useVAlarm;              // 0x00
    u16 unk_02;
    s32 previousVCount;         // 0x04
    s32 vFrameCount;            // 0x08
    OSVAlarmQueue vAlarmQueue;  // 0x0c
} OSVAlarmStatics;

extern OSVAlarmStatics G_023c0afc;
#define OSi_UseVAlarm G_023c0afc.useVAlarm
#define OSi_PreviousVCount G_023c0afc.previousVCount
#define OSi_VFrameCount G_023c0afc.vFrameCount
#define OSi_VAlarmQueue G_023c0afc.vAlarmQueue

void OS_InitVAlarm(void);

#ifdef __cplusplus
}
#endif

#endif // OS_VALARM_H
