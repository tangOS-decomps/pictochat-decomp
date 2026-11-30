#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_EndWMMP(void)
{
    if (Comm_HasFailed() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
