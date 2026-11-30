// decomp: module=arm7 addr=0x022c63d0 name=OS_IsAlarmAvailable
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"

BOOL OS_IsAlarmAvailable(void)
{
    return OSi_UseAlarm;
}
