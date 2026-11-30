#include "include/comm_state.h"

void Comm_OnGameInfoSet(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        if (G_023bd698.unk_1c != 0) {
            Comm_StartWMMP();
        }
    } else if (G_023bd698.unk_1c != 0) {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
