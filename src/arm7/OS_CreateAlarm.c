// decomp: module=arm7 addr=0x022c63e0 name=OS_CreateAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}
