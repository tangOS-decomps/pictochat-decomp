// decomp: module=unk_autoload_0 addr=0x0232ba40 name=CommPort_OnHostData
#include "include/comm_ring.h"
#include "include/comm_link.h"
#include "include/comm_port.h"

void CommPort_OnHostData(const WMPortRecvCallback *arg, const CommPortMsg *msg)
{
    if (CommLink_GetAid() != 0) {
        return;
    }
    if (!CommRing_Push(&G_023bd864, arg->data, arg->length)) {
        Comm_DropLink();
        Comm_SetState(COMM_STATE_FAILED);
        return;
    }
    if (G_023bd814.announceState == 0) {
        CommPort_HostNextAnnounce();
    }
}
