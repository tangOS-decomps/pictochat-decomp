// decomp: module=unk_autoload_0 addr=0x023390b8 name=PMi_DummyCallback
// Completion callback for the synchronous PM calls: hands the result back
// through the caller's variable.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_DummyCallback(u32 result, void *arg)
{
    if (arg != NULL) {
        *(u32 *)arg = result;
    }
}
