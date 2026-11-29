// decomp: module=unk_autoload_0 addr=0x02329ad4 name=Comm_EndWM
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

// Registers Comm_OnEnded through WM_End, reporting a fault and returning 0
// when the registration does not return 2.

#pragma thumb on
extern void Comm_SetState(int);
int Comm_EndWM(void)
{
    if (WM_End(Comm_OnEnded) != 2) {
        Comm_SetState(0xc);
        return 0;
    }
    return 1;
}
