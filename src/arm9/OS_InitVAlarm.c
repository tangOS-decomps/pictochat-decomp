// decomp: module=unk_autoload_0 addr=0x02332044 name=OS_InitVAlarm
#include "include/os_valarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/valarm.h"

void OS_InitVAlarm(void)
{
    if (!OSi_UseVAlarm) {
        OSi_UseVAlarm = TRUE;

        OSi_VAlarmQueue.head = NULL;
        OSi_VAlarmQueue.tail = NULL;
        (void)OS_DisableIrqMask(OS_IE_V_COUNT);

        OSi_VFrameCount = 0;
        OSi_PreviousVCount = 0;
    }
}
