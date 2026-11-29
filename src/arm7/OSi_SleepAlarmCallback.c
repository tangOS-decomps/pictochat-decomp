// decomp: module=arm7 addr=0x022c54e4 name=OSi_SleepAlarmCallback
// flags: -O4,s -noThumb

// Alarm handler for OS_Sleep: clears the sleeper's pointer and wakes it.

#include "include/nitro/os/thread.h"


extern void FUN_037fcde0(OSThread *thread);

void OSi_SleepAlarmCallback(void *arg)
{
    OSThread **pthread = (OSThread **)arg;
    OSThread *thread = *pthread;
    *pthread = 0;
    thread->alarmForSleep = 0;
    FUN_037fcde0(thread);
}
