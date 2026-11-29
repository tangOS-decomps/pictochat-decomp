#ifndef NITRO_SND_COMMON_ALARM_H
#define NITRO_SND_COMMON_ALARM_H

// NitroSDK snd/common/alarm.h: the eight sound alarms. The ARM9 keeps the
// handler for each (snd_command.h); the ARM7 runs the timing below and tells
// the ARM9 when one fires.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_ALARM_NUM 8

typedef void (*SNDAlarmHandler)(void *arg);

#ifdef SDK_ARM7
#include "include/nitro/os/alarm.h"

typedef struct SNDAlarm {
    u8 enable;                  // 0x00
    u8 id;                      // 0x01: bumped by the ARM9 each setup, sent back on fire
    u16 padding;
    OSTick tick;                // 0x04: first fire, from start
    OSTick period;              // 0x0c: 0 for a one-shot alarm
    OSAlarm alarm;              // 0x14
} SNDAlarm;
#endif

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_ALARM_H
