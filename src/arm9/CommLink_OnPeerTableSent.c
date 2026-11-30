#include "include/comm_link.h"

void CommLink_OnPeerTableSent(void *arg)
{
    G_023bd698.peerTableBusy = 0;
    if (G_023bd698.peerTablePending != 0) {
        CommLink_SendPeerTable();
    }
}
