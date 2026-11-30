// decomp: module=unk_autoload_0 addr=0x023390c0 name=PMi_CallCallbackAndUnlock
// Releases the request lock and runs the caller's completion callback once.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_CallCallbackAndUnlock(u32 result)
{
    PMCallback callback = G_023c3564.callback;
    void *arg = G_023c3564.callbackArg;

    G_023c3564.lock = FALSE;
    if (callback != NULL) {
        G_023c3564.callback = NULL;
        callback(result, arg);
    }
}
