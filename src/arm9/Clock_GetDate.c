// decomp: module=unk_autoload_0 addr=0x02322c00 name=Clock_GetDate
#include "include/clock.h"

#pragma optimize_for_size on

void Clock_GetDate(ClockDate *out)
{
    FUN_02322ba8();
    *out = G_0238edc4.date;
}
