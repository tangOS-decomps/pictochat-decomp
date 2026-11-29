// decomp: module=unk_autoload_0 addr=0x02322940 name=Clock_ResetAlarms
#include "include/sleep.h"

#pragma optimize_for_size on

void Clock_ResetAlarms(void)
{
    SleepState *state = &G_0238eda0;

    state->flags = 0;
    state->onSleep = NULL;
    state->onWake = NULL;
    state->alarmStatus = 0;
    FUN_02339ac0(0, &G_0238eda0.alarmStatus);
    FUN_02339ac0(1, &G_0238eda0.alarmStatus);
}
