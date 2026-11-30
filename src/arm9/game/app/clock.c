// flags: -O4,p
#include "include/clock.h"

#pragma push
#pragma optimize_for_size on

void Clock_GetTime(RTCTime *out)
{
    FUN_02322ba8();
    *out = G_0238edc4.time;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Clock_GetDate(RTCDate *out)
{
    FUN_02322ba8();
    *out = G_0238edc4.date;
}
#pragma pop
