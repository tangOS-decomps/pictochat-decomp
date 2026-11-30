// decomp: module=unk_autoload_0 addr=0x02339034 name=PMi_Lock
// Takes the PM request lock. FALSE if a request is already in flight.

#include "include/pm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

BOOL PMi_Lock(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c3564.lock) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    G_023c3564.lock = TRUE;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}
