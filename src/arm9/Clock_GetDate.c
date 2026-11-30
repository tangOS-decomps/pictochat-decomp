#include "include/clock.h"

#pragma optimize_for_size on

void Clock_GetDate(RTCDate *out)
{
    FUN_02322ba8();
    *out = G_0238edc4.date;
}
