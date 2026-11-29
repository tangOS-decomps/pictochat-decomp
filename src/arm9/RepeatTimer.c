#include "include/repeat_timer.h"

#pragma optimize_for_size on

// decomp: module=unk_autoload_0 addr=0x0232517c name=Palette_InitBounds
void Palette_InitBounds(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = 40;
    timer->repeatAt = 45;
}

// decomp: module=unk_autoload_0 addr=0x0232518c name=FUN_0232518c
void FUN_0232518c(RepeatTimer *timer, int firstDelay, int period)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = firstDelay;
    timer->repeatAt = firstDelay + period;
}

// decomp: module=unk_autoload_0 addr=0x0232519c name=Palette_StepAnimation
void Palette_StepAnimation(RepeatTimer *timer)
{
    timer->count++;
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        timer->fired = TRUE;
    if (timer->count > timer->repeatAt)
        timer->count = timer->firstDelay + 1;
}

// decomp: module=unk_autoload_0 addr=0x023251c4 name=Palette_ResetState
void Palette_ResetState(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
}

// decomp: module=unk_autoload_0 addr=0x023251cc name=FUN_023251cc
BOOL FUN_023251cc(const RepeatTimer *timer)
{
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        return TRUE;
    return FALSE;
}

// decomp: module=unk_autoload_0 addr=0x023251e4 name=Palette_GetActiveColor
u16 Palette_GetActiveColor(const RepeatTimer *timer)
{
    return timer->fired;
}
