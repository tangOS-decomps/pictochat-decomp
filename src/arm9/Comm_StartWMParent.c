// decomp: module=unk_autoload_0 addr=0x0232ade8 name=Comm_StartWMParent
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
void Comm_StartWMParent(void)
{
    if (Comm_HasFailed() == 0)
    {
        G_023bd698.timeoutMs = 0;
        if (WM_StartParent(Comm_OnParentEvent) != 2)
            Comm_SetState(0xc);
    }
}
