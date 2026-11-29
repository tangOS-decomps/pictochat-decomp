// decomp: module=unk_autoload_0 addr=0x02331d84 name=OS_InitAlarm
#include "include/os_alarm.h"

void OS_InitAlarm(void)
{
    if (!OSi_UseAlarm) {
        OSi_UseAlarm = TRUE;
        OSi_SetTimerReserved(OS_TIMER_1);
        OSi_AlarmQueue.head = NULL;
        OSi_AlarmQueue.tail = NULL;
        (void)OS_DisableIrqMask(OS_IE_TIMER1);
    }
}
