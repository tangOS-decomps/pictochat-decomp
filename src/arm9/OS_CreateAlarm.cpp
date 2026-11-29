//cpp
// decomp: module=unk_autoload_0 addr=0x02331dd4 name=OS_CreateAlarm
#include "include/os_alarm.h"

extern "C" void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}
