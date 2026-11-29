#ifndef OS_VALARM_H
#define OS_VALARM_H

// NitroSDK os_valarm.c: alarms keyed to a display line (V-count) instead of
// a tick.

#include "include/os_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

// Display status (V-count compare line, V-count IRQ enable) and current line.
#ifndef reg_GX_DISPSTAT
#define reg_GX_DISPSTAT (*(vu16 *)0x04000004)
#define reg_GX_VCOUNT (*(vu16 *)0x04000006)
#endif
#define REG_GX_DISPSTAT_VQI_MASK 0x0020

typedef struct OSVAlarm OSVAlarm;
typedef void (*OSVAlarmHandler)(void *arg);

struct OSVAlarm {
    OSVAlarmHandler handler;    // 0x00: NULL while the alarm is not set
    void *arg;                  // 0x04
    u32 tag;                    // 0x08
    u32 frame;                  // 0x0c: V-blank count it fires in
    s16 fire;                   // 0x10: line it fires on
    s16 delay;                  // 0x12: how many lines late it may still fire
    OSVAlarm *prev;             // 0x14
    OSVAlarm *next;             // 0x18
    BOOL period;                // 0x1c: fires again every frame
    BOOL finish;                // 0x20
    BOOL canceled;              // 0x24
};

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

#ifdef SDK_ARM7
extern OSVAlarmStatics G_0380520c;
#define OSi_VAlarmStatics G_0380520c
#else
extern OSVAlarmStatics G_023c0afc;
#define OSi_VAlarmStatics G_023c0afc
#endif
#define OSi_UseVAlarm OSi_VAlarmStatics.useVAlarm
#define OSi_PreviousVCount OSi_VAlarmStatics.previousVCount
#define OSi_VFrameCount OSi_VAlarmStatics.vFrameCount
#define OSi_VAlarmQueue OSi_VAlarmStatics.vAlarmQueue

#ifdef __cplusplus
}
#endif

#endif // OS_VALARM_H
