// decomp: module=unk_autoload_0 addr=0x0232af28 name=Comm_StartWMConnect
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_StartWMConnect(const WMBssDesc *bssDesc)
{
    if (Comm_HasFailed() == 0 && WM_StartConnectEx(Comm_OnChildEvent, bssDesc, NULL, TRUE, 0) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
