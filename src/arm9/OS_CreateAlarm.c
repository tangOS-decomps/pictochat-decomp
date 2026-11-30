// decomp: module=unk_autoload_0 addr=0x02331dd4 name=OS_CreateAlarm
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}
