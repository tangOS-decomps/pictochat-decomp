// decomp: module=arm7 addr=0x022c658c name=OS_SetPeriodicAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

typedef unsigned long long OSTick;

typedef struct OSAlarm {
    void (*handler)(void *arg);     /* +0x00 */
    void *arg;                      /* +0x04 */
    unsigned int tag;               /* +0x08 */
    OSTick fire;                    /* +0x0c */
    struct OSAlarm *prev;           /* +0x14 */
    struct OSAlarm *next;           /* +0x18 */
    OSTick period;                  /* +0x1c */
    OSTick start;                   /* +0x24 */
} OSAlarm;

void OS_SetPeriodicAlarm(OSAlarm *alarm, OSTick start, OSTick period, void (*handler)(void *), void *arg)
{
    int enabled;

    if (alarm == 0 || alarm->handler != 0) {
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
