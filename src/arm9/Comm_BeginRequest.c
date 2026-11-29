// decomp: module=unk_autoload_0 addr=0x02329b2c name=Comm_BeginRequest
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int Comm_GetState(void);
void Comm_ForceState(int unk);
void Comm_SetState(int state);

void Comm_BeginRequest(WMCallbackFunc callback, BOOL force)
{
    int result;

    if (G_023bd5e0.unk_10 != 0) {
        return;
    }
    if (force) {
        Comm_ForceState(2);
    } else if (Comm_GetState() >= 12) {
        return;
    }
    result = WM_Reset(callback);
    G_023bd5e0.unk_10 = 1;
    if (result != 2) {
        Comm_SetState(12);
        G_023bd5e0.unk_10 = 0;
    }
}
