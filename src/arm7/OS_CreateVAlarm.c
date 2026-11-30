// flags: -O4,s -noThumb
#include "include/nitro/os/valarm.h"

void OS_CreateVAlarm(OSVAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
    alarm->finish = FALSE;
}
