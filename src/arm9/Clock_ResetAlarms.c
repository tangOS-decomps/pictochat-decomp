// decomp: module=unk_autoload_0 addr=0x02322940 name=Clock_ResetAlarms
#include "include/clock.h"

#pragma optimize_for_size on

void Clock_ResetAlarms(void)
{
    ClockAlarmState *state = &G_0238eda0;

    state->unk_0 = 0;
    state->unk_8 = 0;
    state->unk_c = 0;
    state->alarm = 0;
    FUN_02339ac0(0, &G_0238eda0.alarm);
    FUN_02339ac0(1, &G_0238eda0.alarm);
}
