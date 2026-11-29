#include "include/repeat_timer.h"

#pragma optimize_for_size on

// decomp: module=unk_autoload_0 addr=0x0232517c name=RepeatTimer_InitDefault
void RepeatTimer_InitDefault(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = 40;
    timer->repeatAt = 45;
}

// decomp: module=unk_autoload_0 addr=0x0232518c name=RepeatTimer_Init
void RepeatTimer_Init(RepeatTimer *timer, int firstDelay, int period)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = firstDelay;
    timer->repeatAt = firstDelay + period;
}

// decomp: module=unk_autoload_0 addr=0x0232519c name=RepeatTimer_Step
void RepeatTimer_Step(RepeatTimer *timer)
{
    timer->count++;
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        timer->fired = TRUE;
    if (timer->count > timer->repeatAt)
        timer->count = timer->firstDelay + 1;
}

// decomp: module=unk_autoload_0 addr=0x023251c4 name=RepeatTimer_Reset
void RepeatTimer_Reset(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
}

// decomp: module=unk_autoload_0 addr=0x023251cc name=RepeatTimer_IsDue
BOOL RepeatTimer_IsDue(const RepeatTimer *timer)
{
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        return TRUE;
    return FALSE;
}

// decomp: module=unk_autoload_0 addr=0x023251e4 name=RepeatTimer_HasFired
u16 RepeatTimer_HasFired(const RepeatTimer *timer)
{
    return timer->fired;
}
