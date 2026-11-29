// decomp: module=arm7 addr=0x022c544c name=OS_Sleep
// flags: -O4,s -noThumb

// Sleeps the current thread for msec milliseconds on a one-shot alarm.

#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

extern void FUN_037fcf74(void *arg);   // OSi_SleepAlarmCallback (WRAM copy)

void OS_Sleep(u32 msec)
{
    OSAlarm alarm;
    OSThread *volatile thread;
    u32 e;

    OS_CreateAlarm(&alarm);
    thread = *OSi_CurrentThreadPtr;
    e = OS_DisableInterrupts();
    thread->alarmForSleep = &alarm;
    OS_SetAlarm(&alarm, ((OSTick)33514 * msec) / 64, FUN_037fcf74, (void *)&thread);
    while (thread != NULL)
        OS_SleepThread(NULL);
    OS_RestoreInterrupts(e);
}
