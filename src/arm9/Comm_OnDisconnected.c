// decomp: module=unk_autoload_0 addr=0x0232acd8 name=Comm_OnDisconnected
#include "include/comm_port.h"
#include "include/comm_link.h"

void Comm_OnDisconnected(const WMStartConnectCallback *cb)
{
    CommPort_Reset();
    FUN_0232a648(0, NULL);
    if (G_023bd698.leaveRequested == 0) {
        if (Comm_GetState() == 6) {
            G_023bd698.rejoining = 1;
        }
        Comm_BeginRequest(Comm_ReopenRoom, FALSE);
    }
}
