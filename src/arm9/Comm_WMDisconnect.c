// decomp: module=unk_autoload_0 addr=0x0232b00c name=Comm_WMDisconnect
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_WMDisconnect(u16 aid)
{
    if (Comm_HasFailed() == 0 && WM_Disconnect(Comm_OnDisconnectDone, aid) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
