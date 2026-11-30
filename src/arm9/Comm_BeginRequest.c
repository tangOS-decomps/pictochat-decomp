// decomp: module=unk_autoload_0 addr=0x02329b2c name=Comm_BeginRequest
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_ForceState(int unk);

void Comm_BeginRequest(WMCallbackFunc callback, BOOL force)
{
    int result;

    if (G_023bd5e0.busy != 0) {
        return;
    }
    if (force) {
        Comm_ForceState(2);
    } else if (Comm_GetState() >= COMM_STATE_FAILED) {
        return;
    }
    result = WM_Reset(callback);
    G_023bd5e0.busy = 1;
    if (result != 2) {
        Comm_SetState(COMM_STATE_FAILED);
        G_023bd5e0.busy = 0;
    }
}
