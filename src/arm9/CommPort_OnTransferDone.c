// decomp: module=unk_autoload_0 addr=0x0232bac4 name=CommPort_OnTransferDone
#include "include/comm_state.h"

#pragma thumb on

u16 CommLink_GetAid(void);
void CommPort_HostNextAnnounce(void);

void CommPort_OnTransferDone(void *unused, const CommPortMsg *msg)
{
    if (G_023bd814.controlPending != 0) {
        G_023bd814.announceState = 3;
    } else {
        G_023bd814.announceState = 0;
    }
    G_023bd814.lastOffset = -1;
    if (G_023bd814.onReceive != NULL && msg->unk_c != 0) {
        G_023bd814.onReceive(G_023bd814.peer, G_023bd814.buf_30, G_023bd814.unk_18);
    }
    if (CommLink_GetAid() == 0 && G_023bd814.sending == 2) {
        G_023bd814.sending = 0;
        G_023bd814.peer = 0xffff;
    }
    CommPort_HostNextAnnounce();
}
