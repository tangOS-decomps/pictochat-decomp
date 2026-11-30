#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_StartWMParent(void)
{
    if (Comm_HasFailed() == 0)
    {
        G_023bd698.timeoutMs = 0;
        if (WM_StartParent(Comm_OnParentEvent) != 2)
            Comm_SetState(COMM_STATE_FAILED);
    }
}
