// decomp: module=unk_autoload_0 addr=0x0232acb8 name=Comm_OnConnected
#include "include/comm_state.h"

#pragma thumb on

void Comm_SetState(int state);
void FUN_0232b0d0(void);

void Comm_OnConnected(const CommConnectArg *arg)
{
    Comm_SetState(8);
    G_023bd698.aid = arg->aid;
    FUN_0232b0d0();
}
