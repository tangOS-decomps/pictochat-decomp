// decomp: module=arm7 addr=0x022c544c name=OS_Sleep
// flags: -O4,s -noThumb

// Sleeps the current thread for msec milliseconds on a one-shot alarm.

#include "include/os_thread_arm7.h"

typedef struct OSAlarm {
    unsigned char data[0x2c];
} OSAlarm;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_CreateAlarm(OSAlarm *alarm);
extern void OS_SetAlarm(OSAlarm *alarm, unsigned long long tick, void (*handler)(void *), void *arg);
extern void OS_SleepThread(OSThreadQueue *queue);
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
