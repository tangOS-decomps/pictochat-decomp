// decomp: module=unk_autoload_0 addr=0x02322b78 name=Sleep_SetSleepCallback
#include "include/sleep.h"

#pragma optimize_for_size on

void Sleep_SetSleepCallback(SleepCallback callback)
{
    G_0238eda0.onSleep = callback;
}
