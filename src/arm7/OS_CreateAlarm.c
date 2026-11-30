// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}
