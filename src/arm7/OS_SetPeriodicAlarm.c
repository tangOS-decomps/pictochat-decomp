// decomp: module=arm7 addr=0x022c658c name=OS_SetPeriodicAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

void OS_SetPeriodicAlarm(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = period;
    alarm->start = start;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, 0);
    OS_RestoreInterrupts(enabled);
}
