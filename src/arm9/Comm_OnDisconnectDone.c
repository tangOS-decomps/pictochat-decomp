// decomp: module=unk_autoload_0 addr=0x0232b030 name=Comm_OnDisconnectDone
#include "include/comm_state.h"

#pragma thumb on

BOOL Comm_HandleRequest(void);
void FUN_02329bd8(int state);
void CommLink_Reset(void);

void Comm_OnDisconnectDone(const CommCallbackArg *arg)
{
    if (Comm_HandleRequest()) {
        return;
    }
    if (arg->result == 0) {
        FUN_02329bd8(1);
        G_023bd698.leaveRequested = 0;
        G_023bd698.leaving = 0;
        CommLink_Reset();
    } else {
        FUN_02329bd8(12);
    }
}
