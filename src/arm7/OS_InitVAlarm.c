// decomp: module=arm7 addr=0x022c678c name=OS_InitVAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/valarm.h"

// One-shot bring-up of the V-alarm system: marks it started, empties the
// queue, masks the V-count IRQ and clears the frame counters.

void OS_InitVAlarm(void)
{
    if (OSi_UseVAlarm == 0) {
        OSi_UseVAlarm = 1;
        OSi_VAlarmQueue.head = NULL;
        OSi_VAlarmQueue.tail = NULL;
        OS_DisableIrqMask(OS_IE_V_COUNT);
        OSi_VFrameCount = 0;
        OSi_PreviousVCount = 0;
    }
}
