// decomp: module=unk_autoload_0 addr=0x02331064 name=OS_SetSwitchThreadCallback
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Installs the hook called on every thread switch; returns the old one.
OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback)
{
    u32 enabled = OS_DisableInterrupts();
    OSSwitchThreadCallback prev = OSi_ThreadInfo.switchCallback;
    OSi_ThreadInfo.switchCallback = callback;
    (void)OS_RestoreInterrupts(enabled);
    return prev;
}
