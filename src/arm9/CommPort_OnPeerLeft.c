// decomp: module=unk_autoload_0 addr=0x0232bc84 name=CommPort_OnPeerLeft
#include "include/comm_state.h"

#pragma thumb on

void CommRing_Clear(CommRing *ring);
void CommPort_HostNextAnnounce(void);

void CommPort_OnPeerLeft(const WMPortRecvCallback *arg)
{
    if (G_023bd814.peer != arg->aid) {
        return;
    }
    G_023bd814.peer = 0xffff;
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
