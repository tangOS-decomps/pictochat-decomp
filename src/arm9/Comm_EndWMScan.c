// decomp: module=unk_autoload_0 addr=0x0232a16c name=Comm_EndWMScan
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_EndWMScan(void)
{
    if (Comm_HasFailed() == 0 && WM_EndScan(Comm_OnScanEnd) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}
