// decomp: module=unk_autoload_0 addr=0x02331ea8 name=OS_SetAlarm
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/tick.h"

// One-shot alarm: handler(arg) runs tick ticks from now.
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    // A missing or already armed alarm is a fatal error.
    if (alarm == NULL || alarm->handler != NULL)
        OSi_TerminateAfterExitHook();

    enabled = OS_DisableInterrupts();

    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());

    (void)OS_RestoreInterrupts(enabled);
}
