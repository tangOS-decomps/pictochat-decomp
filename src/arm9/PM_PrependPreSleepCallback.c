// decomp: module=unk_autoload_0 addr=0x0233984c name=PM_PrependPreSleepCallback
// Runs info before every other pre-sleep callback.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PM_PrependPreSleepCallback(PMGenCallbackInfo *info)
{
    PMi_InsertList(&G_023c3564.preSleepList, info, PM_CALLBACK_PRIORITY_MIN, PMi_INSERT_BEFORE_SAME);
}
