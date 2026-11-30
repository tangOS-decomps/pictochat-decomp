// decomp: module=arm7 addr=0x022c6ce8 name=OSi_UpdateVFrame
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/os_valarm.h"

// Records the current V-count; if it went backwards a new frame has started
// and the frame count is bumped. Runs with IRQs masked and returns the
// (possibly bumped) frame count.
int OSi_UpdateVFrame(int v)
{
    int state = OS_DisableInterrupts();
    if (v < OSi_PreviousVCount) {
        OSi_VFrameCount = OSi_VFrameCount + 1;
    }
    OSi_PreviousVCount = v;
    OS_RestoreInterrupts(state);
    return OSi_VFrameCount;
}
