// decomp: module=arm7 addr=0x022c544c name=OS_Sleep
// flags: -O4,s -noThumb

// Sleeps the current thread for msec milliseconds on a one-shot alarm.

#include "include/os_thread_arm7.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

typedef struct OSAlarm {
    unsigned char data[0x2c];
} OSAlarm;

extern void FUN_037fcf74(void *arg);

void OS_Sleep(unsigned int msec)
{
    OSAlarm alarm;
    OSThread *volatile thread;
    int e;

    OS_CreateAlarm(&alarm);
    thread = *G_03804f68.currentThreadPtr;
    e = OS_DisableInterrupts();
    thread->alarmForSleep = &alarm;
    OS_SetAlarm(&alarm, ((unsigned long long)33514 * msec) / 64, FUN_037fcf74, (void *)&thread);
    while (thread != 0)
        OS_SleepThread(0);
    OS_RestoreInterrupts(e);
}
