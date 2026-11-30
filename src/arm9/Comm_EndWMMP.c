// decomp: module=unk_autoload_0 addr=0x0232b1c0 name=Comm_EndWMMP
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_EndWMMP(void)
{
    if (Comm_HasFailed() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
