#include "include/repeat_timer.h"

#pragma optimize_for_size on

void RepeatTimer_InitDefault(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = 40;
    timer->repeatAt = 45;
}

void RepeatTimer_Init(RepeatTimer *timer, int firstDelay, int period)
{
    timer->count = 0;
    timer->fired = 0;
    timer->firstDelay = firstDelay;
    timer->repeatAt = firstDelay + period;
}

void RepeatTimer_Step(RepeatTimer *timer)
{
    timer->count++;
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        timer->fired = TRUE;
    if (timer->count > timer->repeatAt)
        timer->count = timer->firstDelay + 1;
}

void RepeatTimer_Reset(RepeatTimer *timer)
{
    timer->count = 0;
    timer->fired = 0;
}

BOOL RepeatTimer_IsDue(const RepeatTimer *timer)
{
    if (timer->count == timer->firstDelay || timer->count == timer->repeatAt)
        return TRUE;
    return FALSE;
}

u16 RepeatTimer_HasFired(const RepeatTimer *timer)
{
    return timer->fired;
}
