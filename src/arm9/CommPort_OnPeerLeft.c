// decomp: module=unk_autoload_0 addr=0x0232bc84 name=CommPort_OnPeerLeft
#include "include/comm_ring.h"
#include "include/comm_port.h"

void CommPort_OnPeerLeft(const WMPortRecvCallback *arg)
{
    if (G_023bd814.peer != arg->aid) {
        return;
    }
    G_023bd814.peer = COMM_PEER_NONE;
    if (G_023bd814.announceState != 0) {
        if (G_023bd814.controlPending != 0) {
            G_023bd814.announceState = 3;
        } else {
            G_023bd814.announceState = 0;
        }
    }
    G_023bd814.lastOffset = -1;
    CommRing_Clear(&G_023bd854);
    CommPort_HostNextAnnounce();
}
