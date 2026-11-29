// decomp: module=unk_autoload_0 addr=0x02339890 name=PM_DeletePreSleepCallback
// Removes a pre-sleep callback.

#include "include/pm.h"

#pragma thumb on

void PM_DeletePreSleepCallback(PMGenCallbackInfo *info)
{
    FUN_02339800(&G_023c3564.preSleepList, info);
}
