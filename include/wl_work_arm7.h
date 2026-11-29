// ARM7 wireless driver work block. The driver keeps a pointer to it at
// 0x0380fff4; only the parts the matched code reaches are modelled here.
#ifndef WL_WORK_ARM7_H
#define WL_WORK_ARM7_H

#include "include/nds/types.h"
#include "include/os_alarm.h"

typedef struct WlWork {
    u8 unk_000[0x608];
    // Created together by WlWork_CreateAlarms. alarm[1] is the one
    // WlAlarm_WaitUsec waits on and leaving MAC state 0x40 cancels.
    OSAlarm alarm[3];           // 0x608, 0x634, 0x660
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

#endif
