// flags: -O4,s -noThumb
#include "include/nitro/os/valarm.h"

BOOL OS_IsVAlarmAvailable(void)
{
    return OSi_UseVAlarm;
}
