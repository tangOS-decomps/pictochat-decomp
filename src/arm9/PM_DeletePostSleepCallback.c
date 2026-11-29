// decomp: module=unk_autoload_0 addr=0x023398a0 name=PM_DeletePostSleepCallback
// Removes a post-sleep callback.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PM_DeletePostSleepCallback(PMGenCallbackInfo *info)
{
    PMi_DeleteList(&G_023c3564.postSleepList, info);
}
