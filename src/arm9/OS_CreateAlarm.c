#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}
