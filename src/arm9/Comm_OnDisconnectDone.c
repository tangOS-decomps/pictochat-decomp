// decomp: module=unk_autoload_0 addr=0x0232b030 name=Comm_OnDisconnectDone
#include "include/comm_state.h"

#pragma thumb on

BOOL Comm_HandleRequest(void);
void Comm_SetState(int state);
void CommLink_Reset(void);

void Comm_OnDisconnectDone(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        Comm_SetState(1);
        G_023bd698.leaveRequested = 0;
        G_023bd698.leaving = 0;
        CommLink_Reset();
    } else {
        Comm_SetState(12);
    }
}
