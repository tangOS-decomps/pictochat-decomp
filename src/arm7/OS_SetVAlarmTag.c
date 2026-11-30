// decomp: module=arm7 addr=0x022c6a54 name=OS_SetVAlarmTag
// flags: -O4,s -noThumb
#include "include/nitro/os/system.h"
#include "include/nitro/os/valarm.h"

void OS_SetVAlarmTag(OSVAlarm *alarm, u32 tag)
{
    if (tag == 0)
        OS_Terminate();
    if (alarm != NULL)
        alarm->tag = tag;
}
