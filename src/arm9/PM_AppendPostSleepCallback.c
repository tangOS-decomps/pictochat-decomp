// Runs info after every other post-sleep callback.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PM_AppendPostSleepCallback(PMGenCallbackInfo *info)
{
    PMi_InsertList(&G_023c3564.postSleepList, info, PM_CALLBACK_PRIORITY_MAX, PMi_INSERT_AFTER_SAME);
}
