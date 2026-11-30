#include "include/sleep.h"

#pragma optimize_for_size on

void Sleep_SetSleepCallback(SleepCallback callback)
{
    G_0238eda0.onSleep = callback;
}
