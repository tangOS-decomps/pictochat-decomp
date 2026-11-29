// decomp: module=unk_autoload_0 addr=0x02331f44 name=OSi_AlarmHandler
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

#pragma thumb off

// Timer 1 IRQ: fire the due alarms and re-arm the timer.
asm void OSi_AlarmHandler(void *arg)
{
    stmfd sp!, {r0, lr}
    bl OSi_ArrangeTimer
    ldmfd sp!, {r0, lr}
    bx lr
}

#pragma thumb on

