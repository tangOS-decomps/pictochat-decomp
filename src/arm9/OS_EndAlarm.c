// decomp: module=unk_autoload_0 addr=0x02331dac name=OS_EndAlarm
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Releases timer 1; alarms stop firing.
void OS_EndAlarm(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (OSi_UseAlarm) {
        OSi_UnsetTimerReserved(OS_TIMER_1);
        OSi_UseAlarm = FALSE;
    }
    (void)OS_RestoreInterrupts(enabled);
}
