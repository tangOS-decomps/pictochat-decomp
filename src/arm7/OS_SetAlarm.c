// decomp: module=arm7 addr=0x022c651c name=OS_SetAlarm
// flags: -O4,s -noThumb
//
// Arms an alarm block: rejects a null or already-armed block, then under the
// usual interrupt-off critical section publishes the handler/user argument and
// links the block in at `tick` ticks past the current tick count.
// The 64-bit `tick` rides in r1:r2 (APCS does not even-align long long), and
// OS_GetTick hands its 64-bit result back in r0:r1.
//
// NOTE: OS_Terminate is called here with no argument set up; src/arm7/
// FUN_022c4914.c declares it as taking an unsigned short.  This call site only
// reproduces with a (void) declaration.
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/tick.h"

void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    enabled = OS_DisableInterrupts();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(enabled);
}
