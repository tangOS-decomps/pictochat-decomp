#include "include/comm_state.h"

void Comm_OnEnded(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        if (G_023bd5e0.endMode == 0) {
            Comm_Release();
            Comm_SetState(0);
        } else if (G_023bd5e0.endMode == 11) {
            Comm_SetState(11);
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
