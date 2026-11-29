// decomp: module=arm7 addr=0x022c5504 name=OS_SetSwitchThreadCallback
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Installs `callback` as OSi_ThreadInfo.switchCallback under the usual
// interrupt-off critical section and hands back whatever was there before.
// The interrupt state from OS_DisableInterrupts rides in r0 untouched all the way to
// OS_RestoreInterrupts, which keeps r0 out of the temp pool and pushes the argument
// and the saved old value into r5/r4.

OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback)
{
    u32 state = OS_DisableInterrupts();
    OSSwitchThreadCallback old = OSi_ThreadInfo.switchCallback;

    OSi_ThreadInfo.switchCallback = callback;
    OS_RestoreInterrupts(state);
    return old;
}
