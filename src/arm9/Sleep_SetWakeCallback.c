#include "include/sleep.h"

#pragma optimize_for_size on

void Sleep_SetWakeCallback(SleepCallback callback)
{
    G_0238eda0.onWake = callback;
}
