#include "include/comm_state.h"

void Comm_EndWMParent(void);
void Comm_WMDisconnect(u16 aid);

void Comm_OnDataSharingEnded(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        if (G_023bd698.leaveRequested != 0) {
            if (G_023bd698.aid == 0) {
                Comm_EndWMParent();
            } else if (G_023bd698.aid != 0) {
                Comm_WMDisconnect(0);
            }
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
