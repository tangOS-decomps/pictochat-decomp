// Adds a pre-sleep callback at the given priority (lower runs first).

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PM_InsertPreSleepCallback(PMGenCallbackInfo *info, int priority)
{
    PMi_InsertList(&G_023c3564.preSleepList, info, priority, PMi_INSERT_AFTER_SAME);
}
