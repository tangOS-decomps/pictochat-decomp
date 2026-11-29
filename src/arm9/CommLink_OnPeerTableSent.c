// decomp: module=unk_autoload_0 addr=0x0232a8a0 name=CommLink_OnPeerTableSent
#include "include/comm_state.h"

void CommLink_SendPeerTable(void);

void CommLink_OnPeerTableSent(void *arg)
{
    G_023bd698.peerTableBusy = 0;
    if (G_023bd698.peerTablePending != 0) {
        CommLink_SendPeerTable();
    }
}
