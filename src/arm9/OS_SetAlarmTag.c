#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"

void OS_SetAlarmTag(OSAlarm *alarm, u32 tag)
{
    alarm->tag = tag;
}
