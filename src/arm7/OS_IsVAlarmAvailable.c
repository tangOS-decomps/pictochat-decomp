// decomp: module=arm7 addr=0x022c67d8 name=OS_IsVAlarmAvailable
// flags: -O4,s -noThumb
#include "include/nitro/os/valarm.h"

BOOL OS_IsVAlarmAvailable(void)
{
    return OSi_UseVAlarm;
}
