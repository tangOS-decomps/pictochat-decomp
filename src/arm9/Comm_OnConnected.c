// decomp: module=unk_autoload_0 addr=0x0232acb8 name=Comm_OnConnected
#include "include/comm_state.h"

void Comm_OnConnected(const WMStartConnectCallback *arg)
{
    Comm_SetState(8);
    G_023bd698.aid = arg->aid;
    Comm_StartWMMP();
}
