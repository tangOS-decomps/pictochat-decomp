//cpp
// decomp: module=unk_autoload_0 addr=0x02331ff8 name=OS_SetAlarmTag
#include "include/os_alarm.h"

extern "C" void OS_SetAlarmTag(OSAlarm *alarm, u32 tag)
{
    alarm->tag = tag;
}
