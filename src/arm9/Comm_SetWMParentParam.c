#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_SetWMParentParam(void)
{
    if (Comm_HasFailed() == 0 && WM_SetParentParameter(Comm_OnParentParamSet, G_023bd698.parentParam) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
