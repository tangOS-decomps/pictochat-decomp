#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_StartWMConnect(const WMBssDesc *bssDesc)
{
    if (Comm_HasFailed() == 0 && WM_StartConnectEx(Comm_OnChildEvent, bssDesc, NULL, TRUE, 0) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
