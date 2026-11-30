// decomp: module=unk_autoload_0 addr=0x02322be8 name=Clock_GetTime
#include "include/clock.h"

#pragma optimize_for_size on

void Clock_GetTime(RTCTime *out)
{
    FUN_02322ba8();
    *out = G_0238edc4.time;
}
