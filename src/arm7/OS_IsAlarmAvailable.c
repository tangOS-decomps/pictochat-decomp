// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"

BOOL OS_IsAlarmAvailable(void)
{
    return OSi_UseAlarm;
}
